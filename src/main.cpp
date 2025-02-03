#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include "LittleFS.h"
#include "file_handler.h"
#include "wifi_manager.h"
#include "routes/capture_settings_route.h"
#include "routes/index_route.h"
#include "routes/wifi_route.h"

AsyncWebServer server(80);

void setup() {
    Serial.begin(115200);

    initFileSystem();
    initWiFi();

    // Set up HTTP Routes
    setupIndexRoute(server);
    setupWifiConfigRoute(server);
    setupCaptureSettingsRoute(server);    

    server.serveStatic("/", LittleFS, "/");

    server.begin();
}

void loop() {

}