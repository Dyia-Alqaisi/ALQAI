<!-- Print A4 landscape, 100%, browser headers/footers off. Three pages per team. -->
<style>
@page { size: A4 landscape; margin: 9mm; }
.d5-sheet { font-family: Arial, sans-serif; color: #17263b; font-size: 9pt; line-height: 1.18; }
.d5-sheet * { box-sizing: border-box; }
.d5-sheet h1 { font-size: 16pt; margin: 0 0 2mm; }
.d5-sheet h2 { font-size: 11pt; margin: 2.5mm 0 1mm; }
.d5-sheet p { margin: 1mm 0; }
.d5-sheet table { border-collapse: collapse; width: 100%; margin: 1mm 0; table-layout: fixed; }
.d5-sheet th, .d5-sheet td { border: .2mm solid #8291a4; padding: 1.1mm 1.4mm; vertical-align: top; overflow-wrap: anywhere; }
.d5-sheet th { background: #edf2f7; text-align: left; }
.d5-sheet .small { font-size: 8pt; }
.d5-sheet .grid { display: grid; grid-template-columns: 1fr 1fr; gap: 4mm; }
.d5-sheet .answer { min-height: 12mm; border-bottom: .2mm solid #8291a4; }
.d5-sheet .cm td { height: 8mm; text-align: center; }
.d5-sheet .live td { height: 7mm; }
@media screen { .d5-sheet { max-width: 279mm; margin: 8mm auto; padding: 4mm; border: 1px solid #ddd; } }
@media print {
  .d5-sheet { break-after: page; page-break-after: always; }
  .d5-sheet:last-of-type { break-after: auto; page-break-after: auto; }
  .d5-sheet table, .d5-sheet tr { break-inside: avoid; }
  .d5-sheet th { print-color-adjust: exact; -webkit-print-color-adjust: exact; }
}
</style>

<section class="d5-sheet">
<h1>Day 5 · Camera check and data plan <span class="small">1 / 3</span></h1>
<p>Team: ________ &nbsp; Names: ______________________ / ______________________ &nbsp; Board/station: ____</p>
<div class="grid">
<div>
<h2>Lab 1 · Camera check (WHY: prove the input before any AI)</h2>
<table>
<tr><th style="width:60%">Check</th><th>✓ / note</th></tr>
<tr><td>Upload settings: ESP32S3 Dev Module, OPI PSRAM, 16MB, partition <b>16M Flash (3MB APP/9.9MB FATFS)</b></td><td></td></tr>
<tr><td>Serial Monitor closed before connecting the collector</td><td></td></tr>
<tr><td>Collector shows READY · 320 × 240 JPEG</td><td></td></tr>
<tr><td>One servo picture saved and <b>opened</b> from the file</td><td></td></tr>
<tr><td>Colours correct (red card looks red, blue looks blue)</td><td></td></tr>
<tr><td>Not upside-down, not mirrored</td><td></td></tr>
</table>
<h2>Privacy check (WHY: pictures are uploaded to the cloud)</h2>
<p>□ No faces or people &nbsp; □ No screens &nbsp; □ No papers with names &nbsp; □ Phones face-down</p>
</div>
<div>
<h2>Variety plan — the same for every class (WHY: avoid "white paper = servo")</h2>
<table>
<tr><th style="width:14%">Burst</th><th>Background</th><th>What changes between pictures</th></tr>
<tr><td>A</td><td>background 1: ________</td><td>turn the object</td></tr>
<tr><td>B</td><td>background 1</td><td>distance + position inside the square</td></tr>
<tr><td>C</td><td>background 2: ________</td><td>turn + distance</td></tr>
<tr><td>D</td><td>new light: ________</td><td>same kinds of changes</td></tr>
<tr><td>Test</td><td>new place / light: ________</td><td>10 new placements per class</td></tr>
</table>
<h2>Counts (from the collector)</h2>
<table>
<tr><th>Label</th><th>Training (target 40)</th><th>Test (target 10)</th><th>Discarded</th></tr>
<tr><td>servo</td><td></td><td></td><td></td></tr>
<tr><td>sonar</td><td></td><td></td><td></td></tr>
<tr><td>background</td><td></td><td></td><td></td></tr>
</table>
</div>
</div>
</section>

<section class="d5-sheet">
<h1>Day 5 · Training and Test result <span class="small">2 / 3</span></h1>
<div class="grid">
<div>
<h2>Impulse settings checked (WHY: the board must see what training saw)</h2>
<p>□ 96 × 96 &nbsp; □ Fit shortest axis &nbsp; □ RGB &nbsp; □ MobileNetV1 96×96 0.1 &nbsp; □ Test uploaded <b>as Test</b></p>
<h2>Validation confusion matrix (actual ↓ · predicted →)</h2>
<table class="cm">
<tr><th></th><th>servo</th><th>sonar</th><th>background</th></tr>
<tr><th>servo</th><td></td><td></td><td></td></tr>
<tr><th>sonar</th><td></td><td></td><td></td></tr>
<tr><th>background</th><td></td><td></td><td></td></tr>
</table>
<p>Which two classes are confused most? Why might that be? _______________________________</p>
<h2>Freeze, then Test ONCE</h2>
<p>□ Model frozen at ____:____ (no changes after this)</p>
</div>
<div>
<h2>Test result (INT8) — write the denominators</h2>
<table>
<tr><th>Class</th><th>Correct</th><th>Out of</th><th>Wrong as…</th></tr>
<tr><td>servo</td><td></td><td>10</td><td></td></tr>
<tr><td>sonar</td><td></td><td>10</td><td></td></tr>
<tr><td>background</td><td></td><td>10</td><td></td></tr>
<tr><th>Total</th><td></td><td>30</td><td></td></tr>
</table>
<p>Which mistake could turn the LED on <b>by mistake</b> (servo ≥ 0.80 twice live)? ______________________</p>
<h2>Deploy (Lab 3)</h2>
<table>
<tr><th style="width:60%">Check</th><th>Result</th></tr>
<tr><td>Startup completes with no STOP line; live scores appear</td><td></td></tr>
<tr><td>Known sample <b>k</b>: board score vs Studio score</td><td>board ____ / Studio ____</td></tr>
<tr><td>Live: servo → green, sonar → blue, empty → off (after <b>a</b>)</td><td></td></tr>
</table>
</div>
</div>
</section>

<section class="d5-sheet">
<h1>Day 5 · Measure, challenge, exit ticket <span class="small">3 / 3</span></h1>
<div class="grid">
<div>
<h2>Lab 4 · Timing (median of 10 cycles, from the <code>median10</code> line)</h2>
<table>
<tr><th>prepare ms</th><th>DSP ms</th><th>classify ms</th><th>total ms</th><th>internal free / PSRAM free after 1st inference</th></tr>
<tr class="live"><td></td><td></td><td></td><td></td><td></td></tr>
</table>
<p>The total does not include printing and the 100 ms pause. From showing the object to the light (phone stopwatch): ______ s</p>
<h2>Live trials (label correct? LED correct?)</h2>
<table class="live">
<tr><th>Condition</th><th>servo</th><th>sonar</th><th>background</th></tr>
<tr><td>New background · 3 placements each</td><td>__/3 · __/3</td><td>__/3 · __/3</td><td>__/3 · __/3</td></tr>
<tr><td>Other team's object · 3 tries each</td><td>__/3 · __/3</td><td>__/3 · __/3</td><td>—</td></tr>
<tr><td>Empty scene / unrelated objects · 3</td><td colspan="3">LED stayed off: __/3</td></tr>
</table>
<h2>One failure we saw (or "none in ___ tries") and what data to add</h2>
<div class="answer"></div>
</div>
<div>
<h2>Exit ticket (5 min, short answers)</h2>
<table>
<tr><td style="width:50%">1. Can our classifier find two servos? Why?</td><td></td></tr>
<tr><td>2. What does Fit shortest axis do to a 320 × 240 picture?</td><td></td></tr>
<tr><td>3. Why take Test pictures in a separate session?</td><td></td></tr>
<tr><td>4. Which time includes capture and crop?</td><td></td></tr>
<tr><td>5. When exactly is the LED green, and when is it off?</td><td></td></tr>
<tr><td>6. Our rule for photographing people? One limit of EmotionCam?</td><td></td></tr>
</table>
<h2>Day 6 idea: a second sense that could block a wrong action</h2>
<div class="answer"></div>
</div>
</div>
</section>
