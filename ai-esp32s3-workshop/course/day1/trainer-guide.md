# Day 1 trainer guide — Edge AI and your first microcontroller

For Dyia. Version 3 (2026-12-03), after a 3-round review: Codex judged the deck, Claude judged Codex's review, then both debated and agreed on a final change list (`IEEE-RAS-UJ/reference/day1-review/`).
Numbers in brackets like [11] point to `sources.md` and the last two slides.

Each slide below has: **Say** (simple words to use) · **Words** (meaning of each term) · **If asked** (likely questions).

---

## 1. Before the session

| ✔ | Item |
|---|---|
| ☐ | **Rehearse everything on the real board** (section 5). Several items below are marked *verify*. |
| ☐ | 8 kits + 1 spare. Each kit: board, **data** USB-C cable, breadboard, 2 LEDs, 2× 220 Ω, 2× 1 kΩ, 1× 2 kΩ, push button, buzzer, HC-SR04, ~15 jumper wires |
| ☐ | **Identify the kit buzzer** (see Lab 4) before class |
| ☐ | Every board flashed with `01_blink` once at home → proves board + cable |
| ☐ | Students get the setup sheet (slide 16) **2 days before**: Arduino IDE 2, esp32 core **2.0.17**, CH343 driver |
| ☐ | Code on a USB stick and as a link (GitHub `ai-esp32s3-workshop/course/day1/code`) |
| ☐ | Decide: do kits stay on site or go home? (Slide 29 homework is code-only until decided.) |

## 2. Wiring map (one board)

| Part | Part pin | Board pin | Note |
|---|---|---|---|
| LED | long leg (+) | **GPIO 2** through 220 Ω | short leg → GND. GPIO 2 also drives the small on-board LED |
| Button | leg A | **GPIO 1** | diagonal leg B → GND, internal pull-up |
| Buzzer | + | **GPIO 14** | − → GND. Only after checking the buzzer type |
| HC-SR04 | VCC | **5V** | |
| HC-SR04 | TRIG | **GPIO 47** | direct |
| HC-SR04 | ECHO | 1 kΩ → junction → **GPIO 21**; junction → 2 kΩ → GND | voltage divider |
| HC-SR04 | GND | GND | |

**Why these pins** (Freenove pinout [30], [34]): camera uses 4–13 and 15–18; SD card uses 38–40; USB uses 19/20; octal PSRAM uses 35–37; **GPIO 48 drives the on-board RGB (WS2812) LED**; GPIO 43/44 are the UART serial; GPIO 41/42 we keep free for I²C on later days (OLED, motion sensor). Boot (strapping) pins 0, 3, 45, 46 must not be used for buttons [11]. Free and clean: 1, 14, 21, 47, plus 2 shared with the on-board LED.
*Verify in rehearsal:* that the on-board LED on GPIO 2 lights with HIGH.

**Board settings (Freenove default = the "UART" USB-C port with the CH343 chip [34]):** Board = ESP32S3 Dev Module · Port = the CH343 COM port · PSRAM = OPI PSRAM · Flash Size = 16MB (your module is N16R8) · USB CDC On Boot = **Disabled**.
*Fallback* if the UART port fails: use the port marked "USB" (native) and set USB CDC On Boot = **Enabled**. Never mix: the port and the CDC setting go together. *Verify both in rehearsal and keep the one that works as the class default.*

---

## 3. Slide by slide

### Slide 1 — Cover
**Say:** "In 6 days you will build devices that sense motion, sound and images, with the AI running on this small board. Today we start from zero and build the distance alarm in the picture."

### Slide 2 — Curricula and research that informed this workshop (30 seconds)
**Say:** "Before building this course I studied how Harvard, Stanford, MIT and Coursera teach this topic, and a Harvard research paper on TinyML. This is our own course, informed by them, not endorsed by them."
**What each one gave us** (from their own course pages [6]–[10]): Harvard syllabus: why TinyML matters and responsible AI; Stanford EE292D week 1: Lab 0, set up a board; MIT 6.5940: efficiency, small models; Coursera module 1: what ML is and its limits and ethics; Reddi et al.: low-cost hardware widens access.
**Never say** "this is a Harvard course".

