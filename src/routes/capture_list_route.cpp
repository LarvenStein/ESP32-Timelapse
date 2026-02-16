#include "capture_list_route.h"

void setupRawListingRoute(AsyncWebServer& server) {
    server.on("/captures.json", HTTP_GET, [](AsyncWebServerRequest *request) {
        File root = SD_MMC.open("/");
        if (!root) {
            request->send(500, "application/json", "{\"error\":\"Failed to open directory\"}");
            return;
        }
        if (!root.isDirectory()) {
            request->send(500, "application/json", "{\"error\":\"Not a directory\"}");
            return;
        }

        std::vector<String> filenames;
        File file = root.openNextFile();
        while (file) {
            if (!file.isDirectory()) {
                filenames.push_back(String(file.name()));
            }
            file = root.openNextFile();
        }

        // Sort filenames by date (assuming the date is at the end of the filename)
        std::sort(filenames.begin(), filenames.end());

        // Create JSON array
        DynamicJsonDocument doc(1024);
        JsonArray array = doc.to<JsonArray>();
        for (const auto& filename : filenames) {
            array.add(filename);
        }

        String output;
        serializeJson(doc, output);
        request->send(200, "application/json", output);
    });
}

void setupHtmlListingRoute(AsyncWebServer& server) {
    server.on("/timelapse", HTTP_GET, [](AsyncWebServerRequest *request) {
        request->send(LittleFS, "/timelapse.html", "text/html", false);
    });
  
}