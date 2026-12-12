# Day 2 trainer guide — Learn from examples, test, improve

For Dyia. IEEE RAS UJ · Edge AI on the ESP32-S3 · 15 beginners · English · 3 hours.
Use `index.html` as the teaching sequence and canonical reference list.
Numbers in brackets like [1] point to [`sources.md`](sources.md). Each block has **Goal · Say · Students do — why · Checks · Common problems**.

---

## 1. Before the session

### End of Day 1 — five-minute Teachable Machine check

1. **Open the image project, signed out (1 min) — why:** check that the site loads without making Google accounts a class requirement. Open [Teachable Machine](https://teachablemachine.withgoogle.com/train), choose Image Project → Standard image model. [6]
2. **Allow and select the webcam (2 min) — why:** solve browser and operating-system camera permissions before Lab A. Check an object is visible; close other camera apps. Use objects, keeping classmates out of frame. [6][25]
3. **Capture a few examples in two named classes (1 min) — why:** check that both collection buttons work; these are a technical check, not the workshop dataset. [6]
4. **Find the local project download (1 min) — why:** show how to keep examples if the tab closes. Record unresolved laptop problems. This camera check does not establish that training works: rehearse training separately below. [6]

### Preflight checklist — do before Day 2

| ✔ | Item — why |
|---|---|
| ☐ | Test the campus Wi-Fi in the actual room, including all seven team laptops loading the site — the page and initial model downloads need a working connection. [6] |
| ☐ | On the **slowest available laptop**, signed out, collect two small object classes, train, preview, download the project, reload it and retrain — camera access alone does not prove this full path works. Record browser/version, loading time, training time and any errors. [6][7] |
| ☐ | Rehearse the actual 40–60-image-per-class workflow on that laptop — the lab budgets are planning estimates, not measured speed guarantees. |
| ☐ | Verify webcams, permissions, object framing, power sockets and chargers — students need a stable view and a laptop that stays awake. [25] |
| ☐ | Prepare **a retrainable local project containing labeled examples**, a separately working trained model, and recorded trial results/screenshots — each covers a different failure: collection, training or complete loss of access. Reopen each before class. [6][7] |
| ☐ | Open a prepared Edge Impulse motion project on the trainer account; keep screenshots and one accelerometer plot available — this is an instructor tour, with no student account setup today. [8][10] |
| ☐ | Rehearse the threshold visual with fixed labeled points and several candidate thresholds — the demonstration must compare mistakes, not fit a numerical-output line. [1] |
| ☐ | Print seven copies of the **two student sheets** in `cards.html`, single-sided, A4, colour, 100%, headers/footers off — colour is part of the deliberate shortcut. Cut cards; keep each team's T1–T6 in an envelope. Keep the separate trainer key private. |
| ☐ | Print seven copies of `worksheets.md` (landscape A4) — one record per team, including the trio. Have pens and a timer. |
| ☐ | Choose board versus breadboard by default; allow pen versus notebook — large objects are easier to frame. Avoid tiny LED/buzzer classes unless the actual webcams passed rehearsal. |
| ☐ | Reserve ten final-test examples, five per class, **before collection** — no final example may enter training or development. See the protocol below. [3] |

**If rehearsals fail:** use the trainer laptop or prepared records; mark results **live / fallback project / recorded**.
**Limit:** a downloaded project is a recovery copy; the site still needs a connection.

### Groups and roles

Six pairs + one trio = 15 students, seven teams. **Operator collects. Recorder writes. Tester guards the final photos.** Pairs: recorder also tests. Rotate at Labs B and C. Swap roles halfway through Lab A.

### The experiment protocol — read before Lab A

- **Training = practice; development = mock exam; final test = untouched final exam.** Development is our classroom check used to choose improvements. It is separate from any validation split created inside the tool. Always explain validation with this exam picture. [3][7]
- **Final exam photos:** Tester takes **10 new photos (5 per object)** before training collection and keeps them in a separate folder. Don't show them to the model until Lab C. Photograph objects, not classmates. In Lab C use **Preview → File**: upload each once and write the top class. If scores tie, record the first listed class. Never train or tune on these photos. [3][6][14]
- **One live trial:** 10 new showings, 5 per object, alternating. Show once, wait **2 s**, write the **top class**, remove the object. **1 showing = 1 trial, not every video frame.** Use this rule in A, B and C repeat. If scores tie, record the first listed class. [2]
- **Balance ten trials — why:** use five per class, alternating the two classes. Fix the order, background, camera distance and object angle instructions before each development run. Write the conditions down so Lab C can repeat the same protocol. [3][2]
- **Separate sets — why:** Lab A uses baseline development presentations. Lab B changes one condition. Lab C repeats **Lab B's condition, order and presentation instructions** after one data repair, using fresh presentations; it then measures the untouched final inputs separately. Do not train on saved development-test images or final images. Collect new training examples to address the weakness. [3]
- **Project download:** Train Model (default settings), then **menu → Download project as file**. Check the download exists, then leave the tab open. Recover with **Open project from file**. In Lab C retrain with the same settings and download the project again. [6][7]

---

## 2. Session map — exactly 180 minutes

| Time | Minutes | Block | Slide ids |
|---|---:|---|---|
| 0:00–0:08 | 8 | From written rules to examples | `cover`, `recap`, `wave-rule`, `demo`, `today` |
| 0:08–0:20 | 12 | Be the learner | `learner`, `learner-test` |
| 0:20–0:30 | 10 | Name the experience | `words` |
| 0:30–0:42 | 12 | Make training visible | `trainer`, `auto-train` |
| 0:42–0:52 | 10 | Prepare the experiment | `exam`, `plan-lab` |
| 0:52–1:17 | 25 | Lab A: build | `lab-a` |
| 1:17–1:27 | 10 | Break | `break` |
| 1:27–1:39 | 12 | Measure fairly | `accuracy`, `confusion` |
| 1:39–1:59 | 20 | Lab B: investigate | `lab-b` |
| 1:59–2:09 | 10 | Explain and choose a repair | `why-fail`, `fit`, `cost` |
| 2:09–2:29 | 20 | Lab C: repair and evaluate | `lab-c` |
| 2:29–2:36 | 7 | Inside the classifier | `inside` |
| 2:36–2:52 | 16 | From images to motion | `motion`, `pipeline` |
| 2:52–3:00 | 8 | Exit ticket and Day 3 | `exit`, `next` |

## 3. Block by block

### 0:00–0:08 — From written rules to examples

**Goal:** connect yesterday's distance rule to learning from examples. [1]

**Say:** “Yesterday's 10 cm rule solved a defined task. Suggest a rule for hand wave versus hand still. What happens with another distance, speed or person? Here is a prepared model that names two objects.”

**Students do — why:** suggest and question a wave/still rule (no more than three minutes), then predict the prepared classifier's output — a familiar sensor problem gives a reason to try examples.

**Checks:** ask “What could we provide instead of listing every rule?” Listen for examples with answers.

**Common problems:** a student's rule works in the demonstration → accept the result and ask which conditions remain untested. Do not pretend handwritten rules must fail. Demo access fails → use recorded inputs and outputs.

### 0:08–0:20 — Be the learner

**Goal:** discover that several patterns can fit the same training examples. [1][3]

**Say:** “These are invented creatures. Use the labeled examples to write a rule. Commit to your rule before opening the test envelope.”

**Students do — why:** inspect A1–A12 (4 min), write a complete rule including what to do with red (2 min), classify T1–T6 without labels (3 min), then reveal the trainer key and count correct answers (3 min) — unseen combinations distinguish rules that looked equally good during practice.

**Checks:** all training Zibs are blue with antenna; Mops are green without antenna. Both antenna and colour fit all 12. The intended rule is **antenna → Zib; no antenna → Mop**. Shape and spots are irrelevant to the intended rule. Antenna gives 6/6 on the hidden set.

**Common problems:** students infer antenna immediately → ask why training alone could not rule out colour. Red confuses a team → apply its written rule honestly. “Blue → Zib; otherwise Mop” gives **3/6**, not 2/6. “Blue → Zib; green → Mop; red → no answer” gives **2/6** when unanswered counts wrong. Never change a team's rule after seeing the key. Full answer table and discussion are in `cards.html`'s separate trainer key.

### 0:20–0:30 — Name the experience

**Goal:** attach simple vocabulary to what students just did. [1]

**Say:** “An example is one creature. Its label is the correct class. Features are the details we use. A model turns an input into a prediction. Training uses labeled examples to adjust the model.”

**Students do — why:** point to one input, label and feature on a card, then describe their rule as a model — words become connected to concrete things. “Classification predicts a category; regression predicts a number.” Use that one sentence, then return to classification.

**Checks:** ask “Is your predicted class guaranteed to be the label?” → no. “Is the collection of examples our dataset?” → yes. Definitions and official sources are in `sources.md`.

**Common problems:** feature confused with label → antenna is a visible feature; Zib is the label. Colourful creature shapes are teaching inventions, not a scientific animal dataset.

### 0:30–0:42 — Make training visible

**Goal:** see training choose a threshold, then use it for inference. [1][2][5]

**Say:** “Our alarm sounds if distance < threshold. Keep the readings fixed. Change the threshold and count mistakes. Then let the computer choose.”

**Live demo — `trainer`:** use these 14 labelled readings (cm):

| Felt too close | Felt fine |
|---|---|
| 3, 5, 6, 8, 9, 11, 13 | 12, 15, 18, 22, 26, 30, 35 |

**Students do — why:** try the slider, or press → for 20 cm, then 12 cm. Count a mistake when a “too close” reading is at or above the threshold, or a “fine” reading is below it. At **10 cm → 2 mistakes** (11 and 13). Ask whether zero is possible.

**Computer training — `auto-train`:** press Train or →. It tries 0–40 cm in **0.5 cm steps**, keeping the first threshold with the fewest mistakes: **11.5 cm → 1 mistake**. Other thresholds tie. Zero is impossible: **12 cm felt fine, but 13 cm felt too close**. A threshold that alarms for 13 also alarms for 12.

**Checks:** examples stay fixed; training changes the model's number; inference uses that number on a new reading.

**Caveat:** these are illustration readings; Teachable Machine reuses pretrained features and trains a classifier rather than sweeping thresholds. [7]

**Paper fallback only — six points:** if the live visual fails, draw 1, 2, 3 labelled A and 7, 8, 9 labelled B. Predict A below the threshold, B otherwise. Thresholds 2, 5, 8 give 2, 0, 1 mistakes. This separate dataset has no overlap.

### 0:42–0:52 — Prepare the experiment

**Goal:** make the data split and measurement plan concrete. [3][6]

**Say:** “Training is practice, development is the mock exam we use to improve, and the final test stays closed until the end.”

**Students do — why:** choose the two objects, assign roles, fill worksheet names/conditions, and have the tester reserve ten final inputs — the final result must not influence the repair. Set up a signed-out image project and two correctly named classes.

**Checks:** seven teams, all 15 students have a role; each team can explain which images are reserved and who controls them. Use board/breadboard or the approved pen/notebook alternative.

**Common problems:** a final input was previewed → replace it before training with a new reserved input. Team lacks a webcam → share the trainer setup and identify whose results are recorded.

### 0:52–1:17 — Lab A: build

**Goal:** collect varied labeled examples, train and establish a development baseline. [3][6][7]

**Say:** “More identical frames do not give more useful variety. Move the object deliberately; keep the correct label.”

**Students do — why:**

1. **Check two class names and camera framing (3 min) — why:** correct labels make the task clear.
2. **Collect approximately 40–60 images per class (9 min) — why:** a starting target, not a guarantee; vary angle, distance and background for both classes. Use short capture bursts with deliberate changes between them, avoiding classmates' faces.
3. **Train with default settings and download the project (5 min).** Why: training learns from the examples; the project file keeps a recovery copy. Keep the training tab active. Do not use the reserved inputs.
4. **Run ten development trials and log true class, predicted class and correctness (5 min) — why:** measure behaviour on fresh presentations instead of judging a moving preview bar. Use five per class and the agreed two-second rule.
5. **Check the record and resolve blockers (3 min) — why:** every team needs a usable baseline before the break. Write the project filename and result mode.

**Checks:** both classes have varied examples and sensible labels; ten rows filled; correct count agrees with recorded predictions. Swap roles halfway through Lab A; rotate again at Labs B and C.

**Problems and fixes**

| Symptom | Why / likely cause | Fix — why |
|---|---|---|
| Camera blocked or black | Permission denied, privacy cover, wrong camera or another app using it [25] | Allow camera in site/OS settings, uncover/select it and close competing apps — restores the input. Use the prepared image project if unresolved. |
| Training slow or appears stuck | Initial download, limited laptop resources or inactive tab [6] | Check connection and progress, keep tab active, close unnecessary heavy apps; at the rehearsed cutoff use the fallback — preserves time for measurement. |
| Model always says one class | Possible wrong labels, uneven/near-identical data or a background shortcut [1][3] | Inspect both classes, remove mislabeled images and add new varied views of both classes — investigate causes before changing settings. |
| Tab reloaded and examples disappeared | Working examples were not saved [6] | Open the most recent local project containing examples, or the prepared retrainable project — recover data rather than only a model. |
| Live bars change rapidly | Many successive frames are being predicted [6][7] | Follow the one-presentation, two-second rule — creates a countable trial. |

### 1:17–1:27 — Break

**Goal:** rest without losing the working project.

**Say:** “Save the project locally, leave the tab open, return at 1:27.”

**Students do — why:** verify their download, leave laptops plugged in and take the break — saved examples support recovery. [6]

**Checks:** timer set for ten minutes. **Common problems:** accidental reload → restore the saved project, not a new empty one.

### 1:27–1:39 — Measure fairly

**Goal:** turn the ten Lab A decisions into evidence. [3][2][2]

**Say:** “Accuracy is correct answers divided by all trials. The confusion matrix shows which class was mistaken for which. A preview score is the model's score for one input; it is not our measured accuracy.”

**Students do — why:** calculate Lab A correct ÷ 10, then tally true rows and predicted columns. Use the deck's ten trials: 4 board → board, 1 board → breadboard, 1 breadboard → board, 4 breadboard → breadboard. That gives **8/10 = 80%**. Fill the Lab A table with the team's own trials.

| True / predicted | board | breadboard |
|---|---:|---:|
| board | 4 | 1 |
| breadboard | 1 | 4 |

**Checks:** row totals 5 and 5, grand total 10, diagonal sum 8 in the example. Revisit practice / mock exam / final exam; classroom development trials are not the tool's internal validation score. [3][7]

**Common problems:** “99% score means 99/100 correct” → ask how many independent trials were actually measured. Ten trials are classroom evidence, not assurance for deployment. A high result can coexist with missing conditions.

### 1:39–1:59 — Lab B: investigate

**Goal:** test one changed condition and propose an explanation. [3]

**Say:** “Choose one change. Predict what will happen before testing. Success is a useful result too.”

**Students do — why:**

Rotate roles and choose one condition: background, presenter, distance **or** angle. Keep the other conditions fixed; changing several at once hides possible causes.

1. **Write your prediction and reason (5 min).** Why: commit before seeing results.
2. **Run 10 fresh trials, 5 per object, using our trial rule (8 min).** Why: compare with Lab A fairly.
3. **Fill the Lab B table (4 min).** Why: see which class was mistaken.
4. **Write one suspected cause (3 min).** Why: choose a justified data repair. Keep the Lab B protocol for Lab C.

**Checks:** ten trials, exactly one planned change, prediction recorded beforehand, actual count and suspected explanation separated.

**Problems and fixes**

| Symptom | Why / likely cause | Fix — why |
|---|---|---|
| No failures | The chosen condition may already be represented | Record success honestly; discuss a prepared failure example separately — failure is not required for a valid experiment. |
| Performance drops | New condition may be missing from training, or input is unclear [3] | Check framing and labels; identify a plausible missing variation — do not call one drop proof of overfitting. |
| Several things changed | Experimental comparison is unclear | Restore baseline conditions, then repeat with only the selected change — makes the comparison interpretable. |
| Camera blocked or training unavailable | Input or access problem [6][25] | Restore permissions or use the working/recorded fallback; mark the mode — avoids fabricating live results. No retraining in Lab B. |
| Tab reloaded | Unsaved browser state [6] | Reload the local working project and its trained state if available; otherwise train from the recovered examples or use the prepared model — keep worksheet observations. |

### 1:59–2:09 — Explain and choose a repair

**Goal:** link one data change to a suspected cause. [1][3]

**Say:** “Maybe one object was always on one background. Maybe some labels were wrong. What new training examples would address your explanation?”

**Students do — why:** compare two examples and choose one repair, writing “We will ___ because ___” — the data change should have a reason. Examples: add both classes on the changed background; add both at the new distance; correct misplaced labels. If Lab B succeeded, choose a plausible missing variation and state that no failure was observed.

**Checks:** define generalisation (useful predictions on new inputs), overfitting (fits training better than new data) and underfitting (misses useful patterns even in training). [1][4]
**Limit:** one failed scene does not prove a shortcut or overfitting.

**Common problems:** “just add 100 more identical images” → ask what new variation those images supply. Several repairs proposed → choose one and hold settings fixed.

### 2:09–2:29 — Lab C: repair and evaluate

**Goal:** compare before/after under matched development conditions, then evaluate once on untouched inputs. [3][2][2]

**Say:** “First repeat the mock exam conditions after one repair. Then open the final exam. Keep the two results separate.”

**Students do — why:**

Rotate roles before the repair. Never import development or final test images.

1. **One data fix (5 min):** correct wrong labels, or add fresh views for a suspected gap — even if Lab B succeeded. Why: cover a condition our examples may be missing.
2. **Retrain (same settings), download the project (5 min).** Why: compare the data repair while keeping training settings fixed.
3. **Repeat ten development trials under Lab B's protocol (4 min) — why:** same condition, order, timing and presentation instructions allow a fairer before/after comparison. Record a separate count; improvement is not guaranteed.

**Final exam (6 min total):**

1. **Open the 10 reserved photos only now.** Why: keep final answers out of our repair.
2. **Preview → File: upload each once and record the top class.** Why: count one decision per photo. If scores tie, record the first listed class.
3. **Fill the final table and accuracy; report separately.** Why: separate final evaluation from development.
4. **Make no further changes using these results.** Why: preserve an untouched final test.

**Checks:** data repair + reason recorded; Lab B and repeated-development protocols match; final matrix row totals 5 each, all cells total 10; diagonal sum equals final correct count. Keep failed trials as well as successes.

**Problems and fixes**

| Symptom | Why / likely cause | Fix — why |
|---|---|---|
| Repair does not help / one class dominates | Suspected cause may be wrong; new views may still be unbalanced [1][3] | Report the observed result and inspect data/labels in discussion — do not erase failures or keep tuning against the final set. |
| Retraining slow | Same download/resource limits as Lab A [6] | Use the rehearsed fallback project's before/after records and label them recorded — preserve comparison and final-test reasoning. |
| Final inputs already used | Final result can no longer be independent [3] | Trainer supplies fresh reserved inputs before evaluation, or explicitly mark the final test compromised and do not present it as untouched. |
| Camera blocked / saved-image input fails | Permission or preview-input problem [6][25] | Use the rehearsed saved-image/live alternative; record a protocol change and its limitation. |
| Tab reloaded and repair lost | New project copy was not saved [6] | Restore latest saved examples; if recovery cannot fit the slot, use labeled fallback records — do not invent a repaired-model result. |
| Final matrix disagrees with count | True/predicted directions swapped or a row missed | Re-tally all ten final rows with true class on rows — makes the error accounting checkable. |

### 2:29–2:36 — Inside the classifier

**Goal:** connect the lab to one simple picture of the model. [7][19]

**Say:** “Image → pretrained feature extractor → learned classifier → class scores. Earlier training taught the first part useful image features. Today's training adjusts the classifier using our labels. Inference uses the trained model.”

**Students do — why:** trace one image through the diagram and point to the learned classifier — distinguish training from prediction without teaching network mathematics.

**Checks:** explain a weight as a learned number and a layer as a stage in the network. Class scores choose an answer; measured trial accuracy still requires true labels. [1][7][19]

**Common problems:** students think the computer understands an object like a human → point to the shortcut experiment. Do not turn this seven-minute block into a network lecture.

### 2:36–2:52 — From images to motion

**Goal:** bridge today's image input to tomorrow's motion input. [8][10]

**Say:** “A motion sensor gives numbers over time. Sample rate means readings per second. A window is one short segment of those readings. The label might be a gesture or idle.”

**Students do — why:** spend four minutes tracing x/y/z acceleration on the prepared plot and marking one window — show what one motion input looks like before opening the pipeline. As an arithmetic illustration, 50 readings/second for 2 seconds gives 100 readings **per axis**; these are example numbers, not verified Day 3 settings. [8]

**Trainer tour, 12 min — why:** show the prepared project's collection and labels → input window and sample rate → processing/features → learned classifier → held-out model testing → deployment package. Spend about two minutes per stop; use screenshots if loading stalls. Explain deployment as packaging the trained pipeline to run on a device. [8][10]

**Checks:** students identify input as a window of sensor readings, label as gesture/idle, and testing as separate from training. Ask whose speed, grip or motion is missing. Today's image model is **not** the model deployed tomorrow: Day 3 builds a motion model from MPU6050 recordings. [26]

**Common problems:** students start creating accounts → stop at instructor demonstration today. They think each single number is a full gesture → point to the highlighted window. Do not teach signal-processing formulas or begin the Day 3 hardware lab.

### 2:52–3:00 — Exit ticket and Day 3

**Goal:** check four ideas and prepare a useful collection plan. [1][3][8][10]

**Say:** “Answer on your own first, then compare with your partner. Tomorrow we collect motion examples, including idle.”

**Students do — why:** Answer individually (4 min), compare with a partner (1 min), discuss answers (2 min), then prepare for Day 3 (1 min). Why: everyone explains the ideas before the session ends.

**Questions — match `exit`; answer alone, then compare:**

1. Tomorrow's gesture model: what is the input, what is the label?
2. Training vs inference?
3. Propose a fair final test for tomorrow's motion model.
4. One wrong prediction and its cost. Whose conditions need examples?

**Answer guide:** (1) motion readings in a window; gesture name or idle; (2) adjust the model from examples; use it on new data; (3) new recordings kept aside, never used to train or tune; (4) for example, a fall detector misses a fall; include different people's speeds and movements.

**Common problems:** “test until it gets 100%” → return to the final-exam analogy. Finish at 3:00. If running late earlier, shorten the network explanation and pipeline tour; protect the repair, final evaluation and exit ticket.

## 4. Where the facts come from

Full glossary and links: [`sources.md`](sources.md). ML terms: Google [1][2][3][4][5][19]. Teachable Machine: [6][7]. Motion and deployment: Edge Impulse [8][9][10]; sensor: TDK [26]. Camera permissions: MDN [25]. Learning activity: [11][16]; shortcuts: [24].

Creatures, timings, roles and trial rules are workshop teaching choices.
