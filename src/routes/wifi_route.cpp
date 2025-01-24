#include "wifi_route.h"

String processor(const String& var) {
    static std::map<String, String> varMap = {
        {"ip", readFile("/localIP.txt")},
        {"gateway", readFile("/gateway.txt")},
        {"subnet", readFile("/subnet.txt")},
        {"ssid", readFile("/wifi_ssid.txt")}
    };

    auto it = varMap.find(var);
    return (it != varMap.end()) ? it->second : String();
}

void setupWifiConfigRoute(AsyncWebServer& server) {
    server.on("/wifi", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(LittleFS, "/wifi_config.html", "text/html", processor);
    });
    
    server.on("/wifi", HTTP_POST, [](AsyncWebServerRequest *request){
        String ssid = request->arg("ssid");
        String password = request->arg("password");
        String ip = request->arg("ip");
        String gateway = request->arg("gateway");
        String subnet = request->arg("subnet");

        writeFile("/wifi_ssid.txt", ssid);
        writeFile("/wifi_password.txt", password);
        writeFile("/localIP.txt", ip);
        writeFile("/gateway.txt", gateway);
        writeFile("/subnet.txt", subnet);

        request->send(200, "text/plain", "WiFi settings saved. Rebooting...");
        delay(1000);
        ESP.restart();
    });
}
