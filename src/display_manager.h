#pragma once
#include <Adafruit_GFX.h>
#include "config.h"
#if OLED_CONTROLLER_SH1106
  #include <Adafruit_SH110X.h>
  typedef Adafruit_SH1106G OledDriver;
  #define OLED_WHITE SH110X_WHITE
#else
  #include <Adafruit_SSD1306.h>
  typedef Adafruit_SSD1306 OledDriver;
  #define OLED_WHITE SSD1306_WHITE
#endif

class DisplayManager {
public:
  DisplayManager();
  bool begin();

  void showBoot();
  void showWarmup(unsigned long secondsLeft, unsigned long totalSeconds, uint8_t batteryPct);
  void showReady(uint8_t batteryPct, int historyCount);
  void showTesting(unsigned long secondsElapsed, unsigned long totalSeconds, uint8_t batteryPct);
  void showResult(const String &name, float level01, const String &category, uint8_t batteryPct);
  void showError(const String &msg);

  // Converte texto UTF-8 (com acentos) para ASCII simples, que é o que a
  // fonte padrão do OLED consegue desenhar. Ex: "João Ângelo" -> "Joao Angelo"
  static String toAscii(const String &utf8);

private:
  OledDriver display;
  void drawHeader(const char *title, uint8_t batteryPct);
  void drawBatteryIcon(int x, int y, uint8_t percentage);
  void drawProgressBar(int x, int y, int w, int h, float fraction);
};
