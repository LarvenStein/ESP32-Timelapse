#include "wifi_manager.h"

IPAddress localIP;
IPAddress localGateway;
IPAddress subnetMask;


void initWiFi() {
    String ssid = readFile("/wifi_ssid.txt");
    String password = readFile("/wifi_password.txt");

    String ipAdress = readFile("/ip_address.txt");
    String gateway = readFile("/gateway.txt");
    String subnet = readFile("/subnet.txt");
    
    if (ssid.length() > 0 && password.length() > 0) {
        WiFi.mode(WIFI_STA);

        localIP.fromString(ipAdress);
        localGateway.fromString(gateway);
        subnetMask.fromString(subnet);

        if (!WiFi.config(localIP, localGateway, subnetMask)){
            Serial.println("STA Failed to configure");
            return;
        }
        
        WiFi.begin(ssid.c_str(), password.c_str());

        unsigned long startAttemptTime = millis();
        while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 10000) {
            delay(100);
        }
        
        if (WiFi.status() != WL_CONNECTED) {
            startAPMode();
        }
    } else {
        startAPMode();
    }
}

void startAPMode() {
    WiFi.softAP("ESP32-Timelapse-Setup", NULL);
}
