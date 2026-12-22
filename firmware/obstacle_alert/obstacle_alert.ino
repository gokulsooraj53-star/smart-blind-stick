// Smart Blind Stick, Arduino Uno: measures the distance ahead and vibrates harder as an obstacle gets closer.
#include "vibration.h"

const uint8_t TRIG_PIN = 8;
const uint8_t ECHO_PIN = 9;
const uint8_t MOTOR_PIN = 10;  // PWM

const uint32_t PING_EVERY_MS = 60;        // lets the previous echo die away
const uint32_t ECHO_TIMEOUT_US = 9000;    // about 150 cm there and back

uint16_t readings[3];
uint8_t nextReading = 0;
uint32_t lastPing = 0;
Vibration vibration = {0, 0, 0};

uint16_t readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  return pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US) / 58;  // sound takes about 58 us per cm, there and back
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(MOTOR_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  uint32_t now = millis();

  if (now - lastPing >= PING_EVERY_MS) {
    lastPing = now;
    readings[nextReading] = readDistanceCm();
    nextReading = (nextReading + 1) % 3;
    uint16_t cm = middleOf(readings[0], readings[1], readings[2]);
    vibration = vibrationFor(cm);
    Serial.println(cm);
  }

  analogWrite(MOTOR_PIN, motorOn(vibration, millis()) ? vibration.strength : 0);
}
