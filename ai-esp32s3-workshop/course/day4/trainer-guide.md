# Day 4 trainer guide — Sound AI: an offline voice controller

For Dyia. IEEE RAS UJ · ALQ-AI · 15 beginners · English · 180 minutes.

Story: **Day 3: we trained a model. Day 4: Espressif trained the models; we connect, design and measure.** Outcome: hear → deploy → customise → challenge → evaluate. Slide ids below match the supplied deck. References [1]–[21] match [sources.md](sources.md). Print [worksheets.md](worksheets.md): three landscape A4 pages per team.

## 1. Before the session

### Preflight — prepare eight stations

Use seven pairs and one supported solo station. Name a helper as the solo student's second tuning speaker. Reserve a third speaker from another team for Lab E. That speaker must not help tune this station.

| Check | Item — WHY |
|---|---|
| □ | Each station: Freenove ESP32-S3 N16R8, soldered INMP441, six jumpers, breadboard, USB data cable, laptop/charger, pen and worksheet — all parts are needed for the complete path. |
| □ | Install Arduino IDE, working USB driver and **Espressif core 3.3.8**; copy `01_mic_test`, `02_mic_diagnose`, `03_voice_commands` locally — avoid downloads and version changes during class. |
| □ | Board **ESP32S3 Dev Module**; **OPI PSRAM**; **16MB flash**; **ESP SR 16M (3MB APP/6MB SPIFFS/3.9MB MODEL)** — the models need their own flash area. [7–9] |
| □ | Label the working USB socket, port and USB CDC On Boot setting; use Serial Monitor at **115200** — the two sockets can expose different ports. Follow the rehearsed station configuration. |
| □ | Enable **Core Debug Level: Info** for registration inspection; save the complete boot log — the sketch prints its requested list before ESP-SR registers it. Inspect phoneme/invalid-command/update errors as well as `Ready`. [5] |
| □ | Precompile on every laptop; measure the slowest first upload and edited rebuild — Lab B allows about 13 minutes building/uploading, Lab C about 12. |
| □ | Prepare tested spare microphones, wire sets and flashed boards, plus exact recovery files, settings screenshots and logs — a broken station must still participate. |
| □ | Open the deck and rehearse sound playback, illustrations, simulation, presenter notes and help/back links — teaching assets must work locally. The laptop spectrogram is a teaching illustration, not this board's measurement. |
| □ | Print worksheets at 100%, landscape A4, browser headers/footers off — preserve writing space and the 36-trial matrix. |

### Overnight rehearsal gate — record evidence before calling it ready

1. Test every soldered mic with quiet → normal speech → quiet; inspect converted audio for persistent clipping — **WHY:** changing random bits can look like sound.
2. Compile and upload the exact student sketch on the slowest laptop — **WHY:** class budgets depend on real deployment time.
3. On a designated spare board, rehearse clean-flash recovery, automatic model upload and cold boot — **WHY:** an old model partition can hide an incomplete upload. Normal serial Upload copies `srmodels.bin` when ESP_SR is used and writes it at **0xC10000** with this partition. Compilation alone does not establish this. [7–9]
4. Verify every registered phrase produces its intended action, including red — **WHY:** the printed requested list is not an acceptance report. Save registration errors and action logs. [5]
5. Test at least five speakers, aiming for ten attempts per command per person; count wake misses, command misses and wrong actions — **WHY:** one trainer's voice is weak evidence for a classroom.
6. Run 30 minutes of representative background sound; count unwanted wakes and action events separately — **WHY:** isolated commands do not measure continuous rejection. [19]
7. Test wake → command, wake → silence, command without wake, two commands after one wake, and repeated commands requesting the current colour — **WHY:** policy must match the claims and logs.
8. Repeat the demo on a power bank — **WHY:** demonstrate offline inference without a hidden laptop link.

Proposed workshop release target: **≥90% first-attempt correct actions overall, no speaker below 80%, zero unwanted actions during the observed 30-minute background interval.** These are local acceptance targets, not vendor guarantees. Record date, people, conditions, firmware and actual counts. The supplied brief reports all three sketches compiled on 3.3.8; `03` uses 1,435,710 app bytes. This delivery does not establish physical recognition, clean-board recovery or that the gate passed.

### Wiring and power

