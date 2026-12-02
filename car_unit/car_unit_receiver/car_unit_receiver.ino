/*
  Car Unit — Receiver
  ---------------------
  Receives a command from the hand unit via ESP32 and
  drives the L298N accordingly.
*/

#include <esp_now.h>
#include <WiFi.h>

#define IN1 4
#define IN2 5
#define IN3 8
#define IN4 7
#define ENA 15
#define ENB 16

typedef struct Message {
  int command; // 0=stop, 1=forward, 2=backward, 3=left, 4=right
} Message;

Message incoming;

void stopCar() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

void forward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void reverse() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void turnLeft() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void turnRight() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void onDataRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  memcpy(&incoming, data, sizeof(incoming));

  switch (incoming.command) {
    case 1: forward();   Serial.println("FORWARD");  break;
    case 2: reverse();   Serial.println("BACKWARD"); break;
    case 3: turnLeft();  Serial.println("LEFT");     break;
    case 4: turnRight(); Serial.println("RIGHT");    break;
    default: stopCar();  Serial.println("STOP");     break;
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  digitalWrite(ENA, HIGH);
  digitalWrite(ENB, HIGH);
  stopCar();

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed!");
    return;
  }

  esp_now_register_recv_cb(onDataRecv);
  Serial.println("Car unit ready, waiting for commands...");
}

void loop() {
  // nothing needed here, everything happens in onDataRecv callback
}
