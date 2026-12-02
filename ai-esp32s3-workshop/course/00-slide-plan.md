# Edge AI on the ESP32-S3 — slide plan (all 6 days)

Course: 6 days × 3 h, ≤15 students in teams of 2, English, zero prior knowledge.
Board: Freenove ESP32-S3-WROOM camera board (same as LAFVIN kit).
Each day = student slides (PDF) + trainer guide (every term explained, demo steps, troubleshooting) + code.

Day shape (3 h): 20 min idea → 15 min demo → 2 × 50 min labs (break between) → 15 min wrap-up + quiz.

Status: Day 1 built (2026-12-03). Days 2–6 = outline only, build after Dyia approves Day 1.

---

## Day 1 — Edge AI + your first microcontroller  ✅ built
1. Cover
2. Today's plan (3 h timeline)
3. What is AI? (a program that learns rules from examples)
4. Cloud AI vs Edge AI (where the "thinking" happens)
5. Why Edge AI: speed, privacy, works offline, low power
6. Edge AI around you (wake words, Face ID, factory sensors)
7. Sense → Think → Act (the pattern of the whole course)
8. What is a microcontroller? (tiny computer, one job, forever)
9. Meet the ESP32-S3 (CPU, RAM, PSRAM, flash, Wi-Fi, camera)
10. Pins: GPIO, 3.3 V, 5 V, GND (and which pins we use)
11. Electricity in 1 slide: voltage, current, resistor
12. Breadboard: how the holes connect
13. Setup: Arduino IDE + ESP32 board package + settings
14. Code anatomy: setup(), loop(), variables, comments
15. Lab 1: Blink (wiring + code + expected result)
16. Serial Monitor: the board talks to you
17. Lab 2: Button → LED (INPUT_PULLUP, LOW = pressed)
18. The HC-SR04: how sound measures distance
19. Voltage divider: protect the 3.3 V pin
20. Lab 3: Measure distance + Serial Plotter
21. Lab 4: Parking alarm = a hand-written RULE
22. Rules vs learning: why Day 2 needs AI
23. Troubleshooting: top 8 problems
24. Recap + quiz (5 questions)
25. Next session

## Day 2 — How machines learn
1. Cover / plan
2. Recap: rules break when the world is messy
3. Machine learning = learning rules from examples
4. Data, labels, features (with a fruit example)
5. Training: the model guesses, checks, adjusts (no maths)
6. Train / validation / test split — why we hide data
7. Accuracy and the confusion matrix
8. Overfitting vs underfitting (memorising vs understanding)
9. Bad data → bad model (bias, imbalance, noise)
10. Neural network in pictures: neurons, layers, weights
11. Classification vs regression vs anomaly detection
12. Lab 1: Teachable Machine (images, in the browser)
13. Lab 2: break it on purpose (bad lighting, one class too small)
14. Edge Impulse tour: project, data, impulse, train, test, deploy
15. Why models must shrink for a chip: quantization (float32 → int8)
16. Responsible AI #1: whose data, consent
17. Troubleshooting + recap + quiz

## Day 3 — Motion AI: gestures on the chip
1. Cover / plan
2. What is an IMU (MPU6050): accelerometer + gyroscope, axes x/y/z
3. I²C: two wires, addresses (0x68)
4. Lab 1: read the IMU, see waves in Serial Plotter
5. A gesture = a pattern in time (windows, sample rate)
6. Features from motion: spectral analysis in Edge Impulse
7. Lab 2: collect data (data forwarder / ingestion sketch), 3 gestures + idle
8. Train, read the confusion matrix, test on new data
9. Deploy: export Arduino library, install, run inference
10. Lab 3: gesture → servo / LED
11. Trainer demo: anomaly detection (fan vibration "health monitor")
12. Fall detection idea: why it needs care (false alarms, safety)
13. Troubleshooting (I²C not found, wrong axis, low accuracy) + quiz

## Day 4 — Sound AI: keyword spotting
1. Cover / plan
2. How a microphone hears: sound = air pressure waves
3. INMP441 + I²S: digital audio, sample rate 16 kHz
4. Lab 1: see your voice in Serial Plotter
5. From sound to picture: spectrogram / MFE
6. Keyword spotting: "yes / no / noise / unknown"
7. Lab 2: record dataset (many voices, room noise)
8. Train + test, why "unknown" and "noise" classes matter
9. Deploy and run continuous inference
10. Lab 3: voice command → LED / buzzer
11. Privacy: audio never leaves the chip
12. Troubleshooting (silence, clipping, I²S pins, false triggers) + quiz

## Day 5 — Vision AI on the chip
1. Cover / plan
2. How a camera sees: pixels, RGB, resolution
3. Camera pins + PSRAM (OPI) — why vision needs memory
4. Lab 1: camera web server, see the stream
5. Image classification vs object detection
6. Transfer learning: MobileNetV2 already knows "edges and shapes"
7. Lab 2: collect images with the board's own camera
8. Train (96×96, grayscale vs colour), test
9. Deploy, latency and FPS on the S3 (realistic numbers)
10. Lab 3: object → action (sort / alert)
11. EmotionCam case study (ALQ-AI project): model on SD → PSRAM
12. Responsible AI: faces, consent, bias
13. Troubleshooting (camera init failed, brownout, PSRAM off) + quiz

## Day 6 — Extend your build + demo day
1. Cover / plan
2. Sensor fusion: two inputs beat one (rule + model, or model + model)
3. Design pattern: confidence threshold + second sensor check
4. Team build time: add a second sensor input to an existing build
5. Testing checklist: works for others, works in new places
6. Responsible AI checklist (privacy, false alarms, who is affected)
7. Demo format: 3 minutes — problem, build, live demo, what failed
8. Demo day
9. What next: TinyML courses, ESP-DL, projects, certificates
