# AI_CONTEXT – linefollower-ROBO2025

Compact, verified facts for AI assistants and for the project web page.
OSHWLab page: https://oshwlab.com/rigopeter11/linefollower-jucha
Source of truth: `hardware/easyeda/*.enet` (netlist), `src/`, `platformio.ini`.
Last checked: 2026-12-12.

## One-line summary

4-wheel-steering line-follower robot for ROBO-VEHICLE Pilsen 2025:
ESP32-S3 + 16 IR sensors + PID, 4 DC motors on MOSFETs, front and rear steering servo,
custom 58 × 110 mm 2-layer PCB designed in EasyEDA Pro.

## Facts (safe to publish)

- Competition: ROBO-VEHICLE Pilsen 2025 (start number 33 on the photo).
- MCU: ESP32-S3-DevKitC-1 plugged onto the PCB, Arduino framework, PlatformIO.
- Sensors: 16 reflectance sensors (2× Pololu QTR-8RC style), RC mode, read via `QTRSensors`;
  line position 0…15000, centre 7500.
- Control loop: QuickPID, 5 ms sample time (Timer interrupt), Kp 0.0155, Ki 0.000013, Kd 0.0005.
- Steering: front servo 1000–2000 µs, rear servo 1900–1100 µs (opposite direction) → 4-wheel steering.
- Drive: 4 DC motors, PWM, low-side N-MOSFET FQP30N06L each, 1N4007 flyback, one direction only.
- Speed: base 50/255, soft start over 2 s; optional full throttle on long straights (`FAST_SPEED`).
- Finish line: > 8 of 16 sensors on black → stop 10 s blinking blue, then restart.
- Power: battery via XT30 → motors; Mini360 buck → +5 V for servos, sensors, LED strip, ESP32 (via solder jumper R14).
- LEDs: WS2812-type strip, 36 pixels, GPIO38; colours show state (red boot, yellow calibrating, green OK, blue finish).
- PCB: 58 × 110 mm, 2 layers, 1.6 mm, mostly through-hole, green solder mask.

## Pin map (PCB netlist)

| Function | GPIO |
|---|---|
| Sensors P1–P16 | 4, 5, 6, 7, 15, 16, 17, 18, 46, 9, 10, 11, 12, 13, 14, 45 |
| Emitter odd / even | 2 / 1 |
| Motor 1 / 2 / 3 / 4 | 47 / 39 / 37 / 36 |
| Servo front / rear | 42 / 40 |
| ARGB LED | 38 |
| Spare header Button2 | 48, 21 |

Known mismatch: `src/pins.h` uses emitters 40/41 and rear servo 21.
Do not "fix" either side without asking the owner; the race robot had hand wiring.

Build: `main` and `main_fast_speed` compile (checked 2026-12-12; flash ~370 kB, RAM ~23 kB).
The straight-line boost uses `straightDuration` = 500 ms from `src/config.h`.

## Media (docs/img/)

| File | Shows | Real or render |
|---|---|---|
| `robot-pilsen-2025.jpg` | finished robot held at the competition | real photo |
| `photo-2025-robot-23.jpg` | robot #23 in hand, PCB and wiring visible, badge ROBO-VEHICLE-PILSEN 2025 | real photo |
| `photo-2025-soldering.jpg` | soldering at the team table, card #23 Peter Rigo / Martin Jucha | real photo |
| `photo-2025-pit.jpg` | tuning the robot, laptop with PlatformIO upload | real photo |
| `pcb-360.gif`, `pcb-360.mp4` | 6 s orbit of the assembled PCB | 3D render (EasyEDA model + Gerber texture) |
| `pcb-3d.png`, `pcb-3d-top.png`, `pcb-3d-bottom.png` | assembled PCB stills | 3D render |
| `pcb-top.png`, `pcb-bottom.png` | copper, mask, silkscreen | flat render from Gerber |
| `pcb-layout-easyeda.png` | EasyEDA editor view | screenshot-style export |
| `schematic.png` | full schematic | export |

Renders are of the PCB only. The real robot also has a 3D-printed chassis,
a separate sensor bar on a ribbon cable and extra wiring not shown in the renders.

## Do not

- Do not claim a battery voltage or speed record – neither is documented.
- Do not invent team members or results; only the start number and event are known.

Competition: robot #23, team Peter Rigo + Martin Jucha, SPŠ techniky a dizajnu Poprad. Result unknown – do not claim a placing.
Predecessor: https://github.com/PeterLinuxOSS/robo2024-linefollower (ROBO 2024, robots #11 and #15).
