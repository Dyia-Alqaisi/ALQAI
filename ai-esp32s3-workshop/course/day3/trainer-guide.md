# Day 3 trainer guide — Teach your board to recognize movement

For Dyia. IEEE RAS UJ · Edge AI on the ESP32-S3 · 15 beginners · English · 180 minutes.
Outcome: **inspect → collect → train → deploy → measure**. Use the deck ids below exactly. References [1]–[21] match [sources.md](sources.md). Print [worksheets.md](worksheets.md), A4 landscape, three pages per team.

## 1. Before the session

### Day 2 handoff

Ask: **“Which two gestures will be confused, and why?”** Use `wave`, `updown`, `circle`, `idle`. Save the prediction for Lab C and the final comparison. A prediction can be wrong; its purpose is to focus observation.

### Preflight checklist — do before Day 3

| Check | Item — why |
|---|---|
| ☐ | Prepare seven stations plus one complete spare — one missing sensor must not stop a team. For 15 students: six pairs and one team of three. In the team of three, two students are recorded as A and B; the third runs the collector and checks the files, then becomes the "new person" for the Lab E bonus. |
| ☐ | At each station: Freenove ESP32-S3 N16R8, USB data cable, MPU6050 breakout, breadboard, jumpers, servo, rehearsed 5 V servo supply arrangement with common ground, laptop/charger, pen and three-page worksheet — these cover the whole pipeline. |
| ☐ | Pre-install Arduino IDE, the board's required USB driver, ESP32 core **3.3.8**, and the **rehearsed ESP32Servo version** — class time is for the model. Record the version that works. [6][15] |
| ☐ | Select ESP32-S3 Dev Module; record **esp32:esp32:esp32s3, PSRAM=opi, FlashSize=16M** plus the working USB/port settings — these are the settings the sketches were compiled with. Verify uploads on each laptop. |
| ☐ | Copy all three sketches and `collector.html` locally. Prepare desktop Chrome/Edge and a working HTTPS collector URL; rehearse local-file opening as fallback — Web Serial depends on browser support and context. [16][17] |
| ☐ | Verify each owner's Edge Impulse login and teammate access. Name the student project **gesture**. Rehearse CSV upload, training, export and ZIP installation — the deployed sketch includes `gesture_inferencing.h`. |
| ☐ | Bring a **known-good gesture Arduino library ZIP**, its matching trained-model identifier, and a working trainer board. Also bring an explicitly labeled **backup board-recorded dataset**, separate Training/Test folders, manifest and saved results — recovery must preserve data provenance. |
| ☐ | Prepare a **separate anomaly model**, its reference dataset, familiar and unfamiliar comparison movements, and screenshots/recorded output — no anomaly training job during the seven-minute demo. |
| ☐ | Run the complete first build on the slowest laptop. The first Edge Impulse build can take **10–25 minutes**; later builds are faster. Compile the reference gesture library once on every laptop before class. Record elapsed time and keep a ready-flashed spare — compilation is not instantaneous. |
| ☐ | Bench-check scan → stream → collector → model → servo. Check gravity, units, signs, axes, gaps, RGB and motor power — compilation alone cannot verify physical behaviour. |
| ☐ | Compare one known sample through Studio and the exported library, then check real acquisition during inference — matching input and predictions helps expose integration mistakes. [13] |
| ☐ | Rehearse all four labels at both speeds and orientations. Confirm circle is distinguishable with the prepared features — frequency summaries do not guarantee geometric shape recognition. [11][12] |
| ☐ | Rehearse the action edge cases listed below. Freeze the supported firmware/model combination before class — policy claims must match its behaviour. |
| ☐ | Print landscape A4 at 100%, browser headers/footers off. Save collector CSVs and manifest before clearing any old station state — progress counts include stored recordings from other teams. |

### Firmware behaviour — what 03_gesture_servo does

- **Input contract:** at start the sketch prints the model's values per window, axes, interval and label count. If the model is not 3 axes at 50 Hz it **stops with a red LED**. Expect `300 values, 100 readings x 3 axes, 20 ms`.
- **Timing:** a background task **aims** to read every 20 ms while the model thinks. A reading that fails, takes longer than 5 ms, or lands outside 15–25 ms after the previous one starts a fresh window, and any result computed on the broken window is ignored. The **target** is a first prediction after 2 s, then one every 0.5 s; measure the real cadence and the printed `ms` (thinking time) once per team.
- **Action rule (= the policy slide):** a prediction counts only at ≥ 0.80; a lower score resets the count. Two counted predictions in a row with the same label → one action. After an action, only **idle (also ≥ 0.80, twice)** makes it ready again. Example: `wave 0.40`, `wave 0.85` → no action (the first did not count).
- **Sensor errors:** a failed read restarts the window and the count (`# sensor read failed…`). Repeated messages = check the four I²C wires.
- **Colour:** blue = ready; amber = latest score below 0.80; green = action done, waiting for idle; red = wrong model (sketch stopped). Count `>>> ACTION` lines, not colours.
- **Collector:** a numbered filename is only unique within the retained station history. Save in a unique team/session folder and audit names after reloads/deletions. `manifest.csv` is a companion record, not automatic Studio metadata.

Still rehearse on real hardware before class: compile time on the slowest laptop, the printed `ms`, and one full wave → idle → updown sequence.

### Wiring and power

Power off before changing wires. Remove the Day 1 external LED from GPIO2.

| Part | Connection | Why |
|---|---|---|
| MPU6050 VCC / GND | **3V3 / GND** | Known workshop logic/supply arrangement; inspect the breakout's pull-ups. |
| MPU6050 SDA / SCL | **41 / 42** | Explicit data/clock pins in both sketches. |
| MPU6050 AD0 | Low → **0x68** | Matches the address in both sketches. |
| Servo signal / red / brown | **GPIO2 / 5 V / GND** | Signal sets angle; motor needs its rehearsed supply and common ground. |
| Onboard addressable RGB | **GPIO48** | Uses the RGB API already in the sketch. |

