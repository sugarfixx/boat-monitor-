#include <Arduino.h>
#include "logger.h"

#define FW_VERSION "0.1.0"

void setup()
{

    Serial.begin(115200);
    Serial.printf("Firmware: %s\n", FW_VERSION);
    delay(1000);

    logInfo("Boat Monitor Starting");
}

void loop()
{
    Serial.println("Heartbeat");
    delay(5000);
}