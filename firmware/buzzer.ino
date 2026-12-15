void buzzerBeep(int ms) {
  digitalWrite(BUZZER_PIN, HIGH);
  vTaskDelay(ms / portTICK_PERIOD_MS);
  digitalWrite(BUZZER_PIN, LOW);
}

void buzzerTask(void* param) {
  int pattern;
  for (;;) {
    if (xQueueReceive(buzzerQueue, &pattern, portMAX_DELAY)) {
      Serial.print(">> BUZZER patron: ");
      Serial.println(pattern);
      switch (pattern) {
        case 1:
          buzzerBeep(80);
          vTaskDelay(60 / portTICK_PERIOD_MS);
          buzzerBeep(100);
          break;
        case 2:
          buzzerBeep(150);
          break;
        case 3:
          buzzerBeep(60);
          vTaskDelay(40 / portTICK_PERIOD_MS);
          buzzerBeep(60);
          vTaskDelay(40 / portTICK_PERIOD_MS);
          buzzerBeep(130);
          break;
        case 4:
          buzzerBeep(100);
          vTaskDelay(50 / portTICK_PERIOD_MS);
          buzzerBeep(220);
          break;
        case 5:
          buzzerBeep(380);
          break;
        case 6:
          buzzerBeep(80);
          break;
        case 7:
          buzzerBeep(60);
          vTaskDelay(40 / portTICK_PERIOD_MS);
          buzzerBeep(60);
          vTaskDelay(40 / portTICK_PERIOD_MS);
          buzzerBeep(110);
          break;
        case 9:
          buzzerBeep(80);
          vTaskDelay(50 / portTICK_PERIOD_MS);
          buzzerBeep(80);
          vTaskDelay(50 / portTICK_PERIOD_MS);
          buzzerBeep(160);
          break;
      }
    }
  }
}