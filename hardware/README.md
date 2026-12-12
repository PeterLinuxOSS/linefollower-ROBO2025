# Hardware – main PCB

Exported from EasyEDA Pro 4.1 on 2026-12-12.
EasyEDA project: `linefollower-ROBO2025` (formerly `LineFollower-jucha`, user `rigopeter11`).
OSHWLab: <https://oshwlab.com/rigopeter11/linefollower-jucha>

| Render | Top copper / silk | Bottom copper |
|---|---|---|
| ![3D](../docs/img/pcb-3d.png) | ![top](../docs/img/pcb-top.png) | ![bottom](../docs/img/pcb-bottom.png) |

Schematic: [schematic.pdf](schematic/schematic.pdf) · [schematic.svg](schematic/schematic.svg)

![schematic](../docs/img/schematic.png)

## Files

| File | What |
|---|---|
| `easyeda/linefollower-ROBO2025.epro` | full EasyEDA Pro project – open with *File → Import → EasyEDA Pro* |
| `easyeda/linefollower-ROBO2025-netlist.enet` | netlist (JSON, EasyEDA format) |
| `fabrication/linefollower-ROBO2025-gerber.zip` | Gerber + drill, ready for JLCPCB |
| `fabrication/BOM.tsv` | bill of materials (tab separated, UTF-8) |
| `fabrication/pick-and-place.tsv` | component positions (mm) |
| `schematic/schematic.pdf`, `.svg` | schematic |
| `3d/linefollower-ROBO2025-step.zip` | STEP model of the assembled board |

## Board

- 58 × 110 mm, 2 layers, 1.6 mm FR4, 4× mounting hole
- Almost everything is through-hole; only D6–D9 (1N4007, SMA) and solder jumper R14 are SMD

## Power

```
XT30 ──► VCC ──┬──► Motor1..4 (+)   (motor − goes to MOSFET drain)
               ├──► Mini360 buck (In+) ──► +5V
               └──► DEBUG pin 3

+5V ──► servos (4 headers), ARGB LED, sensor bar (IDC 21/22), DEBUG pin 2
+5V ──R14 (solder jumper)──► ESP32 5V pin
```

- Battery voltage is not fixed by the design; the buck is labelled `12V_TO_5V`.
  Mini360 accepts up to ~23 V in and gives ~1.8 A max. Two servos under load can
  reach that limit.
- Open `R14` to power the ESP32 only from USB (bench work without the battery).

## Motor drivers

4 identical channels, one direction only (PWM speed):

| Channel | ESP32 GPIO | Gate R | Pull-down | MOSFET | Diode |
|---|---|---|---|---|---|
| Motor1 | GPIO47 | R6 330 Ω | R5 10 kΩ | Mosfet1 FQP30N06L | D6 |
| Motor2 | GPIO39 | R8 330 Ω | R7 10 kΩ | Mosfet2 | D7 |
| Motor3 | GPIO37 | R12 330 Ω | R11 10 kΩ | Mosfet3 | D9 |
| Motor4 | GPIO36 | R10 330 Ω | R9 10 kΩ | Mosfet4 | D8 |

## ESP32-S3-DevKitC-1 pin map (from the netlist)

| GPIO | Net | Goes to |
|---|---|---|
| 4, 5, 6, 7, 15, 16, 17, 18 | P1–P8 | sensor bar IDC |
| 46, 9, 10, 11, 12, 13, 14, 45 | P9–P16 | sensor bar IDC |
| 2 | ODD | IR emitters, odd (IDC 19) |
| 1 | EVN | IR emitters, even (IDC 20) |
| 47 | MOTORIO1 | Motor1 MOSFET |
| 39 | MOTORIO2 | Motor2 MOSFET |
| 37 | MOTORIO3 | Motor3 MOSFET |
| 36 | MOTORIO4 | Motor4 MOSFET |
| 42 | SERVO1 | Servo-Front1, Servo-Front2 |
| 40 | SERVO2 | Servo-Back1, Servo-Back2 |
| 38 | ARGB1 | ARGB LED data |
| 48 | LED2P1 | Button2 pin 2 |
| 21 | LED2P2 | Button2 pin 3 |
| 5V | – | +5V through R14 |

IDC 24-pin to the sensor bar: pins 1, 2, 23, 24 = GND; 21, 22 = +5 V;
3–18 = sensors; 19 = ODD emitter; 20 = EVN emitter.

## Firmware vs PCB

`src/pins.h` and this PCB agree on sensors, motors and the LED.
They **differ** here:

| Signal | `pins.h` | PCB netlist |
|---|---|---|
| `EMITTER_ODD` | GPIO40 | GPIO2 |
| `EMITTER_EVEN` | GPIO41 | GPIO1 |
| `SERVO_REAR` | GPIO21 | GPIO40 |

The competition robot was partly hand-wired, so the firmware may follow
bodge wires. Before using a new board with this firmware, either
change `pins.h` to the PCB values or check the wiring.

## Open in EasyEDA

1. EasyEDA Pro → *File → Import → EasyEDA Pro* → pick `easyeda/linefollower-ROBO2025.epro`.
2. The ESP32-S3-DevKitC-1 and Mini360 footprints are user library parts and come inside the `.epro`.
