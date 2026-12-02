#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  Serial.print("Car unit MAC address: ");
  Serial.println(WiFi.macAddress());
}

void loop() {}