Power off before changing wires. Remove Day 1 button/ultrasonic wiring from GPIO1/47/21 and the Day 3 servo signal from GPIO2. Remove any external Day 1 LED on GPIO2 too. Use printed pin labels, not the illustrated hole positions.

| Part | Connection | WHY |
|---|---|---|
| INMP441 VDD | 3V3 | This microphone is not a 5 V part. [11] |
| GND | GND | Shared electrical reference. |
| L/R | GND | Selects the left channel used by the code. [11] |
| SCK | GPIO1 | Board supplies the bit clock. |
| WS | GPIO47 | Board selects the channel slot. |
| SD | GPIO21 | Microphone sends audio data to the board. |
| Small onboard LED | GPIO2 | Indicates command-listening state; confirm visibility/polarity on the actual board. |
| Onboard RGB | GPIO48 | Stores the commanded red/green/blue/off output. |

The INMP441 supplies signed 24-bit audio in 32-bit channel slots. The voice sketch captures the left slot at 16 kHz and uses Arduino's 32-to-16 receive transform before ESP-SR. ESP-SR expects signed 16-bit mono audio. [1][10][11] The mic diagnostic numbers use different shifts: do not compare their numerical thresholds directly.

### Experiment rules

- A requested sentence is converted to phonemes; it does not retrain the speech model. Use four actions: red, green, blue, off. An alias is another phrase with the same action ID. [5][6]
- Keep commands short and distinct: **2–6 English words** is a workshop rule, not a model limit. No digits or special characters. The 256-byte wrapper buffer is not a promise that any 255-character sentence will register. [1][6][12][21]
- One wake opens command mode. One recognised command performs one action and returns to wake mode. Timeout also returns to wake mode. Neither wake nor timeout resets RGB. Check the small LED and the event log.
- Lab D is development. Freeze firmware, vocabulary, interaction mode, distance and room condition by **minute 145**. Lab E uses fresh first attempts without coaching, retries or edits.
- The third speaker was **not used in our tuning**. Their presence in Espressif's original training data is unknown.
- Start at **30 cm**, normal voice, one station speaking at a time within each nearby group. Keep conditions fixed. If a neighbouring target phrase contaminates a trial, record it; do not silently replace failures.
- Count **ACTION events**, even if RGB already has that colour. `WAKE` is a separate event. A false wake is not automatically a false action.
- For valid trials use exactly one outcome: C = correct action, MW = no wake, MC = wake but no action before timeout, W = wrong action. If an extra/late event occurs, preserve it in notes and report it separately.
- For a missed wake, use a fixed **5-second observation window** after the wake phrase ends; say no command without the listening indication. For a successful wake, say the command once promptly and observe until ACTION or TIMEOUT. This makes a missed wake reproducible; it does not impose a new firmware timeout.
- If the frozen system changes or a reset/recovery interrupts testing, record it, assign a new version and start a separately labelled evaluation. An incomplete test stays incomplete; report actual denominators.

## 2. Session map — exactly 180 minutes

| Time / min | Slide ids in deck order | Students do — WHY | Trainer does |
|---|---|---|---|
| 00–08 / 8 | `cover`, `demo` | Predict and watch another speaker — define success. | Power-bank demo; include a real failure if one occurs. |
| 08–20 / 12 | `pretrained`, `samples`, `i2s`, `wiring` | Identify model ownership, samples and wires — understand the input. | Explain training versus integration; show labelled pins. |
| 20–38 / 18 | `lab-a`, `signal-check` | Wire and compare quiet/speech/clap — verify useful audio. | Check all stations; swap failed hardware quickly. |
| 38–48 / 10 | `features`, `ei-comparison`, `pipeline` | Read a spectrogram and compare routes — explain what the pretrained system supplies. | Keep EI to a comparison, not another training lab. |
| 48–75 / 27 | `settings`, `lab-b` | Upload and check events — deploy the complete path. | Begin builds early; inspect registration. |
| 75–85 / 10 | `break` | Save work and rest — retain a working baseline. | Recover lagging stations with prepared boards. |
| 85–97 / 12 | `wake-command`, `policy`, `command-map` | Trace the gate and IDs — design when an action is allowed. | Contrast listening LED and persistent RGB. |
| 97–120 / 23 | `lab-c` | Change one phrase, rebuild and check — customise the interface. | Protect time for all four action checks. |
| 120–132 / 12 | `errors`, `test-protocol` | Classify outcomes and agree conditions — make results comparable. | Demonstrate one scored trial and one missed wake. |
| 132–145 / 13 | `lab-d`, `freeze` | Challenge, decide and freeze — separate tuning from evaluation. | Stop edits at 145; unchanged baseline is acceptable. |
| 145–173 / 28 | `lab-e` | Run 36 attempts and traps, calculate — measure the frozen system. | Guard conditions and separate events from colour changes. |
| 173–180 / 7 | `results`, `limits`, `exit`, `next` | Report, answer and propose a second sensor — state a supported conclusion. | 2 min results/limits; 5 min exit/bridge/hand-in. |
| **Total** | **180 minutes, including 10-minute break** | | |

