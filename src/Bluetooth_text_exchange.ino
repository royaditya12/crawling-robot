#include <SoftwareSerial.h>  // Include the library

SoftwareSerial BT(10, 11);  // RX = 10, TX = 9 (Adjust according to your wiring)

void setup() {
    Serial.begin(9600);  // Communication with Serial Monitor (USB)
    BT.begin(9600);      // Communication with HC-05 Bluetooth
    Serial.println("Bluetooth Ready!");  
}

void loop() {
    // Receive data from Bluetooth and display it in Serial Monitor
    if (BT.available()) {  
        char received = BT.read();  // Read a single character from Bluetooth
        Serial.print(received);
    }

    // Send data from Serial Monitor to Bluetooth
    if (Serial.available()) {  
        char data = Serial.read();  // Read a single character from Serial Monitor
        BT.write(data);  // Send it to the Bluetooth device
    }
}

