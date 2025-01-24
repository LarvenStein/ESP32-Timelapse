#ifndef WIFI_ROUTE_H
#define WIFI_ROUTE_H

#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include "LittleFS.h"
#include "../file_handler.h"
#include <map>

void setupWifiConfigRoute(AsyncWebServer& server);

#endif