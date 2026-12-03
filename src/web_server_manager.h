#pragma once
#include <WebServer.h>
#include <DNSServer.h>
#include "app_state.h"
#include "storage_manager.h"

class WebServerManager {
public:
  WebServerManager(AppStatus &status, StorageManager &storage);

  void begin();
  void handleClient(); // chamar a cada iteração do loop()

private:
  WebServer server;
  DNSServer dnsServer;
  AppStatus &status;
  StorageManager &storage;

  void setupAccessPoint();
  void setupRoutes();

  void handleRoot();
  void handleFavicon();
  void handleCaptivePortalRedirect();
  void handleStatus();
  void handleTestStart();
  void handleTestReset();
  void handleHistory();
  void handleHistoryClear();
  void handleNotFound();
};
