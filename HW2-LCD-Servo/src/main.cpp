
#include <Arduino.h>
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>

// กำหนดขา
#define DHT_PIN 4
#define SERVO_PIN 18
#define RELAY_PIN 19
#define LED_RED 26
#define LED_GREEN 25

// สร้างอุปกรณ์
DHT dht(DHT_PIN, DHT22);
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo myServo;

// ตัวแปร
float temp, hum;
int angle = 0;
int direction = 2;

bool hotMode = false;

unsigned long lastRead = 0;
unsigned long lastServo = 0;

void setup() {
  Serial.begin(115200);

  dht.begin();

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  myServo.attach(SERVO_PIN);

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);

  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(LED_RED, HIGH);
  digitalWrite(LED_GREEN, LOW);

  lcd.print("Greenhouse");
  delay(2000);
  lcd.clear();
}

void loop() {

  // อ่าน Sensor ทุก 5 วินาที
  if (millis() - lastRead >= 5000) {
    lastRead = millis();

    temp = dht.readTemperature();
    hum = dht.readHumidity();

    if (isnan(temp) || isnan(hum)) {
      Serial.println("Sensor Error");
      return;
    }

    // แสดงผล LCD
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temp, 1);
    lcd.print(" C");

    lcd.setCursor(0, 1);
    lcd.print("Humi: ");
    lcd.print(hum, 1);
    lcd.print(" %");

    Serial.print("Temperature: ");
    Serial.println(temp);

    Serial.print("Humidity: ");
    Serial.println(hum);

    // ควบคุมอุปกรณ์
    if (temp >= 33) {
      hotMode = true;

      digitalWrite(RELAY_PIN, HIGH);
      digitalWrite(LED_GREEN, HIGH);
      digitalWrite(LED_RED, LOW);

    } else {
      hotMode = false;

      digitalWrite(RELAY_PIN, LOW);
      digitalWrite(LED_GREEN, LOW);
      digitalWrite(LED_RED, HIGH);

      angle = 0;
      direction = 2;
      myServo.write(0);
    }
  }

  // ทำให้ Servo ส่ายไปมา
  if (hotMode && millis() - lastServo >= 20) {
    lastServo = millis();

    angle += direction;

    if (angle >= 180) {
      angle = 180;
      direction = -2;
    }

    if (angle <= 0) {
      angle = 0;
      direction = 2;
    }

    myServo.write(angle);
  }
}
