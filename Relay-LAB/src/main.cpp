#include <Arduino.h>

const int RELAY_PIN = 12;
const int BUTTON_PIN = 23;

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  int buttonState = digitalRead(BUTTON_PIN);
  if (buttonState == LOW) { 
    
    digitalWrite(RELAY_PIN, HIGH); // Turn on the relay
  } else {
    digitalWrite(RELAY_PIN, LOW); // Turn off the relay
  }
  delay(50); // Small delay to debounce the button
}