Use 3.3 V I2C pull-ups. Keep sensor power separate from the servo's 5 V connection. Use an adequately rated servo supply and the rehearsed USB/power arrangement. Start with an unloaded horn and clear travel. [1][3]

### Experiment rules

- **Training = practice; validation = mock exam; sealed Test = final exam.** This build uses two upload categories: Training and Testing. Validation is drawn automatically from Training. [9][10]
- **Each class:** eight 10-second Training recordings + two fresh 10-second sealed Test recordings. Four classes = **40 files, 400 seconds**; Training 320 s, Test 80 s. Each person supplies four Training and one Test recording per class.
- Training conditions per person: slow/flat, fast/flat, slow/upright, fast/upright. For idle, replace slow/fast with **on desk / held still**. Support the sensor securely when desk-resting upright. Test A: slow/flat (idle: desk/flat); Test B: fast/upright (idle: held/upright). Make new recordings; never duplicate Training files.
- Reserve whole files before training. Never train, tune thresholds or choose settings using sealed Test. Looking at a recording's quality is allowed; using its model result for development breaks the seal.
- Automatic validation may put overlapping windows from one recording on both sides. This makes its score optimistic. A filename is not actual Studio metadata. Trainer may use verified `recording_id` metadata grouping, but this lesson does **not** depend on it and does not claim it is active. Keep 8/2; do not introduce a third student upload category. [9]
- Freeze model, feature settings, angles and policy before Lab E. Save the final result even when it fails. Retraining later needs new untouched Test recordings.
- Each live attempt is one sustained movement, followed by idle. Prediction windows are not independent trials. Both partners appear in Training; partner swapping tests fresh attempts by familiar people.

## 2. Session map — exactly 180 minutes

| Time / minutes | Slide ids, in deck order | Students do — WHY | Trainer does |
|---|---|---|---|
| 00–08 / 8 | `cover`, `demo` | Predict and watch a command — connect a learned model to Day 1's actuator. | Demonstrate idle → motion → action → idle; gather the Day 2 prediction. |
| 08–20 / 12 | `imu`, `gravity` | Name axes and predict tilt — see what movement numbers mean. | Show the live stream; use recorded trace if needed. |
| 20–38 / 18 | `i2c`, `wiring`, `lab-a`, `plausible` | Wire, scan, inspect — separate communication from believable measurements. | Check power, identity, gravity and nominal 20 ms intervals. |
| 38–48 / 10 | `pattern`, `window`, `gestures`, `variety`, `splits` | Count readings and rehearse collection — make labels and variety deliberate. | Demonstrate grips/planes; seal Test plan. |
| 48–75 / 27 | `lab-b` | Record, inspect, upload — create labeled examples and an untouched assessment. | Audit counts/categories; protect Test. |
| 75–85 / 10 | `break` | Rest after saving — preserve the dataset. | Check upload progress; prepare recovery where needed. |
| 85–105 / 20 | `features`, `lab-c`, `confusion` | Generate features, train, read validation — turn signals into a measurable classifier. | Keep prepared settings and explain overlap limits. |
| 105–140 / 35 | `budget`, `export`, `match`, `lab-d`, `policy` | Check flash/RAM/time, install/export, start compile, study policy while it builds, then check predictions — deploy within the available time. | Start builds early; allow 15 minutes; assist upload and action checks. |
| 140–168 / 28 | `lab-e` | Evaluate sealed files once, run fresh attempts, count idle actions — measure the whole system. | Keep model frozen; distinguish file predictions from live commands. |
| 168–175 / 7 | `anomaly` | Compare familiar/unfamiliar movement — question confident labels. | Optional: if teams are behind, use these 7 min for deployment and testing. |
| 175–180 / 5 | `exit`, `next` | Answer six questions, submit evidence, choose a second sensor — explain a defensible next step. | Use the key; collect all team records. |

## 3. Block by block — per-slide notes and labs

Each slide has **Say / Do / Ask / Bridge**. Lab steps add their WHY, checkpoint and common problem. Show the named lab slide during student work.

### 00–08 — Opening

#### `cover`

**Goal:** connect the three workshop days.
**Say:** “Day 1 used a written rule. Day 2 learned from examples. Today our board learns movement and controls a servo.”
**Do:** point to inspect → collect → train → deploy → measure. Students write their Day 2 confusion prediction.
**Ask:** “Which two gestures will be confused, and why?”
**Bridge:** “What will a working result look like?”

#### `demo`

**Say:** “This is a prepared model. We will build and measure our own.”
**Do:** show idle, wave → 0°, updown → 90°, circle → 180°. Return to idle between commands. Students predict the next action — WHY: make the input/output link visible. Show an `ACTION` line, not only servo travel.
**Ask:** “Why did repeating the same gesture not send another command?”
**Bridge:** “What numbers describe movement?”
**Checks/common problem:** blue/amber/green have different meanings; a servo already at the requested angle may not visibly move. A failed demo → show labeled recorded evidence.

### 08–20 — IMU and gravity

#### `imu`

**Say:** “An IMU is a small unit with motion sensors. An accelerometer measures acceleration along X, Y and Z. A gyroscope measures how fast it rotates. Today we use acceleration only.” [1]
**Do:** point to the sensor's axes. Students point to each axis and predict which trace changes — WHY: axes give numbers a direction. Rotation may change acceleration readings because gravity changes direction relative to the sensor; no gyro values are streamed.
**Ask:** “Should all three readings be zero while it rests?”
**Bridge:** “Watch gravity while I tilt it.”

#### `gravity`

**Say:** “g is a unit based on Earth's gravity. One g is about 9.81 m/s². m/s² means metres per second squared, a unit of acceleration. The accelerometer still senses support against gravity at rest.”
**Do:** place sensor flat, then tilt slowly. Students compare the changing X/Y/Z traces — WHY: static gravity provides a useful plausibility check. Flat: one axis near ±9.8 and two near zero; at other tilts, gravity is shared among axes. Total magnitude stays roughly one g when still.
**Ask:** “Did the sensor fail when gravity moved to another axis?”
**Bridge:** “How do those readings reach our program?”
**Common problem:** students call g “grams” → point to acceleration units. Do not promise exact values on every breakout.