### Slide 3 — Plan and outcomes
**Say:** "By the end you will be able to do these four things." Point to the catch-up block: it is real debugging time, not a gap.
**Timing fallback:** behind schedule → Lab 4 becomes a trainer demo; teams copy it afterwards.

### Slide 4 — Rules we write vs patterns a model learns
**Say:** "AI is the big field. Machine learning is one way to do AI. Deep learning is one kind of machine learning. In a normal program a person writes the rules. In machine learning, people choose examples and a training method, and training adjusts a model."
**Words** [1]:
- *Artificial intelligence* — a program or model that solves complex tasks.
- *Machine learning* — a system that trains a model from data so it can predict on new data.
- *Model* — the result of training: numbers (weights) that turn an input into a prediction.
- *Training* — adjusting those numbers using examples.
- *Label* — the correct answer in an example ("cat").
- *Prediction* — the model's answer for a new input.
**If asked "is ChatGPT a model?"** → Yes, a very large one running on big servers. Ours will be tiny.

### Slide 5 — Cloud, Edge and Hybrid AI
**Say:** "First a key word: inference means using a trained model to make a prediction. The question is where inference happens. Three answers."
- *Cloud AI* [31]: the model runs on remote servers; the device sends data over the internet.
- *Edge AI* [2], [31]: the model runs near the data, on the device itself or a nearby **gateway** (a local computer that connects devices to the network).
- *Hybrid AI* [33]: AI work is shared between devices and the cloud. Qualcomm: "the cloud is only used to offload AI tasks that the device cannot sufficiently perform" (device-centric hybrid).
- Example: **Apple Intelligence** runs on-device when it can, and sends requests that need larger models to Apple's **Private Cloud Compute** [32]. Not every request uses both.
- *TinyML* [7] — ML on microcontrollers: one form of Edge AI. (A phone running AI locally is Edge AI but not TinyML.)
**Spoken example (not on slide):** smart speakers detect the wake word on the device, then send the request to the cloud: hybrid.

### Slide 6 — Choose where each task runs
**Say:** read one row at a time. "No answer is always best. Engineers choose per task."
Facts from IBM [31]: edge AI "significantly reduces latency" and can "function offline"; cloud AI is "more scalable"; edge keeps sensitive data local.
**Important:** our workflow (train in the cloud → run on the chip) is a **cloud–edge development workflow**. After deployment each prediction runs only on the chip, so the *inference* is Edge AI, not hybrid.
**Discuss prompt:** "The internet fails. What still works?" → Edge parts still work; cloud parts stop.

### Slide 7 — AI can fail. Design for that.
**Say:** "Three questions good engineers ask."
**Words:** *Unrepresentative data* — examples that don't cover all the people or situations the model will meet. *Consent* — permission from the person whose data you collect.
**Example:** a fall detector trained only on young adults may miss falls of older people.
Leave the "no echo" question open; answer it in Lab 4.

### Slide 8 — From today's rule to AI on the chip
**Say:** "Today: a rule. Then models for motion, sound and vision, all on this board, as educational prototypes."

### Slide 9 — Sense → Think → Act
**Say:** "Our builds follow three steps. Robotics calls this Sense–Plan–Act [29]. Today's 'think' is only a threshold rule, not a real planner."
**Words:** *Sensor* — measures the world. *Threshold* — a fixed limit (10 cm). *Actuator / output* — does something (light, sound, motion).

### Slide 10 — What is a microcontroller?
**Say:** "A small computer on a single chip [27]. It usually runs one dedicated program, called firmware, from power-on."
**Words:** *Firmware* — the program stored in the chip. *Operating system* — like Windows; optional on an MCU.
**If asked "does the ESP32 have an OS?"** → In our Arduino setup, `setup()` and `loop()` actually run as a task of **FreeRTOS**, a tiny real-time OS inside the ESP32 core [35]. You don't need to manage it.

