# JSN-SR04T Troubleshooting Log

This document records the troubleshooting process for getting the JSN-SR04T V3.3 ultrasonic sensor working with Arduino Uno.

## Problem Summary

The JSN-SR04T sensor was not responding to trigger pulses, displaying "Out of range / no echo" on the LCD despite correct wiring.

## Root Cause

The JSN-SR04T V3.x requires a **20µs trigger pulse** instead of the standard 10µs used by HC-SR04 sensors.

## Troubleshooting Steps Taken

### 1. Initial Diagnosis
- ✅ LCD working correctly (displaying messages)
- ❌ Sensor showing "Out of range / no echo"
- Suspected serial mode vs trigger mode confusion

### 2. Mode Detection
- Examined sensor board - no mode resistor installed
- Board labeled "JSN-SR04T-U3.3" with both "Trig Echo" and "VCC RX TX GND" markings
- Determined sensor defaults to trigger mode (HC-SR04 compatible)

### 3. Wiring Verification
- Created diagnostic sketches to test both serial and trigger modes
- Pin probe test revealed:
  - Pin 6 (Red wire/TX) held LOW by sensor = sensor is powered
  - Pin 7 (Orange wire/RX) floating HIGH = normal input
  - Cross-talk test FAIL = sensor not responding to triggers

### 4. Pin Confusion Resolution
- Initial confusion about which pin connected where
- Photo verification confirmed:
  - Yellow (VCC) → 5V ✓
  - Orange (RX) → Pin 7 ✓
  - Red (TX) → Pin 6 ✓
  - Brown (GND) → GND ✓

### 5. Timing Adjustment (SOLUTION)
Changed trigger pulse timing from standard HC-SR04 values:

**Original (didn't work):**
```cpp
digitalWrite(trigPin, LOW);
delayMicroseconds(2);
digitalWrite(trigPin, HIGH);
delayMicroseconds(10);  // ← Too short!
digitalWrite(trigPin, LOW);
unsigned long duration = pulseIn(echoPin, HIGH, 30000UL);
```

**Working configuration:**
```cpp
digitalWrite(trigPin, LOW);
delayMicroseconds(5);
digitalWrite(trigPin, HIGH);
delayMicroseconds(20);  // ← CRITICAL: 20µs not 10µs
digitalWrite(trigPin, LOW);
delayMicroseconds(10);
unsigned long duration = pulseIn(echoPin, HIGH, 100000UL);
```

## Success Indicators

Once the correct timing was applied:
1. ✅ LCD immediately showed distance readings
2. ✅ **Red LED on sensor board started flashing** (never seen before)
3. ✅ Real-time distance updates working
4. ✅ Accurate measurements in cm and inches

## Key Learnings

1. **JSN-SR04T V3.x ≠ HC-SR04** - Despite being "compatible," it needs different timing
2. **20µs trigger pulse is critical** - This is the key difference from HC-SR04
3. **Visual feedback matters** - The red LED flashing confirms sensor operation
4. **Systematic diagnosis works** - Pin probe tests identified that sensor was powered but not responding
5. **Documentation can be misleading** - Sensor labeled for both modes, defaulted to trigger mode

## Final Working Configuration

### Hardware
- Arduino Uno R3
- JSN-SR04T V3.3 (no mode resistor = trigger mode)
- 20×4 I²C LCD (address 0x27)

### Wiring
| Sensor Pin | Wire Color | Arduino Pin |
|------------|------------|-------------|
| VCC        | Yellow     | 5V          |
| RX (Trig)  | Orange     | Digital 7   |
| TX (Echo)  | Red        | Digital 6   |
| GND        | Brown      | GND         |

### Critical Code Parameters
- **Trigger pulse:** 20µs (not 10µs)
- **Pre-trigger LOW:** 5µs
- **Post-trigger delay:** 10µs
- **Echo timeout:** 100ms
- **Update rate:** 300ms between readings

## References

- JSN-SR04T V3.0 appears to require longer trigger pulse than V2.0
- Some forum posts mention 20µs requirement but not well documented
- Standard HC-SR04 datasheet specifies 10µs minimum (doesn't work for JSN)

## Date

November 15, 2025

## Status

✅ **RESOLVED** - Sensor fully operational with correct timing parameters
