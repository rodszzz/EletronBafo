#include "web_server_manager.h"
#include "config.h"
#include "index_html.h"
#include <WiFi.h>
#include <ArduinoJson.h>

const byte DNS_PORT = 53;

WebServerManager::WebServerManager(AppStatus &status, StorageManager &storage)
  : server(80), status(status), storage(storage) {}

void WebServerManager::setupAccessPoint() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASSWORD, 1, 0, AP_MAX_CONNECTIONS);
  Serial.print("AP iniciado. IP: ");
  Serial.println(WiFi.softAPIP()); // normalmente 192.168.4.1
}

void WebServerManager::begin() {
  setupAccessPoint();

  // Inicia o servidor DNS captive portal redirecionando todas as requisições para o IP da ESP32
  dnsServer.start(DNS_PORT, "*", WiFi.softAPIP());

  setupRoutes();
  server.begin();
  Serial.println("Servidor HTTP e Captive Portal iniciados.");
}

void WebServerManager::handleClient() {
  dnsServer.processNextRequest();
  server.handleClient();
}

void WebServerManager::setupRoutes() {
  // Rotas principais da interface web
  server.on("/", HTTP_GET, [this]() { handleRoot(); });
  server.on("/index.html", HTTP_GET, [this]() { handleRoot(); });
  server.on("/favicon.ico", HTTP_GET, [this]() { handleFavicon(); });

  // Rotas de verificação de conectividade (Captive Portal de Android, iOS e Windows)
  // Isso evita o erro '[E][WebServer.cpp:638] _handleRequest(): request handler not found'
  server.on("/generate_204", HTTP_GET, [this]() { handleCaptivePortalRedirect(); });
  server.on("/gen_204", HTTP_GET, [this]() { handleCaptivePortalRedirect(); });
  server.on("/hotspot-detect.html", HTTP_GET, [this]() { handleCaptivePortalRedirect(); });
  server.on("/canonical.html", HTTP_GET, [this]() { handleCaptivePortalRedirect(); });
  server.on("/connecttest.txt", HTTP_GET, [this]() { handleCaptivePortalRedirect(); });
  server.on("/ncsi.txt", HTTP_GET, [this]() { handleCaptivePortalRedirect(); });

  // Rotas de API
  server.on("/status", HTTP_GET, [this]() { handleStatus(); });
  server.on("/test/start", HTTP_POST, [this]() { handleTestStart(); });
  server.on("/test/reset", HTTP_POST, [this]() { handleTestReset(); });
  server.on("/history", HTTP_GET, [this]() { handleHistory(); });
  server.on("/history/clear", HTTP_POST, [this]() { handleHistoryClear(); });

  server.onNotFound([this]() { handleNotFound(); });
}

void WebServerManager::handleRoot() {
  // A página vem sempre da Flash (PROGMEM). index_html.h é gerado de
  // data/index.html a cada build (tools/embed_html.py), então está sempre
  // em sincronia com o firmware - não precisa de 'uploadfs' (que, aliás,
  // apagaria o histórico salvo no SPIFFS).
  server.sendHeader("Cache-Control", "no-cache");
  server.send_P(200, "text/html; charset=utf-8", INDEX_HTML);
}

void WebServerManager::handleFavicon() {
  // Responde imediatamente com 204 No Content para evitar erros de favicon no console
  server.send(204, "image/x-icon", "");
}

void WebServerManager::handleCaptivePortalRedirect() {
  // Redireciona para a página inicial do Bafômetro
  server.sendHeader("Location", String("http://") + WiFi.softAPIP().toString() + "/", true);
  server.send(302, "text/plain", "");
}