## 3. Block by block — per-slide notes and labs

Each slide has **Say / Do / Ask / Bridge**. Keep the lab slide visible during work. WHY explains each student step.

### 00–08 — Opening

#### `cover`
**Say:** “Yesterday you trained a gesture model. Today we use Espressif's speech models. Our job is to connect, design commands and test.”
**Do:** point along the six-day map. **Ask:** “What would convince you this works?” **Bridge:** “Watch someone else control it.”

#### `demo`
**Say:** “Say ‘Hi E-S-P’, wait for the small LED, then say the command.”
**Do:** a volunteer requests blue; try unrelated talk; wake then stay silent. Use a power bank. Record a failure honestly. Label the slide replay as a simulation, not measured recognition. **Ask:** “Did wake, command or action fail?” **Bridge:** “Who trained these models?”

### 08–20 — Input and wiring

#### `pretrained`
**Say:** “Day 3's 40 recordings included Training and sealed Test. Today we do no model training. We still have engineering work.” [1][2][13]
**Do:** compare the two workflows. **Ask:** “Does typing a command teach it your voice?” **Bridge:** “What numbers represent sound?”

#### `samples`
**Say:** “A sample is one digital measurement of microphone amplitude. 16 kHz means 16,000 samples each second; signed 16-bit values range from −32,768 to 32,767.” [1]
**Do:** play the labelled computer voice; compare 50 Hz motion and 16 kHz sound. **Ask:** “Which changes faster?” **Bridge:** “How do these numbers reach the board?”

#### `i2s`
**Say:** “I²S streams sound. SCK times the bits; WS selects left or right; SD carries data. Our grounded L/R selects left.” [10][11]
**Do:** trace clocks from board to mic and data back. **Ask:** “Which wire carries the sound numbers?” **Bridge:** “Now match the pin labels.”

#### `wiring`
**Say:** “Power off. Six mic connections; RGB48 is our output. GPIO2 is today's listening indicator.”
**Do:** partners check the table and removed Day 1/3 connections — **WHY:** old wiring can compete with today's signals. **Ask:** “Why ground L/R?” **Bridge:** “Can we prove it reacts to speech?”

### 20–38 — Lab A: hear

#### `lab-a`
**Say:** “A big number alone is not sound evidence.”
**Do — 18-minute block, including the signal check:**
1. Power off, remove conflicting parts, wire and partner-check (6 min) — **WHY:** establish power, shared ground and correct signals.
2. Upload `01_mic_test`; open Monitor at 115200 (part of 6 min) — **WHY:** observe the captured data before asking an AI model to use it.
3. Quiet for 5 seconds, speak normally, return to quiet, then clap; repeat for the other partner (rest of 6 min) — **WHY:** repeatable input changes distinguish plausible audio from random data.
4. If stuck or erratic, run `02_mic_diagnose`, compare left/right quiet-versus-speech, repair or swap (6 min with buffer) — **WHY:** channel and wiring faults need hardware checks, not a model change.
5. Record observations and trainer initials — **WHY:** preserve the reason the station is ready.

**Ask:** “Which observation proves more than ‘data arrived’?” **Bridge:** “What can a bad signal look like?”
**Checkpoint:** both partners show repeatable quiet/speech/quiet and clap response; left channel matches L/R low; no stuck or persistently saturated signal. `VARYING DATA` and `OK` are heuristics, not proof. No fixed loudness number is a universal pass mark.

