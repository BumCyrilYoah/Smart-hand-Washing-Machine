/*
  Cynoza Labs - Automatic Touchless Hand Washing Machine
  Arduino Uno
  Ultrasonic-triggered pump with LCD status messages
  and a 3-LED state indicator (Blue = idle, Red = working, Green = cycle complete)
*/
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---- Pin definitions ----
const int TRIG_PIN   = 9;
const int ECHO_PIN   = 10;
const int RELAY_PIN  = 7;
const int LED_BLUE   = 4;   // Idle
const int LED_RED    = 5;   // Working (pump running)
const int LED_GREEN  = 6;   // Suggestion: cycle-complete / sanitized indicator

// ---- Settings ----
const int   TRIGGER_DISTANCE_CM   = 15;   // Activation distance
const unsigned long PUMP_MAX_RUNTIME     = 8000;  // Safety cutoff: 8s max continuous pump run
const unsigned long GOODBYE_DISPLAY_TIME = 2500;  // ms to show "Goodbye"

LiquidCrystal_I2C lcd(0x27, 16, 2); 

enum State { IDLE, ACTIVE, DONE };
State currentState = IDLE;

unsigned long pumpStartTime = 0;
unsigned long doneStartTime = 0;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);

  digitalWrite(RELAY_PIN, HIGH);

  lcd.init();
  lcd.backlight();
  goIdle();
}

void loop() {
  long distance = readDistanceCM();
  switch (currentState) {

    case IDLE:
      if (distance > 0 && distance <= TRIGGER_DISTANCE_CM) {
        goActive();
      }
      break;

    case ACTIVE:
      // Stay active while a hand remains under the sensor, with a safety timeout
      if (distance <= 0 || distance > TRIGGER_DISTANCE_CM) {
        goDone();
      } else if (millis() - pumpStartTime > PUMP_MAX_RUNTIME) {
        goDone(); // safety cutoff even if hand hasn't moved
      }
      break;

    case DONE:
      if (millis() - doneStartTime > GOODBYE_DISPLAY_TIME) {
        goIdle();
      }
      break;
  }

  delay(100); // small sample/debounce delay
}

// ---------- State transitions ----------

void goIdle() {
  currentState = IDLE;
  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(LED_BLUE, HIGH);
  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_GREEN, LOW);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Place hands");
  lcd.setCursor(0, 1);
  lcd.print("under the pump");
}

void goActive() {
  currentState = ACTIVE;
  pumpStartTime = millis();
  digitalWrite(RELAY_PIN, HIGH);
  digitalWrite(LED_BLUE, LOW);
  digitalWrite(LED_RED, HIGH);
  digitalWrite(LED_GREEN, LOW);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Drying tissue");
  lcd.setCursor(0, 1);
  lcd.print("at the side");
}

void goDone() {
  currentState = DONE;
  doneStartTime = millis();
  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_GREEN, HIGH); // suggestion: signals a completed, hygienic cycle
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Goodbye!");
}

// ---------- Sensor ----------

long readDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout (~5m max range)
  if (duration == 0) return -1; // no echo received

  long distanceCm = duration * 0.0343 / 2;
  return distanceCm;
}