void WebServerManager::handleStatus() {
  DynamicJsonDocument doc(1024);

  switch (status.state) {
    case STATE_WARMUP:  doc["state"] = "warmup"; break;
    case STATE_READY:   doc["state"] = "ready"; break;
    case STATE_TESTING: doc["state"] = "testing"; break;
    case STATE_RESULT:  doc["state"] = "result"; break;
  }

  doc["warmup_remaining_sec"] = status.warmupRemainingSec;
  doc["warmup_total_sec"] = status.warmupTotalSec;

  doc["test_elapsed_sec"] = status.testElapsedSec;
  doc["test_total_sec"] = status.testTotalSec;
  doc["test_default_sec"] = TEST_SAMPLING_TIME_MS / 1000;
  doc["test_min_sec"] = TEST_MIN_SEC;
  doc["test_max_sec"] = TEST_MAX_SEC;

  doc["battery_enabled"] = (bool)BATTERY_ENABLED;
#if BATTERY_ENABLED
  doc["battery_percentage"] = status.batteryPercentage;
  doc["battery_voltage"] = status.batteryVoltage;
#endif

  doc["last_name"] = status.lastName;
  doc["last_voltage"] = status.lastVoltage;
  doc["last_level"] = status.lastLevel01;
  doc["last_category"] = status.lastCategory;

  doc["history_count"] = status.historyCount;
  doc["history_rev"] = status.historyRevision;

  doc["baseline_voltage"] = status.baselineVoltage;
  doc["baseline_measured"] = status.baselineMeasured;

  String out;
  serializeJson(doc, out);
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "application/json", out);
}

void WebServerManager::handleTestStart() {
  server.sendHeader("Access-Control-Allow-Origin", "*");

  if (status.state != STATE_READY && status.state != STATE_RESULT) {
    server.send(409, "application/json", "{\"error\":\"Sistema nao esta pronto para iniciar um teste.\"}");
    return;
  }

  String body = server.arg("plain");
  DynamicJsonDocument doc(512);
  DeserializationError err = deserializeJson(doc, body);

  String name = "";
  if (!err && doc.containsKey("name")) {
    name = doc["name"].as<String>();
  }
  name.trim();
  if (name.length() == 0) name = "Anonimo";
  if (name.length() > 40) name = name.substring(0, 40);

  unsigned long sec = TEST_SAMPLING_TIME_MS / 1000;
  if (!err && doc.containsKey("duration_sec")) {
    long req = doc["duration_sec"].as<long>();
    if (req < TEST_MIN_SEC || req > TEST_MAX_SEC) {
      server.send(400, "application/json", "{\"error\":\"Tempo de medicao invalido.\"}");
      return;
    }
    sec = (unsigned long)req;
  }

  status.pendingTestName = name;
  status.pendingTestSec = sec;
  status.testRequested = true;

  server.send(200, "application/json", "{\"ok\":true}");
}

// "Realizar Novo Teste": sai da tela de resultado e volta para READY
void WebServerManager::handleTestReset() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  if (status.state == STATE_RESULT) {
    status.resetRequested = true;
  }
  server.send(200, "application/json", "{\"ok\":true}");
}

void WebServerManager::handleHistory() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Cache-Control", "no-store");
  storage.streamHistoryJson(server);
}

void WebServerManager::handleHistoryClear() {
  server.sendHeader("Access-Control-Allow-Origin", "*");

  // Exige {"confirm":"APAGAR"} no corpo, para que uma requisição acidental
  // (ou alguém mexendo pela rede) não apague tudo
  DynamicJsonDocument doc(128);
  DeserializationError err = deserializeJson(doc, server.arg("plain"));
  if (err || String((const char *)(doc["confirm"] | "")) != "APAGAR") {
    server.send(400, "application/json", "{\"ok\":false,\"error\":\"Confirmacao ausente.\"}");
    return;
  }

  if (status.state == STATE_TESTING) {
    server.send(409, "application/json", "{\"ok\":false,\"error\":\"Aguarde o teste terminar.\"}");
    return;
  }

  bool ok = storage.clearHistory();
  status.historyCount = storage.getHistoryCount();
  status.historyRevision = storage.getRevision();
  server.send(ok ? 200 : 500, "application/json", ok ? "{\"ok\":true}" : "{\"ok\":false}");
}

void WebServerManager::handleNotFound() {
  String uri = server.uri();

  // Detecta se a URL requisitada é de teste de conectividade (Captive Portal)
  if (uri.indexOf("generate_204") >= 0 ||
      uri.indexOf("gen_204") >= 0 ||
      uri.indexOf("hotspot-detect") >= 0 ||
      uri.indexOf("canonical.html") >= 0 ||
      uri.indexOf("connecttest.txt") >= 0 ||
      uri.indexOf("ncsi.txt") >= 0) {
    handleCaptivePortalRedirect();
    return;
  }

  // Se o Host acessado no navegador não for o IP direto da ESP32, redireciona para a raiz
  String host = server.hostHeader();
  if (host != WiFi.softAPIP().toString() && host != "192.168.4.1") {
    handleCaptivePortalRedirect();
    return;
  }

  server.send(404, "text/plain", "Nao encontrado");
}
