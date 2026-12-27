<!-- Print A4 landscape, 100%, browser headers/footers off. Three pages per team + one rubric page for the trainer. -->
<style>
@page { size: A4 landscape; margin: 9mm; }
.d6-sheet { font-family: Arial, sans-serif; color: #17263b; font-size: 9pt; line-height: 1.18; }
.d6-sheet * { box-sizing: border-box; }
.d6-sheet h1 { font-size: 16pt; margin: 0 0 2mm; }
.d6-sheet h2 { font-size: 11pt; margin: 2.5mm 0 1mm; }
.d6-sheet p { margin: 1mm 0; }
.d6-sheet table { border-collapse: collapse; width: 100%; margin: 1mm 0; table-layout: fixed; }
.d6-sheet th, .d6-sheet td { border: .2mm solid #8291a4; padding: 1mm 1.3mm; vertical-align: top; overflow-wrap: anywhere; }
.d6-sheet th { background: #edf2f7; text-align: left; }
.d6-sheet .small { font-size: 8pt; }
.d6-sheet .grid { display: grid; grid-template-columns: 1fr 1fr; gap: 4mm; }
.d6-sheet .answer { min-height: 11mm; border-bottom: .2mm solid #8291a4; }
.d6-sheet .runs td { height: 5.6mm; font-size: 8pt; }
@media screen { .d6-sheet { max-width: 279mm; margin: 8mm auto; padding: 4mm; border: 1px solid #ddd; } }
@media print {
  .d6-sheet { break-after: page; page-break-after: always; }
  .d6-sheet:last-of-type { break-after: auto; page-break-after: auto; }
  .d6-sheet table, .d6-sheet tr { break-inside: avoid; }
  .d6-sheet th { print-color-adjust: exact; -webkit-print-color-adjust: exact; }
}
</style>

<section class="d6-sheet">
<h1>Day 6 · Design sheet and input checks <span class="small">1 / 3</span></h1>
<p>Team: ________ &nbsp; Names: ______________________ / ______________________ &nbsp; Build: □ F3 gesture + sonar &nbsp; □ F1 camera + sonar</p>
<div class="grid">
<div>
<h2>Design (WHY: decide before touching wires)</h2>
<table>
<tr><th style="width:42%">Question</th><th>Our answer</th></tr>
<tr><td>Sense A (AI) and target</td><td></td></tr>
<tr><td>Sense B (permission) and threshold</td><td>sonar · near &lt; ____ cm</td></tr>
<tr><td>Action</td><td></td></tr>
<tr><td>What does B <b>block</b>?</td><td></td></tr>
<tr><td>One limit we expect</td><td></td></tr>
<tr><td>Trainer approval</td><td></td></tr>
</table>
<p class="small">Our sentence: "The model asks for an action. The distance sensor decides whether it is allowed now."</p>
</div>
<div>
<h2>Lab 1 · Each sense alone (WHY: fusion cannot repair a broken sensor)</h2>
<table>
<tr><th style="width:55%">Check (send d)</th><th>Reading / ✓</th></tr>
<tr><td>Hand at 10 cm → near</td><td>____ cm</td></tr>
<tr><td>Hand at 60 cm → far</td><td>____ cm</td></tr>
<tr><td>Aim away from everything close → <b>far or no-echo</b> (never near!)</td><td></td></tr>
<tr><td>Model lines appear and change</td><td></td></tr>
</table>
<h2>Labs 2–4 · Behaviour checks</h2>
<table>
<tr><th style="width:55%">Case</th><th>Baseline (b)</th><th>Fusion (f)</th></tr>
<tr><td>Target + near</td><td></td><td></td></tr>
<tr><td>Target + far</td><td></td><td></td></tr>
<tr><td>Other / idle + near</td><td></td><td></td></tr>
<tr><td>Target + no echo</td><td></td><td></td></tr>
<tr><td>Target kept going after an action</td><td></td><td></td></tr>
</table>
<p><b>Frozen at minute 95:</b> target ______ · NEAR_CM ____ · response window ____ s · sketch ______</p>
</div>
</div>
</section>

<section class="d6-sheet">
<h1>Day 6 · Trial sheet — 20 runs per mode <span class="small">2 / 3</span></h1>
<p>After the break send <b>a</b>. Before every run: select b or f, reach neutral (F3 idle twice · F1 background twice), then start the fixed window. Record A if any ACTION happens in the window, even after BLOCKED. Write the expected result <b>before</b> each run. Alternate modes (b, f, f, b, …). One try per run, no retries. Recorder ≠ operator. Result: A = ACTION, B = BLOCKED, – = nothing. Extra repeated actions → last column.</p>
<table class="runs">
<tr><th style="width:5%">#</th><th style="width:27%">Condition</th><th style="width:10%">Expected</th><th style="width:10%">Baseline result</th><th style="width:10%">Fusion result</th><th style="width:14%">Distance shown (b / f)</th><th>Notes / extra actions</th></tr>
<tr><td>1</td><td>target · near</td><td>act</td><td></td><td></td><td></td><td></td></tr>
<tr><td>2</td><td>target · near</td><td>act</td><td></td><td></td><td></td><td></td></tr>
<tr><td>3</td><td>target · near</td><td>act</td><td></td><td></td><td></td><td></td></tr>
<tr><td>4</td><td>target · near</td><td>act</td><td></td><td></td><td></td><td></td></tr>
<tr><td>5</td><td>target · near</td><td>act</td><td></td><td></td><td></td><td></td></tr>
<tr><td>6</td><td>target · near</td><td>act</td><td></td><td></td><td></td><td></td></tr>
<tr><td>7</td><td>target · near</td><td>act</td><td></td><td></td><td></td><td></td></tr>
<tr><td>8</td><td>target · near</td><td>act</td><td></td><td></td><td></td><td></td></tr>
<tr><td>9</td><td>target · far</td><td>no</td><td></td><td></td><td></td><td></td></tr>
<tr><td>10</td><td>target · far</td><td>no</td><td></td><td></td><td></td><td></td></tr>
<tr><td>11</td><td>target · far</td><td>no</td><td></td><td></td><td></td><td></td></tr>
<tr><td>12</td><td>target · far</td><td>no</td><td></td><td></td><td></td><td></td></tr>
<tr><td>13</td><td>other / idle · near</td><td>no</td><td></td><td></td><td></td><td></td></tr>
<tr><td>14</td><td>other / idle · near</td><td>no</td><td></td><td></td><td></td><td></td></tr>
<tr><td>15</td><td>other / idle · near</td><td>no</td><td></td><td></td><td></td><td></td></tr>
<tr><td>16</td><td>other / idle · near</td><td>no</td><td></td><td></td><td></td><td></td></tr>
<tr><td>17</td><td>other / idle · far</td><td>no</td><td></td><td></td><td></td><td></td></tr>
<tr><td>18</td><td>other / idle · far</td><td>no</td><td></td><td></td><td></td><td></td></tr>
<tr><td>19</td><td>other / idle · far</td><td>no</td><td></td><td></td><td></td><td></td></tr>
<tr><td>20</td><td>other / idle · far</td><td>no</td><td></td><td></td><td></td><td></td></tr>
</table>
<table>
<tr><th>Measure</th><th>Baseline</th><th>Fusion</th></tr>
<tr><td>False actions (should not act: runs 9–20; full test = 12, short test = 6)</td><td>____ / ____</td><td>____ / ____</td></tr>
<tr><td>Misses (should act: runs 1–8; full test = 8, short test = 4)</td><td>____ / ____</td><td>____ / ____</td></tr>
<tr><td>Successful actions</td><td>____ / ____</td><td>____ / ____</td></tr>
</table>
</section>

<section class="d6-sheet">
<h1>Day 6 · Demo card <span class="small">3 / 3</span></h1>
<div class="grid">
<div>
<h2>30 s · Purpose and rule</h2><div class="answer"></div>
<h2>60 s · Allowed case and blocked case we will show</h2><div class="answer"></div><div class="answer"></div>
<h2>60 s · Our result (with denominators)</h2>
<p>"In our test, the gate changed false actions from ____/____ to ____/____. Misses went from ____/____ to ____/____."</p>
<h2>30 s · One limit and the next improvement (with the data it needs)</h2><div class="answer"></div>
</div>
<div>
<h2>Reflection (each student, one sentence)</h2>
<p>Most useful lesson of the six days:</p><div class="answer"></div><div class="answer"></div>
<h2>Which failure would you test next?</h2><div class="answer"></div>
</div>
</div>
</section>

<section class="d6-sheet">
<h1>Day 6 · Demo rubric (trainer) <span class="small">score 0–2 each, total 8</span></h1>
<table>
<tr><th style="width:16%">Team</th><th>Clear decision<br><span class="small">explains when it acts and what B blocks</span></th><th>Working behaviour<br><span class="small">allowed AND blocked action shown</span></th><th>Honest testing<br><span class="small">both modes, false actions + misses, denominators</span></th><th>Explanation + limit<br><span class="small">result, one limit, sensible improvement</span></th><th style="width:9%">Total /8</th></tr>
<tr><td style="height:15mm">1</td><td></td><td></td><td></td><td></td><td></td></tr>
<tr><td style="height:15mm">2</td><td></td><td></td><td></td><td></td><td></td></tr>
<tr><td style="height:15mm">3</td><td></td><td></td><td></td><td></td><td></td></tr>
<tr><td style="height:15mm">4</td><td></td><td></td><td></td><td></td><td></td></tr>
<tr><td style="height:15mm">5</td><td></td><td></td><td></td><td></td><td></td></tr>
<tr><td style="height:15mm">6</td><td></td><td></td><td></td><td></td><td></td></tr>
<tr><td style="height:15mm">7</td><td></td><td></td><td></td><td></td><td></td></tr>
</table>
<p class="small">No extra points for more sensors, a bigger model or a moving motor.</p>
</section>
