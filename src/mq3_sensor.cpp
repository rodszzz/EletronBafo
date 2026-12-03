#include "mq3_sensor.h"
#include "config.h"

void MQ3Sensor::begin() {
  analogReadResolution(12);          // 0-4095
  analogSetPinAttenuation(MQ3_ADC_PIN, ADC_11db); // permite ler até ~3.1V
  pinMode(MQ3_ADC_PIN, INPUT);
  baseline = MQ3_VOLTAGE_BASELINE;
}

int MQ3Sensor::readRawADC() {
  long sum = 0;
  for (int i = 0; i < MQ3_ADC_OVERSAMPLE; i++) {
    sum += analogRead(MQ3_ADC_PIN);
  }
  return sum / MQ3_ADC_OVERSAMPLE;
}

float MQ3Sensor::readVoltage() {
  // analogReadMilliVolts aplica a curva de calibração gravada de fábrica no
  // chip, corrigindo boa parte da não-linearidade do ADC da ESP32
  long sum = 0;
  for (int i = 0; i < MQ3_ADC_OVERSAMPLE; i++) {
    sum += analogReadMilliVolts(MQ3_ADC_PIN);
  }
  return (sum / (float)MQ3_ADC_OVERSAMPLE) / 1000.0f;
}

MQ3Reading MQ3Sensor::classify(float voltage) {
  MQ3Reading r;
  r.voltage = voltage;
  r.rawADC = (int)((voltage / ADC_VREF) * ADC_RESOLUTION);

  float delta = voltage - baseline;
  if (delta < 0) delta = 0;

  float span = MQ3_VOLTAGE_MAX - baseline;
  r.level01 = span > 0 ? (delta / span) : 0;
  if (r.level01 > 1.0) r.level01 = 1.0;

  if (delta < MQ3_THRESHOLD_ATENCAO) {
    r.category = "Sobrio";
  } else if (delta < MQ3_THRESHOLD_ALTERADO) {
    r.category = "Atencao";
  } else {
    r.category = "Alterado";
  }

  return r;
}
