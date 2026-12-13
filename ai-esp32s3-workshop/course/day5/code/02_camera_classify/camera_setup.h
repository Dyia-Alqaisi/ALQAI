#pragma once
#include <Arduino.h>
#include "esp_camera.h"

// WHY: Arduino builds only the sketch folder. Copy this canonical file into BOTH
// sketch folders as camera_setup.h after every change. Keep all three identical.
static constexpr size_t MAX_JPEG_BYTES = 65536;

// WHY: shared settings keep training photos and live inference comparable.
static camera_config_t workshopCameraConfig() {
  camera_config_t c = {};
  c.pin_pwdn = -1; c.pin_reset = -1; c.pin_xclk = 15;
  c.pin_sccb_sda = 4; c.pin_sccb_scl = 5;
  c.pin_d0 = 11; c.pin_d1 = 9; c.pin_d2 = 8; c.pin_d3 = 10;
  c.pin_d4 = 12; c.pin_d5 = 18; c.pin_d6 = 17; c.pin_d7 = 16;
  c.pin_vsync = 6; c.pin_href = 7; c.pin_pclk = 13;
  c.ledc_timer = LEDC_TIMER_0; c.ledc_channel = LEDC_CHANNEL_0;
  c.xclk_freq_hz = 10000000; // WHY: Freenove's starting clock.
  c.pixel_format = PIXFORMAT_JPEG; c.frame_size = FRAMESIZE_QVGA;
  c.jpeg_quality = 12; c.fb_count = 1;
  c.fb_location = CAMERA_FB_IN_PSRAM;
  c.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
  return c;
}

// WHY: discard a queued frame so an idle-period photo is not used as fresh input.
// Caller owns the returned frame and MUST return it on every path.
static camera_fb_t *freshCameraFrame() {
  camera_fb_t *stale = esp_camera_fb_get();
  if (!stale) return nullptr;
  esp_camera_fb_return(stale);
  return esp_camera_fb_get();
}

static const char *cameraFrameError(const camera_fb_t *fb) {
  // WHY: reject wrong dimensions before decoding into a fixed-size buffer.
  if (!fb) return "CAPTURE";
  if (fb->format != PIXFORMAT_JPEG || fb->width != 320 || fb->height != 240 || fb->len < 4)
    return "FORMAT";
  if (fb->len > MAX_JPEG_BYTES) return "FRAME_TOO_LARGE";
  return nullptr;
}

static bool beginWorkshopCamera() {
  // WHY: no networking is started; camera and model need the available RAM.
  if (!psramFound()) { Serial.println("# ERROR: select OPI PSRAM; no PSRAM found."); return false; }
  camera_config_t c = workshopCameraConfig();
  esp_err_t err = esp_camera_init(&c);
  if (err != ESP_OK) { Serial.printf("# ERROR: camera init 0x%x\n", err); return false; }
  sensor_t *s = esp_camera_sensor_get();
  if (!s) return false;
  // WHY: explicit settings prevent acquisition and inference from drifting.
  bool ok = s->set_hmirror(s, 0) == 0;
  ok &= s->set_vflip(s, 0) == 0;
  ok &= s->set_brightness(s, 0) == 0;
  ok &= s->set_saturation(s, 0) == 0;
  ok &= s->set_exposure_ctrl(s, 1) == 0;
  ok &= s->set_gain_ctrl(s, 1) == 0;
  ok &= s->set_whitebal(s, 1) == 0;
  if (!ok) { Serial.println("# ERROR: sensor settings failed."); return false; }
  Serial.printf("# camera PID=0x%x QVGA=320x240 PSRAM=%u XCLK=10000000\n",
                s->id.PID, (unsigned)ESP.getPsramSize());
  // WHY: automatic exposure needs changing frames, not just a delay.
  uint32_t start = millis();
  do {
    camera_fb_t *fb = freshCameraFrame();
    const char *error = cameraFrameError(fb);
    if (fb) esp_camera_fb_return(fb);
    if (error) { Serial.printf("# ERROR: warmup %s\n", error); return false; }
    delay(30);
  } while (millis() - start < 1500);
  return true;
}
