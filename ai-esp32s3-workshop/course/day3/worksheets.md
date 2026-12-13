<!-- Print with an HTML-capable Markdown renderer that preserves the style block.
A4 landscape, 100% scale, no browser headers/footers. Three pages per team.
Raw HTML keeps the compact tables and page breaks together. -->
<style>
@page { size: A4 landscape; margin: 9mm; }
.d3-sheet { font-family: Arial, sans-serif; color: #17263b; font-size: 9pt; line-height: 1.18; }
.d3-sheet * { box-sizing: border-box; }
.d3-sheet h1 { font-size: 16pt; margin: 0 0 2mm; }
.d3-sheet h2 { font-size: 11pt; margin: 2.5mm 0 1mm; }
.d3-sheet p { margin: 1mm 0; }
.d3-sheet table { border-collapse: collapse; width: 100%; margin: 1mm 0; table-layout: fixed; }
.d3-sheet th, .d3-sheet td { border: .2mm solid #8291a4; padding: 1.1mm 1.4mm; vertical-align: top; overflow-wrap: anywhere; }
.d3-sheet th { background: #edf2f7; text-align: left; }
.d3-sheet .small { font-size: 8pt; }
.d3-sheet .grid { display: grid; grid-template-columns: 1fr 1fr; gap: 4mm; }
.d3-sheet .answer { min-height: 12mm; border-bottom: .2mm solid #8291a4; padding-top: 1mm; }
.d3-sheet .matrix td { height: 8mm; }
.d3-sheet .live td { height: 9mm; }
.d3-sheet .fill { white-space: nowrap; }
@media screen { .d3-sheet { max-width: 279mm; margin: 8mm auto; padding: 4mm; border: 1px solid #ddd; } }
@media print {
  .d3-sheet { break-after: page; page-break-after: always; }
  .d3-sheet:last-of-type { break-after: auto; page-break-after: auto; }
  .d3-sheet table, .d3-sheet tr, .d3-sheet .answer { break-inside: avoid; }
  .d3-sheet th { print-color-adjust: exact; -webkit-print-color-adjust: exact; }
}
</style>

<section class="d3-sheet">
<h1>Day 3 · Inspect and collect <span class="small">1 / 3</span></h1>
<p><b>Team:</b> &#95;&#95;&#95;&#95;&#95; <b>Date/session:</b> &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95; <b>Person A:</b> &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95; <b>Person B/helper:</b> &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95; <b>Test guardian:</b> &#95;&#95;&#95;&#95;&#95;&#95;</p>
<p><b>Day 2 handoff prediction:</b> Which two gestures will be confused, and why? &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</p>
<h2>Lab A · Is the sensor ready?</h2>
<table>
<tr><th>Wiring / communication</th><th>Measurements / timing</th><th>Checkpoint</th></tr>
<tr><td>VCC 3V3 □ GND □ SDA41 □ SCL42 □<br>LED2 removed □ Scan address: &#95;&#95;&#95;&#95;&#95;<br>Identity/startup note: &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</td><td>Still X/Y/Z (m/s²): &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95;<br>Tilt changes gravity across axes? □ yes □ no<br>Tick interval: &#95;&#95;&#95; ms · Rate: &#95;&#95;&#95; Hz · Gaps? &#95;&#95;&#95;</td><td>Communication + plausible gravity + timing checked □<br>Trainer initials: &#95;&#95;&#95;&#95;<br>Problem/fix: &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</td></tr>
</table>
<h2>Lab B · Collection matrix: label × person × condition × orientation</h2>
<p class="small"><b>Every cell is one fresh 10 s file.</b> Enter <b>N / R / H / O</b> = filename number / rows / Hz / OK or redo. Write actual values. Accept only 500 rows, 20 ms gaps between rows, no missing intervals, bad lines or reset. Recollect rejected files. Preview the gesture too.</p>
<p class="small"><b>Full filename:</b> label.TEAM-person-condition-orientation-category-NNN.csv. Example: <code>wave.T03-A-slow-A-training-004.csv</code>. TEAM = &#95;&#95;&#95;&#95;&#95;. Row + label + N reconstructs the filename; retain <code>manifest.csv</code>. Orientation A = flat; B = upright. Idle uses desk/held in place of slow/fast. Support upright desk idle securely.</p>
<table class="small">
<colgroup><col style="width:24%"><col style="width:19%"><col style="width:19%"><col style="width:19%"><col style="width:19%"></colgroup>
<tr><th>Category · person · motion / idle · orientation</th><th>wave · N / R / H / O</th><th>updown · N / R / H / O</th><th>circle · N / R / H / O</th><th>idle · N / R / H / O</th></tr>
<tr><td>training · A · slow / desk · A</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td></tr>
<tr><td>training · A · fast / held · A</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td></tr>
<tr><td>training · A · slow / desk · B</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td></tr>
<tr><td>training · A · fast / held · B</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td></tr>
<tr><td>training · B · slow / desk · A</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td></tr>
<tr><td>training · B · fast / held · A</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td></tr>
<tr><td>training · B · slow / desk · B</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td></tr>
<tr><td>training · B · fast / held · B</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td></tr>
<tr><td><b>test · A · slow / desk · A</b></td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td></tr>
<tr><td><b>test · B · fast / held · B</b></td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td><td>&#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;&#95; / &#95;&#95;</td></tr>
</table>
<p><b>Actual accepted Training/Test counts:</b> wave &#95;&#95;/&#95;&#95; · updown &#95;&#95;/&#95;&#95; · circle &#95;&#95;/&#95;&#95; · idle &#95;&#95;/&#95;&#95; <span class="small">Target = 8/2 each; total 32/8. Demo never counts.</span></p>
<p><b>CSV checked:</b> header / ms / X,Y,Z / m/s² □ · Files + manifest saved □ · Studio Training/Testing chosen explicitly □ · Four labels + 50 Hz checked □</p>
<p><b>Dataset source:</b> □ team board □ backup: &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95; <b>Folder/manifest:</b> &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95; <b>Test kept out of training/tuning:</b> □</p>
</section>

<section class="d3-sheet">
<h1>Day 3 · Train, deploy and measure <span class="small">2 / 3</span></h1>
<p><b>Team:</b> &#95;&#95;&#95;&#95;&#95; <b>Project/export + firmware identifier:</b> &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95; <b>Evidence:</b> □ team □ backup □ trainer □ recorded</p>
<h2>Lab C · Read validation (the mock exam)</h2>
<p>2000 ms / 500 ms / 50 Hz / X,Y,Z / spectral / four labels / settings from the board (low-pass 8 Hz order 6, FFT 64, normalize on; Dense 20→10, 30 cycles, 0.0005, 20 %) checked □ · Validation accuracy: &#95;&#95;&#95;&#95; · Actual &#95;&#95;&#95;&#95; → predicted &#95;&#95;&#95;&#95;, cell &#95;&#95;&#95;&#95;</p>
<p><b>Most confused pair / none observed:</b> &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95; <b>Possible reason:</b> &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95; <b>Why can overlap make validation optimistic?</b> &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</p>
<h2>Lab E · Final 4×4 confusion matrix (sealed Test opened once)</h2>
<div class="grid">
<table class="matrix">
<tr><th>Actual ↓ / predicted →</th><th>wave</th><th>updown</th><th>circle</th><th>idle</th></tr>
<tr><th>wave</th><td>&#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td></tr>
<tr><th>updown</th><td>&#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td></tr>
<tr><th>circle</th><td>&#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td></tr>
<tr><th>idle</th><td>&#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td></tr>
</table>
<div>
<p>Frozen model + policy before Test □ · Test files scored: &#95;&#95; / 8</p>
<p><b>Cells contain:</b> □ window counts □ row percentages</p>
<p>Row denominators W/U/C/I: &#95;&#95; / &#95;&#95; / &#95;&#95; / &#95;&#95;</p>
<p>Scored windows: &#95;&#95;&#95; · Correct: &#95;&#95;&#95; · Accuracy: &#95;&#95;&#95;</p>
<p>Unclassified/errors by W/U/C/I: &#95;&#95; / &#95;&#95; / &#95;&#95; / &#95;&#95;</p>
<p class="small">Copy Studio results. Do not guess counts from rounded percentages. Eight recordings create many overlapping windows; windows are not independent trials. This matrix measures file predictions, not servo actions.</p>
<p><b>Compared with our prediction:</b> &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</p>
</div>
</div>
<h2>Live action log · three attempts per gesture per partner = 18</h2>
<p class="small"><b>Each cell:</b> result C/M/W; first commanded label; onset-to-command seconds. C = one correct command within 6 s; M = no command; W = wrong/extra command. Sustain motion for 6 s, return to idle until rearmed. For M, write none / &gt;6 s. Do not repeat failures silently. Count ACTION lines, even if the horn is already at that angle.</p>
<table class="live small">
<colgroup><col style="width:16%"><col style="width:25%"><col style="width:25%"><col style="width:25%"><col style="width:9%"></colgroup>
<tr><th>Operator / intended</th><th>Round 1 · result / label / s</th><th>Round 2 · result / label / s</th><th>Round 3 · result / label / s</th><th>Notes*</th></tr>
<tr><td>A / wave → 0°</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td></tr>
<tr><td>A / updown → 90°</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td></tr>
<tr><td>A / circle → 180°</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td></tr>
<tr><td>B / wave → 0°</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td></tr>
<tr><td>B / updown → 90°</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td></tr>
<tr><td>B / circle → 180°</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95; / &#95;&#95;&#95;&#95; / &#95;&#95;&#95;</td><td>&#95;&#95;&#95;</td></tr>
</table>
<p class="small"><b>Totals:</b> C &#95;&#95; + M &#95;&#95; + W &#95;&#95; = &#95;&#95; completed / 18 planned. <b>*Interventions, extra/late actions, missing trials:</b> &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95; Both partners were in Training. Optional unseen volunteer results go in separate notes.</p>
<table class="small">
<tr><th>Idle test</th><th>Actual duration / unintended actions</th><th>Timing and implementation checks</th></tr>
<tr><td>Desk still (target 30 s)</td><td>&#95;&#95;&#95; s / &#95;&#95;&#95; actions</td><td rowspan="2">Printed processing: &#95;&#95;&#95;, &#95;&#95;&#95;, &#95;&#95;&#95; ms · Actual update interval: &#95;&#95;&#95; ms<br>Three observed onset-to-command times: &#95;&#95;&#95;, &#95;&#95;&#95;, &#95;&#95;&#95; s<br>Idle rearm checked □ · Timing gaps? &#95;&#95;&#95; · Two-score rule checked □</td></tr>
<tr><td>Held still (target 30 s)</td><td>&#95;&#95;&#95; s / &#95;&#95;&#95; actions</td></tr>
</table>
<p><b>One observed failure/limitation + new examples to collect later:</b> &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</p>
</section>

<section class="d3-sheet">
<h1>Day 3 · Explain your evidence <span class="small">3 / 3</span></h1>
<p><b>Team:</b> &#95;&#95;&#95;&#95;&#95; <b>Name A:</b> &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95; <b>Name B/helper:</b> &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</p>
<h2>Exit ticket · answer alone, then compare</h2>
<p class="small">Partners use separate A/B spaces. A solo student answers A; helper may answer B. Short sentences are enough.</p>
<table>
<colgroup><col style="width:34%"><col style="width:33%"><col style="width:33%"></colgroup>
<tr><th>Question</th><th>A · own answer</th><th>B · own answer</th></tr>
<tr><td>1. At 50 Hz, how many three-axis readings enter a two-second window? How many values?</td><td><div class="answer">&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</div></td><td><div class="answer">&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</div></td></tr>
<tr><td>2. Why must collection and inference use identical units and axis order?</td><td><div class="answer">&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</div></td><td><div class="answer">&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</div></td></tr>
<tr><td>3. Which confusion did you predict, and what happened in your measured results?</td><td><div class="answer">&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</div></td><td><div class="answer">&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</div></td></tr>
<tr><td>4. Why can a high-scoring prediction still be unfamiliar input?</td><td><div class="answer">&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</div></td><td><div class="answer">&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</div></td></tr>
<tr><td>5. How does trained idle differ from an anomaly?</td><td><div class="answer">&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</div></td><td><div class="answer">&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</div></td></tr>
<tr><td>6. Which second sensor could check your action on Day 6? What would it check?</td><td><div class="answer">&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</div></td><td><div class="answer">&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;</div></td></tr>
</table>
<h2>Team Day 6 combination choice · trainer confirms the rehearsed row</h2>
<table class="small">
<tr><th>Choose one</th><th>Input pins</th><th>Compatible output / condition</th></tr>
<tr><td>□ IMU + microphone</td><td>IMU41/42; mic1/47/21</td><td>Servo2 or buzzer14; no input moves.</td></tr>
<tr><td>□ IMU + ultrasonic</td><td>IMU41/42; TRIG47/ECHO21-divider</td><td>Servo2 or buzzer14.</td></tr>
<tr><td>□ Camera + ultrasonic</td><td>Camera connector; TRIG47/ECHO21-divider</td><td>Servo2 or buzzer14; verify PWM coexistence.</td></tr>
<tr><td>□ Camera + IMU</td><td>Camera connector; IMU41/42</td><td>Servo2 or buzzer14; verify combined firmware.</td></tr>
<tr><td>□ Camera + microphone</td><td>Camera connector; mic1/47/21</td><td>RGB48; trainer stretch until memory/timing verified.</td></tr>
<tr><td>□ Microphone + ultrasonic</td><td>Mic1/47/21; TRIG2/ECHO14-divider</td><td>RGB48; move both signals, remove LED2/servo2/buzzer14.</td></tr>
</table>
<p><b>Second-sensor check:</b> &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95; <b>Output:</b> &#95;&#95;&#95;&#95;&#95;&#95; <b>Old wires to remove/move:</b> &#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95;&#95; <b>Trainer:</b> &#95;&#95;&#95;&#95;</p>
<p class="small"><b>Hand in:</b> all 3 pages; saved dataset/manifest and model/build id; validation + sealed-Test results; C/M/W and idle counts; timing; limitation; six answers. Keep failures. Do not tune using the final Test. Pin fit still needs combined firmware rehearsal.</p>
</section>
