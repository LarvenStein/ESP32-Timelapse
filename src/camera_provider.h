#ifndef CAMERA_PROVIDER_H
#define CAMERA_PROVIDER_H

#include <Arduino.h>
//#include <../libs/TinyEXIF/TinyEXIF.h>
#include "esp_camera.h"
#include "file_handler.h"
#include "utils/time_utils.h"
#include <vector>


bool initCamera();

void captureAndSaveImage(time_t timestamp);

#endif // CAMERA_PROVIDER_H
