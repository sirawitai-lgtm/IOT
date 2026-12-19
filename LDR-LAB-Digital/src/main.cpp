#include <Arduino.h>

const int RELAY_PIN = 12;
const int LDR_PIN = 23; 

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LDR_PIN, INPUT);
}

void loop() {
  int ldrValue = digitalRead(LDR_PIN);
  
  if (ldrValue == HIGH) { // Adjust threshold as needed
    digitalWrite(RELAY_PIN, HIGH); // Turn on relay
  } else {
    digitalWrite(RELAY_PIN, LOW); // Turn off relay
  }
  delay(100); // Delay for stability
}
