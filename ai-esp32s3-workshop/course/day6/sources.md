# Day 6 — sources (accessed 2026-12-13)

| # | Source | Used for (claim → slide) |
|---|---|---|
| [1] | Harvard — Deploying TinyML. https://pll.harvard.edu/course/deploying-tinyml | Benchmark: deploy → integrate → test progression → `two-senses`, `demo-card-and-rubric` |
| [2] | Coursera / Edge Impulse — Introduction to Embedded Machine Learning. https://www.coursera.org/learn/introduction-to-embedded-machine-learning | Benchmark: embedded ML workflow, motion data → `six-day-toolbox` |
| [3] | MathWorks — Sensor Fusion and Tracking. https://www.mathworks.com/products/sensor-fusion-and-tracking.html | Combining evidence from several sensors (general idea only) → `one-sense-fails` |
| [4] | ALQ-AI — Day 6 templates `01_gesture_sonar_gate`, `02_camera_sonar_gate`, `sonar_gate.h` (2026). | The exact rule: sure, twice, near-now (valid, ≤ 250 ms, < threshold), once → `prediction-to-action` … `fresh-and-ready` |
| [5] | Edge Impulse — Model testing. https://docs.edgeimpulse.com/studio/projects/model-testing | Held-out testing idea; Day 6 adds a test of the whole sensing-and-action system → `fair-comparison` … `results-with-denominators` |
| [6] | Espressif — ESP-SR benchmark. https://docs.espressif.com/projects/esp-sr/en/latest/esp32s3/benchmark/README.html | MultiNet7 ≈ 18 KB internal RAM, 2,920 KB PSRAM (benchmark configuration, not our sketch) → `choose-a-build`, `f2-voice-sonar` |
| [7] | Freenove — FNK0085 board documentation. https://docs.freenove.com/projects/fnk0085/en/latest/fnk0085/codes/Python/Preface.html | Camera, SD (38–40) and OPI PSRAM pin allocations → `wire-and-check`, `pins` |
| [8] | Espressif — ESP-IDF GPIO (ESP32-S3). https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/peripherals/gpio.html | Strapping pins 0, 3, 45, 46; flash/PSRAM pins 26–37 → `pins` |

## Code sources
- `sonar_gate.h`: written for this course (Claude). Interrupt-timed HC-SR04 reading in a low-priority task every 100 ms; no `pulseIn`; priority 1, below the priority-2 IMU task. Interrupts and short critical sections still take time: verify sampling stability during rehearsal. Echo accepted only within 30 ms of its own trigger (Codex round 2).
- `01_gesture_sonar_gate`: Day 3 `03_gesture_servo` with the servo removed, RGB as the action, one target gesture, b/f/a/o/d commands and the distance gate.
- `02_camera_sonar_gate`: Day 5 `02_camera_classify` with one-action-per-presentation and the distance gate.
- Plan, pin decision (TRIG 2 / ECHO 14 for F2, GPIO 3 rejected as a strapping pin), 20-trial paired test and rubric: Codex round 1 (agreed).
- Not verified without hardware: sonar timing alongside the IMU task, F1 camera + sonar timing, response window.
