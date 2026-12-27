# Day 5 trainer guide — Vision AI: teach your board to recognise objects

Audience: up to 15 students with no prior background, after Days 1–4; for 15 students, use six pairs and one team of three. Language: English. Length: 180 minutes including one 10-minute break.
Outcome: **inspect → collect → train → deploy → measure → test a decision**. Each team trains its own three-class image model (`servo`, `sonar`, `background`) in Edge Impulse, runs it on the ESP32-S3, and tests it honestly on new placements and on another team's objects.
Reference numbers [1]–[16] match the deck's reference slides.

## 1. Before the session

### Preflight — prepare seven stations plus one spare

| Check | Item — WHY |
|---|---|
| □ | Each station: Freenove ESP32-S3 N16R8 with OV3660 camera, USB data cable, the team's SG90 servo and HC-SR04 (as photo objects), two different backgrounds (e.g. white paper + wood/cloth), a desk lamp — WHY: the variety plan needs two backgrounds and one lighting change. |
| □ | Arduino IDE with **Espressif core 3.3.8** (frozen); copy `01_camera_capture`, `02_camera_classify` and `collector.html` — WHY: the camera code and the EI library were checked on this core. |
| □ | Board **ESP32S3 Dev Module**, **OPI PSRAM**, **16MB**, partition **16M Flash (3MB APP/9.9MB FATFS)** — WHY: the camera frame buffer and the 230 KB decoded picture live in PSRAM. |
| □ | Label the working USB socket and its **USB CDC On Boot** setting; the collector's speed menu must match `Serial.begin(921600)` — WHY: a mismatched socket or speed gives "no READY". |
| □ | Open `collector.html` in **Chrome or Edge** on every laptop (file opened locally is fine) press **Enter DEMO** once, then **connect a real board**, get READY and save one JPEG — WHY: DEMO checks only the page; a real capture checks Web Serial, driver and cable. |
| □ | Each team has an Edge Impulse account (free) or a shared trainer project per team, created before class — WHY: sign-up e-mails can take minutes. |
| □ | Precompile `02_camera_classify` with the **trainer reference library** on every laptop — keep the reference ZIP available; before installing a team export with the same library name, replace the installed reference copy and verify Arduino selects the team's library (otherwise installation can fail or the wrong model compiles) — WHY: the first EI library compile can take 10–25 minutes; a warm cache cuts Lab 3. |
| □ | Prepare the **fallback dataset** (150 images, same classes) and the **trainer reference library** (`servo_sonar_inferencing`) — WHY: a team whose collection or training fails still deploys and tests. |
| □ | Prepare the FOMO demo model and the EmotionCam approved recording — WHY: both are demonstrations, not student builds. |
| □ | Print worksheets at 100 %, A4 landscape, browser headers/footers off. |

### Rehearsal gate — record evidence before calling it ready

Run the whole path once on one station, end to end, and keep the evidence:

1. `01_camera_capture`: boot line `# camera PID=0x… QVGA=320x240`, then the collector shows **READY**. Save 10 pictures; reopen each file. WHY: proves acquisition and export.
2. Unplug the cable during a burst: the collector reports a failure and **does not count** a partial picture. WHY: proves the transfer checks (length, footer, CRC).
3. Largest expected scene (busy background): note the biggest JPEG size; it must stay below 64 KiB. WHY: larger frames are rejected by design.
4. Orientation and colour: photograph a **red card** and a **blue card**. Upside-down or mirrored → change `set_vflip`/`set_hmirror` in `camera_setup.h` (all copies). Red and blue swapped on the board → check the BGR→RGB line in `cropAndResize()`. WHY: the training images and the board must see the same picture.
5. Train the reference project with the deck's settings; export **Quantized (int8)**; make `known_sample.h` from one validation picture with `known_sample_maker.html`, and confirm the board's `k` result matches Studio's INT8 result within a small tolerance. WHY: separates model/runtime problems from camera problems. Then hold the same object in the square and compare the live picture with Studio (crop, direction, red/blue): the known sample does not test the camera path.
6. Run `02_camera_classify` for 10 minutes: no resets, no STOP line, `median10` line printed. Record prepare / DSP / classify / total ms and the RAM lines. WHY: the timing slide uses your real numbers, not the deck's example.

