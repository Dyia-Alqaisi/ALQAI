// Day 6 · sonar_gate.h — the second sense: "is the target near enough, RIGHT NOW?"
//
// WHY a separate file: both Day 6 templates use the same distance rule.
// Arduino compiles only the sketch folder, so a copy of this file sits in each
// sketch folder. Change all copies together (code/common is the master copy).
//
// HOW IT MEASURES (HC-SR04, Day 1 wiring: TRIG 47, ECHO 21 through the voltage divider)
//  - A small task sends a 10 µs trigger pulse every 100 ms.
//  - An interrupt notes when ECHO goes HIGH and LOW. No pulseIn(), no busy waiting:
//    WHY: busy waiting would steal time from the 50 Hz IMU readings or the camera.
//  - distance (cm) = echo time (µs) / 58     (the usual HC-SR04 rule; 343 m/s gives 58.3)
//
// THE PERMISSION RULE (the "AND gate")
//  permit = reading is VALID  AND  reading is FRESH (≤ 250 ms old)  AND  distance < NEAR_CM
//  - No echo, an echo out of range (< 2 cm or > 400 cm), or an old reading → NOT permitted.
//    WHY: "no answer" must never be treated as "near".
#pragma once
#include <Arduino.h>

namespace sonar {

const int TRIG_PIN = 47, ECHO_PIN = 21;      // Day 1 pins. Remove the mic from 47/21 first.
const uint32_t PERIOD_MS = 100;               // one measurement every 100 ms (rehearsal start value)
const uint32_t MAX_AGE_MS = 250;              // older than this = stale = not permitted
const uint32_t MIN_US = 116, MAX_US = 23200;  // 2 cm … 400 cm (HC-SR04 range)

static volatile uint32_t riseUs = 0, echoUs = 0, pingUs = 0, echoAtMs = 0;
static volatile bool echoDone = false, waiting = false, riseSeen = false;
static portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;

struct Reading { bool valid; float cm; uint32_t atMs; };
static Reading last = {false, 0, 0};

// WHY "waiting": only accept ONE complete pulse, within 30 ms after our trigger.
// Edges outside that window are ignored. It cannot know WHO made the sound: another team's
// sonar pointing at you can still fool it, so keep stations apart and aim away from each other.
static void IRAM_ATTR onEcho() {
  uint32_t now = micros();
  bool high = digitalRead(ECHO_PIN);
  portENTER_CRITICAL_ISR(&mux);
  if (waiting && uint32_t(now - pingUs) <= 30000) {
    if (high && !riseSeen) { riseUs = now; riseSeen = true; }
    else if (!high && riseSeen) { echoUs = now - riseUs; echoAtMs = millis(); echoDone = true; waiting = false; }
  }
  portEXIT_CRITICAL_ISR(&mux);
}

static void task(void *) {
  TickType_t wake = xTaskGetTickCount();
  for (;;) {
    vTaskDelayUntil(&wake, pdMS_TO_TICKS(PERIOD_MS));
    portENTER_CRITICAL(&mux);                         // WHY: tie one trigger to one echo
    waiting = false; echoDone = false; riseSeen = false;
    digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
    pingUs = micros();
    waiting = digitalRead(ECHO_PIN) == LOW;           // ECHO still high from before → skip this round
    digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);
    portEXIT_CRITICAL(&mux);
    vTaskDelay(pdMS_TO_TICKS(30));                    // longest echo ≈ 23 ms; wait, do not spin
    portENTER_CRITICAL(&mux);
    waiting = false;
    Reading r = {false, 0, millis()};
    if (echoDone && echoUs >= MIN_US && echoUs <= MAX_US) {
      r.valid = true; r.cm = echoUs / 58.0f;
      r.atMs = echoAtMs;                              // WHY: age = time of the echo, not of publishing it
    }
    last = r;
    portEXIT_CRITICAL(&mux);
  }
}

// Start on core 0 at a LOWER priority than the IMU task (priority 2): the IMU task goes first.
static bool begin() {
  pinMode(TRIG_PIN, OUTPUT); digitalWrite(TRIG_PIN, LOW);
  pinMode(ECHO_PIN, INPUT);
  attachInterrupt(digitalPinToInterrupt(ECHO_PIN), onEcho, CHANGE);
  return xTaskCreatePinnedToCore(task, "sonar", 3072, nullptr, 1, nullptr, 0) == pdPASS;
}

static Reading read() { portENTER_CRITICAL(&mux); Reading r = last; portEXIT_CRITICAL(&mux); return r; }

// Why was permission given or refused? The answer is printed in every decision line.
enum Why { NEAR, FAR, NO_ECHO, STALE };
static const char *whyText(Why w) { return w == NEAR ? "near" : w == FAR ? "far" : w == NO_ECHO ? "no-echo" : "stale"; }

static Why check(float nearCm, Reading &r) {
  r = read();
  if (r.atMs == 0 || millis() - r.atMs > MAX_AGE_MS) return STALE;
  if (!r.valid) return NO_ECHO;
  return r.cm < nearCm ? NEAR : FAR;
}

}  // namespace sonar
