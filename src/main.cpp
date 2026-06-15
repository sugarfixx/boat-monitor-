#include <Arduino.h>
#include "logger.h"

#define FW_VERSION "0.1.0"

void setup()
{
    Serial.begin(115200);
    delay(2000);

    Serial.println();
    Serial.println("================================");
    Serial.printf("Boat Monitor FW %s\n", FW_VERSION);
    Serial.println("================================");

    logInfo("System startup complete");
}

void loop()
{
    Serial.println("Heartbeat");
    delay(5000);
}