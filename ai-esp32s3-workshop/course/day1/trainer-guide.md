# Day 1 trainer guide — Edge AI + your first microcontroller

For Dyia. Read this once slowly, then do the **rehearsal** (section 5) with a real board before the session.
Every term is backed by a source: the numbers [n] match `sources.md` and the last two slides.
Every slide below has: **Say** (what to say, in simple words) · **Words** (meaning of each term) · **If asked** (likely student questions).

Files: `slides.html` → `2026-12-03-day1-edge-ai-first-microcontroller.pdf` · code in `code/01..04` (all four compile for ESP32-S3).

---

## 1. Before the session (checklist)

| ✔ | Item |
|---|---|
| ☐ | 8 kits + 1 spare. Each kit: board, **data** USB-C cable, breadboard, 2 LEDs, 2× 220 Ω, 2× 1 kΩ, 1× 2 kΩ, push button, active buzzer, HC-SR04, ~15 jumper wires |
| ☐ | Every board flashed with `01_blink` once at home → proves board + cable work |
| ☐ | Arduino IDE 2 + esp32 core **2.0.17** installed on your laptop (and a USB stick with the offline installer for students) |
| ☐ | Send students the setup instructions (slide 15) **2 days before**, so they install at home |
| ☐ | Code folder on a USB stick and as a shared link |
| ☐ | Projector tested with the PDF |
| ☐ | Spare cables (charge-only cables are the #1 problem) |

## 2. Wiring map for the whole day (one board)

| Part | Part pin | Board pin | Note |
|---|---|---|---|
| LED | long leg (+) | GPIO 21 through 220 Ω | short leg → GND |
| Button | one leg | GPIO 1 | diagonal leg → GND, internal pull-up |
| Active buzzer | + | GPIO 14 | − → GND |
| HC-SR04 | VCC | 5V | must be 5 V |
| HC-SR04 | GND | GND | |
| HC-SR04 | TRIG | GPIO 47 | direct |
| HC-SR04 | ECHO | 1 kΩ → GPIO 48 → 2 kΩ → GND | voltage divider |

⚠ **Verify in rehearsal**: on the real Freenove/LAFVIN board, check that GPIO 1, 14, 21, 47, 48 are on the header and not used by the camera/SD. If one is missing, pick another from: 2, 3, 14, 21, 47, 48 (avoid 0, 3, 45, 46 for buttons: they are "strapping" pins that the chip reads at power-on).

**Board settings (Arduino IDE → Tools):** Board = ESP32S3 Dev Module · PSRAM = OPI PSRAM · Flash Size = 16MB (your board is N16R8; some kits are N8R8 → 8MB) · USB CDC On Boot = Enabled when you plug into the port marked **USB** (native USB). If you plug into the port marked **UART/COM**, CDC On Boot can stay Disabled.

---

## 3. Slide by slide

### Slide 1 — Cover
**Say:** "Welcome. In 6 days you will build devices that see, hear and feel motion, and the AI runs inside a chip smaller than your thumb. Today we start from zero: no electronics or coding experience needed."
**Words:** *Edge AI* — AI that runs on the device itself (explained on slide 5). *Microcontroller* — a tiny computer on one chip (slide 10). *Sense → Think → Act* — the 3 steps of every smart device (slide 9).

### Slide 2 — How this course was designed
**Say:** "Before building this course I studied how Harvard, Stanford, MIT and Coursera start their first lesson, and combined the best of each. Every term in these slides has an official source; you'll see **Sources** at the bottom of each slide."
**What each one taught us** (from their own syllabi [6]–[10]):
- *Harvard CS249r / HarvardX* — week 1 "Welcome to TinyML": what it is, applications, challenges, responsible AI.
- *Stanford EE292D* — week 1 intro to edge ML + Lab 0 "first embedded project" on real hardware.
- *MIT 6.5940* — starts from the efficiency problem: models grow faster than memory.
- *Coursera / Edge Impulse* — module 1: what ML is, **limitations and ethics**, ML on embedded devices.
- *Reddi et al. (Harvard Data Science Review)* — TinyML widens access because the hardware is cheap and available everywhere.
**If asked "is this an official Harvard course?"** → No. It is ALQ-AI's own course, *informed by* these curricula. Never say "Harvard course".

### Slide 3 — Plan
**Say:** walk through the table in 30 seconds. "Most of today is hands-on. By the end you will have a parking sensor like in a car."

### Slide 4 — What is AI?
**Say:** "A normal program: a human writes every rule. AI: we show examples and the computer finds the rules. The result of that learning is called a model."
**Words:**
- *Rule* — an instruction like "if this, then that".
- *Machine learning (ML)* — the computer learns rules from examples instead of a human writing them.
- *Model* — what the computer learned. Physically, it is a file full of numbers (called *weights*).
- *Label* — the correct answer attached to an example ("cat").
**If asked:** "Is ChatGPT a model?" → Yes, a very large one that needs big servers. Ours will be tiny.

### Slide 5 — Cloud AI vs Edge AI
**Say:** "Where does the thinking happen? In the cloud, data travels over the internet to a big computer. On the edge, the thinking happens inside the device."
**Words:**
- *Cloud* — big computers in data centres that you use through the internet.
- *Server* — one of those big computers.
- *Edge* — the devices at the end of the network, near the real world (sensors, phones, watches).
- *TinyML* — machine learning on very small, low-power chips (microcontrollers).
**If asked:** "Does Siri run on the phone?" → The wake word "Hey Siri" is detected on the device; the full question often goes to the cloud. That is a perfect example of edge + cloud working together.

### Slide 6 — Four reasons
**Say:** "Fast, private, works offline, cheap and low power. The price: little memory, so models must be small."
**Words:** *Millisecond (ms)* — one thousandth of a second. *Latency* — the waiting time between question and answer. *Memory* — where the chip keeps data and the model.
**Fact on the slide:** Espressif measured a person-detection model on ESP32-S3: 2,300 ms without ESP-NN, **54 ms** with it [15]. Bigger models (MobileNetV3) take ~330 ms, so speed depends on the model.

### Slide 7 — The limits of AI, and our responsibility
**Say:** "Good engineers ask what can go wrong. Three things: AI makes mistakes, it copies the bias of its data, and it touches people's privacy."
**Words:** *Bias* — when a model works better for some groups than others because of its training data. *Consent* — permission from the person whose data you collect. *False alarm* — the device says "yes" when the answer is "no".
**Source:** Coursera/Edge Impulse module 1 "Limitations and Ethics of ML" [6]; Harvard "Responsible AI" in chapter 1 [8].
**Example to tell:** a fall detector that misses falls of short people because all training data came from tall people.

### Slide 8 — Edge AI around you
**Say:** link each card to the day it appears: sound → Day 4, motion → Day 3, vision → Day 5.
**Note:** "~10 JOD board" — adjust to your real kit price if you know it.

### Slide 9 — Sense → Think → Act
**Say:** "This is the pattern of the whole course. Today, the THINK part is a rule we write. From Day 2, THINK becomes a model that learned."
**Words:** *Sensor* — a part that measures something in the world. *Output / actuator* — a part that does something (light, sound, movement).

### Slide 10 — What is a microcontroller?
**Say:** "Your laptop does many things at once and needs an operating system. A microcontroller does one job forever, from the moment it gets power."
**Words:**
- *MCU* — short for microcontroller unit.
- *Operating system* — Windows, Android: the big program that manages other programs. A microcontroller doesn't need one.
- *Pins* — the metal legs that connect the chip to the outside world.
- *Watt* — a unit of power use.

### Slide 11 — Meet the ESP32-S3
**Say:** "Let's read the board's 'ID card'."
**Words:**
- *ESP32-S3* — the chip's name, made by the company **Espressif**. *WROOM* — the metal-shielded module that holds the chip + memory.
- *CPU* — Central Processing Unit, the part that runs instructions.
- *Core* — one CPU inside the chip. The S3 has 2, so it can do 2 things at once.
- *MHz (megahertz)* — millions of steps per second. 240 MHz = 240 million.
- *Vector (AI) instructions* — 128-bit instructions that do several multiplications at once [11]. Neural networks are mostly multiplications, so this makes AI faster. Espressif's library that uses them is **ESP-NN**: person detection 2,300 ms → 54 ms [15].
- *Xtensa LX7* — the name of the processor design (from Cadence/Tensilica) used in the S3 [11].
- *RAM / SRAM* — fast working memory, erased when power goes off. 512 KB = about half a million bytes.
- *PSRAM* — extra RAM outside the chip (8 MB). Slower than SRAM but much bigger. Camera images and AI models live here. Setting "OPI PSRAM" tells the chip how this memory is connected (8 data lines). Wrong setting → the camera fails.
- *Flash* — permanent storage for your program, like a small hard disk. Your board: 16 MB (label **N16R8** = 16 MB flash, 8 MB PSRAM).
- *KB / MB* — kilobyte (1,000 bytes) / megabyte (1,000,000 bytes). A byte = one letter of text.
- *SD slot* — for a micro SD card. In EmotionCam we load the model from SD into PSRAM.
- *Wi-Fi 4 + Bluetooth 5 LE* — Wi-Fi 802.11 b/g/n; Bluetooth **Low Energy only** (no classic Bluetooth audio) [11].
- *ROM 384 KB* (not on slide) — fixed boot code inside the chip [11]
**If asked:** "Why not a Raspberry Pi?" → A Pi is a full computer with Linux, needs more power and costs more. The ESP32-S3 is a microcontroller: cheaper, lower power, instant on. TinyML is about the small ones.

### Slide 12 — Pins
**Say:** "Each GPIO has a number. Our code uses that number. Two rules: never use the camera/SD/USB pins, and never put more than 3.3 V into a GPIO."
**Words:**
- *GPIO* — General Purpose Input/Output: a pin your code can use as input (read) or output (write).
- *Input* — the pin reads a voltage (button, sensor).
- *Output* — the pin gives out a voltage (LED, buzzer).
- *3V3* — the 3.3-volt power pin. *5V* — the 5-volt pin, which comes straight from USB.
- *GND (ground)* — 0 volts, the "return path" of every circuit.
**Exact rule (datasheet [11]):** input HIGH voltage is rated up to VDD + 0.3 V ≈ **3.6 V**. 5 V is outside the rating, so it can damage the pin.
**Pins to avoid [11][13]:** GPIO26–32 (flash/PSRAM), 33–37 (octal PSRAM on R8 boards), 19/20 (USB), strapping pins 0, 3, 45, 46 (read at power-up to pick the boot mode).
**45 GPIOs** exist on the chip (GPIO0–21 and 26–48) [13].

### Slide 13 — Voltage, current, resistor
**Say:** use the water-pipe picture. "Voltage pushes, current flows, a resistor narrows the pipe."
**Words:**
- *Voltage (V, volts)* — electrical "pressure".
- *Current (I, amps; mA = milliamps)* — the amount of flow. Default GPIO drive strength is 20 mA [11].
- *Resistor (R, ohms Ω)* — limits current. *Series* = one after another in the same path.
- *Ohm's law (only if asked):* V = I × R. For the LED: (3.3 V − ~2 V LED) ÷ 220 Ω ≈ 6 mA → safe.
- *LED* — Light Emitting Diode. *Diode* = lets current pass in one direction only, which is why it has + and −. *Anode* = + (long leg), *cathode* = − (short leg, flat side of the rim).
- *Circuit* — a closed loop for current.

### Slide 14 — Breadboard
**Say:** "Inside, the holes are connected by metal strips. Five holes in one short column = one connection. The long rails = power."
**Words:** *Breadboard* — a board for building circuits without soldering. *Rail* — the long rows at the edges for + and −. *Jumper wire* — a wire with pins on the ends.
**Demo tip:** hold a real breadboard up to the projector camera, or show a photo of its back (metal strips).

### Slide 15 — Setup
**Say:** go step by step. Most students should have done it at home.
**Words:**
- *IDE* — Integrated Development Environment: the app where we write, check and upload code.
- *Boards Manager* — where you install support for a type of board. *Core / board package* — the files that teach the IDE how to build code for the ESP32.
- *COM port* — the name Windows gives to the USB connection (COM3, COM5…). On Mac it is `/dev/cu.usbmodem…`.
- *Data cable vs charge-only cable* — some cables have only power wires inside. They charge, but the computer can't see the board.
- *USB CDC On Boot* — makes `Serial` print through the native USB port. If the Serial Monitor is empty, toggling this setting is usually the fix.
- *Why 2.0.17* — Edge Impulse (our training tool from Day 3) gives code that is tested on esp32 core 2.0.x. Core 3.x often fails to compile it. Everyone uses the same version = fewer surprises.

### Slide 16 — Anatomy of a sketch
**Say:** "Every Arduino program has the same two parts."
**Words:**
- *Sketch* — Arduino's name for a program (.ino file). The file must sit in a folder with the same name.
- *Comment `//`* — a note for humans; the chip ignores it.
- *`const int`* — *int* = a whole number; *const* = it never changes.
- *Variable* — a named box that holds a value.
- *Function* — a named block of instructions. `setup()` and `loop()` are functions. `{ }` mark where it starts and ends.
- *`void`* — the function gives back no result.
- *`;`* — ends each instruction.
- *Compile* — translate your C++ text into machine code the chip understands. *Verify* (✓ button) = compile only. *Upload* (→) = compile + send to the board.
- *Language:* Arduino code is C++ with ready-made helper functions.

### Slide 17 — Lab 1: Blink
**Say:** "We start with the 'hello world' of electronics. If this works, your board, cable and IDE are all good."
**Words:**
- *`pinMode(pin, OUTPUT)`* — set the pin as an output.
- *`digitalWrite(pin, HIGH)`* — put 3.3 V on the pin. *LOW* = 0 V. *Digital* = only two states, on or off.
- *`delay(500)`* — wait 500 milliseconds. During delay the chip does nothing else.
**Expected:** LED blinks once per second; monitor shows LED ON / LED OFF.
**Go round the room:** every team must blink before moving on. This catches all cable/port problems early.

### Slide 18 — Serial Monitor
**Words:**
- *Serial* — sending data one bit after another over a wire. Here: over the USB cable.
- *Baud / bits per second* — the speed. Both sides must use the same speed (115200).
- *`Serial.print`* — print without a new line. *`Serial.println`* — print + new line.
- *Serial Plotter* — draws numbers as a graph. Format `name:value` gives the line a label.
**Tip:** only one window can use the COM port. Close the Serial Monitor/Plotter if an upload says the port is busy.

### Slide 19 — Lab 2: Button
**Say:** "Now the board reads the world. Input → decision → output."
**Words:**
- *Input* — the pin reads voltage.
- *`digitalRead(pin)`* — returns HIGH (1) or LOW (0).
- *Floating pin* — an input connected to nothing reads random values.
- *Pull-up resistor* — a resistor that gently pulls the pin to HIGH so it is never floating. `INPUT_PULLUP` turns on one that is built into the chip (≈45 kΩ on ESP32-S3 [11]), so we don't need an extra part. Arduino: an unconnected input "will report seemingly random changes" [17].
- *Active LOW* — "pressed" = LOW. It feels upside-down, but it is the most common way to wire buttons.
- *`if / else`* — a decision: if the condition is true do the first block, otherwise the second. `==` means "is equal to" (one `=` would mean "set to").
**Button tip:** a 4-leg push button has two pairs that are always connected. Using two **diagonal** legs always works.
**Extension (fast teams):** make the button toggle the LED (press once on, press again off). Needs a variable to remember the state.

### Slide 20 — HC-SR04
**Say:** "Bats do this. The sensor shouts, waits for the echo, and the time tells the distance."
**Words:**
- *Ultrasonic* — sound above human hearing (this one uses 40 kHz; humans hear up to ~20 kHz).
- *kHz* — thousand vibrations per second.
- *TRIG (trigger)* — the input pin that tells the sensor "measure now".
- *ECHO* — the output pin that stays HIGH while the sound travels.
- *Pulse* — a short HIGH signal. *µs (microsecond)* — one millionth of a second.
- *0.0343 cm/µs* — speed of sound (343 m/s at ~20 °C).
**Worked example:** echo time 583 µs → 583 × 0.0343 ÷ 2 ≈ 10 cm. Datasheet shortcut: 583 ÷ 58 ≈ 10 cm [25].
**Datasheet facts [25]:** 5 V, 15 mA, range 2–400 cm, 15° measuring angle, accuracy up to 3 mm, 10 µs trigger, eight 40 kHz pulses, wait ≥ 60 ms between measurements (our code waits 100 ms). Speed of sound ≈ 343 m/s at 20 °C [26] (datasheet rounds to 340).
**If asked "why not accurate?"** Soft objects (clothes) absorb sound; angled surfaces bounce it away; range is about 2 cm to 4 m.

### Slide 21 — Voltage divider
**Say:** "The sensor needs 5 V, so its ECHO answer is 5 V. Our pin wants 3.3 V. Two resistors share the voltage."
**Words:** *Voltage divider* — two resistors in series; the middle point gets a fraction of the voltage. Formula: Vout = Vin × R2 ÷ (R1 + R2) = 5 × 2000 ÷ 3000 = 3.33 V.
**If asked "my friend connected it directly and it worked":** it may work for a while, but it is outside the chip's rated limits. Engineers design for safe, not lucky.
**Alternative:** HC-SR04**P** or RCWL-1601 versions work on 3.3 V and don't need the divider.

### Slide 22 — Lab 3: Measure distance
**Words:**
- *`float`* — a number with a decimal point (12.7).
- *`unsigned long`* — a big whole number that can't be negative (for time).
- *`delayMicroseconds(10)`* — wait 10 µs.
- *`pulseIn(pin, HIGH, 30000)`* — measures how long the pin stays HIGH, in µs [16]. The 30000 is a *timeout*: stop waiting after 30 ms (~5 m) so the program never freezes. Returns 0 if no echo.
- *`return`* — the function gives its answer back.
- *Function we wrote: `readDistanceCm()`* — we packed the measuring steps into one name, so `loop()` stays short.
**Expected:** Serial Plotter line that goes down when your hand gets closer.

### Slide 23 — Lab 4: Parking alarm
**Say:** "Sense, think, act. The 'think' is three rules we wrote by hand."
**Words:**
- *Active buzzer* — has its own oscillator; it beeps when it simply gets HIGH. (A *passive* buzzer needs `tone()` and stays silent with HIGH.) Active ones usually have a sealed top with a sticker.
- *`&&`* — AND: both conditions must be true.
- *`else if`* — a second check when the first was false.
- *`map(x, inMin, inMax, outMin, outMax)`* — re-maps a number from one range to another [16]. 10–40 cm → 60–600 ms: closer = shorter pause = faster beeps. It uses whole numbers only, so decimals are dropped.
- *`cm > 0`* — skip the -1 "no echo" value.
**Note:** the slide code is shortened; the full file `04_distance_alarm.ino` also blinks the LED and converts `cm` to `int` for `map`.
**Challenge for fast teams:** three LEDs like a traffic light (green > 40, yellow 10–40, red < 10).

### Slide 24 — Rules vs learning
**Say:** "Our rule worked because the problem was one number. Now imagine a motion sensor giving 600 numbers a second, different for every person. Try writing that `if`. You can't. That is why we need machine learning, which is Day 2."
This is **the most important idea of the day**: it connects Day 1 to the rest of the course.

### Slide 25 — Troubleshooting
See section 4 for the full table with causes.

### Slide 26 — Quiz (answers)
1. Cloud: data goes to a server over the internet. Edge: the model runs on the device itself.
2. Sense → Think → Act.
3. `setup()` runs once; `loop()` runs forever.
4. LOW.
5. The ECHO pin gives 5 V; ESP32 pins accept max 3.3 V.
★ Any complex pattern: recognising a gesture, a spoken word, a face/object in a photo.

### Slide 27 — Next session
Remind: bring laptops, kits stay with teams (or collect them, decide with the chapter), try the challenge at home.

---

## 4. Troubleshooting (full)

| Problem | Most likely cause | Fix |
|---|---|---|
| No COM port appears | Charge-only cable · wrong USB port · missing driver | Swap cable. Try the other USB-C port. If you use the UART port and Windows shows an unknown device, install the **CH343** driver (Freenove/WCH). |
| Port appears and disappears | Board resets in a loop (brownout or crash) | Open Serial Monitor to read the error. Use a shorter cable / a USB port directly on the laptop, not a hub. |
| "Failed to connect to ESP32: No serial data received" | Chip not in download mode | Hold **BOOT**, tap **RST**, release BOOT, upload again. After upload, press RST. |
| "Port is busy / access denied" | Serial Monitor or another app holds the port | Close Serial Monitor/Plotter, Cura, other IDE windows. |
| Upload OK but nothing happens | Code is waiting, or wrong pin | Press RST. Check the pin numbers against the wiring. |
| Serial Monitor empty | CDC On Boot setting ↔ USB port mismatch · wrong speed | Native "USB" port → CDC On Boot **Enabled**. Speed 115200. Press RST after opening the monitor. |
| Garbage characters | Speed mismatch | 115200 in both code and monitor. |
| Compile error `'X' was not declared` | Typo or wrong capital letter | `digitalWrite` ≠ `digitalwrite`. Read the **first** red error line. |
| Compile error `expected ';'` | Missing semicolon on the line **before** the reported one | Add `;`. |
| Board not in list | esp32 core not installed | Boards Manager → esp32 by Espressif → 2.0.17. |
| LED never lights | LED reversed · no GND · wrong row on breadboard | Flip LED. Check both legs are in different columns. |
| LED always on | Wired between 3V3 and GND instead of the GPIO | Move the wire to GPIO 21. |
| Button reads random | `INPUT` instead of `INPUT_PULLUP` · not connected to GND | Use INPUT_PULLUP; second leg to GND. |
| Button always pressed | Both wires on the same (always connected) leg pair | Use diagonal legs. |
| Distance always -1 ("no echo") | VCC on 3V3 · TRIG/ECHO swapped · divider wrong | VCC → 5V. Check TRIG=47, ECHO=48. ECHO goes through 1 kΩ first. |
| Distance jumps randomly | Soft/angled object · loose wires | Point at a flat book. Press wires in. |
| Buzzer silent | Passive buzzer · reversed | Swap for active, or use `tone(BUZZER_PIN, 2000)`. Check + leg. |
| Breadboard power doesn't reach | Split rails | Bridge the two rail halves with a jumper. |

**Golden rule to teach:** change **one** thing at a time, then test.

## 5. Rehearsal (do this at home, ~1 hour)

1. Install Arduino IDE 2 + esp32 core 2.0.17 on a clean laptop user (or uninstall 3.3.8 to test, then reinstall it).
2. On your real board, upload `01_blink` through **both** USB ports. Write down which port + which CDC setting gives Serial output. Update slide 15 if needed.
3. Check pins 1, 14, 21, 47, 48 are on the header. If not, change the code + slide 12 + section 2.
4. Run labs 2, 3, 4. Time yourself (should take ~30 min for you; students take ~2× longer).
5. Measure a real distance with a ruler: 10 cm and 30 cm. Should be within ±1 cm.
6. Break things on purpose: reverse the LED, remove the divider's GND, use a charge-only cable. See the symptom so you recognise it in class.
7. Practise saying slides 2, 4, 5, 7, 9 and 24 out loud. They carry the "AI story".

## 6. Timing control
- Behind schedule? Skip the Lab 2 extension and make Lab 4 a trainer demo that teams copy afterwards.
- Ahead? Traffic-light challenge, then toggle-button challenge.

### Slides 28–29 — References
Don't read them. Say: "All sources are here and in `sources.md`. If you want to go deeper, start with the Harvard TinyML syllabus [8] and the Coursera Edge Impulse course [6]."

## 7. Where the facts come from
Full glossary with every term, its definition and its source: [`sources.md`](sources.md).
Hardware numbers come from Espressif's own datasheets [11][12], ESP-IDF docs [13][14] and the HC-SR04 datasheet [25]. Code terms come from the official Arduino language reference [16]. AI terms come from the Google ML Glossary [1] and IBM [2]–[5].
