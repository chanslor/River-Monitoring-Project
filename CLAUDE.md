# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is an **Arduino Uno R3** learning playground focused on building a river-level sensor node. The repository contains multiple example sketches demonstrating:

- Basic LED control and digital I/O
- I²C LCD display (20×4 HD44780-compatible with LiquidCrystal_I2C library)
- JSN-SR04T V3.x waterproof ultrasonic distance sensor
- Integration of sensors with LCD output

**Hardware Target:** Arduino Uno REV3 [A000066] (ATmega328P, 16 MHz)

**Development Environment:** `arduino-cli` on Ubuntu (command line only, no Arduino IDE)

## Repository Structure

The repository is organized with one directory per sketch (Arduino convention requires the `.ino` file to match its parent directory name):

- `LEDs/` - Basic LED blink example
- `LCD_hello/` - Simple LCD "hello world"
- `LCD_scroll/` - LCD scrolling text demo
- `LCD_eq_mom/` - Animated equalizer display for "MOM"
- `JSN_debug/` - JSN-SR04T sensor debugging/testing
- `JSN_LCD_debug/` - Combined sensor + LCD debugging
- `JSN_LCD/` - Main project: ultrasonic distance sensor with LCD output (current directory)

## Required Libraries

Install these libraries via `arduino-cli`:

```bash
arduino-cli lib install "LiquidCrystal I2C"
```

**Built-in libraries used:**
- `Wire.h` - I²C communication
- `SoftwareSerial.h` - Software serial (used in some sketches)

## Build & Upload Commands

**Compile a sketch:**
```bash
arduino-cli compile --fqbn arduino:avr:uno .
```

**Upload to Arduino:**
```bash
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno .
```

**Note:** The Arduino must be connected via USB. The device path is typically `/dev/ttyACM0` but may vary. Use `arduino-cli board list` to verify.

**Important:** The directory name must match the `.ino` filename (Arduino convention).

## Hardware Configuration

### JSN-SR04T V3.x Ultrasonic Sensor
- **Mode:** HC-SR04 trigger mode (default when no mode resistor installed)
- **Wiring (with wire colors):**
  - VCC (Yellow) → 5V
  - RX/Trigger (Orange) → Pin 7
  - TX/Echo (Red) → Pin 6
  - GND (Brown) → GND
- **Critical Timing:** Requires **20µs trigger pulse** (not 10µs like HC-SR04)
- **Distance calculation:** `distance_cm = duration_us / 58.0`
- **Timeout:** 100ms for pulseIn()
- **Visual Indicator:** Red LED on sensor board flashes when taking measurements

### I²C LCD (20×4)
- **I²C Address:** 0x27 (or 0x3F - check with I²C scanner if needed)
- **Wiring:**
  - VCC → 5V
  - GND → GND
  - SDA → A4 (Uno I²C data)
  - SCL → A5 (Uno I²C clock)

### Pin Assignments (JSN_LCD sketch)
- Pin 6: Echo (from JSN-SR04T)
- Pin 7: Trigger (to JSN-SR04T)
- Pin 13: On-board LED
- A4/A5: I²C (SDA/SCL)

## Development Notes

### arduino-cli Setup
First-time setup requires installing the AVR core:
```bash
arduino-cli core update-index
arduino-cli core install arduino:avr
```

### Serial Monitoring
To view serial output for debugging:
```bash
arduino-cli monitor -p /dev/ttyACM0
```

### Working with Multiple Sketches
Each sketch is self-contained in its directory. Change to the sketch directory before compiling/uploading:
```bash
cd JSN_LCD
arduino-cli compile --fqbn arduino:avr:uno .
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno .
```

## Code Architecture

### Main Sketch (JSN_LCD.ino)
- **Purpose:** Display real-time distance measurements from JSN-SR04T on LCD
- **Update Rate:** ~3 Hz (300ms delay between readings)
- **Display Format:**
  - Row 0: Title "JSN-SR04T Trigger"
  - Row 1: Distance in centimeters (1 decimal place) or error message
  - Row 2: Distance in inches (2 decimal places) or "Point at object!"
  - Row 3: Attempt counter (debugging aid)

### Distance Measurement Function
`readDistanceCm()` handles the ultrasonic ranging:
1. Ensure trigger LOW for 5µs
2. Send **20µs trigger pulse** (critical for JSN-SR04T V3.x)
3. Wait 10µs before reading
4. Measure echo pulse duration (with 100ms timeout)
5. Convert to distance using sound speed in air (duration / 58.0)
6. Return -1.0 if no echo detected (out of range)

**Important:** The JSN-SR04T V3.x requires a 20µs trigger pulse, not the standard 10µs used by HC-SR04.

### Error Handling
- Out of range / no echo displays: "Out of range / no echo"
- LCD lines are cleared before each update to prevent ghosting

## Troubleshooting

### Sensor shows "Out of range / no echo"
1. **Check trigger pulse timing** - Must be 20µs (not 10µs)
2. **Verify object distance** - Must be 25cm to 450cm from sensor
3. **Ensure flat surface** - Best results with walls, books, or flat hand
4. **Check transducers** - Two metal cylinders must be unobstructed
5. **Watch for LED** - Red LED on sensor should flash during measurements

### Sensor completely unresponsive
1. **Check power** - Yellow wire to 5V, Brown wire to GND
2. **Verify trigger wire** - Orange wire must be on Pin 7
3. **Verify echo wire** - Red wire must be on Pin 6
4. **Check for LED** - If red LED never flashes, sensor may be defective

### LCD not working
1. **Check I²C address** - Try 0x3F if 0x27 doesn't work
2. **Verify wiring** - SDA to A4, SCL to A5
3. **Check power** - VCC to 5V, GND to GND

## Future Development Path

The project is designed to evolve into a river-level sensor node. Consider:
- Adding SD card logging
- Real-time clock for timestamped measurements
- LoRa/WiFi connectivity for remote monitoring
- Solar power and weatherproofing
- Calibration against known water levels
