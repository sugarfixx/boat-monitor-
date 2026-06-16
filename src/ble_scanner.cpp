#include <Arduino.h>
#include <NimBLEDevice.h>

#include "ble_scanner.h"

class BoatScanCallbacks : public NimBLEScanCallbacks
{
    void onResult(const NimBLEAdvertisedDevice *device) override
    {
        Serial.println("----------------");

        String mac = device->getAddress().toString().c_str();

        Serial.print("MAC: ");
        Serial.println(mac);

        Serial.print("RSSI: ");
        Serial.println(device->getRSSI());

        if (device->haveName())
        {
            String name = device->getName().c_str();

            Serial.print("Name: ");
            Serial.println(name);

            if (name.indexOf("IP22") >= 0)
            {
                Serial.println(">>> VICTRON IP22 FOUND <<<");
                Serial.println("=== VICTRON DETAILS ===");

                if (device->haveManufacturerData())
                {
                    std::string data = device->getManufacturerData();

                    Serial.print("Manufacturer data length: ");
                    Serial.println(data.length());

                    Serial.print("Manufacturer data HEX: ");
                    for (uint8_t b : data)
                    {
                        Serial.printf("%02X ", b);
                    }
                    Serial.println();
                }
                
                if (device->haveServiceUUID())
                {
                    Serial.print("Service UUID: ");
                    Serial.println(device->getServiceUUID().toString().c_str());
                }
            }

            if (name.indexOf("Fridge") >= 0)
            {
                Serial.println(">>> COOLER / FRIDGE FOUND <<<");
            }
        }
    }
};

void setupBleScanner()
{
    Serial.println("Initializing BLE scanner");

    NimBLEDevice::init("");

    NimBLEScan *scan = NimBLEDevice::getScan();

    scan->setScanCallbacks(new BoatScanCallbacks());

    scan->setActiveScan(true);
    scan->setInterval(100);
    scan->setWindow(50);

    Serial.println("BLE scanner initialized");
}

void startBleScanner()
{
    NimBLEScan *scan = NimBLEDevice::getScan();

    scan->start(0, false, true);

    Serial.println("BLE scan started");
}