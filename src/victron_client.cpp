#include <Arduino.h>
#include <NimBLEDevice.h>

#include "victron_client.h"

void inspectVictronDevice(const char *macAddress)
{
    Serial.println();
    Serial.println("=== VICTRON CLIENT INSPECT ===");
    Serial.print("Connecting to: ");
    Serial.println(macAddress);

    Serial.println("Stopping BLE scan before connecting");
    NimBLEDevice::getScan()->stop();
    delay(500);

    // Type 0 = public address. If connection fails, we may need type 1 = random.
    NimBLEAddress address(std::string(macAddress), 1);

    NimBLEClient *client = NimBLEDevice::createClient();

    if (!client->connect(address))
    {
        Serial.println("Victron connection failed");
        NimBLEDevice::deleteClient(client);
        return;
    }

    Serial.println("Connected to Victron device");

    std::vector<NimBLERemoteService *> services = client->getServices(true);

    if (services.empty())
    {
        Serial.println("No services found");
        client->disconnect();
        NimBLEDevice::deleteClient(client);
        return;
    }

    Serial.println("Services:");

    for (NimBLERemoteService *service : services)
    {
        Serial.println("--------------------------------");
        Serial.print("Service UUID: ");
        Serial.println(service->getUUID().toString().c_str());

        std::vector<NimBLERemoteCharacteristic *> characteristics =
            service->getCharacteristics(true);

        if (characteristics.empty())
        {
            Serial.println("  No characteristics");
            continue;
        }

        for (NimBLERemoteCharacteristic *characteristic : characteristics)
        {
            Serial.print("  Characteristic UUID: ");
            Serial.println(characteristic->getUUID().toString().c_str());

            Serial.print("    Can read: ");
            Serial.println(characteristic->canRead() ? "yes" : "no");

            Serial.print("    Can notify: ");
            Serial.println(characteristic->canNotify() ? "yes" : "no");

            Serial.print("    Can write: ");
            Serial.println(characteristic->canWrite() ? "yes" : "no");

            if (characteristic->canRead())
            {
                std::string value = characteristic->readValue();

                Serial.print("    Value length: ");
                Serial.println(value.length());

                Serial.print("    Value HEX: ");
                for (uint8_t b : value)
                {
                    Serial.printf("%02X ", b);
                }
                Serial.println();
            }
        }
    }

    client->disconnect();
    NimBLEDevice::deleteClient(client);

    Serial.println("Victron inspection complete");
}