### Slide 11 — Meet the ESP32-S3 board
**Say:** point at the diagram first (module, camera, buttons, two USB-C ports, LEDs), then the table.
**Words** [11], [12], [14]:
- *Module (WROOM-1 N16R8)* — the metal-shielded part: chip + 16 MB flash + 8 MB PSRAM.
- *CPU core* — one processor; the S3 has two (Xtensa LX7).
- *MHz* — million clock cycles per second.
- *Vector instructions* — process several small numbers in one instruction, which speeds up neural networks. Espressif's ESP-NN library uses them. Benchmark (for curious students): a person-detection model's inference step took 2,300 ms without ESP-NN and 54 ms with it, at 240 MHz, model only, no camera capture [15].
- *SRAM (512 KB)* — fast internal working memory, lost at power-off.
- *PSRAM (8 MB)* — extra working memory outside the chip; needed for big data such as camera frames. Not every AI model needs it.
- *Flash (16 MB)* — stores the program, kept at power-off.
- *Wi-Fi 4 + Bluetooth 5 LE* — Bluetooth **Low Energy only**.
- *KB / MB* — thousand / million bytes. A *byte* = 8 bits.
- *BOOT / RST buttons* — RST restarts; BOOT held during reset enters upload mode.

### Slide 12 — Pins
**Say:** "Each GPIO has a number. Our code uses that number. Rule: never connect 5 V to a GPIO."
**Exact detail (trainer only):** the datasheet rates inputs up to VDD + 0.3 V ≈ 3.6 V [11]; 5 V is outside the rating.
**Words:** *GPIO* — general-purpose input/output. *Input* — the pin reads a voltage. *Output* — the pin drives a voltage. *GND* — 0 V reference, the return path.

### Slide 13 — Five safety rules
**Say:** read all five, then ask a student to repeat them. Enforce "unplug before rewiring" all day.
**Words:** *Short circuit* — an unintended low-resistance path, e.g. 5V touching GND; can heat wires and damage the board.

