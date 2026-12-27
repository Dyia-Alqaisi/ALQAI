// Day 3 · Sketch 03 — Gesture → servo (the model runs ON the chip, no Wi-Fi)
//
// BEFORE YOU COMPILE
//  1. Edge Impulse → Deployment → Arduino library → Build → download the ZIP.
//  2. Arduino IDE → Sketch → Include Library → Add .ZIP Library… → pick that ZIP.
//  3. Check the #include below. If your Edge Impulse project is called
//     "gesture", the file is gesture_inferencing.h. Otherwise use the name
//     shown in File → Examples → <your library>.
//  The first compile of the library is slow (5–15 min). Do not cancel it.
//
// WHAT IT DOES
//  A small background task reads the MPU6050 exactly like 02_imu_stream
//  (50 Hz, ±4 g, m/s², order X-Y-Z) and keeps the last 2 seconds.
//  Every 0.5 s (the target; the printed ms shows the model's thinking time) the main loop asks the model "which gesture is this?"
//  and moves the servo — but only when the rule below says so.
//  WHY a separate task: the model needs some milliseconds to think. While it
//  thinks, the task keeps reading every 20 ms. If a reading fails or misses its slot,
//  we start a fresh window and ignore the result that was being computed.
//
// THE ACTION RULE (same as the "policy" slide)
//  1. SURE  : a prediction counts only if its score is at least 0.80 (a lower score clears the count).
//  2. TWICE : two counted predictions in a row must name the same gesture.
//  3. READY : after one action, wait for "idle" (also sure, twice) before the next.
//
// Wiring: MPU6050 SDA→41, SCL→42, VCC→3V3, GND→GND (AD0 low → address 0x68).
//         Servo signal (orange)→GPIO2, red→5V, brown→GND.  Onboard RGB LED = GPIO48.
// LED:    blue = ready · amber = latest score below 0.80 · green = acted, waiting for idle · red = stopped (wrong model/sensor).
#include <gesture_inferencing.h>        // <-- your library name
#include <Wire.h>
#include <ESP32Servo.h>

// ---- must match how the training data was collected (02_imu_stream) ----
const int SDA_PIN = 41, SCL_PIN = 42;
const uint8_t MPU = 0x68;
const float G = 9.80665f, LSB_PER_G = 8192.0f;      // ±4 g → 8192 counts per g
const uint32_t PERIOD_MS = 20;                      // 50 Hz

// ---- action rule (WHY: a model is sometimes wrong; a motor should not twitch) ----
const float SURE  = 0.80f;         // rule 1
const int   AGREE = 2;             // rule 2
const char *IDLE_LABEL = "idle";   // rule 3: the "do nothing" class gets the servo ready again
const int   SERVO_PIN = 2, RGB_PIN = 48;
const int   STEP_SAMPLES = 25;     // 25 × 20 ms = ask the model every 0.5 s

// ---- the 2-second window ----
const size_t F = EI_CLASSIFIER_RAW_SAMPLES_PER_FRAME;          // values per reading (3)
const size_t W = EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE;           // values per window (300)
const size_t N = W / F;                                        // readings per window (100)
static float ring[W];                  // written by the sampling task (oldest values overwritten)
static float window_buf[W];            // copy, in time order, given to the model
static volatile uint32_t total = 0;    // readings stored since the last restart
static volatile uint32_t restarts = 0; // counts sensor errors that restarted the window
static portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;

Servo servo;

void rgb(uint8_t r, uint8_t g, uint8_t b) {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  rgbLedWrite(RGB_PIN, r, g, b);
#else
  neopixelWrite(RGB_PIN, r, g, b);
#endif
}

void writeReg(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(MPU); Wire.write(reg); Wire.write(val); Wire.endTransmission();
}

bool readAccel(float &ax, float &ay, float &az) {
  Wire.beginTransmission(MPU); Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(MPU, (uint8_t)6) != 6) return false;
  int16_t raw[3];                              // X, Y, Z
  for (int i = 0; i < 3; i++) {
    uint8_t high = Wire.read(), low = Wire.read();   // separate steps: high byte first, then low byte
    raw[i] = (int16_t)((high << 8) | low);
  }
  ax = raw[0] / LSB_PER_G * G; ay = raw[1] / LSB_PER_G * G; az = raw[2] / LSB_PER_G * G;
  return true;
}

