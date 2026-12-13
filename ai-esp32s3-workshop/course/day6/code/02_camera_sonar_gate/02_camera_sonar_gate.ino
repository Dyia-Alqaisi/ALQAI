// Day 6 · Template F1 (alternative) — Camera "servo" AND distance → RGB action
// Built from Day 5's 02_camera_classify: same model checks, crop, timing and RAM logs.
// NEW: one action per presentation, gated by the sonar (sonar_gate.h, TRIG 47 / ECHO 21 via the divider).
// Commands: a/o actions on/off · f = FUSION (servo AND near) · b = BASELINE (servo only) · d = distance · k = known sample
// LED: green = ACTION · purple = BLOCKED by distance · off = waiting / unsure / background.
// WHY "one action per presentation": a continuous light cannot be counted in the test;
// after an action, two consecutive background predictions (each >= 0.80) re-arm it; unsure frames and errors do not.
// WHY: use the Arduino library exported from the Studio project named servo_sonar.
// If your export has another name, change ONLY the include below to its *_inferencing.h.
#include <servo_sonar_inferencing.h>
#include "camera_setup.h"
#include "img_converters.h"
#include "esp_heap_caps.h"
#include "known_sample.h"
#include "sonar_gate.h"
#include <math.h>

// WHY: image buffers are allocated once, avoiding fragmentation in the live loop.
static constexpr size_t PIXELS = 96 * 96;
static uint8_t *decoded = nullptr, *resized = nullptr;
static bool stopped = false, firstInference = true, actionsEnabled = false;
static int pendingTarget = -1, agreement = 0;
static bool fusion = true, showDistance = false, armedF1 = true;
static int neutralFrames = 0;
static constexpr float NEAR_CM = 20.0f;   // design sheet: permitted distance
static constexpr uint32_t LOOP_DELAY_MS = 100;
static constexpr uint8_t LED_BRIGHTNESS = 20;
// WHY: skip warm-up and known samples; calculate each timing median independently.
static float measured[4][10];
static size_t measuredCount = 0;
static unsigned inferenceErrors = 0;
static void recordTiming(float prepare, float dsp, float classify, float total) {
  const float values[] = {prepare, dsp, classify, total};
  for (int c = 0; c < 4; ++c) measured[c][measuredCount] = values[c];
  if (++measuredCount < 10) return;
  float medians[4];
  for (int c = 0; c < 4; ++c) {
    float sorted[10]; memcpy(sorted, measured[c], sizeof(sorted));
    for (int i = 1; i < 10; ++i) {
      float v = sorted[i]; int j = i - 1;
      while (j >= 0 && sorted[j] > v) { sorted[j+1] = sorted[j]; --j; }
      sorted[j+1] = v;
    }
    medians[c] = (sorted[4] + sorted[5]) / 2.0f;
  }
  Serial.printf("median10,%.3f,%.3f,%.3f,%.3f,errors=%u\n",
                medians[0], medians[1], medians[2], medians[3], inferenceErrors);
  measuredCount = 0; inferenceErrors = 0;
}

static void resetLED() {
  // WHY: uncertainty, errors and a new target must immediately remove old actions.
  pendingTarget = -1; agreement = 0;
  neutralFrames = 0;                                // WHY: errors interrupt consecutive neutral evidence
  rgbLedWrite(48, 0, 0, 0);
}

static void stopWith(const char *why) {
  resetLED(); stopped = true;
  Serial.printf("STOP: %s Expected: camera classification, 96x96, RGB Image block, INT8, servo/sonar/background.\n", why);
}

static void logRAM(const char *phase) {
  // WHY: a combined heap number cannot tell us how much internal RAM remains.
  Serial.printf("RAM,%s,internal_free=%u,psram_free=%u\n", phase,
    (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT),
    (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));
}

static bool modelMatches() {
  // WHY: reject incompatible exports before acquiring input or taking actions.
#if !defined(EI_CLASSIFIER_SENSOR) || EI_CLASSIFIER_SENSOR != EI_CLASSIFIER_SENSOR_CAMERA
  stopWith("Not a camera model."); return false;
#elif EI_CLASSIFIER_OBJECT_DETECTION == 1
  stopWith("Object detection is not this classification task."); return false;
#elif EI_CLASSIFIER_INPUT_WIDTH != 96 || EI_CLASSIFIER_INPUT_HEIGHT != 96
  stopWith("Wrong image size."); return false;
#elif EI_CLASSIFIER_LABEL_COUNT != 3
  stopWith("Expected exactly three labels."); return false;
#elif !defined(EI_CLASSIFIER_TFLITE_INPUT_QUANTIZED) || EI_CLASSIFIER_TFLITE_INPUT_QUANTIZED != 1
  stopWith("Export the INT8 model."); return false;
#else
  if (EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE != PIXELS) {
    stopWith("Signal must contain 9216 packed pixels."); return false;
  }
  // WHY: check the function before interpreting its config as an Image config.
  // WHY: current EI exports define ei_dsp_blocks as a POINTER plus ei_dsp_blocks_size,
  // so sizeof() cannot count the blocks (Claude check against a 2026 export).
  if (ei_dsp_blocks_size != 1 ||
      ei_dsp_blocks[0].extract_fn != extract_image_features || !ei_dsp_blocks[0].config) {
    stopWith("Expected one Image processing block."); return false;
  }
  const auto *image = (const ei_dsp_config_image_t *)ei_dsp_blocks[0].config;
  if (!image->channels || strcmp(image->channels, "RGB")) {
    stopWith("Image block must use RGB, not grayscale."); return false;
  }
  int servo = 0, sonar = 0, background = 0;
  for (size_t i = 0; i < EI_CLASSIFIER_LABEL_COUNT; ++i) {
    servo += !strcmp(ei_classifier_inferencing_categories[i], "servo");
    sonar += !strcmp(ei_classifier_inferencing_categories[i], "sonar");
    background += !strcmp(ei_classifier_inferencing_categories[i], "background");
  }
  if (servo != 1 || sonar != 1 || background != 1) {
    stopWith("Labels do not match."); return false;
  }
  return true;
#endif
}

