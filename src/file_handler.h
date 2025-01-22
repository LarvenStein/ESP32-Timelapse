#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include <Arduino.h>
#include <SD_MMC.h>
#include <LittleFS.h>

void initFileSystem();

String readFile(const char* path);

void writeFile(const char* path, const String& content);

bool saveImageToSD(const uint8_t* buf, size_t len, const char* filename);

#endif // FILE_HANDLER_H