// SENSE — a background task aims to read every 20 ms, even while the model is thinking.
// If a reading fails or misses its slot (more than 5 ms early/late), we start a fresh window:
// a window with uneven spacing would not look like the training data.
void samplingTask(void *) {
  TickType_t wake = xTaskGetTickCount();
  uint32_t lastUs = 0;
  for (;;) {
    vTaskDelayUntil(&wake, pdMS_TO_TICKS(PERIOD_MS));
    uint32_t now = micros();
    float a[3];
    bool ok = readAccel(a[0], a[1], a[2]);
    uint32_t took = micros() - now;                                           // the read itself must be quick
    bool onTime = took <= 5000 && (lastUs == 0 || (uint32_t)(now - lastUs - 15000) <= 10000);   // 15–25 ms apart
    lastUs = now;
    portENTER_CRITICAL(&lock);
    if (ok && onTime) {
      float *dst = &ring[(total % N) * F];
      for (size_t i = 0; i < F; i++) dst[i] = (i < 3) ? a[i] : 0.0f;
      total++;
    } else {
      total = 0; restarts++;
    }
    portEXIT_CRITICAL(&lock);
    if (!ok || !onTime) { wake = xTaskGetTickCount(); lastUs = 0; }   // new schedule from now
  }
}

// Which servo angle for which gesture? Students edit this table.
int angleFor(const char *label) {
  if (strcmp(label, "wave") == 0)   return 0;
  if (strcmp(label, "updown") == 0) return 90;
  if (strcmp(label, "circle") == 0) return 180;
  return -1;                                   // any other label → no action
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  Wire.begin(SDA_PIN, SCL_PIN, 400000);
  Wire.setTimeOut(10);    // ms: a stuck read must not block longer than half a sampling slot
  writeReg(0x6B, 0x01);   // wake up, gyro clock
  writeReg(0x1A, 0x04);   // ~21 Hz low-pass (same as 02)
  writeReg(0x1C, 0x08);   // ±4 g (same as 02)
  servo.setPeriodHertz(50);
  servo.attach(SERVO_PIN, 500, 2400);
  servo.write(90);
  rgb(0, 0, 20);

  Serial.printf("# model: %d values per window, %d readings x %d axes, %.0f ms per reading, %d labels\n",
                (int)W, (int)N, (int)F, (float)EI_CLASSIFIER_INTERVAL_MS, EI_CLASSIFIER_LABEL_COUNT);
  bool bad = false;
  uint8_t range = 0xFF;
  Wire.beginTransmission(MPU); Wire.write(0x1C);
  if (Wire.endTransmission(false) == 0 && Wire.requestFrom(MPU, (uint8_t)1) == 1) range = Wire.read();
  if (range != 0x08) { Serial.println("# STOP: MPU6050 did not accept the ±4 g setting. Check wiring, run 01_i2c_scan."); bad = true; }
  if (W != 300 || N != 100) { Serial.println("# STOP: model window is not 2 s × 50 Hz (100 readings, 300 values)."); bad = true; }
  if (EI_CLASSIFIER_LABEL_COUNT != 4) { Serial.println("# STOP: the model must have 4 labels: wave, updown, circle, idle."); bad = true; }
  if (F != 3) { Serial.println("# STOP: this model does not expect 3 axes (accX, accY, accZ)."); bad = true; }
  if (EI_CLASSIFIER_INTERVAL_MS < 19 || EI_CLASSIFIER_INTERVAL_MS > 21) {
    Serial.println("# STOP: this model was not trained at 50 Hz. Collection and chip must match."); bad = true;
  }
  if (bad) { rgb(30, 0, 0); while (true) delay(1000); }   // red: fix the model, do not guess

  if (xTaskCreatePinnedToCore(samplingTask, "imu", 4096, nullptr, 2, nullptr, 0) != pdPASS) {
    Serial.println("# STOP: could not start the sampling task"); rgb(30, 0, 0); while (true) delay(1000);
  }
  Serial.println("# ready: filling the first 2 s window...");
}

