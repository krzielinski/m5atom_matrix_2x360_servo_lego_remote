# LEGO BLE Robot

A LEGO-based robot controlled wirelessly using a LEGO Bluetooth (BLE) remote and an **M5Stack Atom Matrix**.

The project combines LEGO mechanics with M5Stack hardware, allowing the robot to control motors and display status information through its built-in 5×5 RGB LED matrix.

## Hardware

| Component | Description | link |
|---|---|---|
| M5Stack Atom Matrix | Main microcontroller (ESP32-based) |https://docs.m5stack.com/en/core/Atom-Matrix|
| 2 × Servo Kit 360 | Continuous-rotation servo motors |https://docs.m5stack.com/en/accessory/Servo_Kit_360|
|M5Stack unit hub| expand one HY2.0-4P port into three |https://docs.m5stack.com/en/unit/Unit_Hub| 
| LEGO BLE Remote | Wireless robot controller | original lego bluetooth controller |

## Software & Libraries

The project is developed using **PlatformIO**, Arduino framework and ESP32 (M5Stack Atom Matrix).

Main libraries:
- [M5Unified](https://github.com/m5stack/M5Unified) – M5Stack hardware initialization and control.
- [FastLED](https://github.com/FastLED/FastLED) – RGB LED matrix control.
- gitlab-noefly/SimpleServoESP32@^1.0.1
- `BLEDevice` – ESP32 Bluetooth Low Energy support.
- `LEGORemote` – LEGO Bluetooth remote communication.

## Features

- Wireless control using a LEGO BLE remote.
- Independent control of two continuous-rotation servos.
- 5×5 RGB LED matrix for visual feedback.
- Coordinate-based LED control using `(x, y)` positions.
- ESP32-based control architecture.

## LED Matrix

The Atom Matrix contains 25 individually addressable RGB LEDs.

The matrix is controlled using FastLED.

Example:

```cpp
setPixel(2, 3, CRGB::Red);
FastLED.show();
```

Coordinates range from `(0, 0)` to `(4, 4)`.

## Project Structure

```text
LEGO-BLE-Robot/
├── src/              # Main application source code
├── platformio.ini    # PlatformIO configuration
└── README.md
```

## Development Environment

- Visual Studio Code
- PlatformIO IDE

---
