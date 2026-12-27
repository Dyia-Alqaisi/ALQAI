# Edge AI on the ESP32-S3 — course plan (all 6 days)

18 hours: 6 days × 3 h, 10-minute break each day. Up to 15 students in 7 teams (six pairs and one team of three). English, no prior knowledge.
Board: Freenove ESP32-S3-WROOM camera board (N16R8). Arduino core 3.3.8 for all six days.

Why this order: a rule written by hand (Day 1) → learning from examples (Day 2) → a small model on motion data (Day 3) → a ready speech model (Day 4) → a bigger model on pictures (Day 5) → two senses together (Day 6).

## Day 1 — Edge AI + your first microcontroller
**Students leave with:** a parking alarm with a hand-written rule.

1. Edge AI and your first microcontroller
2. What is AI?
3. Rules vs learning
4. Training and inference
5. Cloud, Edge, Hybrid AI
6. Why choose the edge?
7. A prediction can be wrong
8. Six-day journey
9. Today's plan
10. Sense, Think, Act
11. What is a microcontroller?
12. Meet the board
13. Pins
14. Voltage, current, resistance
15. Safety
16. Breadboard
17. Anatomy of a sketch
18. Upload and Serial Monitor
19. Lab 1 Blink
20. Read a button
21. Lab 2 Button
22. Break
23. How sound measures distance
24. Voltage divider
25. Lab 3 wiring
26. Lab 3 code
27. Decision table
28. Buzzer
29. Lab 4 Parking alarm
30. When would learning help?
31. Quiz
32. Next: Day 2

## Day 2 — How machines learn
**Students leave with:** an image model trained in the browser, tested and improved.

1. How machines learn from examples
2. Recap: a rule we wrote
3. Write a rule for a wave
4. A model that learned
5. Today's plan
6. Be the learner: training cards
7. Be the learner: hidden test
8. Name what we did
9. You be the trainer
10. The computer trains
11. Practice, mock, final
12. Prepare the experiment
13. Lab A: build
14. Break
15. Accuracy
16. Confusion matrix
17. Lab B: break it
18. Why models fail
19. Memorising vs understanding
20. What a mistake costs
21. Lab C: repair and final test
22. Inside the classifier
23. Motion as numbers
24. Edge Impulse pipeline
25. Exit ticket
26. Next: Day 3

## Day 3 — Motion AI: gestures on the chip
**Students leave with:** their own gesture model moving a servo.

1. Motion AI: teach your board to recognise movement
2. Today's goal
3. What is an IMU
4. Gravity
5. I2C
6. Wiring
7. Lab A: connect
8. Are the numbers right
9. A gesture is a pattern in time
10. The window
11. Four classes
12. Record the variety
13. Training and test
14. Lab B: collect
15. Break
16. Features
17. Lab C: train
18. 4x4 confusion matrix
19. Will it fit?
20. To the chip
21. Same settings
22. Lab D: deploy
23. When to act
24. Lab E: final test
25. Anomaly
26. Exit ticket
27. Next: sound

## Day 4 — Sound AI: an offline voice controller
**Students leave with:** a voice controller that works without internet, measured honestly.

1. Cover
2. Demo
3. Pre-trained
4. Samples
5. I2S
6. Wiring
7. Lab A: hear
8. Signal check
9. Spectrogram
10. Train our own?
11. Pipeline
12. Settings
13. Lab B: deploy
14. Break
15. Wake then command
16. One action per wake
17. Command map
18. Lab C: customise
19. Kinds of result
20. Test protocol
21. Lab D: challenge
22. Freeze
23. Lab E: evaluate
24. Report results
25. Limits
26. Exit ticket
27. Next: vision

## Day 5 — Vision AI: recognise objects on the chip
**Students leave with:** their own three-class image model running on the board.

1. Cover
2. Demo
3. Pixels
4. Crop and resize
5. Transfer learning
6. Classify vs detect
7. The camera
8. Lab 1: camera check
9. Classes
10. Responsible data
11. Variety
12. Splits
13. Lab 2A: collect
14. Impulse
15. Lab 2B: train
16. Break
17. Results
18. Export
19. Known sample
20. Match the input
21. Lab 3: deploy
22. LED rule
23. Lab 4: measure + swap
24. FOMO demo
25. EmotionCam
26. Exit ticket
27. Next: project day

## Day 6 — Two senses, one decision + demo day
**Students leave with:** an AI decision that needs permission from the distance sensor, shown in a 3-minute demo.

1. Cover
2. One sense fails
3. Toolbox
4. Prediction → action
5. AND rule
6. Simulator
7. Sequence
8. Veto + expiry
9. Trade-off
10. Choose a build
11. Design sheet
12. Wiring
13. Lab 1: inputs
14. Lab 2: model
15. Lab 3: permission
16. Fresh + ready
17. Lab 4: failures
18. Freeze + break
19. Fair comparison
20. Trial matrix
21. Lab 5: run + record
22. Results
23. Explain
24. Demo card
25. Team demos
26. Next build
