#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <NTPClient.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include "LittleFS.h"
#include "soc/soc.h"           // Disable brownour problems
#include "soc/rtc_cntl_reg.h"  // Disable brownour problems
#include "file_handler.h"
#include "wifi_manager.h"
#include "routes/capture_settings_route.h"
#include "routes/index_route.h"
#include "routes/wifi_route.h"
#include "routes/capture_list_route.h"
#include "camera_provider.h"


AsyncWebServer server(80);
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 0, 60000); // Update interval set to 60 seconds

void setup() {
   // WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);
    Serial.begin(115200);
    delay(1000); // Give power supply time to stabilize
    Serial.println("=== BOOT START ===");

    pinMode(4, OUTPUT);
    digitalWrite(4, LOW);
    Serial.println("Flash LED off");
    
    initCamera();
    initFileSystem();
    initWiFi();
    

    // Initialize NTP client
    timeClient.begin();
    timeClient.update();

    // Set up HTTP Routes
    setupIndexRoute(server);
    setupWifiConfigRoute(server);
    setupCaptureSettingsRoute(server);    
    setupRawListingRoute(server);
    setupHtmlListingRoute(server);

    server.serveStatic("/", LittleFS, "/");
    server.serveStatic("/captures", SD_MMC, "/");

    server.begin();

    Serial.println("=== BOOT COMPLETE ===");
}

void loop() {
    Serial.println("Hewwo :3");
    timeClient.update();
    time_t now = timeClient.getEpochTime();

    int interval = readFile("/interval.txt").toInt();
    time_t until = (time_t)atol(readFile("/duration.txt").c_str());
    time_t last_capture = (time_t)atol(readFile("/last_capture.txt").c_str());


    if (now - last_capture >= interval && now < until) {
        captureAndSaveImage(now);
        Serial.println("Capturing image at: " + formatTimestamp(now, "%Y-%m-%dT%H:%M:%S"));
        writeFile("/last_capture.txt", (String)now);
    }
}