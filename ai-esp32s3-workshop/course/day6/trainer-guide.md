# Day 6 trainer guide — Two senses, one decision (project + demo day)

Audience: up to 15 students after Days 1–5, seven teams (six pairs + one team of three). Language: English. Length: 180 minutes including one 10-minute break.
Aim: **reuse a working model, add one permission rule, measure the change, explain one limit — then present it.**
Reference numbers [1]–[8] match the deck's reference slide.

## 1. Before the session

### Preflight

| Check | Item — WHY |
|---|---|
| □ | Every laptop already has the team's **Day 3 gesture library** (and Day 5 library for F1 teams) installed and **compiled once** — WHY: Day 6 tests decisions; it must not spend its build hour on installs or 20-minute first compiles. |
| □ | Copy `01_gesture_sonar_gate` (F3, default) and `02_camera_sonar_gate` (F1) to every laptop; each folder contains its own `sonar_gate.h` — WHY: Arduino compiles only the sketch folder. |
| □ | Each station: board, MPU6050 + 4 wires (F3), HC-SR04 + the Day 1 **voltage divider** on ECHO, ruler or tape marks at 10 cm and 60 cm — WHY: the trial matrix needs fixed near/far positions. |
| □ | Board settings as Day 3 (ESP32S3 Dev Module, OPI PSRAM, 16MB, 16M Flash 3MB APP) — WHY: same build as the model was tested with. |
| □ | Print: design sheet, trial sheet, demo card, rubric (worksheets.md, A4 landscape) — WHY: expected results are written on paper **before** testing. |
| □ | Prepare certificates and the trainer-provided feedback link in advance — WHY: no administration during the session. |
| □ | Trainer board with the Day 3 model in **baseline** mode for the opening demo. |

### Rehearsal gate — per template, before offering it

1. Cold boot → `# ready: target=… near<…cm mode=FUSION actions=OFF` line. WHY: start checks passed.
2. `d`: near (hand at 10 cm), far (60 cm), and **no-echo** (power off, unplug ECHO, start again) all show correctly. An open space may show far or no-echo; both must block. WHY: missing echo must never look near.
3. F3: no repeated `# reading missed or failed` lines while the sonar runs. WHY: the sonar task must not disturb 50 Hz IMU sampling (it runs at priority 1, below the priority-2 IMU task, and waits without `pulseIn`; interrupts and short critical sections still take time, so check sampling stability here).
4. Target near → `>>> ACTION` (green, once); target far → `### BLOCKED` (purple); idle near → nothing; repeated target → one action until idle. WHY: these are the Lab 3 and Lab 4 checkpoints.
5. Run 10 minutes continuously; no resets. Record internal RAM / PSRAM for F1. WHY: F1 runs a camera model plus a task. F1 re-arms only after two consecutive background predictions (≥ 0.80); unsure frames and errors do not re-arm it.
6. Choose the response window for the test (8 s is a starting value) only after timing a few real trials. WHY: the window must fit the slowest normal action.

### Pins (same as Day 1 + Day 3)

| Part | Pin | WHY |
|---|---|---|
| MPU6050 SDA / SCL (F3) | 41 / 42 | Day 3 wiring, unchanged. |
| HC-SR04 TRIG | 47 | Day 1 wiring. |
| HC-SR04 ECHO → divider → | 21 | ECHO is 5 V; the board input is 3.3 V. |
| HC-SR04 VCC / GND | 5V / GND | Common ground for all parts. |
| RGB | 48 (onboard) | The counted action. |

Remove the Day 4 microphone (it uses 47/21) and the servo signal on GPIO 2. Never use: camera 4–13, 15–18; flash/PSRAM 26–37; strapping 0, 3, 45, 46; USB 19/20; serial 43/44; SD 38–40 [7][8]. F2 (trainer extension only): mic 1/47/21, TRIG 2, ECHO 14 through the divider, no listening LED on 2.

## 2. Session map — exactly 180 minutes

