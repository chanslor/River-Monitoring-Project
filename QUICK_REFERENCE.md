# JSN-SR04T Quick Reference Card

## Wiring (Your Setup)

```
JSN-SR04T          Arduino Uno
─────────────────────────────
VCC (Yellow)   →   5V
RX  (Orange)   →   Pin 7 (Trigger)
TX  (Red)      →   Pin 6 (Echo)
GND (Brown)    →   GND

LCD (I²C)          Arduino Uno
─────────────────────────────
VCC            →   5V
GND            →   GND
SDA            →   A4
SCL            →   A5
```

## Critical Timing (JSN-SR04T V3.x)

```cpp
digitalWrite(trigPin, LOW);
delayMicroseconds(5);

digitalWrite(trigPin, HIGH);
delayMicroseconds(20);    // ← MUST be 20µs!
digitalWrite(trigPin, LOW);

delayMicroseconds(10);
duration = pulseIn(echoPin, HIGH, 100000UL);
```

**⚠️ CRITICAL:** 20µs trigger pulse required (not 10µs like HC-SR04)

## Distance Calculation

```cpp
float cm = duration / 58.0;
float inches = cm / 2.54;
```

## Valid Range

- **Minimum:** 25 cm (10 inches)
- **Maximum:** 450 cm (15 feet)
- **Best accuracy:** 30-400 cm

## Build & Upload

```bash
cd /chanslor/mdc/IOT/ARDUINO/JSN_LCD
arduino-cli compile --fqbn arduino:avr:uno .
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno .
```

## Troubleshooting Checklist

### No readings at all?
- [ ] Check red LED on sensor - should flash during measurements
- [ ] Verify orange wire on Pin 7
- [ ] Verify red wire on Pin 6
- [ ] Check power: yellow to 5V, brown to GND

### "Out of range" constantly?
- [ ] Ensure 20µs trigger pulse in code
- [ ] Point at flat surface 30-100cm away
- [ ] Check nothing blocking sensor transducers
- [ ] Verify red LED is flashing

### LCD not working?
- [ ] Try I²C address 0x3F instead of 0x27
- [ ] Check SDA/SCL connections (A4/A5)

## Success Indicators

✅ Red LED flashes on sensor
✅ LCD shows distance in cm and inches
✅ Values update ~3x per second
✅ "Tries" counter increments

## Performance

- **Update rate:** ~3 Hz (300ms between readings)
- **Accuracy:** ±1 cm typical
- **Beam angle:** ~15° (narrow, directional)
- **Power:** ~15mA @ 5V
