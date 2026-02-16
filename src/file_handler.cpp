#include "file_handler.h"

void initFileSystem() {
    Serial.println("Mounting LittleFS...");
    if(!LittleFS.begin(false)){
        Serial.println("LittleFS Mount Failed!");
        return;
    }
    Serial.println("LittleFS mounted");
    
    Serial.println("Mounting SD_MMC...");
    if(!SD_MMC.begin()){
        Serial.println("SD Card Mount Failed!");
        return;
    }
    Serial.println("SD_MMC mounted");
}

String readFile(const char* path) {
    File file = LittleFS.open(path, "r");
    if (!file) {
        return String();
    }
    String content = file.readString();
    file.close();
    return content;
}

void writeFile(const char* path, const String& content) {
    File file = LittleFS.open(path, "w");
    if (!file) {
        return;
    }
    file.print(content);
    file.close();
}

bool saveImageToSD(const uint8_t* buf, size_t len, const char* filename) {
    File file = SD_MMC.open(filename, FILE_WRITE);
    if (!file) {
        return false;
    }
    file.write(buf, len);
    file.close();
    return true;
}