| Time / min | Slide ids | Students do — WHY | Trainer does |
|---|---|---|---|
| 00–10 / 10 | `two-senses`, `one-sense-fails`, `six-day-toolbox` | See one unwanted action — realise a correct prediction can be a wrong action. | Wave from far away in baseline mode. |
| 10–18 / 8 | `prediction-to-action`, `and-rule` | Predict the AND table — the second sense gives permission. | Teams write answers before reveal. |
| 18–25 / 7 | `fusion-simulator`, `sequence-window`, `veto-and-expiry`, `fusion-tradeoff` | Predict cases incl. no-echo and stale — old evidence must expire. | Keep sequence/veto brief. |
| 25–35 / 10 | `choose-a-build`, `design-sheet` | Choose F3 (default) or F1; fill the design sheet — define when it acts and what B blocks. | Approve each sheet. |
| 35–45 / 10 | `wire-and-check`, `lab-inputs` | Wire, check each input alone — fusion cannot fix a broken sensor. | Check near / far / no-echo at every station. |
| 45–60 / 15 | `lab-model` | Baseline first — a usable baseline to compare against. | No threshold or rule changes. |
| 60–80 / 20 | `lab-permission`, `fresh-and-ready` | Add the gate; show three cases — the distance decides. | Watch for "same scene ≠ same object" (F1). |
| 80–95 / 15 | `lab-failure-check` | Try to make it act wrongly; freeze at 95 — one fixed system. | Check frozen settings are written. |
| 95–105 / 10 | `freeze-and-break` | Break; outputs off. | Check trial sheets have expected outcomes. |
| 105–110 / 5 | `fair-comparison`, `trial-matrix` | Agree the test — only the gate changes. | Mark near/far positions. |
| 110–125 / 15 | `run-and-record` | 40 runs, alternating modes — complete counts. | Guard: no retries, recorder ≠ operator. |
| 125–133 / 8 | `results-with-denominators`, `explain-the-result` | Calculate and explain — turn counts into a claim. | Help with denominators. |
| 133–143 / 10 | `demo-card-and-rubric` | Fill the demo card and rehearse once — a clear 3 minutes. | Check that every team shows one blocked case. |
| 143–171 / 28 | `team-demos` | 7 × (3 min + 1 min change). | Run the on-screen timer; score with the rubric. |
| 171–180 / 9 | `next-build` | One lesson each; feedback; certificates. | Thank IEEE RAS UJ. |
| **Total** | **180 minutes including the 10-minute break** | | |

## 3. Block by block

### 00–10 — Why two senses
- **`one-sense-fails`** — **Do:** trainer board, baseline, wave from 2 m while talking to someone: it acts. **Ask:** "Was the model wrong?" (No.) "Was the action wrong?" (Yes.) Real systems combine sensors because each one misses something [3].
- **`six-day-toolbox`** — distance (Day 1 rule), motion (Day 3 model), sound (Day 4 pre-trained), vision (Day 5 model). Today: one AI sense + distance. No new training, no new installs. The models stay the same; F1 gets a new action rule (one action per showing), used in both baseline and fusion.

