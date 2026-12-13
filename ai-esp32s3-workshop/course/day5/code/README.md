# Day 5 code — Vision AI

| Folder | What it does | Serial speed |
|---|---|---|
| `01_camera_capture` | Takes JPEG pictures (320 × 240) on request and sends them to `collector.html` over USB with length + CRC-32 checks. No AI. | 921600 (collector) |
| `02_camera_classify` | Runs YOUR Edge Impulse image model (96 × 96 RGB, INT8) on live frames; servo ≥ 0.80 twice → green, sonar → blue, otherwise off. | 921600 (Serial Monitor) |
| `common/camera_setup.h` | Camera pins (Freenove = ESP32-S3-EYE map), XCLK 10 MHz, QVGA JPEG, PSRAM frame buffer. A copy sits in each sketch folder because Arduino compiles only the sketch folder. | — |

## Board settings (Tools menu)
ESP32S3 Dev Module · PSRAM **OPI PSRAM** · Flash Size **16MB** · Partition **16M Flash (3MB APP/9.9MB FATFS)** · core **esp32 3.3.8**.

## `02_camera_classify` commands
| Send | Effect |
|---|---|
| `k` | Classify the static known sample (`known_sample.h`) and compare with Studio. |
| `a` | Enable the RGB light (it starts **disabled**). |
| `o` | Turn the light off and disable it. |

At start the sketch checks: camera model, 96 × 96 input, one RGB image block, labels `servo` / `sonar` / `background`, INT8, not object detection. Any mismatch prints `STOP: …` and the light stays off. It cannot check crop, orientation or colours: use the saved picture and red/blue cards.

## Using your own model
1. Edge Impulse → Deployment → Arduino library → **Quantized (int8)** → Build.
2. Arduino IDE → Sketch → Include Library → Add .ZIP Library. If the trainer reference library with the same name is installed, replace it first and check that Arduino uses YOUR library.
3. If your project is not named `servo_sonar`, change line 3: `#include <YOUR_PROJECT_inferencing.h>`.
4. Known sample (trainer helps): paste 9,216 raw packed RGB features of one **validation** picture into `known_sample.h`, set `KNOWN_SAMPLE_IS_PLACEHOLDER = false`, send `k`, compare all three scores with Studio's INT8 result. A placeholder cannot pass.

## Changing camera orientation
If pictures are upside-down or mirrored, edit `set_vflip` / `set_hmirror` in **every** copy of `camera_setup.h`, then re-collect.

## Verified
- `01_camera_capture` compiles (core 3.3.8, 370,385 bytes); `collector.html` passed a simulated-serial test (frames counted, corrupt CRC rejected, ZIP + manifest valid).
- `02_camera_classify` compiles against a stand-in EI library (96 × 96 RGB INT8).
- Not yet verified on hardware: colours/orientation, transfer speed, timing, accuracy.
