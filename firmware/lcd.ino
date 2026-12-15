LiquidCrystal lcd(LCD_RS, LCD_E, LCD_D4, LCD_D5, LCD_D6, LCD_D7);

String lastLcdLine0 = "";
String lastLcdLine1 = "";

void setupLCD() {
  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Casa Inteligente");
  lcd.setCursor(0, 1);
  lcd.print("Iniciando...    ");
  lastLcdLine0 = "Casa Inteligente";
  lastLcdLine1 = "Iniciando...    ";
}

void updateLCD() {
  bool tvOn     = devCacheState[NUM_DIM + 1];
  bool salaLuz  = devCacheState[0] || devCacheState[NUM_DIM + 0];
  bool salaVent = devCacheState[NUM_DIM + 2];
  bool dormAC   = devCacheState[NUM_DIM + 4];
  bool dormVent = devCacheState[NUM_DIM + 5];

  String line0 = doorCacheState ? "Puerta: Abierta " : "Puerta: Cerrada ";
  String line1;

  if (tvOn) {
    line1 = "TV: Encendida   ";
  } else if (dormAC) {
    line1 = "Aire: Encendido ";
  } else if (salaVent || dormVent) {
    line1 = "Ventilador: ON  ";
  } else if (salaLuz) {
    line1 = "Sala: Encendida ";
  } else {
    int activeCount = 0;
    for (int i = 0; i < NUM_DIM + NUM_DIG; i++) {
      if (devCacheState[i]) activeCount++;
    }
    if (activeCount > 0) {
      line1 = "Activos: " + String(activeCount) + "      ";
      line1 = line1.substring(0, 16);
    } else {
      line1 = "Todo apagado    ";
    }
  }

  if (line0 != lastLcdLine0) {
    lcd.setCursor(0, 0);
    lcd.print(line0);
    lastLcdLine0 = line0;
  }
  if (line1 != lastLcdLine1) {
    lcd.setCursor(0, 1);
    lcd.print(line1);
    lastLcdLine1 = line1;
  }
}