### 10–25 — Rules
- **`prediction-to-action`** — model → policy (sure, twice, ready) → **permission (new)** → action. Student sentence: *"The model asks for an action. The distance sensor decides whether it is allowed now."* Describe it as "a model decision gated by distance" [4].
- **`and-rule`** — four rows; only yes + yes acts. Row 3 (not sure + near) matters: distance alone never acts.
- **`fusion-simulator`** — predict first, then reveal. Cases: far; **no echo** ("nothing there" must not mean near); **stale** (> 250 ms); baseline (sonar ignored). It is a rule simulation, not proof that the hardware works.
- **`sequence-window`, `veto-and-expiry`** — 2–3 min only: other rules exist (Day 4's wake window is a sequence). 100 ms / 250 ms are rehearsal starting values, not measured performance.
- **`fusion-tradeoff`** — the gate *may* reduce false actions and *may* increase misses. Students report their real result; an unexpected result is a valid finding.

### 25–35 — Choose and design
- **`choose-a-build`** — F3 gesture + sonar is the default (Day 3 model, < 25 cm). F1 camera + sonar only for teams whose Day 5 model passed and whose laptop compiled it (< 20 cm). F2 voice + sonar is a trainer extension. No template runs ESP-SR and Edge Impulse together [6].
- **`design-sheet`** — sense A + target, sense B + threshold, action, **what B blocks**, one expected limit. Trainer signs it.

### 35–95 — Build labs

#### Lab 1 · `lab-inputs` (10 min)
1. Power off; connect only today's parts. **WHY:** earlier wiring may share today's pins.
2. Upload; Serial Monitor at 115200 (F3) or 921600 (F1); send **d**; move a hand. **WHY:** fusion cannot repair a broken sensor.
3. Point the sonar away from everything close. **WHY:** it must say `far` or `no-echo`, never `near`. An empty view can still return a far wall; to force `no-echo`, power off and unplug ECHO.
4. Watch model lines; actions stay **off** (F3: dim white; F1: off). **WHY:** check sense A before any action.

**Checkpoint:** near, far and no-echo readings; model lines appear and change. Lights — F3: dim white = actions disabled, blue = ready, amber = unsure, green = action, purple = blocked, red = stopped. F1: off = disabled or waiting, green = action, purple = blocked. Count Serial `>>> ACTION` lines, not the light.

#### Lab 2 · `lab-model` (15 min)
1. Set `TARGET` (F3) in the sketch; upload. **WHY:** only the chosen gesture may act in the test.
2. Send **b** then **a**. **WHY:** baseline = the model's behaviour without the sonar.
3. Target → green once; idle → ready again. **WHY:** a working baseline to compare.

**Checkpoint:** Serial separates model result, policy and distance (with its reason). Do **not** change the threshold or the rule today.

#### Lab 3 · `lab-permission` (20 min)
Send **f**. Show three cases: target + near → `>>> ACTION` (green); target + far → `### BLOCKED` (purple); other gesture + near → nothing. **WHY:** each case tests one part of the AND rule.
F3: keep the IMU moving as during training; use the other hand or a flat object over the sonar. F1: frame camera and sonar so the same object satisfies both — seeing the same scene does not prove both measured the same object.

#### `fresh-and-ready`
Sure (≥ 0.80) → twice → near **now** (valid, ≤ 250 ms old, < threshold) → once (then idle / object removed). A blocked request stays ready: moving near within the window can still act.

#### Lab 4 · `lab-failure-check` (10 + 5 min)
1. Target gesture, sonar facing nothing. **WHY:** missing evidence must block.
2. Hand near, but idle or another gesture. **WHY:** distance alone must not act.
3. Keep the target going after an action. **WHY:** one presentation = one action.
4. Freeze at minute 95: write target, `NEAR_CM`, mode, response window. **WHY:** the test measures one fixed system.

## 4. The test (105–133)

Intended behaviour, written first: *"Act only for our selected target when it is inside the permitted distance."* Both modes are judged against this same goal.

| Condition | Trials per mode | Expected |
|---|---:|---|
| Target, clearly near (≈ 10 cm) | 8 | act |
| Target, clearly far (≈ 60 cm) | 4 | no action |
| Non-target / idle, near | 4 | no action |
| Non-target / idle, far | 4 | no action |
| **Total** | **20** (40 runs for both modes) | 8 act · 12 no action |

Rules: After the break, send **a** to enable actions. Before every run, select b or f and establish neutral: F3 requires idle sure twice; F1 requires background sure twice. Start the fixed response window only after neutral is established (WHY: each run needs the same opportunity to act). Record A if any ACTION occurs during the window, even after BLOCKED; otherwise B if blocked, or – if nothing happens. Count each no-action trial with A once as a false action; record additional actions separately. Alternate modes (b, f, f, b, …); fixed response window; reset to idle before each run; operator ≠ recorder; write ACTION / BLOCKED / nothing; **no retries**; extra repeated actions recorded separately; boundary (24 vs 26 cm) and no-echo checks are separate extra tests, not in these denominators [5].

Report: false actions = unwanted actions ÷ 12; misses = no action ÷ 8; successful actions ÷ 8. Example (illustrative): baseline 5/12, 1/8, 7/8 → fusion 1/12, 2/8, 6/8 → *"In our test, the gate reduced false actions from 5/12 to 1/12. Misses went from 1/8 to 2/8."* Limits to name: sonar says "something is near", not "a person"; one room, one performer, 20 trials.

## 5. Demo card (133–143) and demo day (143–171) — rubric

Each team: 30 s purpose + rule · 60 s allowed **and** blocked case · 60 s results · 30 s limit + next step. Score 0–2 per criterion, total 8:

| Criterion | 0 | 1 | 2 |
|---|---|---|---|
| Clear decision | cannot explain the rule | names both inputs | explains when it acts and what the second sense blocks |
| Working behaviour | no clear evidence | shows an allowed action | shows an allowed **and** a blocked action |
| Honest testing | no usable counts | incomplete comparison | both modes, false actions and misses, with denominators |
| Explanation + limit | no explanation | explains one part | explains the result, one limit and a sensible improvement |

No extra points for more sensors, a bigger model or a moving motor.

## 6. Troubleshooting

| Symptom | Possible cause | Fix |
|---|---|---|
| Always `no-echo` | TRIG/ECHO swapped; no 5 V; divider wrong | TRIG 47, ECHO 21 via divider, VCC 5V, common GND. |
| Always `stale` | Sonar task did not start | Check the `# ready` line; re-upload. |
| `# reading missed` repeats (F3) | IMU wires loose | Check 41/42; Day 3 `01_i2c_scan`. |
| Never acts in fusion | Target outside the threshold; sonar not facing the hand | Send **d** and watch the distance during the gesture. |
| Acts twice per presentation | The model saw idle / background twice in the middle, or the board restarted | Read the ACTION log; hold the gesture or object steady; check the power cable. |
| Acts once, then never again | Idle not reached / object not removed | Return to idle; F1: remove the object until background shows twice. |
| Compile: header not found | Library name differs | Change the `#include` to your `*_inferencing.h`. |
| Upload: "Access is denied" | Serial Monitor holds the port | Close the Serial Monitor. |

## 7. Fallback decisions
- A team's Day 3 model is unreliable → use the trainer's reference gesture library; the test still compares baseline vs fusion.
- Sonar fails at a station → swap the sonar module (keep the divider); do not invent distances.
- A station is slow → choose the short protocol, 4 + 6 per mode, **before the first run** and write /4 and /6 in the results. **WHY:** changing the plan after seeing results is not a fair test.
