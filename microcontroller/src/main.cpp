#include <Arduino.h>
#include <WiFi.h>

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("ESP32 Brew Controller Starting...");
  
  String ssid = WIFI_SSID;
  String password = WIFI_PASSWORD;
  
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  
  // Wait for connection
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  Serial.println();
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("WiFi connected! IP address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.print("WiFi connection failed. Status: ");
    Serial.println(WiFi.status());
  }
}

void loop() {
  // Your main loop code here
  delay(100);
}

float tempStream() {
  return (static_cast <float> (rand()) / static_cast <float> (RAND_MAX))* 100;
}

