# Arduino Uno River-Sensor Playground

<p align="center">
  <img src="Complete-setup.jpg" alt="Complete Arduino Setup" />
</p>

This README documents the little lab we built around an **Arduino Uno R3**, using:

- LEDs + button (basic digital I/O)
- A 20×4 I²C LCD
- A **JSN-SR04T V3.x** waterproof ultrasonic distance sensor
- `arduino-cli` on Ubuntu (command line only)

The goal: a setup we can revisit later and extend into a river-level sensor node.

---

## 1. Hardware Used

### 1.1 Core board

- **Arduino Uno REV3 [A000066]**
  - ATmega328P, 16 MHz
  - 14 digital I/O pins (D0–D13)
  - 6 analog inputs (A0–A5)
  - On-board LED on **pin 13**
  - Powered via USB from the Ubuntu gaming laptop

### 1.2 Components

- **LEDs** (standard 5 mm)
- **Resistors**
  - 220 Ω–1 kΩ (current-limiting for LEDs)
- **4-pin tactile push button**
- **I²C 20×4 LCD module**
  - Typical backpack with **VCC, GND, SDA, SCL**
  - HD44780-compatible, controlled via `LiquidCrystal_I2C`
  - I²C address: 0x27 (or 0x3F on some modules)
- **JSN-SR04T-V3.x waterproof ultrasonic sensor**
  - Board marked `JSN-SR04T-V3.3`
  - 4-wire connector with pins: `VCC RX TX GND`
  - Operating mode: **HC-SR04 trigger mode** (default when no mode resistor installed)
  - Range: 25cm to 450cm (10 inches to 15 feet)
  - Requires 5V power
- **Jumper wires**
  - Male-to-female and female-to-female
- **Breadboard** (for fanning out 5 V and GND)

---

## 2. Wiring Diagram

### 2.1 JSN-SR04T to Arduino Uno

The JSN-SR04T has a 4-pin connector (left to right when facing the connector):

| JSN Pin | Wire Color | Arduino Pin | Function |
|---------|------------|-------------|----------|
| VCC     | Yellow     | 5V          | Power    |
| RX      | Orange     | Digital 7   | Trigger Input |
| TX      | Red        | Digital 6   | Echo Output |
| GND     | Brown      | GND         | Ground   |

**Important:** The JSN-SR04T operates in trigger mode (like HC-SR04). It requires:
- A trigger pulse on RX (Pin 7) to initiate measurement
- Returns echo pulse on TX (Pin 6) with duration proportional to distance

### 2.2 I²C LCD to Arduino Uno

| LCD Pin | Arduino Pin | Function |
|---------|-------------|----------|
| VCC     | 5V          | Power    |
| GND     | GND         | Ground   |
| SDA     | A4          | I²C Data |
| SCL     | A5          | I²C Clock|

---

## 3. Software Environment

### 3.1 `arduino-cli` setup (Ubuntu)

Install and update cores:

```bash
arduino-cli core update-index
arduino-cli core install arduino:avr
```

### 3.2 Install required libraries

```bash
arduino-cli lib install "LiquidCrystal I2C"
```

The `Wire` library for I²C is built-in to the Arduino AVR core.

### 3.3 Compile and upload

From the `JSN_LCD` directory:

```bash
arduino-cli compile --fqbn arduino:avr:uno .
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno .
```

**Note:** The device path may vary. Use `arduino-cli board list` to verify the port.

---

## 4. JSN-SR04T Configuration & Troubleshooting

### 4.1 Operating Mode

The JSN-SR04T V3.x can operate in two modes:
1. **Trigger Mode (HC-SR04 compatible)** - Default when no mode resistor installed
2. **Serial Mode** - Requires mode resistor/jumper on the sensor board

Our sensor operates in **Trigger Mode** (no mode resistor present).

### 4.2 Trigger Mode Timing Requirements

The JSN-SR04T V3.x requires specific timing for reliable operation:

```cpp
// Ensure trigger is LOW
digitalWrite(trigPin, LOW);
delayMicroseconds(5);

// Send 20µs trigger pulse (longer than HC-SR04's 10µs)
digitalWrite(trigPin, HIGH);
delayMicroseconds(20);
digitalWrite(trigPin, LOW);

// Wait before reading echo
delayMicroseconds(10);

// Read echo pulse (up to 100ms timeout)
unsigned long duration = pulseIn(echoPin, HIGH, 100000UL);
```

**Critical:** The JSN-SR04T needs a **20µs trigger pulse** (not 10µs like HC-SR04).

### 4.3 Distance Calculation

```cpp
float distanceCm = duration / 58.0;
float distanceInches = distanceCm / 2.54;
```

The constant 58 comes from the speed of sound: `(29 µs/cm) × 2` (round trip).

### 4.4 Common Issues

**Problem:** "Out of range / no echo"

**Solutions:**
1. Ensure trigger pulse is **20µs** (not 10µs)
2. Check that object is within range (25cm to 450cm)
3. Use a flat surface for best reflection (wall, book, hand)
4. Ensure sensor transducers are unobstructed
5. Verify wiring: RX→Pin7 (trigger), TX→Pin6 (echo)

**Problem:** No response at all

**Solutions:**
1. Check power connections (VCC to 5V, GND to GND)
2. Verify the sensor is in trigger mode (check for mode resistor)
3. Ensure orange wire (RX) is connected to Pin 7
4. Ensure red wire (TX) is connected to Pin 6

---

## 5. Code Architecture

### 5.1 Main Sketch (JSN_LCD.ino)

The sketch displays real-time distance measurements on the LCD:

- **Line 0:** Title ("JSN-SR04T Trigger")
- **Line 1:** Distance in centimeters or error message
- **Line 2:** Distance in inches
- **Line 3:** Attempt counter (for debugging)

### 5.2 Key Functions

**`float readDistanceCm()`**
- Sends trigger pulse to JSN-SR04T
- Measures echo pulse duration
- Returns distance in cm, or -1.0 if no echo detected

**`void setup()`**
- Initializes GPIO pins (Pin 7 = OUTPUT, Pin 6 = INPUT)
- Initializes LCD with I²C
- Sends initialization pulses to sensor

**`void loop()`**
- Calls `readDistanceCm()` every 300ms
- Updates LCD display with distance or error message
- Increments attempt counter

---

## 6. Performance Characteristics

- **Update Rate:** ~3 Hz (300ms between readings)
- **Range:** 25cm to 450cm (10 inches to 15 feet)
- **Accuracy:** ±1cm (typical)
- **Best Results:** Flat surfaces perpendicular to sensor
- **Beam Angle:** ~15° (narrow beam, good for rivers)

---

## 7. Future Enhancements

This project is designed to evolve into a river-level sensor node:

- **Data Logging:** Add SD card module for timestamped measurements
- **Real-time Clock:** Add DS3231 RTC for accurate timestamps
- **Wireless Connectivity:** LoRa or WiFi for remote monitoring
- **Solar Power:** Weather-proof enclosure with solar panel
- **Calibration:** Map sensor readings to actual water levels
- **Alarms:** Trigger alerts when water level exceeds thresholds
- **Multiple Sensors:** Monitor different points on the river

---

## 8. References

- [JSN-SR04T Datasheet](https://www.dropbox.com/s/615w1321sg9epjj/JSN-SR04T-V3.0.pdf)
- [LiquidCrystal_I2C Library](https://github.com/johnrickman/LiquidCrystal_I2C)
- [Arduino Uno Documentation](https://docs.arduino.cc/hardware/uno-rev3)
- [arduino-cli Documentation](https://arduino.github.io/arduino-cli/)