### 20–38 — Lab A: observe the sensor

#### `i2c`

**Say:** “I2C lets chips share two communication wires. SDA carries data. SCL carries the clock that times the exchange. An address is the number used to select one device.” [3]
**Do:** trace board → wires → sensor. Students distinguish 50 readings/s from I2C's wire clock — WHY: communication speed and collection rate are different.
**Ask:** “Does an address tell us whether the acceleration is sensible?”
**Bridge:** “First connect the right pins.”

#### `wiring`

**Say:** “Power off. MPU6050 uses 3V3, GND, SDA41 and SCL42. Remove the LED from GPIO2 before the servo uses it.”
**Do:** show the wiring table; partner checks all four sensor wires before USB power — WHY: a second check catches swapped pins. Keep servo power off until the sensor works.
**Ask:** “Which connection makes the board and sensor share a voltage reference?”
**Bridge:** “Now ask whether the sensor answers.”

#### `lab-a`

**Say:** “A scan checks communication. Plausible values check the measurement.”
**Do — students follow these steps (18-minute block includes wiring explanation):**

1. **Wire and partner-check (4 min) — WHY:** correct supply and pins establish the physical link.
2. **Upload `01_i2c_scan`; open Monitor at 115200 (3 min) — WHY:** a response at 0x68 shows a device acknowledges the address. AD0 high gives 0x69; use AD0 low to match the sketches.
3. **Upload `02_imu_stream` (4 min) — WHY:** wake/configure/read the actual sensor. Read the startup messages. Expected identity is 0x68; scanner ACK alone does not check identity. The stream warns and continues on another identity, so ask the trainer to inspect it. [2]
4. **Close Monitor; open collector → Connect board (3 min) — WHY:** one program owns the serial port. Choose the correct board port.
5. **Observe still/tilt and rate; write checks (4 min) — WHY:** values and timing must be plausible before becoming examples. Look for about 50 Hz and inspect 20 ms tick spacing.

**Ask:** “What have we proved beyond finding 0x68?”
**Bridge:** “An answering device can still produce bad measurements.”
**Checkpoint:** address found; identity inspected; gravity/tilt plausible; rate about 50 Hz; no repeated gaps. Trainer initials Lab A. **Common problem:** no response → inspect wiring before changing ML settings.

#### `plausible`

**Say:** “At rest we expect gravity. When we tilt, its share across the axes changes. A zero-filled or frozen trace is not ready for collection.”
**Do:** students compare their trace with the trainer's — WHY: detect swapped axes, scale errors and frozen data. Board lines are `t,ax,ay,az`; `#` lines are human messages. t counts 20 ms board ticks. A 40 ms jump exposes a missed slot; the collector must reject that capture.
**Ask:** “Can one of these readings tell us a whole gesture?”
**Bridge:** “A gesture is a pattern over time.”

### 38–48 — Time and dataset design

#### `pattern`

**Say:** “One reading may occur in several gestures. The order of readings gives a pattern.”
**Do:** compare a single marked point with a full repeated trace. Students name what is missing from the point — WHY: motivate the model's time input.
**Ask:** “How long a segment will we give the model?”
**Bridge:** “Our input is a two-second window.”

#### `window`

**Say:** “Sample rate is readings per second. Hz means per second. A window is one short section of readings. We use 50 Hz and two seconds: 100 readings, each with three axes, so 300 values.”
**Do:** students compute 50 × 2 and 100 × 3. Slide the window forward by 500 ms — WHY: show that updates share data. A window increase is how far the next window starts after the previous start.
**Ask:** “Are two overlapping windows two independent experiments?”
**Bridge:** “Which four patterns do these windows represent?”

#### `gestures`

**Say:** “Wave left–right. Move up–down. Repeat a circle in the demonstrated plane. Idle means on the desk or held naturally still.”
**Do:** mark a grip/reference edge. Demonstrate orientation A flat and B upright. For both, keep wave horizontal (left–right), updown vertical, and circle **parallel to the table, like stirring a pot**. With the board flat, circle moves X and Y; updown moves Z. Upright, the axes swap: that is why we record both orientations. Students rehearse sustained repetition without twisting the sensor arbitrarily — WHY: labels need shared meaning. Hold the sensor securely; allow slack in wires.
**Ask:** “Whose motion and speed must the examples cover?”
**Bridge:** “Variety starts during collection.”
**Trainer note:** use the exact rehearsed geometry. If circle does not separate, fix the data or the features before class; do not silently relabel during evaluation.

#### `variety`

**Say:** “Both partners record slow and fast, flat and upright. Idle needs desk and held examples.”
**Do:** point to the worksheet's ten condition rows and four label columns — WHY: deliberate coverage is easier to audit than a large count of near-identical examples.
**Ask:** “Does 500 almost identical rows replace another person's motion?”
**Bridge:** “Some fresh recordings must stay out of learning.”

#### `splits`

**Say:** “Training is practice. Validation is a mock exam drawn from practice. Test is a separate final exam that stays closed.”
**Do:** identify eight Training/two Test files per class. Students name the person guarding Test — WHY: prevent accidental training upload. Explain optimistic validation in trainer language: overlapping pieces can resemble material already seen. [9][10]
**Ask:** “Does choosing test in the collector choose Testing in Studio?”
**Bridge:** “No. Choose it again when uploading.”

### 48–75 — Lab B: collect and upload

#### `lab-b`

**Goal:** create 32 Training and 8 sealed Test files.
**Say:** “Capture the planned variety. Check every recording. Keep the final exam separate.”
**Do — students follow:**