### Slide 14 — Voltage, current, resistance
**Say:** "Voltage pushes, current flows, resistance limits. V = I × R [20]."
**Words:** *Series* — one after another in the same path. *LED* — a light-emitting diode; conducts one way [21]. *Anode* (+, long leg), *cathode* (−, short leg).
**Worked example (Ohm's law, if asked):** (3.3 V − ~2 V LED) ÷ 220 Ω ≈ 6 mA, a safe LED current.
**Note:** the GPIO's 20 mA *drive strength* is a setting, not a current limiter [11]. The resistor limits the current.

### Slide 15 — Breadboard
**Say:** "Inside, metal strips join each column of 5 holes. The centre gap separates the halves. Rails have no power until you connect them."
**Demo:** hold a breadboard to the camera, or show its back.
**Split rails:** some breadboards break the rails in the middle; check with the trainer, unpowered.

### Slide 16 — Setup
**Say:** "Most of you did this at home. Check the five Tools settings, then do the checkpoint: open Blink, Verify, Upload, the on-board LED blinks."
**Words:** *IDE* — the app to write, compile and upload code. *Board package / core* — files that teach the IDE about the ESP32 [19]. *Driver (CH343)* — lets Windows talk to the board's USB-serial chip [34]. *COM port* — Windows' name for that connection.
**Why 2.0.17:** the Edge Impulse Arduino library we use later is built and tested for the 2.0.x core; we pin one version so all laptops behave the same. *Record the exact version that works in rehearsal.*

### Slide 17 — Anatomy of a sketch
**Words** [16]: *Sketch* — Arduino program (.ino, inside a folder with the same name). *Named constant* (`const int LED_PIN = 2`) — a name for a number that never changes. *Function* — a named block; `setup()` and `loop()` are functions. `{ }` — start and end of a block. `void` — returns nothing. *Compile* — translate the code for the chip. *Verify* ✓ = compile only. *Upload* → = compile + send.
Point out: this example turns the LED on and **leaves it on** (no off step).

### Slide 18 — Serial Monitor
**Words:** *Serial* — data sent one bit after another. *Baud* — bits per second. `Serial.begin(115200)` sets it [16]. *Serial Plotter* — draws numbers; `name:value` labels the line [18].
**Trainer detail:** with the native USB port (CDC), the baud number doesn't change the real speed, but the monitor setting must still match for clean text in our setup. Only one program can use the COM port: close the monitor if an upload says "port busy".

### Slide 19 — Lab 1: Blink
**Say:** "Unplug, wire, check, plug in, upload."
**Words:** `pinMode(pin, OUTPUT)` — set the pin as output. `digitalWrite(pin, HIGH)` — 3.3 V on the pin; `LOW` — 0 V. `delay(500)` — pause **this program** for 500 ms (other ESP32 tasks such as Wi-Fi keep running).
**Checkpoint:** every team's LED and on-board LED blink before moving on.

### Slide 20 — Lab 2: Button
**Say:** "Now the board reads the world."
**Words:**
- *Floating input* — an unconnected input reads random values [17].
- *Pull-up resistor* — gently holds the pin HIGH. `INPUT_PULLUP` turns on a built-in one (≈45 kΩ on ESP32-S3) [11].
- *Active LOW* — pressed = LOW.
- `digitalRead()` — returns HIGH or LOW. `if / else` — a decision. `==` — "is equal to" (one `=` means "set to").
- *4-leg button* — two pairs of legs are always connected. Diagonal legs A and B connect only while pressed.
**Extension (fast teams):** press once = on, press again = off (needs a variable to remember the state, and debouncing).

### Slide 21 — How sound measures distance
**Say:** "Like a bat: shout, wait for the echo, time it."
**Datasheet facts [25]:** 5 V, 15 mA, range 2–400 cm, 15° cone, 10 µs trigger, eight 40 kHz pulses; wait ≥ 60 ms between measurements (our code waits 100 ms).
**Words:** *Ultrasonic* — above human hearing (~20 kHz). *µs* — microsecond, one millionth of a second. *Speed of sound* ≈ 343 m/s in air at 20 °C [26] = 0.0343 cm/µs; it changes with temperature.

### Slide 22 — Voltage divider
**Say:** "The ECHO pulse is 5 V. Two resistors share the voltage so the pin sees about 3.3 V."
**Formula** [23]: V_out = V_in × R2 ÷ (R1 + R2) = 5 × 2000 ÷ 3000 ≈ 3.33 V. Valid only if both resistors are connected.
**Safety:** if the 2 kΩ (to GND) is missing, the junction can rise toward 5 V → GPIO damage. That is why the trainer checks every divider **before power-on**.
**Alternative parts:** HC-SR04P / RCWL-1601 versions run on 3.3 V and need no divider (check the exact part's datasheet).

### Slide 23 — Lab 3 wiring
**Say:** "Follow the table line by line. Unplugged. Then I check."
**Check list for the trainer:** VCC on 5V (not 3V3) · TRIG 47 · ECHO goes **into** the 1 kΩ · junction to GPIO 21 · 2 kΩ from junction to GND · all GNDs common.

### Slide 24 — Lab 3 code
**Words:** `float` — number with decimals. `unsigned long` — large whole number, never negative. `pulseIn(pin, HIGH, 30000)` — measures how long the pin stays HIGH in µs; returns **0** if nothing arrives within 30 ms [16]. `delayMicroseconds(10)` — wait 10 µs.
**Checkpoint:** ruler test, a flat book at 10 cm and 30 cm, readings within about ±1 cm.

### Slide 25 — Lab 4: Parking alarm
**Say:** "Sense, think, act. Four cases, including an error case."
**Words:** `else if` — the next check when the previous was false. `map(x, 10, 40, 60, 600)` — re-maps 10–40 cm to a 60–600 ms pause; uses whole numbers only [16].
**The buzzer, decide before class:**
- *Active buzzer* — has its own oscillator; beeps when given a steady HIGH. *Passive* — needs a changing signal such as `tone()` [24]. Don't judge by the sticker: test it, or check its part number.
- Direct GPIO drive only if the buzzer/module works with a 3.3 V control signal and draws ≤ 20 mA. Otherwise use a transistor driver (designed for that exact part). *Verify in rehearsal.*
**Answer to slide 7's question:** "no echo" does **not** prove the path is clear: soft (clothes), angled, too-close (< 2 cm) or out-of-range objects return no echo. A safe design reports an error instead of saying "all clear". This is a responsible-design habit we reuse with AI models.
**Challenge for fast teams:** traffic-light LEDs (needs extra verified GPIOs and their own resistors: ask first).

### Slide 26 — When rules become hard to write
**Say:** "Our rule works because the pattern is simple. For a gesture, a voice or a face, the numbers change from person to person. Handwritten rules become hard to design and maintain. Machine learning can help when we have representative examples, and we must still test it. That's Day 2."

### Slide 27 — Troubleshooting
See section 4 for causes.

### Slide 28 — Quiz (answers)
1. Edge AI (runs on the phone, no internet needed).
2. Training adjusts a model using examples; inference uses the trained model to predict.
3. `setup()` runs once; `loop()` repeats.
4. LOW.
5. It turns the 5 V ECHO into ≈3.3 V; without it the GPIO can be damaged.
6. No: soft, angled, too-close or far objects give no echo. Report an error.

### Slide 29 — Next session
Homework is code-only (predict what new distances will do) until kit custody is decided.

### Slides 30–31 — References
Don't read them. "All sources are here and in `sources.md`."

---

## 4. Troubleshooting (full)

| Problem | Likely cause | Fix (in order) |
|---|---|---|
| No COM port | Charge-only cable · wrong port · no driver | Swap cable → use the UART USB-C → install CH343 driver [34] → Tools → Port |
| Port appears and disappears | Board resets in a loop | Open Serial Monitor to read the error; plug directly into the laptop, not a hub |
| "Failed to connect to ESP32" | Not in download mode | Hold BOOT, tap RST, release BOOT, upload; press RST afterwards |
| "Port busy / access denied" | Monitor or another app holds the port | Close Serial Monitor/Plotter and other IDE windows |
| Serial Monitor empty | Port and CDC setting don't match | UART port → CDC Disabled; USB port → CDC Enabled; 115200; press RST |
| Garbage text | Speed mismatch | 115200 in code and monitor |
| `'X' was not declared` | Typo / capital letters | `digitalWrite` ≠ `digitalwrite`; read the **first** error |
| `expected ';'` | Missing `;` on the line **before** | Add `;` |
| LED never lights | Reversed · no GND · same breadboard column | Unplug, flip the LED, check both legs are in different columns |
| Button random | `INPUT` instead of `INPUT_PULLUP` · leg B not on GND | Fix mode and wiring |
| Button always pressed | Using an always-connected leg pair | Use diagonal legs A and B |
| Always "no echo" | VCC on 3V3 · TRIG/ECHO swapped · divider wrong | VCC → 5V; TRIG 47, ECHO 21; check the junction |
| Distance jumps | Soft/angled target · loose wire | Use a flat book; press wires in |
| Buzzer silent | Passive buzzer · reversed | Check type; test with `tone(14, 2000)`; check + leg |
| Rails have no power | Split rails | Bridge the two halves (unpowered) |

Golden rule: change **one** thing at a time, then test.

## 5. Rehearsal (at home, about 1 hour)

1. Fresh setup: Arduino IDE 2 + esp32 core 2.0.17 + CH343 driver. Note the exact versions that work.
2. Upload `01_blink` through the **UART** port (CDC Disabled), then through the **USB** port (CDC Enabled). Record which works best; update slide 16 if needed.
3. Confirm the on-board LED on GPIO 2 blinks with the external LED.
4. Confirm GPIO 1, 14, 21, 47 are on the headers (Freenove pinout).
5. Identify the buzzer (active/passive, voltage, current). Decide direct drive or transistor.
6. Measure the divider output **with a multimeter**: ECHO side fed from 5V through the circuit, junction ≈ 3.3 V. Never test by removing a resistor while powered.
7. Run labs 2–4. Ruler test at 10 cm and 30 cm.
8. Show fault symptoms **safely, unpowered or on a diagram**: reversed LED, wrong button legs, swapped TRIG/ECHO. Do **not** disconnect the divider's GND while powered.
9. Time yourself (students take about twice as long).
10. Take photos of the finished alarm and the board, to replace the diagrams on slides 1 and 11.
11. Practise slides 4, 5, 6, 7 and 26 out loud: they carry the AI story.

## 6. Where the facts come from
Full glossary: [`sources.md`](sources.md). Hardware numbers come from Espressif datasheets [11][12], ESP-IDF docs [13][14], Freenove docs and pinout [30][34], and the HC-SR04 datasheet [25]. Code terms come from the Arduino language reference [16]. AI terms come from the Google ML Glossary [1] and IBM [2]–[5], [31]. Hybrid AI comes from Apple [32] and Qualcomm [33].
