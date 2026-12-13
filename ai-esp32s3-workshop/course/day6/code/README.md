# Day 6 code — Two senses, one decision

| Folder | Build | Model | Distance rule | Serial speed |
|---|---|---|---|---|
| `01_gesture_sonar_gate` | **F3 (default)** gesture + sonar | your Day 3 gesture library | act only when the target gesture is sure twice AND an object is < 25 cm | 115200 |
| `02_camera_sonar_gate` | F1 camera + sonar | your Day 5 image library | act only on "servo" sure twice AND < 20 cm | 921600 |
| `common/sonar_gate.h` | shared distance gate (copied into each sketch folder) | — | valid AND fresh (≤ 250 ms) AND near | — |

## Wiring (same as Day 1 + Day 3)
MPU6050 SDA 41 / SCL 42 (F3) · HC-SR04 TRIG 47 · ECHO → **voltage divider** → 21 · VCC 5V · common GND · RGB 48 (onboard).
Unplug the Day 4 microphone (47/21) and the Day 3 servo first.

## Commands
| Send | Effect |
|---|---|
| `a` / `o` | actions on / off (start disabled: F3 dim white; F1 off) |
| `b` / `f` | baseline (model only) / fusion (model AND distance) |
| `d` | toggle distance logging: F3 every 200 ms; F1 after each inference |

## Light colours
F3: dim white = actions disabled · blue = ready · amber = unsure · **green = action** · **purple = blocked** · red = stopped. F1: off = disabled or waiting · **green = action** · **purple = blocked**. Count Serial ACTION lines.

## How the distance is read
`sonar_gate.h` measures every 100 ms in a low-priority task and times the echo with an interrupt (no `pulseIn`), and runs at priority 1, below the priority-2 IMU task. Interrupts and short critical sections still take time: verify sampling stability during rehearsal. The interrupt accepts only one complete echo within 30 ms of its own trigger. Each reading carries its time; a reading older than 250 ms, or no echo, never counts as near.

## Before class
Edit the `#include` to the team's library name; set `TARGET` (F3) and `NEAR_CM` from the design sheet; compile once on every laptop.

## Verified / not verified
- Both sketches compile against stand-in Edge Impulse libraries on core 3.3.8 (F3 442,402 B · F1 422,426 B before the round-2 fixes; recompiled after).
- Not yet verified on hardware: sonar + IMU timing together, F1 timing, the response window.