1. **Set team, person, label, category, speed/idle type and orientation (3 min) — WHY:** labels and conditions must describe the motion actually recorded. Keep those fields fixed during countdown and capture. Use board mode, not Demo.
2. **Rehearse once, then Record 10 s after the 3–2–1 countdown (12 min for collection) — WHY:** start already prepared and sustain one class. Per label: A's four Training conditions, B's four, then two fresh Test recordings. Rotate operator/recorder halfway. Allow role changes and short pauses.
3. **Check each capture as it completes — WHY:** accept **500 rows, 20 ms intervals, no gaps, no bad lines, no reset**. OK auto-downloads. A failed capture must be recollected. Inspect the preview; an OK quality flag does not prove the correct gesture was performed. Use Discard only for the known rejected capture. Confirm before deleting retained work.
4. **Inspect one CSV and complete worksheet/manifest (4 min) — WHY:** establish the import contract. Header `timestamp,accX,accY,accZ`; time starts at zero, then 20, 40… milliseconds. 500 rows end at 9980 ms: 499 intervals, nominal 10-second capture. Hz = 499 / 9.98 = 50.0. Gaps remain gaps; never rewrite them away. [7]
5. **Upload by category and audit (6 min) — WHY:** the filename prefix chooses the label, but the uploader category chooses the split. Data acquisition → Upload data: upload 32 `training` files as **Training**; then 8 `test` files as **Testing**. Use filename labels; do not auto-redistribute. Verify four labels, 8/2 per class and 50 Hz. Keep Test model results unopened. [7][8]
6. **Save all accepted CSVs and `manifest.csv` (2 min) — WHY:** files recover the data; manifest preserves conditions/source. Download again if automatic download was blocked. Keep separate team/session Training and Test folders.

**Filename example:** `wave.T03-A-slow-A-training-004.csv`. First A = person; second A = flat orientation. The worksheet records the final numeric suffix so the full name can be reconstructed. Idle uses `desk`/`held` instead of speed.

**Ask:** “Which files are still untouched by training and model decisions?”
**Bridge:** “After the break we turn the traces into useful summaries.”
**Checkpoint:** each class 8 accepted board Training + 2 accepted board Test; files saved; manifest retained; category/label/rate audited. Collector's progress may include older teams' recordings; verify this team's filenames. Demo files never count as real board data.
**Common problems:** behind at minute 70 → preserve valid team captures, complete the pipeline with an identified backup dataset. State whose data/model/results are used. Do not fabricate missing rows or counts.

### 75–85 — Break

#### `break`

**Say:** “Save the files and manifest. Leave the project open. Return at minute 85.”
**Do:** students verify downloads — WHY: preserve work. Trainer audits upload progress and prepares labeled recovery data.
**Ask:** “Who is guarding your Test files?”
**Bridge:** “How can a model compare so many readings?”

### 85–105 — Lab C: features and training

#### `features`

**Say:** “A feature is a useful summary number. Spectral means describing repetition at different frequencies. FFT is a fast method that turns a time trace into frequency information. RMS is a summary of signal size, with positive and negative parts both contributing.” [11]
**Do:** compare slow/fast versions of one gesture. Students point to repetition and signal strength — WHY: connect the summaries to visible traces. Avoid formulas and keep prepared processing settings.
**Ask:** “How do those summaries become class scores?”
**Bridge:** “Train the prepared classifier from labeled examples.”

#### `lab-c`

**Say:** “Keep the prepared model settings. We are testing the full path, not searching many models.”
**Do — students follow (20-minute block includes features and matrix reading):**

1. **Audit Training and sealed Testing categories (2 min) — WHY:** training must not include the final exam.
2. **Impulse design: 2000 ms window, 500 ms increase, 50 Hz, accX/accY/accZ; Spectral Analysis → Classification; save (4 min) — WHY:** defines the exact input and processing path. An impulse is this connected input/processing/model pipeline. No student anomaly block today.
3. **Generate features with the prepared settings (4 min) — WHY:** turn windows into summaries the classifier can compare. Point to the feature view; separation is a clue, not proof of future accuracy.
4. **Train the small prepared classifier (6 min allowance) — WHY:** adjust learned numbers from labeled examples. Leave automatic validation from Training; keep rehearsed settings. Write the project/export identifier.
   **Workshop settings for Lab C (same for every team).** Edge Impulse's docs give no numeric defaults for Spectral Analysis [11], so the workshop fixes these values. WHY each: gestures repeat 1–3 times per second, so an 8 Hz low-pass keeps them and removes hand tremor and sensor noise; 25 Hz is the highest frequency 50 Hz sampling can show.

   | Block | Setting | Workshop value |
   |---|---|---|
   | Time series input | Window / increase / frequency / axes | 2000 ms / 500 ms / 50 Hz / accX, accY, accZ |
   | Spectral Analysis | Scale axes · input decimation | 1 · 1 |
   | Spectral Analysis | Filter type · cut-off · order | low-pass · 8 Hz · 6 |
   | Spectral Analysis | Analysis type · FFT length · log of spectrum · overlap FFT frames | FFT · 64 · on · on |
   | Generate features | Normalize features | on |
   | Classification | Architecture | Dense 20 → Dense 10 → 4 outputs (softmax) |
   | Classification | Training cycles · learning rate · validation | 30 · 0.0005 · 20 % (automatic, from Training) |
   | Anomaly (trainer demo only) | K-means clusters · axes | 32 · accX RMS, accY RMS, accZ RMS (as in the official tutorial [12]) |

   **Reference project (rehearsal task):** build Edge Impulse project **alqai-day3-gesture-reference** with exactly these values on the rehearsal dataset, record the Studio block version shown on the Spectral features page, and keep its Arduino export as the known-good fallback. If its Feature explorer does not separate the four classes, run the block's Autotune once, write the new values into this table, and use those for every team.

   Do not tune these in class: changing settings after seeing results is tuning on validation.

5. **Read validation results (4 min) — WHY:** identify which classes need attention and distinguish development evidence from final assessment. Record accuracy and one confused pair with actual matrix cells.

**Ask:** “Does a good validation score prove the servo will act correctly?”
**Bridge:** “Read the mistakes before exporting.”
**Checkpoint:** four exact labels, correct impulse, training finished, validation interpretation recorded. If no off-diagonal errors, write “none observed”; do not invent a confusion.
**Common problem:** high validation score → mention window overlap; preserve sealed Test. Slow training → switch to the prepared project/model at the block boundary and mark provenance.

