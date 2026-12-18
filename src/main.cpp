#include <Arduino.h>
#include "drivers/iButton/iButton.h"

// Use Serial for USB connection on Arduino Nano
iButton myIButton(Serial);

void setup() {
    // Standard baud rate for many modules, adjust if necessary (e.g., 115200)
    Serial.begin(9600);
    delay(2000); // Give time for serial connection to stabilize
}

void loop() {
    // Read key every 2 seconds
    uint16_t key = myIButton.readKey();
    if (key != 0) {
        // Logic for when a key is detected
        Serial.println(key);
    }

    // Example: Write a specific key to the module every 10 seconds
    static unsigned long lastWrite = 0;
    if (millis() - lastWrite > 10000) {
        myIButton.writeKey(12345);
        lastWrite = millis();
    }



    delay(2000);
}