void loop() {
  static uint32_t lastRun = 0, seenRestarts = 0;
  static int streakLabel = -1, streak = 0;
  static bool armed = true;

  // Wait until the window is full and 25 new readings arrived; copy it in ONE locked step,
  // oldest reading first, exactly like a training window.
  uint32_t t, r;
  bool ready;
  portENTER_CRITICAL(&lock);
  t = total; r = restarts;
  if (r != seenRestarts) lastRun = 0;
  ready = t >= N && t - lastRun >= (uint32_t)STEP_SAMPLES;
  if (ready) {
    size_t start = t % N;
    for (size_t i = 0; i < N; i++)
      memcpy(&window_buf[i * F], &ring[((start + i) % N) * F], F * sizeof(float));
  }
  portEXIT_CRITICAL(&lock);
  if (r != seenRestarts) {                       // missed/failed reading: forget the streak too
    seenRestarts = r; streak = 0; streakLabel = -1;
    Serial.println("# reading missed or failed: fresh window (repeats? check the 4 wires)");
  }
  if (!ready) { delay(2); return; }
  lastRun = t;

  // THINK — run the model on the last 2 seconds
  signal_t signal;
  numpy::signal_from_buffer(window_buf, W, &signal);
  ei_impulse_result_t result = {0};
  uint32_t t0 = millis();
  EI_IMPULSE_ERROR e = run_classifier(&signal, &result, false);
  uint32_t ms = millis() - t0;
  portENTER_CRITICAL(&lock); uint32_t r2 = restarts; portEXIT_CRITICAL(&lock);
  if (e != EI_IMPULSE_OK || r2 != r) {           // error, or the window broke while thinking: ignore
    streak = 0; streakLabel = -1;
    Serial.println(e != EI_IMPULSE_OK ? "# model error: result ignored" : "# window broke during thinking: result ignored");
    return;
  }

  static bool labelsChecked = false;            // once: are the labels exactly our four?
  if (!labelsChecked) {
    const char *want[4] = {"circle", "idle", "updown", "wave"};
    int seen = 0;                                // one bit per required label: duplicates cannot fill a gap
    for (size_t i = 0; i < EI_CLASSIFIER_LABEL_COUNT; i++)
      for (int k = 0; k < 4; k++) if (strcmp(result.classification[i].label, want[k]) == 0) seen |= 1 << k;
    if (seen != 0x0F) {
      Serial.println("# STOP: labels must be exactly wave, updown, circle, idle (same spelling as the file names).");
      rgb(30, 0, 0); while (true) delay(1000);
    }
    labelsChecked = true;
  }

  // A broken result (not a number between 0 and 1) must never move the servo.
  bool broken = false;
  for (size_t i = 0; i < EI_CLASSIFIER_LABEL_COUNT; i++) {
    float v = result.classification[i].value;
    if (!(v >= 0.0f && v <= 1.01f)) broken = true;     // also true for NaN
  }
  if (broken) { Serial.println("# invalid scores: ignored"); streak = 0; streakLabel = -1; rgb(25, 12, 0); return; }

  size_t best = 0;
  for (size_t i = 1; i < EI_CLASSIFIER_LABEL_COUNT; i++)
    if (result.classification[i].value > result.classification[best].value) best = i;
  const char *label = result.classification[best].label;
  float conf = result.classification[best].value;

  Serial.printf("%-7s %.2f |", label, conf);
  for (size_t i = 0; i < EI_CLASSIFIER_LABEL_COUNT; i++)
    Serial.printf(" %s %.2f", result.classification[i].label, result.classification[i].value);
#if EI_CLASSIFIER_HAS_ANOMALY
  Serial.printf(" | anomaly %.2f", result.anomaly);
#endif
  Serial.printf(" | %lu ms\n", (unsigned long)ms);

  // ACT — rule 1: sure?
  if (conf < SURE) { streak = 0; streakLabel = -1; rgb(25, 12, 0); return; }   // amber, do nothing
  if (armed) rgb(0, 0, 20); else rgb(0, 30, 0);  // blue = ready, green = acted, waiting for idle
  // rule 2: the same sure answer twice in a row?
  streak = ((int)best == streakLabel) ? streak + 1 : 1;
  streakLabel = (int)best;
  if (streak < AGREE) return;

  // rule 3: idle gets ready; a gesture acts only when ready
  if (strcmp(label, IDLE_LABEL) == 0) {
    if (!armed) Serial.println("# idle: ready for the next gesture");
    armed = true; rgb(0, 0, 20); return;
  }
  if (!armed) return;                            // already acted: waiting for idle
  int a = angleFor(label);
  if (a < 0) return;
  servo.write(a);
  rgb(0, 30, 0);
  Serial.printf(">>> ACTION: %s -> servo %d deg\n", label, a);
  armed = false;
}
