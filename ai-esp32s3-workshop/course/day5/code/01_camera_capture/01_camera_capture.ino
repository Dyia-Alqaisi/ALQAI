// WHY: request-driven raw JPEG framing avoids base64; only one frame is in flight.
// Core 3.3.8, ESP32S3 Dev Module, OPI PSRAM, 16MB. See ../README.md.
// Serial maps to UART0 with CDC disabled, or native USB with CDC enabled.
#include "camera_setup.h"
#include <errno.h>
#include <stdlib.h>

static bool cameraOK = false, transferBroken = false, droppingLine = false;
static char command[129];
static size_t commandLength = 0;

// WHY: CRC-32/ISO-HDLC detects missing or changed payload bytes.
static uint32_t jpegCRC(const uint8_t *p, size_t n) {
  uint32_t crc = 0xFFFFFFFF;
  while (n--) {
    crc ^= *p++;
    for (int b = 0; b < 8; ++b) crc = (crc >> 1) ^ ((crc & 1) ? 0xEDB88320 : 0);
  }
  return crc ^ 0xFFFFFFFF;
}

static bool writeAll(const uint8_t *p, size_t n) {
  // WHY: writes can be partial, especially on native USB CDC.
  uint32_t lastProgress = millis();
  while (n) {
    size_t sent = Serial.write(p, n < 1024 ? n : 1024);
    if (sent) { p += sent; n -= sent; lastProgress = millis(); }
    else { if (millis() - lastProgress > 3000) return false; delay(1); }
  }
  return true;
}

static void handleCommand() {
  if (!strcmp(command, "HELLO 1")) {
    // WHY: only a new connection handshake can recover a broken transfer.
    transferBroken = false;
    Serial.println(cameraOK ? "READY 1 320 240 JPEG" : "ERR 0 CAMERA_INIT");
    return;
  }
  if (transferBroken) return;
  if (strncmp(command, "CAP ", 4)) { Serial.println("ERR 0 COMMAND"); return; }
  char *end = nullptr;
  errno = 0;
  const char *digits = command + 4;
  unsigned long id = strtoul(digits, &end, 10);
  if (*digits < '0' || *digits > '9' || *end || errno || id > UINT32_MAX) {
    Serial.println("ERR 0 COMMAND"); return;
  }
  if (!cameraOK) { Serial.printf("ERR %lu CAMERA_INIT\n", id); return; }
  // WHY: this timestamp marks acquisition start, not exact sensor exposure time.
  uint32_t captureUs = micros();
  camera_fb_t *fb = freshCameraFrame();
  const char *error = cameraFrameError(fb);
  if (error) {
    if (fb) esp_camera_fb_return(fb);
    Serial.printf("ERR %lu %s\n", id, error); return;
  }
  char header[129], footer[32];
  int h = snprintf(header, sizeof(header), "JPG %lu %u 320 240 %lu %08lX\n",
                   id, (unsigned)fb->len, (unsigned long)captureUs,
                   (unsigned long)jpegCRC(fb->buf, fb->len));
  int f = snprintf(footer, sizeof(footer), "\nEND %lu\n", id);
  bool sent = writeAll((const uint8_t *)header, h) && writeAll(fb->buf, fb->len)
           && writeAll((const uint8_t *)footer, f);
  esp_camera_fb_return(fb);
  // WHY: an ASCII error after a partial payload would corrupt binary framing.
  if (!sent) transferBroken = true;
}

void setup() {
  Serial.begin(921600);
  Serial.setDebugOutput(false);
  delay(1000);
  cameraOK = beginWorkshopCamera();
}

void loop() {
  // WHY: bounded commands avoid memory growth from noise or the wrong client.
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\n') {
      if (droppingLine) { if (!transferBroken) Serial.println("ERR 0 LINE_TOO_LONG"); }
      else { command[commandLength] = 0; handleCommand(); }
      commandLength = 0; droppingLine = false;
    } else if (ch != '\r' && !droppingLine) {
      if (commandLength == 128) droppingLine = true;
      else command[commandLength++] = ch;
    }
  }
  delay(2);
}
