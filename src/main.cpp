#include <Arduino.h>

#include "logger.h"
#include "ble_scanner.h"
#include "victron_client.h"

#define FW_VERSION "0.1.0"

void setup()
{
    Serial.begin(115200);
    delay(2000);

    Serial.println();
    Serial.println("================================");
    Serial.printf("Boat Monitor FW %s\n", FW_VERSION);
    Serial.println("================================");

    logInfo("System startup");

    setupBleScanner();
    startBleScanner();

    delay(5000);
    inspectVictronDevice("c5:a0:d1:31:85:ba");
}

void loop()
{
    delay(5000);
}