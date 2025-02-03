#ifndef CAPPTURE_SETTINGS_ROUTE_H
#define CAPPTURE_SETTINGS_ROUTE_H

#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include "LittleFS.h"
#include "file_handler.h"
#include "../utils/time_utils.h"
#include <map>

void setupCaptureSettingsRoute(AsyncWebServer& server);

#endif 