### Experiment rules

- **Objects only.** No faces or people, no screens, no papers with names, in any picture, including the background. WHY: privacy, and pictures are uploaded to Edge Impulse's cloud [4][14].
- **Same plan for every class**: both backgrounds and the light change appear in servo, sonar **and** background. WHY: otherwise the model can learn "white paper = servo" (shortcut learning, Day 2: "blue = Zib").
- **Test is a separate session**: new position or light, captured after training data, uploaded as **Test**, opened **once** after freezing. WHY: burst pictures look alike; a random split would be too easy [3].
- **Keep the collector's original QVGA JPEG.** The square on the preview is a guide; Edge Impulse does the crop (Fit shortest axis) [11].

## 2. Session map — exactly 180 minutes

| Time / min | Slide ids | Students do — WHY | Trainer does |
|---|---|---|---|
| 00–08 / 8 | `cover`, `demo` | Predict, watch servo/sonar/background and one failure — define success and uncertainty. | Power-bank demo; show a failure on purpose. |
| 08–20 / 12 | `pixels`, `crop`, `transfer`, `task` | Read pixels, crop, transfer learning, classify vs detect — understand the input and output. | Let students move the magnifier and toggle Fit/Squash. |
| 20–35 / 15 | `camera`, `lab-1` | Upload, connect the collector, save and reopen one JPEG — verify acquisition before ML. | Check every station shows READY and a correct picture. |
| 35–43 / 8 | `classes`, `responsible`, `variety`, `splits` | Define labels, privacy rule, variety plan, Test session — prevent misleading data. | Show the two backgrounds and the lamp. |
| 43–63 / 20 | `lab-2a` | Capture 120 Training + 30 Test, review, export two ZIPs — create correct evidence. | Walk around: wrong labels, people in frame, hands. |
| 63–78 / 15 | `impulse`, `lab-2b` | Upload, set the impulse, generate features, start training — reuse the EI workflow. | Check Training vs Test counts per team. |
| 78–88 / 10 | `break` | Rest; training runs. | Recover stuck teams with the fallback dataset. |
| 88–103 / 15 | `results`, `export`, `known-sample`, `match` | Read the matrix, freeze, run Test once, export INT8, start the compile — separate development from assessment. | Start compiles early; they are slow. |
| 103–133 / 30 | `lab-3`, `policy` | Known sample → live scores → enable LED — isolate runtime and camera problems. | Teams with a failed model use the reference library. |
| 133–158 / 25 | `lab-4` | Measure 10 cycles; new background; borrowed objects; one failure — test practical limits. | Pair teams for object swaps. |
| 158–168 / 10 | `fomo` | Compare scene labels with centroids and counts — when a classifier is not enough. | Live FOMO demo with the prepared model. **Optional:** if any team has no working deployment at minute 158, use 158–175 to fix it. |
| 168–175 / 7 | `emotioncam` | Pipeline, ~3 s inference, one-person data — responsible claims about people. | Show the approved recording only. |
| 175–180 / 5 | `exit`, `next` | Six answers; Day 6 proposal — prepare the next build. | Collect hand-ins. |
| **Total** | **180 minutes including the 10-minute break** | | |

## 3. Block by block — per-slide notes and labs

### 00–08 — Opening

#### `cover`
**Say:** "Day 3 you trained on motion, Day 4 you used a pre-trained voice model. Today you train a picture model yourselves: collect, train, test honestly, deploy." **Do:** drag the 3D camera. **Bridge:** "Let me show you the finished system."

#### `demo`
**Do:** ask for predictions first. Servo → green, sonar → blue, empty desk → off. Then a new background or a half-hidden object: it fails or stays off. **Ask:** "Why might it fail?" **Bridge:** "What does the camera actually measure?"

### 08–20 — Pixels and the model

#### `pixels`
A picture is a grid of numbers: each pixel has Red, Green, Blue values 0–255. QVGA = 320 × 240 = 76,800 pixels, so 230,400 numbers per picture [8]. **Do:** students move the mouse to read RGB values (the picture is a 3D render, not a camera frame). **Ask:** "Day 4 had 16,000 numbers per second. How many in ONE picture?" **Bridge:** "Do all 76,800 pixels reach the model?"

