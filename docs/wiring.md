# Wiring reference

## ESP32 → MPU6050 (I2C)
| ESP32 pin | MPU6050 pin |
|---|---|
| GPIO21 | SDA |
| GPIO22 | SCL |
| 3.3V   | VCC |
| GND    | GND |

## ESP32 → TB6612FNG (motor driver)
| ESP32 pin | TB6612FNG pin |
|---|---|
| GPIO25 | PWMA |
| GPIO26 | AIN1 |
| GPIO27 | AIN2 |
| GPIO14 | PWMB |
| GPIO12 | BIN1 |
| GPIO13 | BIN2 |
| GPIO33 | STBY |
| 3.3V   | VCC (logic) |
| GND    | GND |

## TB6612FNG → motors
| TB6612FNG pin | Destination |
|---|---|
| A01 / A02 | Left motor leads |
| B01 / B02 | Right motor leads |
| VM | Raw battery+ (NOT through the buck converter) |

## Encoders → ESP32
| Signal | ESP32 pin |
|---|---|
| Left encoder | GPIO34 (input-only, interrupt-capable) |
| Right encoder | GPIO35 (input-only, interrupt-capable) |

## Power
- 3x 18650 cells (~11.1V nominal) → LM2596 buck converter → ESP32 5V pin
- 3x 18650 cells (raw, unregulated) → TB6612FNG VM pin directly
- Common ground rail: battery−, buck converter GND, ESP32 GND, TB6612 GND, MPU6050 GND all tied together
