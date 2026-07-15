# Bill of materials

## Electronics
| Item | Qty | Notes |
|---|---|---|
| ESP32 DevKitC | 1-2 | 2nd is a spare, also reusable for other projects |
| MPU6050 IMU (GY-521) | 1 | |
| TB6612FNG motor driver | 1-2 | 2nd is a spare |
| Breadboard + jumper wire kit | 1 | Dupont wires OK for signal lines, not final motor power leads |
| Digital multimeter | 1 | |

## Power
| Item | Qty | Notes |
|---|---|---|
| Samsung 35E 18650 cells (flat-top) | 4 | 3 for the pack, 1 spare |
| 3-cell 18650 holder w/ leads | 1 | |
| Nitecore Ci2 charger (or equivalent) | 1 | |
| LM2596 buck converter | 1 | Steps ~11V pack down to 5V for ESP32 |

## Chassis & motors — Pololu (verified pricing)
| Item | Part # | Qty | Unit price |
|---|---|---|---|
| 20.4:1 Metal Gearmotor 25D×65L mm, MP 12V, 48 CPR Encoder | #4863 | 2 | $53.95 |
| 25D mm Metal Gearmotor Bracket Pair | #2676 | 1 | $10.95 |
| Pololu Wheel 60×8mm Pair (Red) | #1421 | 1 | $6.75 |
| Universal Aluminum Mounting Hub, 4mm Shaft, M3 Holes (2-Pack) | #1997 | 1 | $10.95 |

Chassis plate: DIY (acrylic/plywood), drilled to match the bracket's published
[dimension PDF](https://www.pololu.com/file/0J825/2676-bracket-dimensions.pdf) — Pololu's
purpose-built Balboa chassis is out of stock as of this writing.

## Status
- [x] Electronics ordered
- [x] Power ordered
- [x] Chassis/motors ordered (Pololu)
- [ ] Assembly
- [ ] Bring-up test passed
- [ ] PID/Kalman tuned on hardware
