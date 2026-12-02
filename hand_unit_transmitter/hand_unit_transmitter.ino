/*
  Hand Unit — Transmitter
  -------------------------
  Reads tilt from the sensor and sends a simple command
  (0=stop, 1=forward, 2=backward, 3=left, 4=right) to the
  car unit via ESP32

  IMPORTANT: replace carMacAddress below with your car unit's
  actual MAC address (from get_mac_address.ino).
*/

#include <esp_now.h>
#include <WiFi.h>
#include <Wire.h>

// ---- Car unit's MAC address ----
uint8_t carMacAddress[] = {0xB8, 0x1F, 0x3F, 0xDA, 0x1B, 0x10};

const int MPU_ADDR = 0x68;
const float THRESHOLD = 0.35; // tune this based on your real tilt readings

typedef struct Message {
  int command; // 0=stop, 1=forward, 2=backward, 3=left, 4=right
} Message;

Message outgoing;
esp_now_peer_info_t peerInfo;

void onDataSent(const wifi_tx_info_t *tx_info, esp_now_send_status_t status) {
  // optional: could print success/fail here for debugging
}

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22); // SDA = G21, SCL = G22

  // Wake up sensor
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0x00);
  Wire.endTransmission(true);

  // Set +/-2g range
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x1C);
  Wire.write(0x00);
  Wire.endTransmission(true);

  // ESP-NOW setup
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed!");
    return;
  }

  esp_now_register_send_cb(onDataSent);

  memcpy(peerInfo.peer_addr, carMacAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer!");
    return;
  }

  Serial.println("Hand unit ready.");
}

void loop() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6, true);

  int16_t rawX = Wire.read() << 8 | Wire.read();
  int16_t rawY = Wire.read() << 8 | Wire.read();
  int16_t rawZ = Wire.read() << 8 | Wire.read();

  float ax = rawX / 16384.0;
  float ay = rawY / 16384.0;

  int command;
  if (ay > THRESHOLD) {
    command = 1; // forward
  } else if (ay < -THRESHOLD) {
    command = 2; // backward
  } else if (ax > THRESHOLD) {
    command = 4; // right
  } else if (ax < -THRESHOLD) {
    command = 3; // left
  } else {
    command = 0; // stop
  }

  outgoing.command = command;
  esp_now_send(carMacAddress, (uint8_t *)&outgoing, sizeof(outgoing));

  Serial.print("Sent command: ");
  Serial.println(command);

  delay(150);
}
