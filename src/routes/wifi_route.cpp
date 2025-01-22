#include "wifi_route.h"

void setupWifiConfigRoute(AsyncWebServer& server) {
    server.on("/wifi", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(LittleFS, "/wifi_config.html", "text/html");
    });
    
    server.on("/wifi", HTTP_POST, [](AsyncWebServerRequest *request){
        String ssid = request->arg("ssid");
        String password = request->arg("password");
        writeFile("/wifi_ssid.txt", ssid);
        writeFile("/wifi_password.txt", password);
        request->send(200, "text/plain", "WiFi settings saved. Rebooting...");
        delay(1000);
        ESP.restart();
    });
}
