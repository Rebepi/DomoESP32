void clapTask(void* param) {
  int           clapCount   = 0;
  unsigned long windowStart = 0;
  unsigned long lastEdge    = 0;
  bool          windowOpen  = false;
  bool          prevState   = LOW;

  Serial.println(">> clapTask iniciada, escuchando en GPIO " + String(MIC_PIN));

  for (;;) {
    bool          cur = digitalRead(MIC_PIN);
    unsigned long now = millis();

    if (cur && !prevState && (now - lastEdge > 150)) {
      lastEdge = now;
      Serial.println(">> PALMADA DETECTADA");
      if (!windowOpen) {
        windowOpen  = true;
        windowStart = now;
        clapCount   = 1;
        Serial.println(">> Ventana abierta, palmada #1");
      } else {
        clapCount++;
        Serial.print(">> Palmada #");
        Serial.println(clapCount);
      }
    }
    prevState = cur;

    if (windowOpen && (now - windowStart > 700)) {
      windowOpen = false;
      Serial.print(">> Ventana cerrada. Palmadas detectadas: ");
      Serial.println(clapCount);

      if (clapCount >= 1 && clapCount <= 3) {
        String target = "none";
        if (xSemaphoreTake(clapMutex, pdMS_TO_TICKS(50)) == pdTRUE) {
          target = clapConfigs[clapCount - 1].target;
          if (target != "none") {
            clapActionTarget  = target;
            clapActionDoor    = (target == "door");
            clapActionPending = true;
          }
          xSemaphoreGive(clapMutex);
        }
        Serial.print(">> Target para "); Serial.print(clapCount); Serial.print(" palmada(s): ");
        Serial.println(target);
        if (target != "none") {
          int pat = 7;
          xQueueSend(buzzerQueue, &pat, 0);
          Serial.println(">> ACCION PENDIENTE ejecutada");
        } else {
          Serial.println(">> Sin accion configurada para este conteo");
        }
      } else {
        Serial.println(">> Conteo fuera de rango, sin accion");
      }

      clapCount = 0;
    }
    vTaskDelay(pdMS_TO_TICKS(5));
  }
}