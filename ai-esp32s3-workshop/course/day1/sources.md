# Day 1 — glossary and sources

Every term on the Day 1 slides, with a plain-English definition and the source it comes from.
Numbers in brackets, like [11], match the **Sources** line on each slide and the reference list at the end of the deck.
Checked: 2026-12-03.

## How the course was designed (benchmark)

These courses and research informed the workshop. It is ALQ-AI's own course, not endorsed by these institutions.

| Source | What it covers | What we took |
|---|---|---|
| Harvard instructor TinyML syllabus [8] | "Welcome to TinyML": what TinyML is, applications, challenges, responsible AI | Start with *why*. Responsible AI from day one |
| Stanford EE292D [9] | Intro to edge ML + Lab 0: set up the board, "first embedded project" | A hands-on hardware lab in the first session |
| MIT 6.5940 (Song Han) [10] | The efficiency problem: models grow faster than device memory | The "small memory = small model" trade-off |
| Coursera / Edge Impulse, *Intro to Embedded ML* [6] | What ML is, **limitations and ethics**, ML on embedded devices, hardware | ML definition, limits of ML, start from real sensor data |
| Reddi et al., Harvard Data Science Review [7] | Why TinyML widens access: low-cost, globally available hardware | Use one low-cost board for the whole course |

Our Day 1 = Harvard's *why* + Stanford's *Lab 0* + Coursera's *limits* + MIT's *trade-off*, on a low-cost ESP32-S3.

## Glossary

### Part 1 — AI ideas
| Term | Meaning (plain English) | Source |
|---|---|---|
| Artificial intelligence (AI) | A non-human program or model that can solve sophisticated tasks. | [1] |
| Machine learning (ML) | A program or system that trains a model from input data, so it can make useful predictions on new, never-seen data. | [1], [6] |
| Model | What training produces: the parameters (weights and biases) that turn an input into a prediction. | [1] |
| Training | Finding the best parameters for a model by reading examples and adjusting step by step. | [1] |
| Inference | Using a trained model to make predictions on new, unlabeled examples. | [1] |
| Label | The "answer" part of an example ("spam" / "not spam"). | [1] |
| Feature | An input variable to a model (temperature, humidity…). | [1] |
| Cloud computing | On-demand computing resources (servers, storage, software) used over the internet. | [4] |
| Edge computing | Computing done close to where data is created (devices, sensors) instead of a far data centre. | [3] |
| Edge AI | Running AI models directly on local edge devices, such as sensors or IoT devices, for real-time processing. | [2] |
| TinyML / embedded ML | Embedded ML = running ML inside a device. TinyML = its smallest form: ML on microcontrollers, with very little power and memory. | [6], [7] |
| Cloud AI | A model runs on remote servers; the device sends input over the internet. | [31] |
| Hybrid AI | AI work distributed between cloud and edge devices; e.g. on-device first, cloud for larger models. | [32], [33] |
| Gateway | A nearby computer that connects local devices to the network; edge AI can also run there. | [31] |
| Latency | The delay in a system: the time between a request and its answer. | [5] |
| Sense → Think → Act | Adapted from robotics' **sense–plan–act** cycle. In Day 1 the "think" step is a simple threshold rule, not a planner. | [29] |
| Responsible AI | Designing AI that handles mistakes, uneven data and people's privacy safely. | [6], [8] |

