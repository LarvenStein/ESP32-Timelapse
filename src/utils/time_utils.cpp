#include "time_utils.h"

time_t parseTimestamp(const String& datetime, const String& format) {
    struct tm tm = {0};
    if (strptime(datetime.c_str(), format.c_str(), &tm) == nullptr) {
        std::cerr << "Failed to parse date/time string: " << datetime.c_str() << std::endl;
        return -1;
    }
    return mktime(&tm);
}

String formatTimestamp(time_t timestamp, const String& format) {
    struct tm *tm = localtime(&timestamp);
    if (tm == nullptr) {
        std::cerr << "Failed to convert timestamp: " << timestamp << std::endl;
        return "";
    }

    char buffer[80];
    if (strftime(buffer, sizeof(buffer), format.c_str(), tm) == 0) {
        std::cerr << "Failed to format timestamp: " << timestamp << std::endl;
        return "";
    }

    return String(buffer);
}