#### `signal-check`
**Say:** “Stuck, floating and clipping data can all stop recognition. We want a repeatable response.”
**Do:** compare four illustrated traces to observations — **WHY:** recognise a measurement fault before blaming speech recognition. **Ask:** “Could a floating wire look loud?” **Bridge:** “How can a model compare sounds?”

### 38–48 — Features and the pretrained route

#### `features`
**Say:** “A spectrogram shows energy at different frequencies over time. MFE groups energy into mel bands; MFCC transforms that into compact coefficients. Neither is a transcript.” [14][15]
**Do:** play and follow the recording; optional laptop-mic illustration, then stop it. **Ask:** “Where is the pause?” **Bridge:** “Could we collect examples and train our own keyword model?”

#### `ei-comparison`
**Say:** “Yes. We'd need varied voices, target words, unrelated words and background noise. Often that means hundreds of utterances per word. EI suggests ten minutes per class for its example; that is not a universal minimum.” [13][16]
**Do:** show the prepared workflow only. Explain the old one-voice test's silence errors as local evidence, not ESP-SR performance. **Ask:** “Why would only target words be a weak dataset?” **Bridge:** “What has ESP-SR already supplied?”

#### `pipeline`
**Say:** “Audio enters the front end. VAD asks ‘speech?’, WakeNet asks ‘Hi ESP?’, MultiNet asks ‘which command?’, then our code chooses an action.” [1–5]
**Do:** trace the conceptual path. VAD/WakeNet are front-end functions, not a claim that each box is an independent serial model. Installed configuration selects WakeNet9 Hi ESP, MultiNet7 English and VADNet1 medium. [20]
**Ask:** “Does VAD understand a sentence?” **Bridge:** “Where do the model files live?”

### 48–75 — Lab B: deploy

#### `settings`
**Say:** “The sketch and the model files occupy different flash areas. Freeze core 3.3.8 and use the named speech partition.” [7–9]
**Do:** show the four Tools settings and rehearsed USB/debug settings. **Ask:** “Does a successful compile prove models were flashed?” **Bridge:** “Let's run the entire path.”

#### `lab-b`
**Say:** “Keep the original four phrases for our baseline.”
**Do:**
1. Open `03_voice_commands`; select settings (4 min including `settings`) — **WHY:** PSRAM, board and model area must match the build.
2. Upload; open Monitor at 115200; reset if needed (about 13 min) — **WHY:** the running device must load the models and expose startup errors.
3. Inspect requested phrases, registration errors and `Ready` (within 7 min checks) — **WHY:** a printed request does not prove acceptance. With Info debug enabled, reject phoneme failures, invalid-command messages and `err cmd id` errors; test every phrase.
4. Each partner says wake once, waits for the small LED, then requests blue or another action once — **WHY:** exercise both recognition stages and the actuator.
5. Wake and remain silent; then try a command without another wake; try two commands after one wake — **WHY:** verify timeout, unchanged RGB and one-action-per-wake behavior.
6. Save baseline version and results (3 min recovery/buffer) — **WHY:** a later change needs a known starting point.

**Ask:** “Which event allowed the action?” **Bridge:** “After the break, we design that rule.”
**Checkpoint:** both partners achieve WAKE → ACTION; all four actions checked; TIMEOUT returns to wake with RGB unchanged; unarmed command causes no ACTION. If incomplete at 75, use a labelled prepared board during the break.

### 75–85 — Break

#### `break`
**Say:** “Save your sketch and return in ten minutes.” **Do:** save — **WHY:** preserve the baseline; trainer recovers stations. **Ask:** “When should a recognised sentence be allowed to act?” **Bridge:** “The wake is a gate.”

### 85–97 — Design the interaction

#### `wake-command`
**Say:** “The simulator shows the intended rule. Real recognition can mishear.”
**Do:** predict then click unarmed command, wake, unrelated talk, timeout and two commands. Its timers are illustrative. **Ask:** “Why separate wake from command?” **Bridge:** “Make the action rule explicit.”

#### `policy`
**Say:** “Wake opens command mode; one command acts; timeout or action returns to wake mode. RGB stores the last command.” [5]
**Do:** contrast GPIO2 listening state with RGB48 output. **Ask:** “Should timeout turn blue off?” **Bridge:** “Which sentence selects blue?”

