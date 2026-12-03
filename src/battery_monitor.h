#pragma once
#include <Arduino.h>

class BatteryMonitor {
public:
  void begin();

  // Tensão real da bateria (já corrigida pelo divisor + fator de calibração)
  float readVoltage();

  // Percentual estimado (0-100) via tabela de calibração por faixas
  uint8_t readPercentage();

  // Leitura crua do ADC (útil para calibração manual via Serial)
  int readRawADC();

private:
  float interpolatePercentage(float voltage);
};