#### `confusion`

**Say:** “A confusion matrix counts actual labels on rows and predicted labels on columns. The diagonal is correct. Other cells show mistakes.”
**Do:** students read one row and compare with their Day 2 prediction — WHY: a total score can hide a weak class. Distinguish **confidence**, the model's score on one input, from accuracy across labeled decisions.
**Ask:** “What remains untested by this validation table?”
**Bridge:** “We still need local deployment and fresh evaluation.”

### 105–140 — Lab D: deployment, with policy during compilation

#### `budget`

**Say:** “Flash is the bookshelf, RAM is the desk, time is the deadline. A model like ours has about 1,000 weights (40 → 20 → 10 → 4 gives 1,074 with biases). As int8 each weight uses 1 byte instead of 4.” [4][5][22][23]
**Do (2 min):** set the target device in the Studio Dashboard before class — WHY: the estimates belong to the chosen target. Students copy the estimated time, peak RAM and flash to the worksheet, then compare the time with the printed `ms` in Lab D — WHY: an estimate is not a measurement.
**Limit:** 4 KB → 1 KB counts the weights only. The whole sketch is several hundred KB because it also holds the program and libraries.
**Ask:** “Why must an answer take less than 0.5 s?” → the next question is already waiting.
**Bridge:** “The estimate fits. How do we get it onto the ESP32?”

#### `export`

**Say:** “Deployment packages the trained pipeline to run on the board. The Arduino library contains processing and the model. Our sketch still reads the sensor.” [13]
**Do:** trace sensor → window → features → scores → policy → servo. Students locate Deployment → Arduino library → **Quantized (int8)** → Build → ZIP — WHY: export the model they actually trained.
**Ask:** “Which input details must stay the same?”
**Bridge:** “Compare the collection and deployed input.”

#### `match`

**Say:** “Same units, axes, range, rate and window. A model trained on m/s² must receive m/s².”
**Do:** students check X/Y/Z, m/s², ±4 g, 50 Hz, 2000 ms/300 values, 500 ms target update, and the same sensor filter — WHY: avoid changing the meaning of every input. Both sketches use CONFIG=0x04 and raw/8192 × 9.80665. [1][2][14]
**Ask:** “Would changing X and Z preserve what the model learned?”
**Bridge:** “Install and compile with the prepared settings.”

#### `lab-d`

**Say:** “Start the compile now. We will discuss the policy while it builds.”
**Do — students follow:**

1. **Export/install (about 5 min, starting at 105) — WHY:** put the trained team pipeline into Arduino. Name project `gesture`; Deployment → Arduino library → **Quantized (int8)** → Build → ZIP. Arduino: Sketch → Include Library → Add .ZIP Library. Open `03_gesture_servo`. If a rehearsed project has another name, its header must match; avoid duplicate gesture libraries. [13]
2. **Verify board settings and start compile/upload (15 min allowance) — WHY:** the first build on a laptop can take 10–25 min, so it was compiled once before class. If it still runs after 15 min, continue on the ready-flashed board. Confirm core 3.3.8, OPI PSRAM, 16 MB flash, partition **16M Flash (3MB APP/9.9MB FATFS)**, correct port, ESP32Servo and `gesture_inferencing.h`. Disconnect collector and close Monitor before upload. While compilation runs, advance to `policy` below.
3. **Check predictions before motor testing (within the next 10 min) — WHY:** isolate sensing/model errors from actuator errors. Keep the servo signal wire unplugged until the labels, scores and timing look right; then power off, connect it, and clear the horn: it can move at start-up. Open Monitor at 115200. Verify 300 inputs/four labels and no mismatch warnings. Wait for window fill; perform repeated motion; inspect all class scores and printed ms. A model line is not an action command.
4. **Power off, connect/recheck the servo, then run the sequence (same 10 min) — WHY:** verify the final output under the rehearsed supply arrangement. GPIO2 signal; red 5 V; brown ground; common ground. Test wave0/updown90/circle180, idle between. Count `>>> ACTION` once, then show no repeat until idle. Observe RGB48 blue/amber/green. If already at the angle, use command output as evidence.
5. **Save model/build identity and note issues (5 min buffer) — WHY:** final evaluation must identify the exact system measured. Freeze settings before minute 140.

**Ask:** “When should a prediction be allowed to move the servo?”
**Bridge:** “A model score needs an action rule.”
**Checkpoint:** local predictions; matching metadata; measured processing time/cadence; one command and idle rearm checked. If `sensor read failed` messages repeat, fix wiring first; if it still fails, use the disclosed fallback board. Disconnect laptop Wi-Fi after deployment for a short local-inference demonstration; USB remains for power/logs.

#### `policy` — teach while compilation runs

**Say:** “A threshold is a cutoff. Our confidence cutoff is 0.80. The intended rule asks for two agreeing confident predictions, sends one command, then waits for idle.”
**Do:** students trace label/score pairs through the rule — WHY: separate recognition from decision stability. A score below 0.80 clears the count. Two consecutive predictions with the same label and scores of at least 0.80 count. A gesture sends one command. Afterward, two confident idle predictions make it ready again. Example: wave 0.62 (not sure) → wave 0.86 (sure ×1) → wave 0.91 (one 0° command) → circle 0.55 (not sure) → idle 0.90, idle 0.92 (ready) → updown 0.88, 0.92 (one 90° command). This is exactly what the `policy` slide animates.
**Ask:** “Can a wrong prediction still have a score above 0.80?”
**Bridge:** “Yes. Now measure on inputs kept out of learning.”
**Trainer note:** 0.80 and two agreements are workshop settings, not calibrated certainty. The printed `ms` measures the classifier call, including feature processing; it is not the full motion-to-command response time. No fixed latency guarantee follows from the two-second window.

### 140–168 — Lab E: final evaluation

#### `lab-e`