#### `crop`
"Fit shortest axis" keeps the centre 240 × 240 and resizes it to 96 × 96; "Squash" squeezes the whole frame [11]. **Do:** toggle both buttons — the servo gets thinner with Squash. **Say:** "Keep the object inside the square." **Bridge:** "How do 96 × 96 pixels become 'servo 0.93'?"

#### `transfer`
Transfer learning reuses MobileNetV1 pretrained on ImageNet (over a million photos); only a small new last layer learns our three classes [1]. "Edges → shapes → parts" is the usual simplified picture of CNN layers [13]. **Say:** "We have 40 photos per class, not a million." Accuracy on our board is not promised by the docs: we measure it. **Bridge:** "What kind of answer does this model give?"

#### `task`
Classification = one label per picture. Detection = boxes. FOMO = centre dots, count, no size [6]. **Ask:** "Two servos in view?" (Still just "servo".) **Bridge:** "Can our board give us useful pictures?"

### 20–35 — Lab 1: observe the camera

#### `camera`
OV3660 → JPEG 320 × 240 → PSRAM buffer → USB to the collector. No wiring, no Wi-Fi. PSRAM must be **OPI** [7][8]. The Day 4 mic pins (1/47/21) do not clash with the camera; nothing must be unplugged.

#### `lab-1`
1. Upload `01_camera_capture` with OPI PSRAM, 16MB. **WHY:** the camera needs PSRAM for its picture buffer.
2. Close the Serial Monitor; open `collector.html` in Chrome/Edge. **WHY:** only one program can own the port.
3. Connect → status **READY · 320 × 240 JPEG**. **WHY:** proves camera, size and connection before ML.
4. Servo inside the square → Capture one → download → open the file. **WHY:** a preview is not proof that saving works.

After opening the saved JPEG, discard the Lab 1 capture in the collector (**WHY:** collection should start at zero).

**Checkpoint:** the saved JPEG opens; colours and orientation look right; no resets, no half pictures.

How the collector protects data: it sends `HELLO`, expects `READY`; each `CAP n` must come back as `JPG n size 320 240 time CRC`, exactly `size` bytes, then `END n`. A wrong length, footer or CRC → the picture is rejected and never counted; the port closes and the team reconnects [10].

### 35–43 — Data decisions

#### `classes`
`servo` (SG90), `sonar` (HC-SR04, unplugged), `background` (empty desk + pen, phone face-down, cable, cup). One target object per picture. "background" is learned from examples; it will not reject every unknown object.

#### `responsible`
Objects only; no screens or names; uploads are stored by Edge Impulse [4]; collect only what the task needs [14]. The model **runs** offline; **training** happens in the cloud.

#### `variety`
Four bursts of ten per class: A background 1 + turn; B background 1 + distance/position; C background 2 + turn/distance; D new light. Same plan for every class. Hands out of the picture, or in all classes equally.

