# Day 3 sources

## Final reference numbers for Claude's deck

Keep these numbers in the deck, guide and worksheets. Access date for all links: **2026-12-13**. Titles below give the exact official URLs cited in rounds 1–2. Reference [2] was found in the official search index, but its PDF could not be fetched in this pass; this is not a new verification of its contents.

1. **[1] MPU6050 product specification — TDK/InvenSense.** https://product.tdk.com/system/files/dam/doc/product/sensor/mortion-inertial/imu/data_sheet/mpu-6000-datasheet1.pdf
2. **[2] MPU6050 register map — TDK/InvenSense.** https://invensense.tdk.com/wp-content/uploads/2015/02/MPU-6000-Register-Map.pdf
3. **[3] Arduino ESP32 I2C API — Espressif.** https://docs.espressif.com/projects/arduino-esp32/en/latest/libraries/i2c.html
4. **[4] ESP32-S3 chip datasheet — Espressif.** https://documentation.espressif.com/esp32_s3_datasheet_en.pdf
5. **[5] ESP32-S3-WROOM module datasheet — Espressif.** https://documentation.espressif.com/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf
6. **[6] Freenove ESP32-S3 board reference.** https://docs.freenove.com/projects/fnk0085/en/latest/fnk0085/codes/C/Preface.html
7. **[7] CSV format and filename labels — Edge Impulse.** https://docs.edgeimpulse.com/tools/specifications/data-acquisition/csv
8. **[8] Dataset uploader — Edge Impulse.** https://docs.edgeimpulse.com/studio/projects/data-acquisition/dataset/uploader
9. **[9] Learning blocks and validation settings — Edge Impulse.** https://docs.edgeimpulse.com/studio/projects/learning-blocks
10. **[10] Advanced dataset settings — Edge Impulse.** https://docs.edgeimpulse.com/studio/projects/data-acquisition/dataset/advanced-settings
11. **[11] Spectral analysis — Edge Impulse.** https://docs.edgeimpulse.com/studio/projects/processing-blocks/blocks/spectral-analysis
12. **[12] Motion recognition with anomaly detection — Edge Impulse.** https://docs.edgeimpulse.com/tutorials/end-to-end/motion-recognition
13. **[13] Arduino library deployment — Edge Impulse.** https://docs.edgeimpulse.com/hardware/deployments/run-arduino-2-0
14. **[14] Official inertial acquisition source — Edge Impulse.** https://github.com/edgeimpulse/firmware-arduino-nano-33-ble-sense/blob/master/src/sensors/ei_inertialsensor.cpp
15. **[15] ESP32Servo maintainer repository.** https://github.com/madhephaestus/ESP32Servo
16. **[16] Web Serial — Chrome for Developers.** https://developer.chrome.com/docs/capabilities/serial
17. **[17] Secure Contexts — W3C.** https://www.w3.org/TR/secure-contexts/
18. **[18] Anomaly detection, K-means — Edge Impulse.** https://docs.edgeimpulse.com/studio/projects/learning-blocks/blocks/anomaly-detection-k-means
19. **[19] Introduction to Embedded Machine Learning — Coursera / Edge Impulse.** https://www.coursera.org/learn/introduction-to-embedded-machine-learning (motion → features → deployment sequence)
20. **[20] Deploying TinyML — Harvard Online.** https://harvardonline.harvard.edu/course/deploying-tinyml (physical TinyML deployment; benchmark only, not the exact lesson order)
21. **[21] XIAO ESP32S3 Motion Classification — M. Rovai, TinyML4D.** https://tinyml.seas.harvard.edu/EdgeMLUP-23/assets/slides/2.XIAO_ESP32S3-Motion_Classification.pdf (MPU6050 at 50 Hz on an ESP32-S3)

## Claim → source

| Claim used in teaching | Source and relevant part |
|---|---|
| An IMU combines motion sensors; MPU6050 has three acceleration axes and three rotation-rate axes. Acceleration includes gravity at rest. | [1], product overview and accelerometer section. |
| AD0 selects bus address 0x68/0x69. At ±4 g, accelerometer sensitivity is 8192 counts/g. | [1], digital interface and accelerometer specifications. |
| Wake/configuration registers, signed high-byte-first accelerometer data, WHO_AM_I 0x68 even with bus address 0x69. | [2], register descriptions; inherited from round-two review, PDF retrieval unavailable in this pass. |
| I2C uses SDA for data and SCL for clock; explicit pins and bus frequency are supported; pull-ups are needed. | [3], About, begin and requestFrom. |
| GPIO functions and reservations depend on chip/module variant. GPIO41/42 also have JTAG functions. R16V qualifications must not be generalized to N16R8. | [4][5], pin definitions and module variants. |
| Freenove board setup includes CH343 driver guidance and the ESP32-S3 board selection; camera/PSRAM connections constrain free pins. | [6], board diagrams, GPIO notes and setup. Our core version comes from local evidence, not its older setup example. |
| Default time-series CSV uses a header, millisecond timestamp first and constant intervals; label prefix ends at the first period. | [7], CSV format and filename sections. |
| Existing recordings can be uploaded through Studio; choose the intended dataset category explicitly. | [8]; category labels also confirmed by the supplied collector instructions. |
| Studio can hold validation out of Training; 20% is a suggested default. A metadata key can keep a group together. | [9], neural network settings. |
| Explicit validation is an optional alternative; validation is used for development, Test for later evaluation. | [10], explicit validation set. It is not the student workflow in this build. |
| Spectral analysis describes signal repetition/power and statistics; FFT changes a time signal into frequency information. | [11], block overview and spectral parameters. RMS is a signal-size summary; use the prepared feature names, since block versions differ. |
| Repeated motion and collection variety motivate a gesture classifier; unfamiliar input can still receive a familiar label. | [12], collection and anomaly sections. Workshop gestures and timing are our choices. |
| An Arduino export packages signal processing, model and configuration. Custom sensor acquisition remains application code. ZIP installation and deployment troubleshooting. | [13], export, connecting sensors and troubleshooting. |
| An official EI inertial example multiplies acceleration by 9.80665 to use m/s². | [14], CONVERT_G_TO_MS2. This does not mean Studio automatically converts our uploads. |
| Maintainer documents ESP32Servo support for Arduino ESP32 3.x and ESP32-S3. | [15], compatibility section. Exact installed version still needs the local rehearsal record. |
| Browser serial access requires a user-selected port and a supported secure environment. | [16], feature detection and port access; [17], potentially trustworthy origins. Local-file support must be rehearsed. |
| K-means groups similar feature points. EI's anomaly score uses distance from the nearest cluster edge; inside can be negative. | [18], How does it work. A threshold makes a decision; it does not identify a fault. |

