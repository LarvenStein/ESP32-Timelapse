#ifndef CAPTURE_LIST_ROUTE_H
#define CAPTURE_LIST_ROUTE_H

#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>
#include <SD_MMC.h>


void setupRawListingRoute(AsyncWebServer& server);

#endif // CAPTURE_LIST_JSON_ROUTE_H