**Say:** “Freeze the model and policy. Keep every result, including failures.”
**Do — students follow the fixed protocol:**

1. **Write model/export, firmware and evidence mode (1 min) — WHY:** make the result traceable. Mark team / backup / trainer / recorded and note the actual policy limit.
2. **Open Model testing, select Quantized (int8) and classify the eight sealed Testing recordings once (about 6 min; int8 is off by default, enable it in the settings menu beside Classify all [8]) — WHY:** these files did not select the model. Keep the impulse settings fixed. Transcribe the final 4×4 matrix, actual rows/predicted columns. Prefer counts from per-window results; if Studio shows percentages, record each row's count and percentages explicitly. Do not turn percentages into guessed counts. Record failures/unclassified outcomes separately; do not omit them.
3. **Audit matrix totals (1 min) — WHY:** distinguish eight source recordings from their many overlapping window predictions. Write number of files, scored windows, unclassified/errors and reporting unit. Diagonal/total is accuracy over scored predictions. Overlap means the windows are not independent experiments. This Studio matrix tests the model on sealed files; it does not test servo policy.
4. **Run fresh partner attempts (about 12 min) — WHY:** test the deployed end-to-end system. Each partner makes **three attempts each** of wave, updown, circle: **18 attempts total**. Use wave → updown → circle, three rounds per partner. See the trial rule below. Rotate operator/recorder. Both partners contributed Training data.
5. **Idle tests and timing (about 4 min) — WHY:** a useful system must also stay quiet. Test desk-resting 30 s and naturally held still 30 s; count all unintended `ACTION` lines. Record actual durations. Include at least three movement-onset-to-command timings from step 4 and several printed processing times.
6. **Report one failure/limitation and missing examples (4 min) — WHY:** say what evidence supports and what remains unknown. Compare the predicted confusion with validation and sealed Test. Preserve the final result; propose future collection without tuning now. An adjacent-team volunteer is optional only if time remains; mark absent from Training and keep those trials separate.

**One live trial — read aloud:**

- Start after two confident idle predictions have made it ready (LED blue). Recorder confirms readiness.
- On “go,” start the assigned repeated motion; keep it for **six seconds**, unless a wrong action requires stopping the trial. Recorder times from movement onset to the first `ACTION` line, not to visible horn arrival. Use a stopwatch or video with consent; this workshop uses stopwatch estimates.
- **C = correct:** exactly one intended command within six seconds. **M = missed:** no command. **W = wrong:** any wrong or extra command. Record the commanded label and onset-to-first-command time; for M write “none / >6 s”. If a correct command is followed by an extra one, classify W and note both.
- Return to idle until rearmed before the next attempt. Rearm failure is logged; allow up to six seconds of idle, then mark a reset/intervention and keep it in the record. Do not silently repeat a failed attempt.
- A window that ends after movement stops can cause a late command. Count it as a late/unintended action in notes, not a success for the closed six-second trial.

**Ask:** “Which errors came from class predictions, and which came from the action rule or timing?”
**Bridge:** “What happens when none of the four labels describes the movement?”
**Checkpoint:** final matrix + denominators; C/M/W totals = 18 scheduled attempts or explicit incomplete count; two idle durations/counts; separate processing and observed response times; one limitation. Do not call an interrupted/missing trial a miss unless it actually ran.
**Common problems:** perfect matrix but bad live actions → check acquisition, latency, transition windows and policy. High familiar-partner performance does not establish unseen-person performance. Do not change threshold after opening Test.

### 168–175 — Anomaly demonstration

#### `anomaly`

**Say:** “Idle is a class we taught. An anomaly is an input unlike the reference examples. A confident class score can still appear for an unfamiliar movement.”
**Do (7 min):** show one familiar movement (2 min), then an unfamiliar twist/shake absent from the prepared reference dataset (2 min). Show its class score and prepared anomaly score. Compare two anomaly thresholds with the same recorded examples (2 min); ask for a conclusion (1 min). WHY: classification and unfamiliar-input detection answer different questions. Use a separate prepared build/board; keep Lab E's frozen result.
**Say:** “K-means groups similar feature points into K clusters. Here the score measures distance from a cluster edge; inside can be negative. A threshold chooses when to flag.” [18]
**Ask:** “What do we lose when we lower the anomaly threshold?”
**Bridge:** “We may catch more unusual inputs and also flag familiar ones. What evidence justifies trusting an action?”
**Checks/common problem:** an unfamiliar movement is not flagged → record that limitation. The gesture sketch prints an anomaly score if exported, but does **not** use it to block servo commands. Do not describe this demo as automatic safety or fault diagnosis.

### 175–180 — Exit and Day 6

#### `exit`

**Say:** “Answer the six questions with short answers, then compare.”
**Do:** 3 minutes to write, 1 minute to compare, 1 minute to choose and write the Day 6 second sensor — total 5 minutes — WHY: every student explains the evidence. Accept short answers. Team submits all three sheets and saved file/model identifiers.
**Ask:** “What is one limitation of your result?”
**Bridge:** “Choose a second sensor that can check something useful.”

#### `next`

**Say:** “Day 6 reuses your gesture or camera model and adds the distance sensor. Other combinations are your own project after the workshop.”
**Do:** students spend the last minute choosing combination, check and actuator — WHY: a second sensor needs a purpose as well as free pins. Example: IMU gesture asks to move; ultrasonic checks clearance.
**Ask:** “What will the second sensor confirm before the action?”
**Bridge:** “Keep your evidence and bring this proposal to Day 6.”

## 4. Appendix notes, troubleshooting and fallback decisions

### `troubleshoot`

**Say:** “Check the earliest broken stage.” **Do:** follow symptom → cause → fix → lesson below. **Ask:** “Is the problem sensing, data, model, build or action?” **Bridge:** “Use the pin table before moving wires.”

