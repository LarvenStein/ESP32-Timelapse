#include "wifi_route.h"

static String processor(const String& var) {
    static std::map<String, String> varMap = {
        {"IP", readFile("/localIP.txt")},
        {"GATEWAY", readFile("/gateway.txt")},
        {"SUBNET", readFile("/subnet.txt")},
        {"SSID", readFile("/wifi_ssid.txt")},
        {"P_DNS", readFile("/primaryDNS.txt")},
        {"S_DNS", readFile("/secondaryDNS.txt")}
    };

    auto it = varMap.find(var);
    return (it != varMap.end()) ? it->second : String();
}
void setupWifiConfigRoute(AsyncWebServer& server) {
    server.on("/wifi", HTTP_GET, [](AsyncWebServerRequest *request){
       request->send(LittleFS, "/wifimanager.html", "text/html", false, processor);
    });
    
    server.on("/wifi", HTTP_POST, [](AsyncWebServerRequest *request){
        String ssid = request->arg("ssid");
        String password = request->arg("pass");
        String ip = request->arg("ip");
        String gateway = request->arg("gateway");
        String subnet = request->arg("subnet");
        String primaryDNS = request->arg("p_dns");
        String secondaryDNS = request->arg("s_dns");

        writeFile("/wifi_ssid.txt", ssid);
        writeFile("/wifi_password.txt", password);
        writeFile("/localIP.txt", ip);
        writeFile("/gateway.txt", gateway);
        writeFile("/subnet.txt", subnet);
        writeFile("/primaryDNS.txt", primaryDNS);
        writeFile("/secondaryDNS.txt", secondaryDNS);

        String newLocation = "http://" + ip;
        request->redirect(newLocation);
        delay(1000);

        ESP.restart();
    });
}
