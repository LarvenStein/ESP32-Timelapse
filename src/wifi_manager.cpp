#include "wifi_manager.h"

void initWiFi() {
    String ssid = readFile("/wifi_ssid.txt");
    String password = readFile("/wifi_password.txt");
    
    if (ssid.length() > 0 && password.length() > 0) {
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