### Part 2 — The board
| Term | Meaning | Source |
|---|---|---|
| Microcontroller (MCU) | A small computer on a single chip: processor, memory and input/output; usually runs dedicated firmware. | [27] |
| ESP32-S3 | Espressif's chip: Xtensa LX7 dual-core, up to 240 MHz, 512 KB SRAM, 384 KB ROM, 45 programmable GPIOs, Wi-Fi 802.11 b/g/n, Bluetooth 5 (LE). | [11] |
| ESP32-S3-WROOM-1 | The shielded module that carries the chip, flash and PSRAM. N16R8 = 16 MB flash + 8 MB PSRAM. | [12] |
| CPU core | One processor inside the chip; the S3 has two. | [11] |
| MHz | Million clock cycles per second. | [11] |
| SRAM | Fast on-chip working memory; loses its data without power. | [11] |
| PSRAM | Extra external RAM (8 MB here) for big buffers such as camera images and AI models; octal (8-line) on our board. | [14] |
| Flash | Permanent storage for the program; keeps data without power. | [12] |
| Vector instructions | 128-bit instructions that do several math operations at once; they accelerate neural networks and signal processing. | [11] |
| ESP-NN | Espressif's optimised neural-network library. Benchmark: person-detection model invoke() on ESP32-S3 at 240 MHz, 2,300 ms → 54 ms (model only, no camera capture). | [15] |
| GPIO | General-purpose input/output pin controlled by your code. | [13], [17] |
| Strapping pins | GPIO0, 3, 45, 46: read at power-up to choose boot mode. Avoid them for buttons. | [11] |
| Pins used inside the module | GPIO26–32 (flash/PSRAM), GPIO33–37 (octal PSRAM), GPIO19/20 (USB). Do not use. | [13] |
| GPIO input voltage | Rated up to VDD + 0.3 V (≈3.6 V at 3.3 V). Classroom rule: never connect 5 V to a GPIO. | [11] |
| Freenove board pins | GPIO2 = on-board LED, GPIO48 = on-board WS2812 RGB LED, 43/44 = UART0, 38–40 = SD, camera on 4–13, 15–18. Day 1 uses 1, 2, 14, 21, 47. | [30], [34] |
| GPIO drive strength | Default setting 20 mA for most pins. It is a drive setting, not a current limiter. | [11] |
| Voltage (V) | Electrical "push" between two points. | [20] |
| Current (A) | The flow of charge: 1 A = 1 coulomb per second. | [20] |
| Resistance (Ω) / Ohm's law | Opposition to current; V = I × R. | [20] |
| LED, anode, cathode | Light-emitting diode; conducts one way. Long lead = anode (+). Backwards = it does not light: unplug and turn it around. | [21] |
| Current-limiting resistor | The resistor in series with an LED that keeps current safe (we use 220 Ω). | [20], [21] |
| Breadboard | Solderless board: each short row of 5 holes is connected; long red/blue rails carry power. | [22] |

### Part 3 — Code and tools
| Term | Meaning | Source |
|---|---|---|
| Arduino IDE / board package | The editor that compiles and uploads code; Espressif's package adds ESP32 support. | [19] |
| Sketch | An Arduino program (.ino). | [16] |
| setup() | Runs once after each power-up or reset. | [16] |
| loop() | Runs again and again, so the program can respond. | [16] |
| pinMode() | Sets a pin as INPUT, OUTPUT or INPUT_PULLUP. | [16] |
| digitalWrite() / digitalRead() | Set a pin HIGH/LOW · read a pin as HIGH/LOW. | [16] |
| delay() | Pause the program for a number of milliseconds. | [16] |
| Serial.begin(115200) | Sets the serial data rate in bits per second (baud). | [16] |
| Serial Plotter | Draws serial numbers as a live graph; `name:value` labels each line. | [18] |
| USB CDC | The USB "communications device" class that makes the board appear as a serial (COM) port. | [28] |
| Pull-up resistor / floating input | An unconnected input reads random values ("floats"); a pull-up holds it HIGH. INPUT_PULLUP turns on the chip's built-in one (≈45 kΩ on ESP32-S3). | [17], [11] |
| pulseIn() | Measures how long a pin stays HIGH (µs); returns 0 if the timeout passes. | [16] |
| map() | Re-maps a number from one range to another; uses whole-number math. | [16] |

### Part 4 — The sensor
| Term | Meaning | Source |
|---|---|---|
| HC-SR04 | Ultrasonic distance sensor: 5 V, 15 mA, 2–400 cm, 15° cone, 10 µs trigger, eight 40 kHz pulses. Datasheet formula: µs ÷ 58 = cm. Measure no faster than every 60 ms. | [25] |
| Ultrasonic | Sound above human hearing (this sensor: 40 kHz). | [25] |
| Speed of sound | ≈343 m/s in air at 20 °C = 0.0343 cm/µs. | [26] |
| Voltage divider | Two resistors in series: Vout = Vin × R2 ÷ (R1 + R2). 5 V × 2k ÷ 3k = 3.33 V. | [23] |
| Active / passive buzzer | Active: built-in oscillator, beeps with a plain HIGH. Passive: needs a changing signal, e.g. `tone()`. | [24] |

## Reference list