#### `command-map`
**Say:** “Text maps to an action ID. An alias shares that ID. The library converts English text to phonemes without retraining.” [5][6]
**Do:** trace `ACT_BLUE` through the table and callback; phrase index and action ID have different jobs. **Ask:** “Should a second OFF sentence get a new action?” **Bridge:** “Now change one phrase.”

### 97–120 — Lab C: customise

#### `lab-c`
**Say:** “Four actions remain. Change only one sentence or add one alias.”
**Do:**
1. Write all four action IDs, current phrases and outputs (within 5 min editing) — **WHY:** decide the map before changing code.
2. Record old → new phrase; edit the quoted text, or add one alias with the same ID — **WHY:** one deliberate change makes cause and effect easier to trace. Keep the comma and braces.
3. Compile/upload (about 12 min); inspect registration errors — **WHY:** a syntactically valid sketch can still contain a rejected phrase.
4. Test all registered phrases, including every action and the new phrase (6 min) — **WHY:** the edit must not break the other paths.
5. Check wake/timeout preserve RGB and save the new version — **WHY:** customisation must preserve the interaction policy.

**Ask:** “What evidence shows the change worked?” **Bridge:** “Define every kind of test result.”
**Checkpoint:** four working actions, changed phrase/alias checked, no registration errors, output survives wake and timeout. If the rebuild runs long, retain the working baseline and record that decision.

### 120–132 — Plan a fair test

#### `errors`
**Say:** “Valid trials end as correct, missed wake, missed command or wrong action. Background can cause unwanted wakes or actions.”
**Do:** score examples aloud. A missed command requires successful wake; no-action valid trials are our end-to-end false rejects. **Ask:** “Is a false wake already a false action?” **Bridge:** “Now give each count a denominator.” [19]

#### `test-protocol`
**Say:** “Three speakers, four frozen phrases, three fresh attempts each: 36.”
**Do:** demonstrate one trial with the 5-second wake observation window. Assign A/B/third-speaker roles; rotate adjacent speakers in two waves so each station has a recorder. The helper acts as recorder for the solo station. Fix 30 cm, normal voice and room condition. Select one frozen phrase per action; extra aliases are development checks unless separately recorded.
**Ask:** “Why keep the third person out of tuning?” **Bridge:** “Try challenges before freezing.”

### 132–145 — Lab D and freeze

#### `lab-d`
**Say:** “Find a weakness, explain its stage, and make a checked decision.”
**Do:**
1. Try similar-sounding noncommands, unrelated sentences after wake, commands without wake, ordinary noise and distance changes (about 6 min) — **WHY:** success on target phrases does not show rejection. These are development observations, not Lab E results.
2. Record input, condition, WAKE/ACTION/TIMEOUT evidence and failing stage (2 min) — **WHY:** the stage guides the fix.
3. Make at most one change only if it can be uploaded and fully checked by minute 145; otherwise keep the baseline (about 3 min decision/check budget) — **WHY:** an untested last-minute edit is worse evidence than a measured baseline. A 12-minute rebuild generally will not fit here; choose no edit unless a rehearsed fast path fits.
4. Recheck all actions and the policy after any change — **WHY:** a local fix can introduce another failure.

**Ask:** “Which evidence supports your decision?” **Bridge:** “Stop changing it now.”

#### `freeze`
**Say:** “Final attempts measure this version only.”
**Do:** record firmware ID/file, four final phrases, aliases, settings, mic, interaction mode, speakers, distance, room condition and time; sign by minute 145 (about 2 min) — **WHY:** define exactly what is being evaluated. **Ask:** “What happens if we edit after seeing failures?” **Bridge:** “Run the frozen plan.”

### 145–173 — Lab E: evaluate

