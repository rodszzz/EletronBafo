#pragma once
#include <Arduino.h>

struct MQ3Reading {
  int rawADC;          // 0-4095
  float voltage;        // tensão no pino do ADC (após o divisor)
  float level01;         // 0.0-1.0, nível relativo já normalizado
  String category;       // "Sobrio", "Atencao", "Alterado"
};

class MQ3Sensor {
public:
  void begin();

  // Uma amostra (média de MQ3_ADC_OVERSAMPLE leituras)
  int readRawADC();
  float readVoltage(); // usa a calibração de fábrica do ADC (eFuse)

  // Baseline (tensão em ar limpo) usado na classificação
  void setBaseline(float v) { baseline = v; }
  float getBaseline() const { return baseline; }

  // Converte uma tensão de pico em nível relativo + categoria
  MQ3Reading classify(float voltage);

private:
  float baseline = 0;
};