## Local evidence vs proposed settings

### Inputs inspected for this delivery

- `reference/day3-build/r3-codex-materials-brief.md`: fixed build facts and exact slide ids.
- `reference/day3-build/r2-codex-reply.md`: final 180-minute plan, assessment and pin tables.
- `reference/day3-build/r1-codex-survey.md`: earlier official reference URLs. Superseded expander, split and timing proposals are not used.
- `ALQAI-day2/ai-esp32s3-workshop/course/day2/trainer-guide.md`: guide structure.
- `ALQAI-day3/ai-esp32s3-workshop/course/day3/code/01_i2c_scan/01_i2c_scan.ino`.
- `ALQAI-day3/ai-esp32s3-workshop/course/day3/code/02_imu_stream/02_imu_stream.ino`.
- `ALQAI-day3/ai-esp32s3-workshop/course/day3/code/03_gesture_servo/03_gesture_servo.ino`.
- `ALQAI-day3/ai-esp32s3-workshop/course/day3/collector.html`.

Paths above are under `D:/ALQ-AI/`. Source inspection establishes what the supplied files say. It does not establish physical operation.

| Evidence level | What it supports | What remains to check |
|---|---|---|
| Supplied build report | Three sketches compiled on core 3.3.8; FQBN esp32:esp32:esp32s3, PSRAM=opi, FlashSize=16M. First EI compile exceeded ten minutes on Dyia's laptop. | No independent compile or hardware test was performed for these written materials. Record the actual EI library, servo version, USB settings and slowest-laptop timing. |
| Inspected acquisition code | 50 Hz scheduler; timestamps in 20 ms ticks; skipped ticks remain visible. ±4 g; conversion raw/8192 × 9.80665; X/Y/Z order. CONFIG=0x04, nominal ~21 Hz accelerometer filter. | Tick timestamps expose missed slots, not sub-tick acquisition jitter. Bench-check real timing and plausible values. The code does not explicitly set SMPLRT_DIV; do not claim sensor-register output is configured to 50 Hz. |
| Inspected collector | 500 rows; 20 ms spacing; rejects gaps, malformed lines and resets; rebases timestamps; explicit metadata/manifest; counts accepted board recordings. | Demo is synthetic, never physical evidence. Progress counts span stored recordings, not a per-team filter. Use a clean station state or audit filenames. Names can repeat after deletions/new browser sessions; preserve files and use unique team/session folders. |
| Inspected inference code (rewritten after round 3–4) | Sampling task every 20 ms; a failed or late reading restarts the window; window copied oldest-first under one lock; results computed on a broken window are ignored; stops on wrong axes/rate/window/labels/range; GPIO2 servo, RGB48. | Target 0.5 s cadence and printed ms still need measuring on real hardware. |
| Inspected action code | A score below 0.80 clears the count; two consecutive same-label predictions ≥ 0.80 → one command; two confident idle predictions make it ready again. Matches the deck `decide()` function. | Behaviour on real gestures must be rehearsed. |
| Workshop settings | Four labels; 2000 ms / 500 ms / 50 Hz; 8 Training + 2 sealed Test per label; prepared classifier; gesture angles; 18 fresh motion attempts and two idle tests. | These are teaching choices. They do not guarantee accuracy, response time, unknown-person performance or safe use in another application. |
| Build-specific split decision | Automatic validation from the 8-recording Training pool; sealed Test is the final assessment. | Overlap can make validation optimistic. Filenames/manifest are not Studio sample metadata. Group by recording_id only if the trainer has verified actual metadata import and grouping. No claim that grouping is enabled by this collector. |
| Recovery bundle requirement | Known-good ZIP, backup board dataset, prepared anomaly model and recorded results are required before class. | This writing task did not create or verify those assets. Mark team / backup / trainer / recorded evidence on the worksheet. |
| Per-day and Day 6 pin tables | Chosen wiring fits the round-two allocation without an expander. | Pin fit alone does not verify combined memory, timing, power or PWM resources. Offer only rehearsed combinations. |

The guide's glossary, roles, test rules and fallback cutoffs are classroom instructions. They are not vendor performance claims. The collection target is deliberately small. Treat results as evidence for these trials only.