#### `splits`
Training pool 40 per class, split by Studio into a learning subset and a validation subset (record Studio's actual counts). Studio selects validation pictures from the Training pool; pictures from one burst may appear in both sets, making validation optimistic. Our separate Test session provides the stronger check. Explicit validation grouping needs extra configuration; filenames alone do not establish it [3]. Test: 10 per class, new session, uploaded **as Test** — a filename with "test" does not set the category [4].

### 43–63 — Lab 2A: collect

1. Fill team, session, condition, label, **Training**. **WHY:** the file name and manifest carry the label.
2. Burst 10 × A, B, C, D for each class. **WHY:** the same variety plan for every class.
3. New place or light → **Test**, 10 per class. **WHY:** the test must be a new session.
4. Discard bad pictures and capture replacements until every label has exactly 40 Training and 10 Test images; download the Training ZIP and the Test ZIP. **WHY:** one wrong label teaches the wrong thing.

**Checkpoint:** 120 Training + 30 Test; labels correct; files open; no people or screens. Roles: camera operator ↔ reviewer, swap each class. Behind schedule → fallback dataset for training, keep your own Test pictures.

### 63–78 — Lab 2B: impulse and training

#### `impulse` — settings (same for every team)

| Setting | Value | WHY |
|---|---|---|
| Image data | 96 × 96, **Fit shortest axis** | Same crop as the collector square and the board [11]. |
| Image block colour depth | **RGB** | Colour helps separate the objects; the board check expects RGB. |
| Learning block | Transfer learning, **MobileNetV1 96×96 0.1** | Small enough for the chip [1]. |
| Training settings | Trainer supplies the reference project's recorded training cycles, learning rate, validation percentage and augmentation settings (fill in before printing: ____ / ____ / ____ / ____). Every team copies these values before training. | Changing defaults make comparisons unreliable. |
| Deployment | Arduino library, **Quantized (int8)** | The version we test is the version we deploy [5]. |

#### `lab-2b`
1. Extract both ZIPs. In Studio's uploader select only the JPG files (not manifest.csv). Upload Training images as **Training** and Test images as **Test**; label = infer from filename. Check 40 Training and 10 Test images per label. **WHY:** the upload category and labels decide how Studio uses each picture.
2. Impulse: 96 × 96, Fit shortest, RGB. **WHY:** same view as on the board.
3. Generate features; look at a few processed images. **WHY:** catch a wrong crop before training.
4. Start training (it runs during the break). **WHY:** training takes minutes.

**INT8 in one line:** 8-bit numbers instead of 32-bit: the stored weights get about 4× smaller, a little less exact [5]. Picture buffers and the rest of the program do not shrink.

### 88–103 — Evidence and export

#### `results`
Read the validation confusion matrix first (actual ↓, predicted →). Then **freeze** the model, select **Quantized (int8)** in Model testing (off by default: settings menu beside Classify all) and run it **once**. **WHY:** it is the version we deploy. Report correct/30 **and** per class. Example: 27/30, but background 8/10: two backgrounds were labelled servo. They could produce a false green light if servo scores reach 0.80 on two consecutive live frames. After Test results change the model, those pictures are no longer a fair test.

#### `export`
Deployment → Arduino library → Quantized (int8) → Sketch → Include Library → Add .ZIP. Header `servo_sonar_inferencing.h` if the project is named servo_sonar; otherwise change the `#include` (comment at the top of the sketch). Start the compile now.

#### `known-sample`
Before compiling: open `known_sample_maker.html` → paste the raw features of one validation picture from Studio → check the preview → type the three INT8 scores → **Download** → put `known_sample.h` in the sketch folder. Upload, send **k**, compare. A placeholder cannot pass this checkpoint. **WHY:** this checks the exported runtime on identical input [5]. Matching scores support correct deployment for this sample; live failures may still involve the model, scene, camera or preprocessing. The packed signal is one `0xRRGGBB` value per pixel, 9,216 values [12]. With the placeholder pattern the line says `PLACEHOLDER PATTERN, no accuracy claim` — it cannot pass the checkpoint.

#### `match`
Crop x 40…279, y 0…239 → 240 × 240 → 96 × 96; not mirrored; R G B order (red/blue card test); 96 × 96. The sketch checks at start: camera model, 96 × 96, one RGB Image block, three labels by name, INT8, not object detection. A mismatch prints `STOP: …` with the expected configuration and keeps the LED off. Startup checks cannot verify crop, orientation or colours: students check those with the saved picture and red/blue cards.

### 103–133 — Lab 3: deploy in two stages

1. Add your ZIP library, open `02_camera_classify`. **WHY:** the sketch needs your model.
2. Upload; Serial Monitor at **921600**; send **k**, compare with Studio. **WHY:** checks the model without the camera.
3. Watch live scores; the LED starts **disabled**. **WHY:** check predictions before trusting the light.
4. All three labels sensible → send **a** to enable the LED (**o** = off). **WHY:** actions only after evidence.

**Checkpoint:** known sample ≈ Studio; servo → green, sonar → blue; unsure or empty → off; startup completes with no STOP line and live scores appear.

#### `policy`
servo ≥ 0.80 twice in a row → green; sonar ≥ 0.80 twice → blue; first qualifying frame → still off; a different target restarts the count; background, < 0.80, a tie, invalid scores or any error → off and the count resets. Unlike Day 3's servo, the LED is a continuous indicator, so no re-arming is needed.

### 133–158 — Lab 4: measure and challenge

1. Warm up once, then log **10 cycles**; the sketch prints `median10,prepare,dsp,classify,total`. **WHY:** the first run includes setup. Median of 10 = average of the 5th and 6th sorted values; the median total need not equal the sum of medians.
2. Three new placements per class on a **new background**. **WHY:** did it learn the desk?
3. Three tries with **another team's** servo and sonar. **WHY:** a different object of the same kind.
4. Empty scenes and unrelated objects. **WHY:** no light by mistake.
5. Write down **one failure you saw** and what data might fix it. None? Write "none in ___ tries" and one condition you did not test. **WHY:** repairs must follow evidence.

Allocation: 7 min measuring, 12 min trials, 6 min reporting. Record **label correct** and **LED correct** separately. RAM lines: internal free and PSRAM free are separate numbers; they are snapshots, not peak use.

### 158–175 — Beyond classification

#### `fomo`
Grid of cells, each asks "is an object centre here?" Count = number of dots; no size; touching objects can merge [6]. Live demo with the prepared model; students' projects stay unchanged.

#### `emotioncam`
2 min recording and hardware; 2 min pipeline (SD → PSRAM model load, MobileNetV2 α0.50, 128 × 128 RGB, ~3 s per picture, asynchronous inference); 3 min limits: a face label is not a feeling, one-person data, consent [15].

### 175–180 — Exit and bridge

#### `exit` — expected essentials
1. No: one label per picture; counting needs a detector, for example FOMO (centre points) or boxes. 2. Centre 240 × 240, then 96 × 96. 3. Burst pictures look alike; the test must be new. 4. prepare (and total). 5. servo ≥ 0.80 twice; off when unsure, background or error. 6. Objects only; one-person data, label ≠ feeling.

**Team hand-in:** Test result /30 per class, measurement row, one failure + repair idea, Day 6 proposal.

#### `next`
Day 6: two senses, one decision. Example: camera says "servo" AND sonar says < 20 cm. Camera + sonar fit together (TRIG 47, ECHO 21 through the divider, mic disconnected).

## 4. Troubleshooting

| Symptom | Possible cause | Fix |
|---|---|---|
| `# ERROR: camera init 0x…` | PSRAM not OPI; camera ribbon loose | Tools → PSRAM: OPI; power off, reseat the ribbon. |
| Collector: no READY within 10 s | Serial Monitor open; wrong socket or speed | Close the Serial Monitor; labelled socket; speed 921600 to match the sketch. |
| Picture rejected (CRC / timeout / size) | Loose cable; very detailed scene > 64 KiB | Reconnect; simpler background. Rejected pictures are never counted. |
| Picture upside-down or mirrored | Sensor flip settings | Trainer edits `camera_setup.h` in **all** copies. |
| Sonar looks orange on the board | Red/blue swapped | Red/blue card test; fix the colour order once. |
| Training: background ↔ servo confused | Different backgrounds per class | Same backgrounds for every class (variety plan). |
| `STOP: … 96x96, RGB Image block, INT8 …` | Impulse settings differ, or float32 export | 96 × 96, Fit shortest, RGB; export Quantized (int8) again. |
| Compile: header not found | Library name differs | Change the `#include` to your `*_inferencing.h`. |
| Scores fine, LED never on | Actions not enabled; below 0.80; label names differ | Send **a**; check Serial; labels must be servo / sonar / background. |
| Very slow first compile | EI library builds from scratch | Expected (10–25 min); precompile before class. |

## 5. Fallback decisions (decide before class, not during)

- **Web Serial fails on a laptop** → CameraWebServer (appendix `cameraweb`): ESP32S3_EYE model, classroom Wi-Fi, QVGA, "Get Still", label in the file name.
- **Collection runs late** → train on the fallback dataset, keep the team's own Test pictures.
- **A team's model fails its checks** → deploy the trainer reference library; the team still runs Lab 4.
- **Compile too slow** → use a pre-warmed laptop or a pre-flashed board with the reference model.
