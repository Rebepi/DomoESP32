void pollBackend() {
  if (clapActionPending) {
    clapActionPending = false;
    executeClapAction();
    updateLCD();
  }

  if (WiFi.status() != WL_CONNECTED) return;

  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.begin(client, String(BACKEND_STR) + "/api/status");
  http.setTimeout(3000);
  int code = http.GET();

  if (code == 200) {
    String payload = http.getString();
    StaticJsonDocument<2048> doc;
    if (!deserializeJson(doc, payload)) {
      bool door = doc["door"] | false;
      if (door != lastDoorState) {
        lastDoorState  = door;
        doorCacheState = door;
        servoPuerta.write(door ? 90 : 0);
        int pat = door ? 1 : 2;
        xQueueSend(buzzerQueue, &pat, 0);
      }

      JsonObject devObj = doc["devices"];
      JsonObject briObj = doc["brightness"];

      for (int i = 0; i < NUM_DIM; i++) {
        bool state       = devObj[dimmable[i].id] | false;
        int  bri         = briObj[dimmable[i].id] | (state ? 100 : 0);
        int  pwm         = state ? map(bri, 0, 100, 0, 255) : 0;
        ledcWrite(dimmable[i].pin, pwm);
        devCacheState[i] = state;
      }

      for (int i = 0; i < NUM_DIG; i++) {
        bool state                 = devObj[digital_devs[i].id] | false;
        digitalWrite(digital_devs[i].pin, state ? HIGH : LOW);
        devCacheState[NUM_DIM + i] = state;
      }

      updateLCD();
    }
  }

  http.end();
}

void pollTask(void* param) {
  for (;;) {
    pollBackend();
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}