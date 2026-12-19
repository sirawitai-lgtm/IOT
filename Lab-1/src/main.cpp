
#include <Arduino.h>

#define LED_RED 25
#define LED_GREEN 26
#define BUTTON 21

void setup() {
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);
}

void loop() {

  int buttonState = digitalRead(BUTTON);

  if (buttonState == LOW) {
    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_GREEN, LOW);
  }
  else {
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, HIGH);
  }

}
