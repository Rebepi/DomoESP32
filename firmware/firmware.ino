#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <ESP32Servo.h>
#include <Preferences.h>
#include <LiquidCrystal.h>
#include "esp_wifi.h"
#include "esp_netif.h"
#include "config.h"
#include "html_page.h"
#include "html_home.h"

WebServer         server(80);
Servo             servoPuerta;
Preferences       prefs;
QueueHandle_t     buzzerQueue;
SemaphoreHandle_t clapMutex;

struct DevPin { const char* id; int pin; int ch; };
DevPin dimmable[] = {
  {"sala_techo",   1,  0},
  {"dorm_techo",   6,  1},
  {"cocina_techo", 10, 2},
  {"bano_techo",   12, 3},
  {"ext_entrada",  15, 4},
  {"ext_jardin",   16, 5}
};
const int NUM_DIM = sizeof(dimmable) / sizeof(dimmable[0]);

struct DigPin { const char* id; int pin; };
DigPin digital_devs[] = {
  {"sala_lampara",     2},
  {"sala_tv",          4},
  {"sala_ventilador",  5},
  {"dorm_lampara",     7},
  {"dorm_ac",          8},
  {"dorm_ventilador",  9},
  {"cocina_extractor", 11},
  {"bano_extractor",   17}
};
const int NUM_DIG = sizeof(digital_devs) / sizeof(digital_devs[0]);

bool devCacheState[14] = {false};

struct ClapConfig { String target; };
ClapConfig clapConfigs[3];

volatile bool clapActionPending = false;
volatile bool clapActionDoor    = false;
String        clapActionTarget  = "";

bool          lastDoorState  = false;
bool          doorCacheState = false;

String        connectionResult = "";
String        assignedIP       = "";
volatile bool natEnabled       = false;
volatile bool natPending       = false;
volatile bool wifiSavePending  = false;
volatile bool staConnecting    = false;
unsigned long staStartTime     = 0;
unsigned long lastReconnect    = 0;
const unsigned long RECONNECT_INTERVAL = 30000;

String pendingSSID    = "";
String pendingPass    = "";
bool   pendingConnect = false;
String savedSSID      = "";
String savedPass      = "";

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("=== INICIANDO ESP32 ===");

  prefs.begin("clap", true);
  clapConfigs[0].target = prefs.getString("target1", "none");
  clapConfigs[1].target = prefs.getString("target2", "none");
  clapConfigs[2].target = prefs.getString("target3", "none");
  prefs.end();

  prefs.begin("wifi", true);
  savedSSID = prefs.getString("ssid", "");
  savedPass = prefs.getString("pass", "");
  prefs.end();

  Serial.println("Clap config cargada:");
  for (int i = 0; i < 3; i++) {
    Serial.print("  "); Serial.print(i + 1); Serial.print(" palmada(s) -> ");
    Serial.println(clapConfigs[i].target);
  }

  buzzerQueue = xQueueCreate(10, sizeof(int));
  clapMutex   = xSemaphoreCreateMutex();

  setupHardware();
  setupLCD();

  WiFi.onEvent(onWiFiEvent);
  esp_wifi_set_ps(WIFI_PS_NONE);
  WiFi.mode(WIFI_AP_STA);
  delay(100);
  WiFi.softAP(AP_SSID_STR, AP_PASS_STR);
  delay(200);
  Serial.print("AP iniciado: ");
  Serial.println(WiFi.softAPIP());

  if (savedSSID.length() > 0) {
    startSTAConnection(savedSSID, savedPass);
  }

  server.on("/",                HTTP_OPTIONS, handleOptions);
  server.on("/home",            HTTP_OPTIONS, handleOptions);
  server.on("/connect",         HTTP_OPTIONS, handleOptions);
  server.on("/check",           HTTP_OPTIONS, handleOptions);
  server.on("/disconnect",      HTTP_OPTIONS, handleOptions);
  server.on("/api/clap-config", HTTP_OPTIONS, handleOptions);
  server.on("/api/buzzer",      HTTP_OPTIONS, handleOptions);

  server.on("/",                HTTP_GET,  handleRoot);
  server.on("/home",            HTTP_GET,  handleHome);
  server.on("/connect",         HTTP_POST, handleConnect);
  server.on("/check",           HTTP_GET,  handleCheck);
  server.on("/disconnect",      HTTP_GET,  handleDisconnect);
  server.on("/api/clap-config", HTTP_GET,  handleGetClapConfig);
  server.on("/api/clap-config", HTTP_POST, handleSetClapConfig);
  server.on("/api/buzzer",      HTTP_POST, handleBuzzerEndpoint);

  server.begin();
  Serial.println("Servidor HTTP iniciado");

  xTaskCreate(pollTask,   "poll",   8192, NULL, 1, NULL);
  xTaskCreate(buzzerTask, "buzzer", 4096, NULL, 2, NULL);
  xTaskCreate(clapTask,   "clap",   4096, NULL, 1, NULL);
}

void loop() {
  server.handleClient();
  if (pendingConnect) {
    pendingConnect = false;
    startSTAConnection(pendingSSID, pendingPass);
  }
  handleSTAConnection();
  if (wifiSavePending) {
    wifiSavePending = false;
    prefs.begin("wifi", false);
    prefs.putString("ssid", savedSSID);
    prefs.putString("pass", savedPass);
    prefs.end();
  }
  if (natPending) enableNAT();
  if (!staConnecting && !pendingConnect && WiFi.status() != WL_CONNECTED && savedSSID.length() > 0) {
    if (millis() - lastReconnect > RECONNECT_INTERVAL) {
      startSTAConnection(savedSSID, savedPass);
    }
  }
  delay(2);
}