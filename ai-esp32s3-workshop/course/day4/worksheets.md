<!-- Use an HTML-capable Markdown renderer that preserves this style block.
Print A4 landscape, 100%, browser headers/footers off. Three pages per team.
Raw HTML contains the complete printable document; do not print this comment. -->
<style>
@page { size: A4 landscape; margin: 9mm; }
.d4-sheet { font-family: Arial,sans-serif; color:#17263b; font-size:9pt; line-height:1.16; }
.d4-sheet * { box-sizing:border-box; }
.d4-sheet h1 { font-size:16pt; margin:0 0 2mm; }
.d4-sheet h2 { font-size:11pt; margin:2.5mm 0 1mm; }
.d4-sheet p { margin:1mm 0; }
.d4-sheet table { border-collapse:collapse; width:100%; table-layout:fixed; margin:1mm 0; }
.d4-sheet th,.d4-sheet td { border:.2mm solid #8291a4; padding:1mm 1.3mm; vertical-align:top; overflow-wrap:anywhere; }
.d4-sheet th { background:#edf2f7; text-align:left; }
.d4-sheet .small { font-size:8pt; }
.d4-sheet .grid { display:grid; grid-template-columns:1fr 1fr; gap:4mm; }
.d4-sheet .answer { min-height:13mm; }
.d4-sheet .map td { height:9mm; }
.d4-sheet:first-of-type { font-size:8pt; line-height:1.1; }
.d4-sheet:first-of-type h2 { margin:1.8mm 0 .8mm; }
.d4-sheet:first-of-type td,.d4-sheet:first-of-type th { padding:.7mm 1.1mm; }
.d4-sheet:first-of-type .map td { height:7mm; }
.d4-sheet .trials td { height:7mm; }
@media screen { .d4-sheet { max-width:279mm; margin:8mm auto; padding:4mm; border:1px solid #ddd; } }
@media print {
 .d4-sheet { break-after:page; page-break-after:always; padding-top:3mm; display:flow-root; }
 .d4-sheet:last-of-type { break-after:auto; page-break-after:auto; }
 .d4-sheet table,.d4-sheet tr { break-inside:avoid; }
 .d4-sheet th { print-color-adjust:exact; -webkit-print-color-adjust:exact; }
}
</style>

<section class="d4-sheet">
<h1>Day 4 · Hear, design, freeze <span class="small">1 / 3</span></h1>
<p><b>Team:</b> __________ <b>Date/session:</b> __________ <b>A:</b> __________________ <b>B/helper:</b> __________________ <b>Recorder:</b> ______________</p>
<h2>Lab A · Does the microphone react?</h2>
<p class="small">1. Power off, remove old wires, partner-check — <b>WHY:</b> each pin needs today's job. 2. Upload 01_mic_test, Monitor 115200 — <b>WHY:</b> inspect audio before AI. 3. Quiet 5 s → voice → quiet → clap, both partners — <b>WHY:</b> repeatable response beats random numbers. 4. If needed, run 02_mic_diagnose — <b>WHY:</b> inspect channels and stuck data. Record — <b>WHY:</b> preserve readiness evidence.</p>
<table><tr><th>Wiring / setup</th><th>Observed values or descriptions (units differ by sketch)</th><th>Decision</th></tr>
<tr><td>VDD 3V3 □ GND □ L/R GND □<br>SCK1 □ WS47 □ SD21 □<br>Old button/ultrasonic removed □<br>Servo2 / external LED2 removed □</td><td>A: quiet ______ voice ______ clap ______ back to quiet? ____<br>B: quiet ______ voice ______ clap ______ back to quiet? ____<br>Diagnostic used? ____ Left response ____ Right response ____<br>Stuck / persistent maximum / random in silence? ______________</td><td>Repeatable quiet/voice/quiet □<br>Left matches grounded L/R □<br>Trainer initials: ______<br>Problem/fix: __________________</td></tr></table>
<h2>Lab B · Working baseline</h2>
<p class="small">Open 03_voice_commands, set Tools, upload — <b>WHY:</b> load code and models. Read registration errors, then test every phrase — <b>WHY:</b> a printed requested list or Ready alone proves no acceptance. Check gate and timeout — <b>WHY:</b> action policy matters.</p>
<p>Core 3.3.8 □ OPI PSRAM □ 16MB □ ESP SR 16M □ Info debug □ Port/socket/CDC: __________________<br>Four actions checked □ Each partner WAKE→ACTION □ Silence→TIMEOUT, RGB stays □ No wake→no ACTION □ Second command needs new wake □</p>
<h2>Lab C · Four actions; one changed phrase or alias</h2>
<p class="small">1. Write the map — <b>WHY:</b> decide before editing. 2. Change one quoted phrase or add one alias — <b>WHY:</b> trace one change. 3. Upload and read registration errors — <b>WHY:</b> code can compile with a rejected phrase. 4. Check every phrase plus wake/timeout — <b>WHY:</b> protect the other actions and policy.</p>
<table class="map"><tr><th style="width:15%">Action ID</th><th style="width:44%">Final spoken phrase (one per action for Lab E)</th><th>Output</th><th>Phrase/action checked?</th></tr>
<tr><td>ACT_RED</td><td></td><td>RGB red</td><td>□</td></tr>
<tr><td>ACT_GREEN</td><td></td><td>RGB green</td><td>□</td></tr>
<tr><td>ACT_BLUE</td><td></td><td>RGB blue</td><td>□</td></tr>
<tr><td>ACT_OFF</td><td></td><td>RGB off</td><td>□</td></tr></table>
<p>Changed: old __________________________ → new __________________________ OR alias ____________________ → ID __________<br>Registration errors? __________ New phrase works? ____ All phrases checked? ____ RGB survives wake + timeout? ____ Version: ______________</p>
<h2>Lab D · Challenge notes and freeze at minute 145</h2>
<p class="small">1. Try noncommands, no-wake commands, noise and distance — <b>WHY:</b> test rejection. 2. Log the failed stage — <b>WHY:</b> choose a relevant fix. 3. Make one fully checked change, or keep baseline — <b>WHY:</b> unchecked edits are guesses. 4. Freeze — <b>WHY:</b> final attempts must assess one system.</p>
<table class="small"><tr><th>Challenge / distance / noise</th><th>WAKE / ACTION / TIMEOUT evidence</th><th>Stage / decision / recheck</th></tr>
<tr><td>Similar noncommand: __________________</td><td>__________________________________</td><td>__________________________________</td></tr>
<tr><td>No wake / unrelated / noise: ____________</td><td>__________________________________</td><td>__________________________________</td></tr>
<tr><td>Further / quieter: _____________________</td><td>__________________________________</td><td>__________________________________</td></tr></table>
<p class="small"><b>FREEZE:</b> time ______ firmware/file ID ____________________ □ team build □ prepared board (owner/version) ____________________<br>Final four phrases above □ Aliases saved □ Core/Tools above □ Mic ID ______ Mode: wake→one action □ other __________<br>Distance ______ cm (target 30) · Room/noise __________________ · Third speaker __________________ (not used in our tuning □)<br>Decision/change __________________________ Fully rechecked? ____ OR unchanged □ · Trainer ______ · No edits during Lab E □</p>
</section>

<section class="d4-sheet">
<h1>Day 4 · Lab E: 36 first attempts <span class="small">2 / 3</span></h1>
<p><b>Team:</b> ______ <b>Frozen version:</b> ______________ <b>A:</b> __________ <b>B/helper:</b> __________ <b>Third speaker:</b> __________ <b>Recorder:</b> __________</p>
<p class="small"><b>Budget:</b> setup 2 min; positives 12; no-wake 2; background 5; armed unrelated 3; calculate 4 = 28 min.<br>1. Confirm freeze/30 cm/room, start unarmed — <b>WHY:</b> same conditions. 2. Say “Hi ESP” once; wait up to 5 s after phrase ends — <b>WHY:</b> define a missed wake. If no wake, mark MW and do not say command. If listening, say assigned phrase once promptly; wait for ACTION or TIMEOUT — <b>WHY:</b> test both stages. 3. Record without retry/coaching; return to wake — <b>WHY:</b> preserve first-attempt evidence.</p>
<p class="small"><b>Each attempt cell:</b> wake Y/N · actual action (red/green/blue/off/none) · outcome C/MW/MC/W.<br><b>C</b> correct ACTION; <b>MW</b> no WAKE in 5 s; <b>MC</b> WAKE but no ACTION before TIMEOUT; <b>W</b> wrong ACTION. Count ACTION lines even if colour was already set. Extra/late events go in notes; keep failures. Every cell is one trial: 12 rows × 3 = 36. Phrases are the frozen map on page 1.</p>
<table class="trials"><colgroup><col style="width:18%"><col style="width:23%"><col style="width:23%"><col style="width:23%"><col style="width:13%"></colgroup>
<tr><th>Speaker / expected</th><th>Attempt 1 · wake / actual / result</th><th>Attempt 2 · wake / actual / result</th><th>Attempt 3 · wake / actual / result</th><th>Notes / extra events</th></tr>
<tr><td>A / red</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td></td></tr>
<tr><td>A / green</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td></td></tr>
<tr><td>A / blue</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td></td></tr>
<tr><td>A / off</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td></td></tr>
<tr><td>B / red</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td></td></tr>
<tr><td>B / green</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td></td></tr>
<tr><td>B / blue</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td></td></tr>
<tr><td>B / off</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td></td></tr>
<tr><td>Third / red</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td></td></tr>
<tr><td>Third / green</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td></td></tr>
<tr><td>Third / blue</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td></td></tr>
<tr><td>Third / off</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td>___ / ______ / ___</td><td></td></tr>
</table>
<h2>Traps · quiet when no valid request is made</h2>
<p class="small">Start each no-wake trial unarmed — <b>WHY:</b> test the gate. Observe background continuously without deliberate wake/command phrases — <b>WHY:</b> measure spontaneous activation. Arm then say unrelated speech, waiting for timeout between trials — <b>WHY:</b> test rejection after wake. Record actual events/duration — <b>WHY:</b> retain a valid denominator.</p>
<table class="small"><tr><th style="width:22%">Test</th><th>Trial 1</th><th>Trial 2</th><th>Trial 3</th><th>Trial 4</th><th>Trial 5</th></tr>
<tr><td>Command without wake<br>Write phrase / ACTION count</td><td>_______ / ___</td><td>_______ / ___</td><td>_______ / ___</td><td>_______ / ___</td><td>_______ / ___</td></tr>
<tr><td>Wake + unrelated sentence<br>Write armed Y/N / ACTION count</td><td>___ / ___</td><td>___ / ___</td><td>___ / ___</td><td>___ / ___</td><td>___ / ___</td></tr></table>
<p class="small">Unrelated sentences / notes: _____________________________________________________________________________________<br>Background start ______ end ______ actual duration ______ min (target 5) · Noise/conditions ___________________________<br>Unwanted WAKE count ______ · Unwanted ACTION count ______ · Event times/actions _________________________________<br>Neighbour target phrases, resets, extra/late actions, missing trials or other interventions: ___________________________________<br>Failed to arm? Record it; use actual armed windows on page 3. Deliberate neighbour wake+command is separate cross-activation evidence.</p>
</section>

<section class="d4-sheet">
<h1>Day 4 · Report and explain <span class="small">3 / 3</span></h1>
<p><b>Team:</b> ______ <b>A:</b> __________________ <b>B/helper:</b> __________________ <b>Frozen version:</b> __________________</p>
<h2>Results · count, then divide — WHY: an average can hide a weak speaker or action</h2>
<p class="small">C ____ + MW ____ + MC ____ + W ____ = ____ completed / 36 planned. No action = MW + MC = ____. Successful wake = C + MC + W = ____.<br>Use /36 only for a completed 36-trial test. Otherwise use actual completed counts and mark incomplete. Undefined denominator 0 → N/A.</p>
<div class="grid">
<table class="small"><tr><th>Overall measure</th><th>Actual fraction / result</th></tr>
<tr><td>Correct action</td><td>____ / 36 = ____ %</td></tr>
<tr><td>No action (end-to-end false reject)</td><td>(MW + MC) ____ / 36 = ____ %</td></tr>
<tr><td>Wrong action</td><td>____ / 36 = ____ %</td></tr>
<tr><td>Wake-stage miss</td><td>MW ____ / 36 = ____ %</td></tr>
<tr><td>Command-stage miss</td><td>MC ____ / successful wakes ____ = ____ %</td></tr>
</table>
<table class="small"><tr><th>Correct actions by group</th><th>Correct / completed (planned)</th></tr>
<tr><td>Speaker A / B / third</td><td>___/___ (12) · ___/___ (12) · ___/___ (12)</td></tr>
<tr><td>Red / green</td><td>___/___ (9) · ___/___ (9)</td></tr>
<tr><td>Blue / off</td><td>___/___ (9) · ___/___ (9)</td></tr>
<tr><td>Background: false wakes / false actions</td><td>___ wakes / ___ min · ___ actions / ___ min</td></tr>
<tr><td>No-wake / armed-invalid unwanted actions</td><td>___ actions / ___ trials (5 planned)<br>___ actions / ___ armed windows (5 planned)</td></tr>
</table>
</div>
<p class="small"><b>Arithmetic check:</b> group correct totals equal overall C □ Outcome totals equal completed attempts □ Trap counts kept separate □<br><b>Example:</b> C31 + MW2 + MC2 + W1 = 36; correct 31/36 = 86.1%; no action 4/36 = 11.1%; command misses 2/34 = 5.9%.<br>Zero observed false actions in five minutes does not mean “never.” Our limit, supported by a count/condition: __________________________________</p>
<h2>Exit ticket · answer alone, then compare — WHY: explain your own design and evidence</h2>
<table><colgroup><col style="width:36%"><col style="width:32%"><col style="width:32%"></colgroup>
<tr><th>Question</th><th>A · own answer</th><th>B/helper · own answer</th></tr>
<tr><td>1. What did we train on Day 3, and what are we using on Day 4?</td><td class="answer"></td><td class="answer"></td></tr>
<tr><td>2. What is the difference between a wake word, VAD and a command?</td><td class="answer"></td><td class="answer"></td></tr>
<tr><td>3. Why capture in 32-bit words but deliver 16-bit samples to ESP-SR?</td><td class="answer"></td><td class="answer"></td></tr>
<tr><td>4. Why include unrelated speech and noise in testing?</td><td class="answer"></td><td class="answer"></td></tr>
<tr><td>5. Four of 20 valid attempts were missed; two unwanted actions in five minutes. Report both with denominators.</td><td class="answer"></td><td class="answer"></td></tr>
<tr><td>6. After command or timeout, what happens? What could a second sensor check before action?</td><td class="answer"></td><td class="answer"></td></tr>
</table>
<p class="small"><b>Day 6 rule:</b> If __________________________ and __________________________, allow __________________________.<br><b>Hand in:</b> three pages + frozen sketch/map + settings/wiring record + one limitation + sensor proposal. Evidence: □ team □ prepared board □ recorded demo. Keep failed and incomplete trials.</p>
</section>
