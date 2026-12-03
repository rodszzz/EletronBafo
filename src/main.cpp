#include <Arduino.h>
#include "config.h"
#include "app_state.h"
#include "display_manager.h"
#include "mq3_sensor.h"
#include "battery_monitor.h"
#include "storage_manager.h"
#include "web_server_manager.h"

// ---------------------------------------------------------------
// Objetos globais
// ---------------------------------------------------------------
AppStatus status;
DisplayManager displayMgr;
MQ3Sensor mq3;
BatteryMonitor battery;
StorageManager storage;
WebServerManager webServer(status, storage);

// Controle de tempo do warmup
unsigned long warmupStartMs = 0;

// Baseline automático (média das leituras no fim do warmup)
double baselineSum = 0;
unsigned long baselineSamples = 0;
unsigned long lastBaselineSampleMs = 0;

// Controle de tempo do teste + amostragem
unsigned long testStartMs = 0;
unsigned long testDurationMs = TEST_SAMPLING_TIME_MS;
float testPeakVoltage = 0;
unsigned long lastSampleMs = 0;

// Média móvel das últimas MQ3_PEAK_SMOOTHING amostras do teste
float smoothBuf[MQ3_PEAK_SMOOTHING];
int smoothCount = 0;
int smoothIdx = 0;

// Controle de tempo da tela de resultado
unsigned long resultStartMs = 0;

// Controle de atualização do display e da bateria
unsigned long lastDisplayUpdateMs = 0;
unsigned long lastBatteryReadMs = 0;

// ---------------------------------------------------------------
void updateBatteryReading() {
#if BATTERY_ENABLED
  status.batteryVoltage = battery.readVoltage();
  status.batteryPercentage = battery.readPercentage();
#endif
}

void syncHistoryStatus() {
  status.historyCount = storage.getHistoryCount();
  status.historyRevision = storage.getRevision();
}

void finishBaseline() {
#if MQ3_AUTO_BASELINE
  if (baselineSamples > 0) {
    float measured = baselineSum / baselineSamples;
    if (measured >= MQ3_BASELINE_MIN_VALID && measured <= MQ3_BASELINE_MAX_VALID) {
      mq3.setBaseline(measured);
      status.baselineMeasured = true;
      Serial.printf("Baseline medido: %.3f V (%lu amostras)\n", measured, baselineSamples);
    } else {
      Serial.printf("Baseline medido fora da faixa (%.3f V) - usando o do config.h (%.3f V)\n",
                    measured, (float)MQ3_VOLTAGE_BASELINE);
    }
  }
#endif
  status.baselineVoltage = mq3.getBaseline();
}

void enterReadyState() {
  status.state = STATE_READY;
  syncHistoryStatus();
}

void enterTestingState(const String &name, unsigned long durationSec) {
  status.state = STATE_TESTING;
  status.lastName = name;
  if (durationSec < TEST_MIN_SEC || durationSec > TEST_MAX_SEC) durationSec = TEST_SAMPLING_TIME_MS / 1000;
  status.testTotalSec = durationSec;
  testDurationMs = durationSec * 1000UL;
  status.testElapsedSec = 0;
  testStartMs = millis();
  testPeakVoltage = 0;
  lastSampleMs = 0;
  smoothCount = 0;
  smoothIdx = 0;
}

// Guarda a amostra e devolve a média móvel das últimas N amostras
float pushSmoothedSample(float v) {
  smoothBuf[smoothIdx] = v;
  smoothIdx = (smoothIdx + 1) % MQ3_PEAK_SMOOTHING;
  if (smoothCount < MQ3_PEAK_SMOOTHING) smoothCount++;
  float sum = 0;
  for (int i = 0; i < smoothCount; i++) sum += smoothBuf[i];
  return sum / smoothCount;
}

void finishTestingState() {
  MQ3Reading r = mq3.classify(testPeakVoltage);

  status.lastRawADC = r.rawADC;
  status.lastVoltage = r.voltage;
  status.lastLevel01 = r.level01;
  status.lastCategory = r.category;

  if (!storage.appendRecord(status.lastName, r.rawADC, r.voltage, r.level01, r.category)) {
    Serial.println("Falha ao gravar o teste no SPIFFS!");
  }
  syncHistoryStatus();

  status.state = STATE_RESULT;
  resultStartMs = millis();
}

// ---------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\n=== Bafometro ESP32 - EletronJun ===");

  if (!displayMgr.begin()) {
    Serial.println("Falha ao iniciar o display SSD1306! Verifique a fiacao I2C.");
  }
  displayMgr.showBoot();

  mq3.begin();
#if BATTERY_ENABLED
  battery.begin();
