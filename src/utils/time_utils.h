#ifndef TIME_UTILS_H
#define TIME_UTILS_H

#include <ctime>
#include <Arduino.h>
#include <iostream>

time_t parseTimestamp(const String& datetime, const String& format);
String formatTimestamp(time_t timestamp, const String& format);

#endif // TIME_UTILS_H