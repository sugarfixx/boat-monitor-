#include <Arduino.h>
#include "logger.h"

void logInfo(const char *message)
{
    Serial.print("[INFO] ");
    Serial.println(message);
}