#### `lab-e`
**Say:** “One attempt per row. Record failures without coaching or repeating.”
**Do:**
1. Verify freeze record, speakers and recorder; start from wake mode (2 min) — **WHY:** every attempt needs the same starting rule.
2. Run 36 positive trials (12 min): say wake once; if not detected within 5 seconds after the phrase ends, record MW and do not say the command. If detected, wait for the small LED, say the assigned phrase once promptly, then record C/MC/W from ACTION or TIMEOUT — **WHY:** count a first attempt and distinguish the failed stage. Reset to wake mode between attempts; record actual action and any extra events.
3. Try five commands without wake, starting unarmed each time (2 min) — **WHY:** test the gate. Count unwanted ACTION events, not visible colour changes.
4. Observe five continuous minutes of ordinary conversation/typing/room sound without deliberate target phrases (5 min) — **WHY:** measure spontaneous false wakes and actions. Record start/end and actual duration. Deliberate neighbouring wake+command is cross-activation; log it separately.
5. Run five wake → unrelated-sentence trials; allow timeout between trials (3 min) — **WHY:** test rejection while the command gate is open. Record failure to arm separately; if fewer than five windows were armed, use the actual armed-window denominator and mark the test incomplete.
6. Total counts and calculate overall, per-speaker, per-command and trap results (4 min) — **WHY:** a class average can hide one speaker's failures.

**Ask:** “What did it do when it should have stayed quiet?” **Bridge:** “Report what the counts actually say.”
**Checkpoint:** 36 scored first attempts; two sets of five trap records; actual background duration, separate wake/action counts; freeze unchanged; counts reconcile. Record incomplete rows instead of inventing data.

### 173–180 — Results, limits and bridge

#### `results`
**Say:** “Correct 31/36 = 86.1%; MW 2/36; MC 2/34 successful wakes; W 1/36. No action: 4/36 = 11.1%. New person: 8/12 = 66.7%. These are example numbers.”
**Do:** use worksheet totals. Check C + MW + MC + W = 36; A/B/third total C and command totals equal overall C. A consistent example is A 12/12, B 11/12, third 8/12. **Ask:** “What does 1 unwanted action per 5 minutes mean?” **Bridge:** “What remains unknown?”

#### `limits`
**Say:** “Three people in one room at one distance cannot establish all-day reliability. Zero actions in five minutes means zero observed in those five minutes.” [19]
**Do:** each team writes one observation-supported limit. **Ask:** “Could anyone who knows the phrase command it?” **Bridge:** “Explain the system yourself.”

#### `exit`
**Say:** “Answer alone, then compare. Short sentences are enough.”
**Do:** give five minutes across exit/next and hand-in; reveal answers only afterwards. **Ask:** the six worksheet questions. **Bridge:** “What extra evidence could another sensor provide?”

Answer key: (1) own gesture model versus pretrained speech models; (2) wake = specific gate phrase, VAD = speech present, command = requested action; (3) signed 24-bit mic data in 32-bit slots converted to ESP-SR's 16-bit input; (4) test rejection and unintended actions; (5) 4/20 = 20% misses, 2 actions/5 minutes; (6) after action or timeout return to wake, preserve RGB; e.g. a recognised gesture opens a short voice window. The worksheet's sixth question restores the policy part of the agreed plan; the current deck asks only the sensor part.

#### `next`
**Say:** “Day 5 adds vision. Day 6 combines evidence: perhaps a gesture opens the voice window.”
**Do:** write one proposed second-sensor condition — **WHY:** fusion needs a testable rule. IMU41/42 + mic1/47/21 + RGB48 fits the pin plan; combined power, memory and timing still need rehearsal. Servo2 requires removing the LED2 role. **Ask:** “Would your extra condition reduce false actions and increase misses?” **Bridge:** “Bring the saved evidence and kit tomorrow.”

### Appendix — use on demand, no extra scheduled minutes

| Slide id | Say | Do | Ask | Bridge |
|---|---|---|---|---|
| `troubleshoot` | “Symptom → likely cause → check.” | Follow the table below; return to the lab using Back. | “Which stage failed?” | “Recheck that stage before continuing.” |
| `pins` | “Today each pin has one job.” | Partner checks labels with power off. | “What old wire conflicts?” | “Return to Lab A.” |
| `ei-backup` | “This is a different prepared interaction.” | Show only a rehearsed backup and its changed test rules. | “Is it continuously listening?” | “Measure the actual implementation.” |
| `refs-1` | “Numbers connect claims to evidence.” | Find [1]–[11] in sources.md. | “Is this documentation or local observation?” | “Check the remaining sources.” |
| `refs-2` | “Installed versions and workshop choices differ.” | Find [12]–[21], especially local [20]. | “Does a source guarantee our classroom score?” | “Return to the measured results.” |