| Symptom | Possible cause | Fix | Lesson |
|---|---|---|---|
| No COM port/upload | Charge-only cable, driver, connector or port selection | Try tested data cable/connector; inspect Device Manager/driver and selected board/port. | Power light does not prove USB data. |
| Port busy | Collector, Monitor or Plotter owns it | Disconnect collector; close serial tools; reopen only the needed tool. | One owner at a time. |
| No I2C device | Wrong supply, swapped SDA/SCL, loose ground | Power off; check 3V3/GND/41/42 and breakout pull-ups; use spare. | Solve communication before training. |
| Address 0x69 | AD0 high | Power off; set AD0 low for these sketches, or trainer uses a consistently rehearsed address change. | Address and identity are different. |
| Address found, frozen/zero/extreme data | Sleep/configuration, incompatible sensor, failed/short reads or conversion | Inspect startup identity; compare still/tilt; use known-good sensor/stream sketch. | ACK is not measurement validation. |
| Collector unavailable | Unsupported browser/context or denied permission | Use rehearsed desktop Chrome/Edge HTTPS/local route; select/allow correct port. | Browser capabilities are part of setup. |
| Capture rejected | Gaps, malformed lines, reset, unplug | Stabilize cable/power; run only stream sketch; record again. Do not interpolate missing rows. | Preserve evidence of acquisition failure. |
| 40 ms tick jump | Missed scheduler slot/read | Recollect after fixing load/connection; inspect board-time intervals. | Browser arrival timing is not sampling timing. |
| OK capture, wrong movement | Wrong selected label or mixed gestures | Preview/inspect; recollect with matching label; retain notes. | Quality checks do not validate labels. |
| Progress complete for wrong team | Stored old recordings counted | Audit team/session filenames and manifest; preserve downloads before any authorized clearing. | Counts need provenance. |
| Missing download/duplicate name | Browser download control, reused local numbering | Download again; allow multiple downloads; use unique session folders and audit names. | Browser storage is not the only backup. |
| Wrong Studio label/rate/category | Missing prefix, wrong header or uploader category | Inspect CSV; choose filename labels and correct Training/Testing; audit before training. | Metadata fields have different jobs. |
| Validation looks excellent | Easy data, repeated/overlapping windows | Report limits and keep sealed Test independent; verified metadata grouping is trainer-only. | Validation can be optimistic. |
| gesture header not found | ZIP not installed or project/header mismatch | Add correct ZIP; verify project `gesture` and installed header; remove ambiguity in active libraries with trainer help. | Export must match the sketch. |
| Compile error about initializers in `conv.cpp` or `depthwise_conv.cpp` | Known issue of some Edge Impulse exports with ESP32 core 3.x | Trainer applies the fix from the Edge Impulse Arduino page [13] (make all, or none, of the initializers designated), or uses the rehearsed library ZIP. | That page says its examples are tested on core 2.0.4; our exports compiled on 3.3.8, but a new export must be rehearsed. |
| Compile very slow | First EI build, long Windows path/resources | Keep short local path; wait within allowance; teach policy; use ready-flashed trainer board at cutoff. | Build time belongs in the lesson plan. |
| Predictions but no action | Low score, no agreement, not rearmed, wrong label names | Inspect scores, exact labels and idle; check policy using `ACTION` output. | Recognition and action are separate. |
| Servo still despite ACTION | Already at angle, wrong wire, no power/ground | Check command/angle, then supply and wiring with power off. | Mechanical travel is not the command log. |
| Reset when servo moves | Supply dip or loose common ground | Use rehearsed rated supply/common ground; unload motor; trainer checks power arrangement. | Actuation affects the sensing system. |
| Repeated timing-gap restarts | Inference blocks acquisition too long | Measure printed processing and observed cadence; use known-good build/recorded timing. | A nominal schedule is not a measured guarantee. |
| High confidence on strange motion | Classifier selects among known labels | Show prepared anomaly comparison; keep failures in log. | Confidence is not familiarity. |
| Green stays lit | LED retains action state | Count `ACTION` lines, not green frames. | Status display has memory. |

### Fallback decisions — protect evaluation and exit time

| Trigger / decision time | Action | Evidence to write |
|---|---|---|
| No working IMU after Lab A help; by minute 38 | Swap spare sensor/board. If unavailable, use identified board-recorded backup data for training and trainer board for live checks. Collector Demo can teach UI only. | Team hardware incomplete; backup dataset/model id; trainer board or recorded mode. |
| Collection incomplete by 75 | Save accepted team files/manifest; use a complete labeled backup dataset with its separate Test files. Do not quietly mix missing classes from other sources. | Actual team counts and complete backup provenance; no invented completion. |
| No internet/login/training by 85–105 | Continue local collection, inspect saved traces/features/results; install known-good ZIP and deploy offline. Use separately saved sealed-test results as recorded evidence. | Local data vs backup model vs recorded results clearly distinguished. A backup dataset alone cannot provide cloud training offline. |
| Build fails or runs beyond the 15-minute compile allowance | One quick header/board/path fix if concrete; then ready-flashed spare/trainer station by minute 140. A ZIP still needs compilation; it is not a compiled firmware image. | Team deployment incomplete; exact trainer model/build used for live checks. |
| Runtime input warnings, persistent gaps or policy not verified | Stop claiming the intended timing/rule. Use rehearsed trainer build/recorded comparison and retain the failure record. | Observed limits, actual cadence and actual action implementation. |
| Studio Model testing unavailable at Lab E | Use saved results for the prepared model's separately held-out Test set. Run local live trials where hardware works. | Matrix marked recorded, associated dataset/model; team sealed files remain unevaluated. |

### `pins` — per-day and Day 6 wiring

**Say:** “Pins belong to today's combination.” **Do:** compare the selected row before powering up. **Ask:** “Which old wire must move?” **Bridge:** “Choose a tested combination, then consider extensions.”

