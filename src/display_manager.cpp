#include "display_manager.h"
#include "config.h"
#include <Wire.h>

DisplayManager::DisplayManager()
  : display(OLED_WIDTH, OLED_HEIGHT, &Wire, -1) {}

bool DisplayManager::begin() {
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  Wire.setClock(OLED_I2C_CLOCK_HZ);
#if OLED_CONTROLLER_SH1106
  if (!display.begin(OLED_ADDRESS, true)) {
    return false;
  }
#else
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    return false;
  }
#endif
  display.clearDisplay();
  display.setTextColor(OLED_WHITE);
  display.setTextWrap(false); // texto longo é cortado em vez de invadir a linha de baixo
  display.display();
  return true;
}

String DisplayManager::toAscii(const String &utf8) {
  String out;
  out.reserve(utf8.length());
  const char *s = utf8.c_str();
  for (size_t i = 0; s[i]; i++) {
    uint8_t c = (uint8_t)s[i];
    if (c < 0x80) { out += (char)c; continue; }

    // Letras latinas acentuadas: UTF-8 0xC3 0x80..0xBF (U+00C0..U+00FF)
    if (c == 0xC3 && s[i + 1]) {
      uint8_t d = (uint8_t)s[++i];
      static const char MAP[] =
        "AAAAAAACEEEEIIII"   // C0-CF: ÀÁÂÃÄÅÆÇÈÉÊËÌÍÎÏ
        "DNOOOOOxOUUUUYTs"   // D0-DF: ÐÑÒÓÔÕÖ×ØÙÚÛÜÝÞß
        "aaaaaaaceeeeiiii"   // E0-EF
        "dnooooo/ouuuuyty";  // F0-FF
      if (d >= 0x80 && d <= 0xBF) out += MAP[d - 0x80];
      else out += '?';
      continue;
    }

    // Qualquer outro caractere multibyte (emoji etc.): pula os bytes de
    // continuação e troca por '?'
    while (s[i + 1] && ((uint8_t)s[i + 1] & 0xC0) == 0x80) i++;
    out += '?';
  }
  return out;
}

void DisplayManager::drawBatteryIcon(int x, int y, uint8_t percentage) {
  // Ícone simples de bateria no canto: contorno + preenchimento proporcional
  display.drawRect(x, y, 20, 10, OLED_WHITE);
  display.drawRect(x + 20, y + 3, 2, 4, OLED_WHITE); // terminal
  int fillWidth = map(percentage, 0, 100, 0, 16);
  display.fillRect(x + 2, y + 2, fillWidth, 6, OLED_WHITE);
}

void DisplayManager::drawHeader(const char *title, uint8_t batteryPct) {
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(title);
#if BATTERY_ENABLED
  drawBatteryIcon(OLED_WIDTH - 24, 0, batteryPct);
#else
  (void)batteryPct;
#endif
  display.drawLine(0, 10, OLED_WIDTH, 10, OLED_WHITE);
}

void DisplayManager::drawProgressBar(int x, int y, int w, int h, float fraction) {
  if (fraction < 0) fraction = 0;
  if (fraction > 1) fraction = 1;
  display.drawRect(x, y, w, h, OLED_WHITE);
  int fillW = (int)((w - 2) * fraction);
  display.fillRect(x + 1, y + 1, fillW, h - 2, OLED_WHITE);
}

void DisplayManager::showBoot() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 20);
  display.println("Bafometro EletronJun");
  display.setCursor(0, 35);
  display.println("Inicializando...");
  display.display();
}

void DisplayManager::showWarmup(unsigned long secondsLeft, unsigned long totalSeconds, uint8_t batteryPct) {
  display.clearDisplay();
  drawHeader("Aquecendo sensor", batteryPct);

  display.setTextSize(1);
  display.setCursor(0, 18);
  display.println("Aguarde o sensor");
  display.setCursor(0, 28);
  display.println("MQ-3 estabilizar...");

  display.setTextSize(2);
  display.setCursor(40, 40);
  display.print(secondsLeft);
  display.print("s");

  float fraction = totalSeconds > 0 ? (float)(totalSeconds - secondsLeft) / (float)totalSeconds : 0;
  drawProgressBar(0, 58, OLED_WIDTH, 6, fraction);

  display.display();
}

void DisplayManager::showReady(uint8_t batteryPct, int historyCount) {
  display.clearDisplay();
  drawHeader("Pronto", batteryPct);

  display.setTextSize(1);
  display.setCursor(0, 20);
  display.println("Conecte no Wi-Fi:");
  display.setCursor(0, 30);
  display.println(AP_SSID);

  display.setCursor(0, 45);
  display.print("Testes salvos: ");
  display.print(historyCount);

  display.setCursor(0, 55);
  display.println("Inicie pelo celular");
  display.display();
}

void DisplayManager::showTesting(unsigned long secondsElapsed, unsigned long totalSeconds, uint8_t batteryPct) {
  display.clearDisplay();
  drawHeader("Assopre agora!", batteryPct);

  display.setTextSize(1);
  display.setCursor(0, 20);
  display.println("Sopre continuamente");
  display.setCursor(0, 30);
  display.println("perto do sensor");

  display.setTextSize(2);
  display.setCursor(40, 42);
  unsigned long remaining = (secondsElapsed >= totalSeconds) ? 0 : (totalSeconds - secondsElapsed);
  display.print(remaining);
  display.print("s");

  float fraction = totalSeconds > 0 ? (float)secondsElapsed / (float)totalSeconds : 0;
  drawProgressBar(0, 58, OLED_WIDTH, 6, fraction);

  display.display();
}

void DisplayManager::showResult(const String &name, float level01, const String &category, uint8_t batteryPct) {
  display.clearDisplay();
  drawHeader("Resultado", batteryPct);

  display.setTextSize(1);
  display.setCursor(0, 16);
  display.print("Nome: ");
  String shown = name.length() ? toAscii(name) : String("-");
  if (shown.length() > OLED_NAME_MAX_CHARS) shown = shown.substring(0, OLED_NAME_MAX_CHARS);
  display.println(shown);

  display.setCursor(0, 28);
  display.print("Nivel: ");
  display.print((int)(level01 * 100));
  display.println("%");

  display.setTextSize(2);
  display.setCursor(0, 42);
  display.println(category);

  display.display();
}

void DisplayManager::showError(const String &msg) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("ERRO:");
  display.setCursor(0, 15);
  display.println(msg);
  display.display();
}