## 4. Troubleshooting — symptoms, checks and reasons

| Symptom | Likely cause / check — WHY | Decision |
|---|---|---|
| Zero, −1 or stuck readings | Check VDD/GND, SD21, clocks1/47, L/R low and solder — missing or wrong-slot data cannot become speech. | Power off; reseat, diagnose, swap tested mic/wires. |
| Huge random values in silence | Floating SD or loose power; require repeatable quiet/speech response — random bits can pass heuristic tests. | Do not accept `OK`/`VARYING DATA` alone. |
| Sound comes and goes or changes channel | Loose unsoldered contacts or L/R — channel selection must be stable. | Use presoldered tested hardware; no class soldering task. |
| Flat tops / always near limit | Clipping or bad data — recogniser needs useful audio, not maximum numbers. | Move voice back; inspect wiring/converted PCM; compare known-good station. |
| No serial / changed COM | Wrong socket/CDC/port or Monitor opened after boot — serial routing must match. | Use labelled socket/settings; open at 115200 then reset. |
| Port access denied | Another serial application owns the port — only one owner at a time. | Close competing Monitor/browser/server connection; upload again. |
| ESP-SR fails or resets | Missing model upload, wrong partition, no PSRAM, local partition override — compilation does not check physical flash contents. | Confirm OPI/16MB/ESP SR 16M, verbose model upload at 0xC10000 and known-good bundle. Trainer recovery or swap board. [7–9] |
| Ready but one phrase fails | Requested list printed before registration; phoneme or update error — Ready is not per-phrase proof. | Enable Info debug; read complete log; check every phrase with an action. [5] |
| Wake fails | Audio, distance, pronunciation or room interference — distinguish from command failure. | Return to Lab A; trainer diagnostic; do not coach during final trials. |
| Wake works, command times out | Phrase registration, similar sounds, accent or timing — command stage is separate. | Check exact frozen phrase and registration; try fixes only in development. |
| Servo moves / small LED wrong | Day 3 servo or old external circuit still on GPIO2 — pin conflict. | Power off and unplug conflicting signal. |
| All stations respond | Nearby exact target phrases — recogniser does not identify its owner. | Stagger stations; record cross-activation separately. |
| Build exceeds time | Cold library compile or slow laptop — class time is fixed. | Continue design/testing on prepared board; trainer handles recovery. |

Historical `03_wire_check` is a trainer-only tool from the old learn folder, not one of today's three supplied sketches. Remove the microphone before its LED/resistor procedure. The old phone bridge is not an approved classroom fallback.

## 5. Fallback decisions

1. **Hardware failure during Lab A:** swap tested mic/wires, then board — **WHY:** changing speech software cannot repair a loose connection. Do not spend more than the six-minute diagnosis buffer on one station.
2. **Deployment failure by the break or Lab C deadline:** use a labelled prepared board with a recorded baseline version — **WHY:** students can still map and evaluate commands. State whose firmware is being measured.
3. **Wake-only weakness:** use a separately rehearsed trainer diagnostic or gated command build; document the different interaction and adapt tests — **WHY:** a successful command-only route does not demonstrate wake performance.
4. **ESP-SR fails the overnight gate:** choose a prepared EI keyword route before class; update the deck, vocabulary, action rule and worksheets — **WHY:** no-wake operation makes the “command without wake” trap a valid command, not a rejection test. Replace it with five non-target inputs; mark wake-stage measures N/A and keep action/miss/wrong counts. Establish a fresh frozen protocol.
5. **No verified alternative:** use labelled trainer/recorded evidence and report incomplete hands-on work — **WHY:** do not present a simulation as a working student system.

The existing `04_keyword_test` records then infers with gaps and uses GPIO2. It is not a verified continuous listener. An EI backup needs a matching exported library, acquisition, unknown/noise classes, action gate and separate rehearsal. [13][16] “Sure twice” also needs a defined reset/rearm rule; do not assume it is implemented.

## 6. Hand-in

Collect all three worksheet pages, final sketch/version, four-action phrase map, wiring/settings record, event counts with denominators, one supported limit and one Day 6 rule. Keep failed trials. Save team, prepared-board and recorded-demo evidence under distinct labels.
