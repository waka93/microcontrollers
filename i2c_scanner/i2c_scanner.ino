#include <Wire.h>

void setup() {
    Wire.begin();
    Serial.begin(9600);
}

void loop() {
    Serial.println("Scanning I2C bus...");

    int found = 0;
    for (byte addr = 1; addr < 127; addr++) {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0) {
            Serial.print("Device found at 0x");
            Serial.println(addr, HEX);
            found++;
        }
    }

    if (found == 0)
        Serial.println("No I2C devices found.");
    else
        Serial.println("Scan complete.");

    delay(3000);
}