1. Google for Developers — *Machine Learning Glossary*. https://developers.google.com/machine-learning/glossary
2. IBM — *What is edge AI?* https://www.ibm.com/think/topics/edge-ai
3. IBM — *What is edge computing?* https://www.ibm.com/think/topics/edge-computing
4. IBM — *What is cloud computing?* https://www.ibm.com/think/topics/cloud-computing
5. IBM — *What is latency?* https://www.ibm.com/think/topics/latency
6. Edge Impulse (Coursera) — *Introduction to Embedded Machine Learning*, S. Hymel & A. Fred-Ojala. https://www.coursera.org/learn/introduction-to-embedded-machine-learning
7. V. J. Reddi et al. — *Widening Access to Applied Machine Learning with TinyML*, Harvard Data Science Review, 2022. https://arxiv.org/abs/2106.04008
8. Harvard CS249r — *Tiny Machine Learning syllabus*. https://harvard-edge.github.io/cs249r_book_dev/instructors/tinyml-syllabus.html
9. Stanford EE292D — *Machine Learning on Embedded Systems*. https://ee292d.github.io
10. MIT 6.5940 — *TinyML and Efficient Deep Learning Computing*, Prof. Song Han. https://hanlab.mit.edu/courses/2024-fall-65940
11. Espressif — *ESP32-S3 Series Datasheet*, v2.2. https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf
12. Espressif — *ESP32-S3-WROOM-1 / WROOM-1U Datasheet*, v1.8. https://www.espressif.com/sites/default/files/documentation/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf
13. Espressif — *ESP-IDF: GPIO (ESP32-S3)*. https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-reference/peripherals/gpio.html
14. Espressif — *ESP-IDF: Support for External RAM (ESP32-S3)*. https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-guides/external-ram.html
15. Espressif — *ESP-NN*. https://github.com/espressif/esp-nn
16. Arduino — *Language Reference* (setup, loop, pinMode, digitalWrite, digitalRead, delay, Serial.begin, pulseIn, map). https://docs.arduino.cc/language-reference/
17. Arduino — *Digital Pins*. https://docs.arduino.cc/learn/microcontrollers/digital-pins/
18. Arduino — *Using the Serial Plotter Tool (IDE 2)*. https://docs.arduino.cc/software/ide-v2/tutorials/ide-v2-serial-plotter/
19. Espressif — *Arduino-ESP32: Installing*. https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html
20. T. Kuphaldt — *Lessons in Electric Circuits, Vol. I, ch. 2* (All About Circuits). https://www.allaboutcircuits.com/textbook/direct-current/chpt-2/voltage-current-resistance-relate/
21. Adafruit Learn — *All About LEDs*. https://learn.adafruit.com/all-about-leds
22. Adafruit Learn — *Breadboards for Beginners*. https://learn.adafruit.com/breadboards-for-beginners
23. T. Kuphaldt — *Lessons in Electric Circuits, Vol. I, ch. 6: Voltage Divider Circuits*. https://www.allaboutcircuits.com/textbook/direct-current/chpt-6/voltage-divider-circuits/
24. Makeability Lab, University of Washington — *Physical Computing: Playing Tones (ESP32)*. https://makeabilitylab.github.io/physcomp/esp32/tone.html
25. Elecfreaks — *HC-SR04 Ultrasonic Ranging Module datasheet*. https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf
26. HyperPhysics, Georgia State University — *Speed of Sound in Air*. http://hyperphysics.phy-astr.gsu.edu/hbase/Sound/souspe.html
27. IBM — *What is a microcontroller?* https://www.ibm.com/think/topics/microcontroller
28. USB Implementers Forum — *Class Definitions for Communication Devices 1.2*. https://www.usb.org/document-library/class-definitions-communication-devices-12
29. R. R. Murphy — *Introduction to AI Robotics*, 2nd ed., MIT Press, 2019 (hierarchical sense–plan–act paradigm).
30. Freenove — *ESP32-S3 WROOM Board* (pinout, USB/UART ports). https://github.com/Freenove/Freenove_ESP32_S3_WROOM_Board
31. IBM — *Edge AI versus cloud AI: What's the difference?* https://www.ibm.com/think/topics/edge-vs-cloud-ai
32. Apple Security Research — *Private Cloud Compute: A new frontier for AI privacy in the cloud* (2024). https://security.apple.com/blog/private-cloud-compute/
33. Qualcomm — *How on-device AI is enabling generative AI to scale* (hybrid AI, 2023). https://www.qualcomm.com/news/onq/2023/05/how-on-device-ai-is-enabling-generative-ai-to-scale
34. Freenove — *ESP32-S3 WROOM tutorial: Preface / Notes for GPIO* (CH343 upload, camera, SD, strapping pins). https://docs.freenove.com/projects/fnk0085/en/latest/fnk0085/codes/C/Preface.html
35. Espressif — *Arduino core for ESP32* (setup/loop run as a FreeRTOS task). https://github.com/espressif/arduino-esp32