static void cropAndResize() {
  // WHY: Fit shortest axis means x=40..279, y=0..239, then a 96x96 square.
  // Pixel-centre bilinear sampling uses separate buffers, so input is never overwritten.
  // The pinned camera JPEG converter returns B,G,R; swap once here to store R,G,B.
  for (int y = 0; y < 96; ++y) {
    float sy = (y + 0.5f) * 2.5f - 0.5f;
    int y0 = (int)sy, y1 = y0 + 1; float fy = sy - y0;
    for (int x = 0; x < 96; ++x) {
      float sx = (x + 0.5f) * 2.5f - 0.5f;
      int x0 = (int)sx + 40, x1 = x0 + 1; float fx = sx - (int)sx;
      for (int c = 0; c < 3; ++c) {
        int bgr = 2 - c;
        float top = decoded[(y0 * 320 + x0) * 3 + bgr] * (1 - fx)
                  + decoded[(y0 * 320 + x1) * 3 + bgr] * fx;
        float bottom = decoded[(y1 * 320 + x0) * 3 + bgr] * (1 - fx)
                     + decoded[(y1 * 320 + x1) * 3 + bgr] * fx;
        resized[(y * 96 + x) * 3 + c] = (uint8_t)(top * (1 - fy) + bottom * fy + 0.5f);
      }
    }
  }
}

static int imageGetData(size_t offset, size_t length, float *out) {
  // WHY: EI expects one exact 0xRRGGBB value per pixel, without normalization.
  if (offset > PIXELS || length > PIXELS - offset || !resized || !out) return -1;
  for (size_t i = 0; i < length; ++i) {
    const uint8_t *p = resized + (offset + i) * 3;
    out[i] = (float)((uint32_t(p[0]) << 16) | (uint32_t(p[1]) << 8) | p[2]);
  }
  return 0;
}

static void printDistance(sonar::Why w, const sonar::Reading &r) {
  if (r.valid) Serial.printf("dist=%.1fcm(%s)", r.cm, sonar::whyText(w));
  else Serial.printf("dist=---(%s)", sonar::whyText(w));
}

static bool applyPolicy(const ei_impulse_result_t &result) {
  // WHY: match label names, since Studio may change output order.
#if EI_CLASSIFIER_OBJECT_DETECTION == 1
  resetLED(); return false;
#else
  int winner = -1; float best = -1; bool tie = false;
  for (size_t i = 0; i < EI_CLASSIFIER_LABEL_COUNT; ++i) {
    float v = result.classification[i].value;
    if (!isfinite(v) || v < 0 || v > 1 || !result.classification[i].label) { resetLED(); return false; }
    if (v > best) { best = v; winner = i; tie = false; } else if (v == best) tie = true;
  }
  bool isServo = winner >= 0 && !tie && best >= 0.80f && !strcmp(result.classification[winner].label, "servo");
  if (!isServo) {
    pendingTarget = -1; agreement = 0;
    // WHY: only POSITIVE evidence that the object is gone re-arms: background, sure, twice in a row.
    // Unsure frames or errors do not count (otherwise one presentation could act twice).
    bool neutral = winner >= 0 && !tie && best >= 0.80f && !strcmp(result.classification[winner].label, "background");
    neutralFrames = neutral ? min(neutralFrames + 1, 2) : 0;
    if (neutralFrames >= 2 && !armedF1) { armedF1 = true; Serial.println("# background twice: ready again"); }
    rgbLedWrite(48, 0, 0, 0);
    return true;
  }
  neutralFrames = 0;
  if (pendingTarget != 0) { pendingTarget = 0; agreement = 1; return true; }   // first sure frame: wait for the second
  agreement = 2;
  if (!armedF1 || !actionsEnabled) return true;     // already acted for this presentation / actions off
  // FUSE — read the distance NOW: the frame took a few hundred ms, old evidence does not count.
  sonar::Reading r; sonar::Why w = sonar::check(NEAR_CM, r);
  if (fusion && w != sonar::NEAR) {
    rgbLedWrite(48, LED_BRIGHTNESS, 0, LED_BRIGHTNESS);
    Serial.printf("### BLOCKED servo  mode=fusion  "); printDistance(w, r); Serial.println();
    return true;
  }
  rgbLedWrite(48, 0, LED_BRIGHTNESS, 0);
  Serial.printf(">>> ACTION  servo  mode=%s  ", fusion ? "fusion" : "baseline"); printDistance(w, r); Serial.println();
  armedF1 = false;
  return true;
#endif
}

