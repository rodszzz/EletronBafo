#pragma once
#include <Arduino.h>

enum SystemState {
  STATE_WARMUP,
  STATE_READY,
  STATE_TESTING,
  STATE_RESULT
};

// Estado compartilhado entre o loop principal e o servidor web.
// O webserver só LÊ estes campos (exceto pendingTestName/testRequested e
// resetRequested, que ele escreve ao receber POST /test/start e
// POST /test/reset). Webserver e loop() rodam na mesma thread, então não há
// condição de corrida.
struct AppStatus {
  SystemState state = STATE_WARMUP;

  unsigned long warmupTotalSec = 0;
  unsigned long warmupRemainingSec = 0;

  unsigned long testTotalSec = 0;
  unsigned long testElapsedSec = 0;

  uint8_t batteryPercentage = 0;
  float batteryVoltage = 0;

  // Último resultado calculado
  String lastName = "";
  int lastRawADC = 0;
  float lastVoltage = 0;
  float lastLevel01 = 0;
  String lastCategory = "";

  float baselineVoltage = 0;   // baseline do MQ-3 em uso
  bool baselineMeasured = false; // true = medido no warmup, false = valor do config.h

  int historyCount = 0;
  uint32_t historyRevision = 0; // muda a cada alteração do histórico

  // Preenchido pelo webserver quando o usuário pede pra iniciar um teste
  bool testRequested = false;
  String pendingTestName = "";
  unsigned long pendingTestSec = 0; // duração pedida pelo site (segundos)

  // Preenchido pelo webserver quando o usuário toca em "Realizar Novo Teste"
  bool resetRequested = false;
};