| Day | Inputs | Outputs | Required change |
|---|---|---|---|
| 1 | Button1; ultrasonic TRIG47/ECHO21 through divider | External LED2; buzzer14 | Keep Day 1 unchanged. |
| 2 | Laptop activities | Laptop display | No board wiring needed. |
| 3 | MPU6050 SDA41/SCL42 | Servo2; RGB48 | Remove external LED2. |
| 4 | INMP441 SCK1/WS47/SD21 | RGB48; LED2 only if selected voice sketch uses it | Disconnect button1, ultrasonic47/21, and servo2 if LED2 is used. |
| 5 | Camera dedicated connector | RGB48 | Preserve camera/PSRAM; attach required parts only. |
| 6 | Selected compatible inputs below | Selected compatible output | Power off; follow the chosen row. |

Reserve camera GPIO4–13 and 15–18; PSRAM35–37; SD38–40; USB19/20; UART43/44; strapping0/3/45/46. GPIO14 is outside the camera allocation. GPIO41/42 can serve I2C when external pin-based JTAG is not using them. This allocation is for the specified N16R8 hardware. [4][5][6]

| Day 6 build | Connections | Output | For whom |
|---|---|---|---|
| F3: gesture + ultrasonic | IMU41/42; TRIG47/ECHO21-divider | RGB48 | Default, ready sketch |
| F1: camera + ultrasonic | Camera connector; TRIG47/ECHO21-divider | RGB48 | Ready sketch, for teams whose Day 5 model passed |
| F2: voice + ultrasonic | Mic1/47/21; **TRIG2/ECHO14-divider** | RGB48 | Trainer extension; remove LED2, servo2 and buzzer14 |

Other combinations (IMU + microphone, camera + IMU, camera + microphone, servo or buzzer outputs) are projects for after the workshop: the pins may fit, but combined memory, timing and power need their own tested sketch. Keep the Day 1 ultrasonic ECHO divider and common ground.

### `fan`

**Say:** “Fan monitoring is an optional later project.” **Do:** describe a prepared normal-reference dataset from a fixed mounting/speed — WHY: a vibration task needs its own data and sampling plan. **Ask:** “Would 50 Hz capture the fan's useful vibration?” **Bridge:** “Check evidence before transferring our settings.” No fan construction in this session. Do not block or unbalance blades; use a mechanically safe prepared comparison. An anomaly is not a fault diagnosis.

### `refs-1`

**Say:** “These are the official hardware and data sources.” **Do:** point to [1]–[10] in sources.md. **Ask:** “Which source supports the CSV contract?” **Bridge:** “The remaining sources explain features, deployment and anomaly.”

### `refs-2`

**Say:** “Documentation supports methods. Our logs support our measured claims.” **Do:** point to [11]–[18] and the local-evidence table. **Ask:** “Which statement needs a bench test?” **Bridge:** “Use this distinction when reporting Day 6.”

## 5. Plain-word glossary

| Term | Meaning for today |
|---|---|
| IMU | Inertial measurement unit: a small unit containing motion sensors. |
| Accelerometer | Sensor that measures acceleration along axes, including the effect of support against gravity at rest. |
| Gyroscope | Sensor that measures rotation rate; excluded from today's model input. |
| g | Acceleration unit based on standard gravity; 1 g = 9.80665 m/s². |
| m/s² | Metres per second squared; unit of acceleration. |
| I2C | Communication between chips using data and clock wires. |
| SDA / SCL | Serial data wire / serial clock wire. |
| Address | Device-selection number on the shared bus; MPU6050 normally 0x68 here. |
| Sample rate / Hz | Readings per second / “per second”; 50 Hz means 50 readings each second. |
| Window / increase | Short section of readings / shift to the next window start. |
| Axis | One measurement direction, X, Y or Z. |
| Label / class | Correct name attached to an example / one category the model predicts. |
| Dataset | Collection of examples and their labels. |
| Feature | Summary number derived from the readings. |
| Spectral | Describing a signal by its frequency content, including repetition. |
| FFT | Fast Fourier transform: a fast way to turn a time trace into frequency information. |
| RMS | Root mean square: a signal-size summary that includes positive and negative parts without cancellation. |
| Model / classifier | Learned numbers and computation that map an input to class scores. |
| Training / inference | Adjust the model using examples / use the trained model on an input. |
| Impulse | Edge Impulse's connected input, processing and model pipeline. |
| Confidence | A model's score for one class on one input; not measured test accuracy. |
| Threshold | A cutoff used to decide whether a score permits an action or anomaly flag. |
| Validation / sealed Test | Development check from Training / fresh recordings reserved for final assessment. |
| Confusion matrix / accuracy | Actual-vs-predicted counts / correct predictions divided by scored predictions. |
| Latency | Delay; state whether it is classifier processing or movement-onset-to-command response. |
| Deployment / compile | Package/run on the board / turn code into a program for the board. |
| Anomaly | Input unlike the reference examples in the chosen feature space. |
| K-means | Method that groups similar feature points into K clusters. |
| Rearm | Allow a new command after recognized idle. |
| Manifest / metadata | Companion list of recordings / descriptive information such as person or orientation. |

## 6. Exit-ticket answer key and hand-in

1. **50 Hz, two seconds:** 100 three-axis readings, 300 acceleration values. A reading is not one scalar value.
2. **Matching units/axes:** the learned patterns assign meaning to each number and direction. Different scale/order changes the input the model receives.
3. **Predicted confusion vs observed:** accept the student's original pair/reason and an honest comparison to validation and sealed Test cells. “None observed” is valid when supported. Predictions need not be right.
4. **High score on unfamiliar input:** the classifier chooses among known classes; its score is not proof the input belongs to any of them.
5. **Idle vs anomaly:** idle is a trained do-nothing category. Anomaly measures difference from reference patterns; unfamiliar input can still look like a known class. A low class score and an anomaly are different quantities.
6. **Day 6 second sensor:** the ultrasonic distance sensor. It checks that a hand (or object) is near before the gesture or camera result may act. Output: the onboard RGB LED.

Collect: Day 2 prediction; Lab A checks; collection counts/manifest; validation reading; exact model/build and evidence mode; sealed-Test matrix with unit/counts; 18 live attempts or explicit incomplete count; idle durations/false actions; processing and response times; six individual answers; one limitation and Day 6 combination. Finish at minute 180.
