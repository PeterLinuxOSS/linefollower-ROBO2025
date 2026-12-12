# linefollower-ROBO2025

Line-following robot built for the **ROBO-VEHICLE Pilsen 2025** competition.
This repo holds both halves of the project:

- **Firmware** – PlatformIO / Arduino for the ESP32-S3 (`src/`)
- **Hardware** – the main PCB, exported from EasyEDA Pro (`hardware/`), also on [OSHWLab](https://oshwlab.com/rigopeter11/linefollower-jucha)

![PCB 360° render](docs/img/pcb-360.gif)

| The robot at Pilsen 2025 | PCB top (from Gerber) | PCB bottom (from Gerber) |
|---|---|---|
| ![robot](docs/img/robot-pilsen-2025.jpg) | ![top](docs/img/pcb-top.png) | ![bottom](docs/img/pcb-bottom.png) |

### At the competition

Robot **#23** – Peter Rigo, Martin Jucha (SPŠ techniky a dizajnu Poprad).

| The robot (#23) | Last-minute soldering | Tuning in the pit |
|---|---|---|
| ![robot #23](docs/img/photo-2025-robot-23.jpg) | ![soldering](docs/img/photo-2025-soldering.jpg) | ![pit](docs/img/photo-2025-pit.jpg) |

Predecessor: [robo2024-linefollower](https://github.com/PeterLinuxOSS/robo2024-linefollower) (ROBO 2024).

## How it works

```
 16× IR sensor (2× QTR-8RC) ──IDC 24p──►┐
                                         │   ESP32-S3-DevKitC-1
 battery ─XT30─► VCC ──► 4× motor        │   PID loop every 5 ms
              │      (low-side MOSFETs) ◄┤   QTR RC read → line position
              └► Mini360 buck ─► +5 V ───┤   → steering + motor speed
                    │                    │
                    ├► 2× steering servo ◄┤ (front + rear, each with 2 headers)
                    └► ARGB LED strip  ◄──┘ (status colours)
```

- **Sensing:** 16 reflectance sensors in RC mode, odd/even IR emitter control.
- **Control:** QuickPID, error = line position − 7500 (centre of 0…15000).
- **Steering:** front and rear servo steer in opposite directions (4-wheel steering).
- **Drive:** 4 DC motors, PWM through logic-level MOSFETs (one direction only).
- **Finish line:** more than half of the sensors see black → stop, blink blue, restart.
- **Status LEDs:** red = boot, yellow = calibrating, 3× green = calibration OK,
  blinking red = calibration failed, blue = finish line.

## PCB at a glance

| | |
|---|---|
| Size | 58 × 110 mm, 2 layers, 1.6 mm |
| MCU | ESP32-S3-DevKitC-1 (plugged in, not soldered to the board) |
| Power in | XT30 battery connector → `VCC` (motors) |
| 5 V rail | Mini360 buck module (`12V_TO_5V`) |
| Motors | 4× FQP30N06L low-side switch, 330 Ω gate + 10 kΩ pull-down, 1N4007 flyback |
| Servos | 2 channels (front / rear), 2 headers each, powered from +5 V |
| Sensors | 24-pin IDC (2 × 12) to the sensor bar |
| Extras | ARGB LED header, 3-pin `Button2` header (GPIO48 / GPIO21), `DEBUG` header (GND / 5 V / VCC) |
| ESP 5 V | through solder jumper `R14` – open it when testing on USB only |

More detail, the full pin map and manufacturing notes: **[hardware/README.md](hardware/README.md)**.

> ⚠️ **Pin mismatch:** `src/pins.h` does not fully match this PCB revision
> (IR emitters and rear servo). See [hardware/README.md](hardware/README.md#firmware-vs-pcb).

## Repository layout

```
src/                 firmware (main.cpp, pins.h, config.h)
platformio.ini       build environments (main, fast, tests …)
hardware/
  easyeda/           EasyEDA Pro project (.epro) + netlist
  fabrication/       Gerber zip, BOM, pick-and-place
  schematic/         schematic PDF + SVG
  3d/                STEP model (zipped)
docs/img/            renders, photos, 360° video
AI_CONTEXT.md        compact facts for AI assistants / the web page
```

## Build and flash the firmware

Needs [PlatformIO](https://platformio.org/).

```bash
pio run -e main -t upload          # normal run
pio run -e main_fast_speed -t upload   # full speed on long straights + stop line
pio device monitor -b 9600
```

| Environment | What it does |
|---|---|
| `main` | race firmware |
| `main_fast_speed` | `main` + full throttle on long straights + finish-line stop |
| `main_stop_line` | `main` + finish-line stop |
| `main_debug` | `main` + LED shows line position (red = left, blue = right) |
| `main_without_motor` / `main_without_servo` | bench tests with one subsystem off |
| `test_motor` / `test_servo` / `test_sensor` | hardware tests |
| `design` | only the LED design, robot does not drive |

Tuning lives in `src/config.h` (`Kp`, `Ki`, `Kd`, `baseSpeed`, servo ranges).


## Order the PCB

1. Upload `hardware/fabrication/linefollower-ROBO2025-gerber.zip` to JLCPCB (or any fab).
2. 2 layers, 1.6 mm, any colour (ours was green).
3. Parts: see `hardware/fabrication/BOM.tsv`. All through-hole except the SMA diodes –
   easy to hand-solder.

The EasyEDA project is also on OSHWLab: <https://oshwlab.com/rigopeter11/linefollower-jucha> (open it in the editor, clone, or order).

## Author

[PeterLinuxOSS](https://github.com/PeterLinuxOSS) – built for ROBO-VEHICLE Pilsen 2025.
