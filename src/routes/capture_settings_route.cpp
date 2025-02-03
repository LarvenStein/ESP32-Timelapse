#include "capture_settings_route.h"

static String processor(const String& var) {
    static std::map<String, String> varMap = {
        {"INTERVAL", readFile("/interval.txt")},
        {"UNTIL", formatTimestamp((time_t)atol(readFile("/duration.txt").c_str()), "%Y-%m-%dT%H:%M")}
    };

    auto it = varMap.find(var);
    return (it != varMap.end()) ? it->second : String();
}

void setupCaptureSettingsRoute(AsyncWebServer& server) {
    server.on("/settings", HTTP_GET, [](AsyncWebServerRequest *request) {
        request->send(LittleFS, "/capture_settings.html", "text/html", false, processor);
    });

    server.on("/settings", HTTP_POST, [](AsyncWebServerRequest *request) {
        String interval = request->arg("interval");
        String captureUntil = request->arg("until");

        time_t untilTimestamp = parseTimestamp(captureUntil, "%Y-%m-%dT%H:%M");

        writeFile("/interval.txt", interval);
        writeFile("/duration.txt", (String)untilTimestamp);
        
        request->redirect("/settings");
        ESP.restart();
    });
}