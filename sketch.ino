/*
 * Simple Biometric Access Control with Real-Time Logging
 * Arduino Uno, simulated in Wokwi
 *
 * The fingerprint sensor is emulated with 3 push buttons:
 *   Button 1 = Finger of User 1 (registered)
 *   Button 2 = Finger of User 2 (registered)
 *   Button 3 = Unknown finger   (not registered)
 *
 * Database : access count per user, stored in EEPROM
 * Logging  : every event printed live to the Serial Monitor (9600 baud)
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <EEPROM.h>

const uint8_t PIN_FINGER[3] = {2, 3, 4};   // buttons to GND (INPUT_PULLUP)
const uint8_t PIN_GREEN = 7;
const uint8_t PIN_RED   = 8;

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---- Database: EEPROM address 0 and 1 hold the access count of user 1 and 2 ----
uint8_t getCount(uint8_t user)           { return EEPROM.read(user - 1) == 255 ? 0 : EEPROM.read(user - 1); }
void    setCount(uint8_t user, uint8_t c) { EEPROM.write(user - 1, c); }

// ---- Emulated sensor: returns 0 = no finger, 1..3 = finger ID ----
uint8_t scanFinger() {
  for (uint8_t i = 0; i < 3; i++) {
    if (digitalRead(PIN_FINGER[i]) == LOW) {
      delay(30);                                       // debounce
      while (digitalRead(PIN_FINGER[i]) == LOW) {}     // wait for release
      return i + 1;
    }
  }
  return 0;
}

// ---- Real-time log: time(s), result, user ----
void logEvent(const char *result, uint8_t user, uint8_t count) {
  Serial.print(millis() / 1000);
  Serial.print(F(" s | "));
  Serial.print(result);
  Serial.print(F(" | user "));
  Serial.print(user);
  Serial.print(F(" | total accesses "));
  Serial.println(count);
}

void showReady() {
  lcd.clear();
  lcd.print(F("Place finger..."));
}

void setup() {
  Serial.begin(9600);
  for (uint8_t i = 0; i < 3; i++) pinMode(PIN_FINGER[i], INPUT_PULLUP);
  pinMode(PIN_GREEN, OUTPUT);
  pinMode(PIN_RED, OUTPUT);
  lcd.init();
  lcd.backlight();
  Serial.println(F("Biometric system started"));
  showReady();
}

void loop() {
  uint8_t finger = scanFinger();
  if (finger == 0) return;

  lcd.clear();
  if (finger == 1 || finger == 2) {              // registered user -> grant
    uint8_t c = getCount(finger) + 1;
    setCount(finger, c);
    lcd.print(F("ACCESS GRANTED"));
    lcd.setCursor(0, 1);
    lcd.print(F("User "));
    lcd.print(finger);
    digitalWrite(PIN_GREEN, HIGH);
    logEvent("GRANTED", finger, c);
  } else {                                       // unknown finger -> deny
    lcd.print(F("ACCESS DENIED"));
    lcd.setCursor(0, 1);
    lcd.print(F("Unknown finger"));
    digitalWrite(PIN_RED, HIGH);
    logEvent("DENIED", 0, 0);
  }
  delay(2000);
  digitalWrite(PIN_GREEN, LOW);
  digitalWrite(PIN_RED, LOW);
  showReady();
}
