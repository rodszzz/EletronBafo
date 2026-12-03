#include "battery_monitor.h"
#include "config.h"

void BatteryMonitor::begin() {
  analogReadResolution(12);
  analogSetPinAttenuation(BATTERY_ADC_PIN, ADC_11db);
  pinMode(BATTERY_ADC_PIN, INPUT);
}

int BatteryMonitor::readRawADC() {
  // Média de várias amostras para reduzir ruído
  long sum = 0;
  for (int i = 0; i < BATTERY_ADC_SAMPLES; i++) {
    sum += analogRead(BATTERY_ADC_PIN);
    delayMicroseconds(200);
  }
  return sum / BATTERY_ADC_SAMPLES;
}

float BatteryMonitor::readVoltage() {
  int raw = readRawADC();
  float vAdc = (raw / ADC_RESOLUTION) * ADC_VREF;
  float vBattery = vAdc * BATTERY_DIVIDER_RATIO * BATTERY_CALIBRATION_FACTOR;
  return vBattery;
}

float BatteryMonitor::interpolatePercentage(float voltage) {
  // BATTERY_TABLE está em ordem decrescente de tensão
  if (voltage >= BATTERY_TABLE[0].voltage) {
    return BATTERY_TABLE[0].percentage;
  }
  if (voltage <= BATTERY_TABLE[BATTERY_TABLE_SIZE - 1].voltage) {
    return BATTERY_TABLE[BATTERY_TABLE_SIZE - 1].percentage;
  }

  for (int i = 0; i < BATTERY_TABLE_SIZE - 1; i++) {
    float vHigh = BATTERY_TABLE[i].voltage;
    float vLow = BATTERY_TABLE[i + 1].voltage;
    if (voltage <= vHigh && voltage >= vLow) {
      float pHigh = BATTERY_TABLE[i].percentage;
      float pLow = BATTERY_TABLE[i + 1].percentage;
      float fraction = (voltage - vLow) / (vHigh - vLow);
      return pLow + fraction * (pHigh - pLow);
    }
  }
  return 0;
}

uint8_t BatteryMonitor::readPercentage() {
  float v = readVoltage();
  float pct = interpolatePercentage(v);
  if (pct < 0) pct = 0;
  if (pct > 100) pct = 100;
  return (uint8_t)round(pct);
}
