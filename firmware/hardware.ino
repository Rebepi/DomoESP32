void setupHardware() {
  Serial.println(">> Iniciando hardware...");
  for (int i = 0; i < NUM_DIM; i++) {
    ledcAttachChannel(dimmable[i].pin, 5000, 8, dimmable[i].ch);
    ledcWrite(dimmable[i].pin, 0);
  }
  for (int i = 0; i < NUM_DIG; i++) {
    pinMode(digital_devs[i].pin, OUTPUT);
    digitalWrite(digital_devs[i].pin, LOW);
  }
  servoPuerta.attach(SERVO_PIN, 500, 2400);
  servoPuerta.write(0);
  pinMode(MIC_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  digitalWrite(BUZZER_PIN, HIGH);
  delay(100);
  digitalWrite(BUZZER_PIN, LOW);
  delay(80);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(200);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println(">> Hardware listo");
}

void sendDeviceControl(String deviceId, bool state, int brightness) {
  if (WiFi.status() != WL_CONNECTED) return;
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.begin(client, String(BACKEND_STR) + "/api/control");
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(3000);
  String body = "{\"device\":\"" + deviceId + "\",\"state\":" + (state ? "true" : "false") + ",\"brightness\":" + String(brightness) + "}";
  http.POST(body);
  http.end();
}

void executeClapAction() {
  String target = "";
  bool isDoor = false;
  if (xSemaphoreTake(clapMutex, pdMS_TO_TICKS(50)) == pdTRUE) {
    target = clapActionTarget;
    isDoor = clapActionDoor;
    xSemaphoreGive(clapMutex);
  }
  if (target.length() == 0) return;

  Serial.print(">> Ejecutando accion clap: ");
  Serial.println(target);

  if (isDoor) {
    doorCacheState = !doorCacheState;
    lastDoorState  = doorCacheState;
    servoPuerta.write(doorCacheState ? 90 : 0);
    sendDeviceControl("door", doorCacheState, 0);
    return;
  }
  for (int i = 0; i < NUM_DIM; i++) {
    if (String(dimmable[i].id) == target) {
      bool ns = !devCacheState[i];
      devCacheState[i] = ns;
      ledcWrite(dimmable[i].pin, ns ? 255 : 0);
      sendDeviceControl(target, ns, ns ? 100 : 0);
      return;
    }
  }
  for (int i = 0; i < NUM_DIG; i++) {
    if (String(digital_devs[i].id) == target) {
      bool ns = !devCacheState[NUM_DIM + i];
      devCacheState[NUM_DIM + i] = ns;
      digitalWrite(digital_devs[i].pin, ns ? HIGH : LOW);
      sendDeviceControl(target, ns, 0);
      return;
    }
  }
}