static void inferOnce(bool known) {
  // WHY: total includes capture, preprocessing, inference and the LED, not printing.
  bool warmup = firstInference;
  if (firstInference) logRAM("before_first_inference_after_setup");
  uint32_t start = micros();
  if (known) {
    resetLED();
    for (size_t i = 0; i < PIXELS; ++i) {
      uint32_t p = knownSamplePixel(i);
      resized[i*3] = p >> 16; resized[i*3+1] = p >> 8; resized[i*3+2] = p;
    }
  } else {
    camera_fb_t *fb = freshCameraFrame();
    const char *error = cameraFrameError(fb);
    bool ok = !error && fmt2rgb888(fb->buf, fb->len, fb->format, decoded);
    if (fb) esp_camera_fb_return(fb);
    if (!ok) { ++inferenceErrors; resetLED(); Serial.printf("ERROR: %s\n", error ? error : "JPEG_DECODE"); return; }
    cropAndResize();
  }
  float prepareMs = (micros() - start) / 1000.0f;
  ei::signal_t signal;
  signal.total_length = PIXELS; signal.get_data = imageGetData;
  ei_impulse_result_t result = {};
  EI_IMPULSE_ERROR err = run_classifier(&signal, &result, false);
  bool valid = false;
  if (err == EI_IMPULSE_OK) {
    // WHY: a known sample checks runtime only and must never command a live LED.
    if (known) { resetLED(); valid = true; }
    else valid = applyPolicy(result);
  } else resetLED();
  float totalMs = (micros() - start) / 1000.0f;
  if (firstInference) { logRAM("after_first_inference"); firstInference = false; }
  if (err != EI_IMPULSE_OK || !valid) {
    ++inferenceErrors; resetLED(); Serial.printf("ERROR: inference=%d valid_scores=%d\n", (int)err, valid); return;
  }
  Serial.printf("%s,%.3f,%d,%d,%.3f\n", known ? "known" : "live", prepareMs,
                result.timing.dsp, result.timing.classification, totalMs);
  if (!known && !warmup) recordTiming(prepareMs, result.timing.dsp, result.timing.classification, totalMs);
#if EI_CLASSIFIER_OBJECT_DETECTION != 1
  for (size_t i = 0; i < EI_CLASSIFIER_LABEL_COUNT; ++i)
    Serial.printf("%s=%.5f%s", result.classification[i].label, result.classification[i].value,
                  i + 1 == EI_CLASSIFIER_LABEL_COUNT ? "\n" : ", ");
#endif
}

void setup() {
  Serial.begin(921600); delay(1000); resetLED();
  logRAM("boot_before_camera");
  if (!modelMatches()) return;
  if (!beginWorkshopCamera()) { stopWith("Camera setup failed."); return; }
  decoded = (uint8_t *)heap_caps_malloc(320 * 240 * 3, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  resized = (uint8_t *)heap_caps_malloc(PIXELS * 3, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  if (!decoded || !resized) { stopWith("PSRAM image allocation failed."); return; }
  if (!sonar::begin()) { stopWith("Sonar task failed."); return; }
  logRAM("camera_and_buffers_ready");
  Serial.println("source,prepare_ms,dsp_ms,classify_ms,total_ms");
  Serial.printf("Loop delay=%lu ms (excluded). Commands: k=known, a=enable actions, o=off.\n", (unsigned long)LOOP_DELAY_MS);
  Serial.println("Actions start disabled. Inspect predictions, then send a to enable. Verify INT8 export in Studio.");
}

void loop() {
  if (stopped) { delay(1000); return; }
  bool known = false;
  // WHY: explicit action enable follows the workshop's inspect-then-enable step.
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 'k') known = true;
    if (c == 'a') { actionsEnabled = true; resetLED(); Serial.println("Actions enabled."); }
    if (c == 'o') { actionsEnabled = false; resetLED(); Serial.println("Actions disabled."); }
    if (c == 'f') { fusion = true;  Serial.println("# mode = FUSION (servo AND near)"); }
    if (c == 'b') { fusion = false; Serial.println("# mode = BASELINE (servo only)"); }
    if (c == 'd') showDistance = !showDistance;
  }
  if (known) Serial.println(KNOWN_SAMPLE_IS_PLACEHOLDER ? "KNOWN: PLACEHOLDER PATTERN, no accuracy claim." : "KNOWN: trainer Studio raw features.");
  inferOnce(known);
  if (showDistance) { sonar::Reading r; sonar::Why w = sonar::check(NEAR_CM, r); Serial.print("# "); printDistance(w, r); Serial.println(); }
  delay(LOOP_DELAY_MS);
}
