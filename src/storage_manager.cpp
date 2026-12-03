#include "storage_manager.h"
#include "config.h"
#include <SPIFFS.h>
#include <ArduinoJson.h>

static const char *TMP_FILE_PATH = "/history.tmp";

bool StorageManager::begin() {
  if (!SPIFFS.begin(true)) { // true = formata se não conseguir montar
    return false;
  }
  migrateLegacyFile();
  if (!SPIFFS.exists(HISTORY_FILE_PATH)) {
    File f = SPIFFS.open(HISTORY_FILE_PATH, FILE_WRITE);
    if (f) f.close();
  }
  scanFile();
  revision = 1;
  return true;
}

// Versões antigas do firmware salvavam um único array JSON em
// /history.json. Converte (uma única vez) para o formato de linhas.
void StorageManager::migrateLegacyFile() {
  if (!SPIFFS.exists(LEGACY_HISTORY_FILE_PATH)) return;

  File in = SPIFFS.open(LEGACY_HISTORY_FILE_PATH, FILE_READ);
  File out = SPIFFS.open(HISTORY_FILE_PATH, FILE_APPEND);
  if (in && out && in.find('[')) {
    // Lê um objeto do array por vez, sem carregar o array inteiro
    StaticJsonDocument<512> rec;
    do {
      if (deserializeJson(rec, in) != DeserializationError::Ok) break;
      serializeJson(rec, out);
      out.print('\n');
    } while (in.findUntil(",", "]"));
  }
  if (in) in.close();
  if (out) out.close();
  SPIFFS.remove(LEGACY_HISTORY_FILE_PATH);
}

// Conta as linhas e descobre o próximo ID (lê um registro por vez)
void StorageManager::scanFile() {
  count = 0;
  nextId = 1;
  File f = SPIFFS.open(HISTORY_FILE_PATH, FILE_READ);
  if (!f) return;

  StaticJsonDocument<512> rec;
  while (f.available()) {
    String line = f.readStringUntil('\n');
    line.trim();
    if (line.length() == 0) continue;
    if (deserializeJson(rec, line) != DeserializationError::Ok) continue;
    count++;
    int id = rec["id"] | 0;
    if (id >= nextId) nextId = id + 1;
  }
  f.close();
}

bool StorageManager::appendRecord(const String &name, int rawADC, float voltage, float level01, const String &category) {
  StaticJsonDocument<384> rec;
  rec["id"] = nextId;
  rec["name"] = name;
  rec["timestamp_ms"] = millis(); // tempo desde o boot (sem RTC/NTP no modo AP offline)
  rec["raw_adc"] = rawADC;
  rec["voltage"] = serialized(String(voltage, 3));
  rec["level"] = serialized(String(level01, 4));
  rec["category"] = category;

  File f = SPIFFS.open(HISTORY_FILE_PATH, FILE_APPEND);
  if (!f) return false;
  serializeJson(rec, f);
  f.print('\n');
  f.close();

  nextId++;
  count++;
  revision++;

  // Só reescreve o arquivo quando passa um pouco do limite, para não
  // reescrever a cada teste
  if (count > MAX_HISTORY_RECORDS + HISTORY_TRIM_SLACK) {
    trimToMax();
  }
  return true;
}

// Mantém só os MAX_HISTORY_RECORDS registros mais recentes
bool StorageManager::trimToMax() {
  int toSkip = count - MAX_HISTORY_RECORDS;
  if (toSkip <= 0) return true;

  File in = SPIFFS.open(HISTORY_FILE_PATH, FILE_READ);
  File out = SPIFFS.open(TMP_FILE_PATH, FILE_WRITE);
  if (!in || !out) {
    if (in) in.close();
    if (out) out.close();
    return false;
  }

  int kept = 0;
  while (in.available()) {
    String line = in.readStringUntil('\n');
    line.trim();
    if (line.length() == 0) continue;
    if (toSkip > 0) { toSkip--; continue; }
    out.print(line);
    out.print('\n');
    kept++;
  }
  in.close();
  out.close();

  SPIFFS.remove(HISTORY_FILE_PATH);
  if (!SPIFFS.rename(TMP_FILE_PATH, HISTORY_FILE_PATH)) return false;
  count = kept;
  revision++;
  return true;
}

void StorageManager::streamHistoryJson(WebServer &server) {
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "application/json", "");
  server.sendContent("[");

  // Junta várias linhas num bloco de ~1 KB antes de enviar, para não
  // mandar um pacote TCP por registro
  String buf;
  buf.reserve(1200);
  File f = SPIFFS.open(HISTORY_FILE_PATH, FILE_READ);
  if (f) {
    bool first = true;
    while (f.available()) {
      String line = f.readStringUntil('\n');
      line.trim();
      if (line.length() == 0) continue;
      if (!first) buf += ',';
      buf += line;
      first = false;
      if (buf.length() >= 1024) {
        server.sendContent(buf);
        buf = "";
      }
    }
    f.close();
  }

  buf += ']';
  server.sendContent(buf);
  server.sendContent(""); // finaliza a resposta chunked
}

bool StorageManager::clearHistory() {
  File f = SPIFFS.open(HISTORY_FILE_PATH, FILE_WRITE); // FILE_WRITE trunca
  if (!f) return false;
  f.close();
  count = 0;
  nextId = 1;
  revision++;
  return true;
}
