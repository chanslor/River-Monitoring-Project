#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Adjust 0x27 to your LCD's I2C address if needed (e.g., 0x3F)
LiquidCrystal_I2C lcd(0x27, 20, 4);

// JSN-SR04T in TRIGGER MODE
// Orange wire (RX/Trigger) = Pin 7
// Red wire (TX/Echo) = Pin 6
const int trigPin = 7;
const int echoPin = 6;

// Read one distance measurement in cm
float readDistanceCm() {
  // Ensure trigger is LOW for longer
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);

  // CRITICAL: 20µs HIGH pulse (JSN-SR04T V3.x requires this, not 10µs)
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(20);
  digitalWrite(trigPin, LOW);

  // Wait a tiny bit before reading
  delayMicroseconds(10);

  // Measure the time of the echo pulse (timeout: 100ms for longer range)
  unsigned long duration = pulseIn(echoPin, HIGH, 100000UL);

  // If no echo (timeout), return -1
  if (duration == 0) {
    return -1.0;
  }

  // JSN-SR04T timing: distance (cm) ≈ duration / 58
  float distanceCm = duration / 58.0;
  return distanceCm;
}

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Try keeping trigger pin HIGH initially (some sensors need this)
  digitalWrite(trigPin, HIGH);
  delay(100);
  digitalWrite(trigPin, LOW);
  delay(100);

  lcd.init();
  lcd.backlight();
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("JSN-SR04T Trigger");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");

  delay(1000);
}

void loop() {
  static int attempts = 0;
  attempts++;

  float cm = readDistanceCm();

  lcd.setCursor(0, 1);
  lcd.print("                    "); // clear line

  lcd.setCursor(0, 2);
  lcd.print("                    "); // clear line

  lcd.setCursor(0, 3);
  lcd.print("                    "); // clear line

  // Show attempt counter
  lcd.setCursor(0, 3);
  lcd.print("Tries: ");
  lcd.print(attempts);

  if (cm < 0) {
    // No echo / out of range
    lcd.setCursor(0, 1);
    lcd.print("Out of range / no echo");

    lcd.setCursor(0, 2);
    lcd.print("Point at object!");
  } else {
    float inches = cm / 2.54;

    lcd.setCursor(0, 1);
    lcd.print("Dist: ");
    lcd.print(cm, 1);
    lcd.print(" cm");

    lcd.setCursor(0, 2);
    lcd.print("Dist: ");
    lcd.print(inches, 2);
    lcd.print(" in");
  }

  delay(300);  // update ~3x per second
}

