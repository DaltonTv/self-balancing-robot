# Two-Wheeled Self-Balancing RC Car — Project Scaffold

**Team:** Dalton + Dad (both software-capable, splitting evenly, pairing on integration)
**Starting point:** Cart-pole simulator already live (RK4 physics, Kalman filter, PID, deployed via GitHub Pages), PlatformIO repo scaffolded, Pololu hardware on order.

---

## Guiding Principle

Since you're both comfortable in code, don't split "software person / hardware person." Split into **vertical slices** — each of you can own a slice end-to-end (sim → firmware → bench test), and you pair up at the two points where things always break: **sensor fusion** and **motor/balance tuning**. This keeps both of you hands-on with hardware *and* software, and avoids one person blocked waiting on the other.

---

## Phase 0 — Foundations (mostly done)

- [x] Cart-pole simulator (RK4 integration, Kalman filter, PID) deployed to GitHub Pages
- [x] PlatformIO repo scaffolded
- [x] Pololu hardware ordered
- [ ] Resolve outstanding PlatformIO Python interpreter error
- [ ] Confirm GitHub Pages deployment is stable/live
- [ ] Write a one-page project brief (goals, budget, target demo date) — do this together, first session

**Owner:** Dalton (already has context on this from prior sessions)

---

## Phase 1 — Extend the Model: Cart-Pole → Two-Wheel Inverted Pendulum

The cart-pole sim proves the control math but assumes 1D linear motion. A two-wheeled bot needs:
- Differential drive dynamics (two independent motors, not one linear actuator)
- Yaw/heading control in addition to pitch balance
- Motor dynamics (torque curves, not ideal force input)

**Slice A — Dalton:** Extend the sim's physics model to differential-drive dynamics; add a heading/yaw controller alongside the existing pitch PID.
**Slice B — Dad:** Model motor characteristics (stall torque, no-load RPM, gear ratio from the Pololu motor's datasheet) and feed realistic actuator limits into the sim.
**Pair checkpoint:** Merge both into one updated sim — validate the robot can balance *and* drive straight in simulation before touching hardware.

---

## Phase 2 — Firmware Port

Port the working sim logic (Kalman filter + PID) onto the actual microcontroller in PlatformIO.

**Slice A — Dalton:** Port Kalman filter (IMU sensor fusion) to firmware; set up serial/telemetry output for debugging live sensor data.
**Slice B — Dad:** Port PID loop to firmware; set up PWM motor control output and safety cutoffs (e.g., kill switch if tilt angle exceeds threshold).
**Pair checkpoint:** First bench test — robot propped in a test rig (not free-standing yet), confirming sensor reads and motor responses look sane before attempting a real balance.

---

## Phase 3 — Hardware Bring-Up

- [ ] IMU mounting + calibration (accelerometer/gyro bias, mounting orientation)
- [ ] Motor driver wiring (H-bridge or Pololu motor driver board)
- [ ] Power system (battery selection, voltage regulation for logic vs. motors)
- [ ] Chassis fabrication (3D print or off-the-shelf frame)

**Slice A — whoever's more excited about CAD/fabrication:** chassis design and print/machining
**Slice B — the other:** wiring harness, power distribution, battery mounting
**Pair checkpoint:** Full hardware assembly + continuity/power-on test before flashing firmware.

---

## Phase 4 — Balance Loop Integration (the hard part)

This is where sim meets reality — sensor noise, latency, and motor deadband will require re-tuning the PID and Kalman filter gains that worked in simulation.

**Both together, in person if possible.** This phase resists being split; treat it as a joint tuning session:
1. Static balance test (robot held, verify correction direction is right)
2. Tethered balance attempt (robot on a string/rig as a spotter)
3. Free balance attempt
4. Gain tuning pass (Kalman Q/R, PID P/I/D)

---

## Phase 5 — RC Control Layer

Add remote steering/throttle on top of the working balance loop.

**Slice A — Dalton:** Command protocol (how throttle/steering commands get parsed and blended with the balance controller output — this needs care so RC input doesn't destabilize the balance loop).
**Slice B — Dad:** RF hardware (receiver selection — e.g. simple RC receiver PWM in, or ESP-NOW/Bluetooth from a phone — plus wiring into the microcontroller).
**Pair checkpoint:** Combined test — drive the balanced robot around.

---

## Phase 6 — Tuning, Polish, Demo

- [ ] Full gain tuning pass on flat ground, carpet, incline
- [ ] Battery life / runtime check
- [ ] Documentation pass on the GitHub repo (README, wiring diagram, BOM)
- [ ] Demo video

**Both together.**

---

## Suggested Repo Structure

```
self-balancing-rc-car/
├── sim/                  # existing cart-pole sim, extended to diff-drive
│   ├── physics.js
│   ├── kalman.js
│   ├── pid.js
│   └── index.html        # GitHub Pages deploy
├── firmware/              # PlatformIO project
│   ├── src/
│   │   ├── main.cpp
│   │   ├── imu.cpp
│   │   ├── motor_control.cpp
│   │   └── rc_input.cpp
│   ├── lib/
│   └── platformio.ini
├── hardware/
│   ├── cad/               # chassis files
│   ├── wiring-diagram.png
│   └── bom.md             # bill of materials
└── docs/
    └── build-log.md        # running notes from each session
```

## Suggested Workflow

- **GitHub Projects board** with columns per phase above — cheap way to track who owns what without a meeting
- **One shared `docs/build-log.md`** — after each session, whoever worked logs what changed and what broke (saves re-explaining context next time)
- **Branch per slice**, merge at pair checkpoints — avoids two people fighting over `main` mid-tuning

---

## Immediate Next Steps

1. Resolve the outstanding PlatformIO interpreter error (blocks everything downstream)
2. Confirm GitHub Pages sim is live and shareable with your dad
3. Decide together: RC link is PWM receiver (simpler, more traditional "RC car" feel) or Bluetooth/phone app (easier iteration, less extra hardware)
4. Divide Phase 1 slices and set a target date for the first pair checkpoint
