# Self-Balancing Robot

A two-wheeled, ESP32-based self-balancing robot — an inverted-pendulum control
problem, solved with a complementary sensor pipeline (MPU6050 → Kalman filter)
and a tuned PID loop, in both simulation and on real hardware.

**Live simulator:** _(enable GitHub Pages on this repo — Settings → Pages →
Deploy from branch → `main` /`simulator` — then link it here)_

## Repo layout
```
firmware/
  platformio.ini        PlatformIO project config (recommended path)
  src/main.cpp           Bring-up/test firmware (PlatformIO)
  arduino_ide/            Same firmware, plain .ino for Arduino IDE users
simulator/
  index.html              Interactive cart-pole + PID + Kalman filter simulator
docs/
  wiring.md               Full pin mapping
  bom.md                  Bill of materials, verified pricing, order status
  vscode-wsl-setup.md      VS Code + WSL + PlatformIO environment setup
```

## Why this project
Most portfolio projects are web apps. This one demonstrates control theory,
sensor fusion, and embedded firmware — skills that are hard to fake and that
map directly onto embedded/robotics engineering roles.

## Status / roadmap
- [x] Parts selected and ordered (see `docs/bom.md`)
- [x] Wiring plan finalized (see `docs/wiring.md`)
- [x] Hardware bring-up firmware written (I2C + motor + encoder test)
- [x] Cart-pole physics + Kalman filter + PID simulator (browser, no hardware needed)
- [ ] Physical assembly
- [ ] Hardware bring-up test passed
- [ ] Port Kalman filter + PID from simulator to ESP32 firmware
- [ ] Tune gains on real hardware
- [ ] Video demo

## Quickstart (VS Code + WSL)
See [`docs/vscode-wsl-setup.md`](docs/vscode-wsl-setup.md) for the full
environment setup, including USB passthrough for flashing from WSL.

```bash
cd firmware
pio run --target upload
pio device monitor
```

## License
MIT — see `LICENSE`.
