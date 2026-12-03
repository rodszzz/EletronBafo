#pragma once
#include <Arduino.h>
#include <WebServer.h>

// Histórico persistente no SPIFFS em formato JSON Lines (um registro JSON
// por linha). Assim nunca é preciso carregar o histórico inteiro na RAM:
// gravar um teste é só um "append" de uma linha, e a contagem/próximo ID
// ficam em memória.
class StorageManager {
public:
  bool begin();

  // Adiciona um registro de teste ao histórico persistente
  bool appendRecord(const String &name, int rawADC, float voltage, float level01, const String &category);

  // Envia o histórico completo como um array JSON, em streaming (sem montar
  // tudo numa String na RAM)
  void streamHistoryJson(WebServer &server);

  // Quantidade de registros salvos atualmente (valor em cache, custo zero)
  int getHistoryCount() const { return count; }

  // Muda toda vez que o histórico muda (append/clear). A página web usa
  // isso para só baixar o histórico quando há algo novo.
  uint32_t getRevision() const { return revision; }

  // Apaga todo o histórico
  bool clearHistory();

private:
  int nextId = 1;
  int count = 0;
  uint32_t revision = 0;

  void scanFile();
  void migrateLegacyFile();
  bool trimToMax();
};