#endif

  if (!storage.begin()) {
    Serial.println("Falha ao montar o SPIFFS!");
    displayMgr.showError("Falha no SPIFFS");
  }

  webServer.begin();

  status.state = STATE_WARMUP;
  status.warmupTotalSec = WARMUP_TIME_MS / 1000;
  status.warmupRemainingSec = status.warmupTotalSec;
  warmupStartMs = millis();
  status.baselineVoltage = mq3.getBaseline();
  syncHistoryStatus();

  updateBatteryReading();

  Serial.println("Conecte-se na rede Wi-Fi:");
  Serial.println(AP_SSID);
  Serial.println("Depois abra http://192.168.4.1 no navegador do celular.");
}

// ---------------------------------------------------------------
#if CALIBRATION_MODE
unsigned long lastCalPrintMs = 0;
#endif

void loop() {
  webServer.handleClient();

  unsigned long now = millis();

#if CALIBRATION_MODE
  // Modo calibração: imprime raw ADC e tensão continuamente, sem esperar
  // aquecimento nem passar pela máquina de estados normal.
  if (now - lastCalPrintMs >= CALIBRATION_PRINT_INTERVAL_MS) {
    lastCalPrintMs = now;
    int raw = mq3.readRawADC();
    float v = mq3.readVoltage();
    Serial.printf("RAW=%4d  V=%.3f\n", raw, v);
  }
  return; // não roda o resto do loop (warmup/testing/etc) nesse modo
#endif

  // Atualiza leitura de bateria a cada 2s (não precisa ser mais rápido)
#if BATTERY_ENABLED
  if (now - lastBatteryReadMs >= 2000) {
    lastBatteryReadMs = now;
    updateBatteryReading();
  }
#endif

  // -------------------- Máquina de estados --------------------
  switch (status.state) {

    case STATE_WARMUP: {
      unsigned long elapsedMs = now - warmupStartMs;
      if (elapsedMs >= WARMUP_TIME_MS) {
        finishBaseline();
        enterReadyState();
      } else {
        status.warmupRemainingSec = (WARMUP_TIME_MS - elapsedMs) / 1000 + 1;
#if MQ3_AUTO_BASELINE
        // Nos últimos segundos do aquecimento, mede o ar limpo
        if (WARMUP_TIME_MS - elapsedMs <= MQ3_BASELINE_WINDOW_MS &&
            now - lastBaselineSampleMs >= TEST_SAMPLE_INTERVAL_MS) {
          lastBaselineSampleMs = now;
          baselineSum += mq3.readVoltage();
          baselineSamples++;
        }
#endif
      }
      // Pedidos feitos durante o aquecimento são descartados
      status.testRequested = false;
      status.resetRequested = false;
      break;
    }

    case STATE_READY: {
      status.resetRequested = false;
      if (status.testRequested) {
        String name = status.pendingTestName;
        status.testRequested = false;
        enterTestingState(name, status.pendingTestSec);
      }
      break;
    }

    case STATE_TESTING: {
      unsigned long elapsedMs = now - testStartMs;

      // Amostragem periódica não bloqueante durante a janela de teste
      if (now - lastSampleMs >= TEST_SAMPLE_INTERVAL_MS) {
        lastSampleMs = now;
        float v = pushSmoothedSample(mq3.readVoltage());
        if (v > testPeakVoltage) testPeakVoltage = v;
      }

      status.testElapsedSec = elapsedMs / 1000;

      if (elapsedMs >= testDurationMs) {
        finishTestingState();
      }
      break;
    }

    case STATE_RESULT: {
      // Se o usuário já pedir outro teste pelo app, começa na hora.
      if (status.testRequested) {
        String name = status.pendingTestName;
        status.testRequested = false;
        enterTestingState(name, status.pendingTestSec);
      } else if (status.resetRequested ||
                 now - resultStartMs >= RESULT_DISPLAY_TIME_MS) {
        // Depois de um tempo mostrando o resultado, volta sozinho pro READY
        enterReadyState();
      }
      break;
    }
  }

  // -------------------- Atualização do display --------------------
  if (now - lastDisplayUpdateMs >= DISPLAY_UPDATE_INTERVAL_MS) {
    lastDisplayUpdateMs = now;

    switch (status.state) {
      case STATE_WARMUP:
        displayMgr.showWarmup(status.warmupRemainingSec, status.warmupTotalSec, status.batteryPercentage);
        break;
      case STATE_READY:
        displayMgr.showReady(status.batteryPercentage, status.historyCount);
        break;
      case STATE_TESTING:
        displayMgr.showTesting(status.testElapsedSec, status.testTotalSec, status.batteryPercentage);
        break;
      case STATE_RESULT:
        displayMgr.showResult(status.lastName, status.lastLevel01, status.lastCategory, status.batteryPercentage);
        break;
    }
  }
}
