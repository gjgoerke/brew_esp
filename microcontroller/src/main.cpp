#include <Arduino.h>

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("ESP32 Brew Controller Starting...");
  
  // Your setup code here
}

void loop() {
  // Your main loop code here
  Serial.println("Running...");
  delay(1000);
}

