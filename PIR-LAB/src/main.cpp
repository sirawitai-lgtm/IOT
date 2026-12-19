#include <Arduino.h>

const int PIR_PIN = 23;
const int RELAY_PIN = 12;


void setup() {
  pinMode(PIR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
}

void loop() {
  int pirValue = digitalRead(PIR_PIN);
  
  if (pirValue == HIGH) { // Motion detected
    digitalWrite(RELAY_PIN, HIGH); // Turn on relay
  } else {
    digitalWrite(RELAY_PIN, LOW); // Turn off relay
  }
  delay(100); // Delay for stability
}

