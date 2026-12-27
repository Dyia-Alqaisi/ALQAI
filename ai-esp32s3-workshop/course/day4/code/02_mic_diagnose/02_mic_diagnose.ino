// Step 2b - Microphone DIAGNOSE (INMP441 + Freenove ESP32-S3)
// Reads BOTH channels (left + right) and shows which one reacts to your voice.
// These numbers are hints: very large values can also mean loud sound or a wiring fault.
// Open Tools > Serial Monitor at 115200. Stay quiet 3 s, then talk, then clap.
//
// Wiring (same as before)
//   VDD -> 3V3, GND -> GND, L/R -> GND
//   SCK -> GPIO 1, WS -> GPIO 47, SD -> GPIO 21

#include <ESP_I2S.h>

const int PIN_SCK = 1;
const int PIN_WS  = 47;
const int PIN_SD  = 21;
const int SAMPLE_RATE = 16000;

I2SClass i2s;
int32_t buf[512];                 // stereo: L, R, L, R, ...

void setup() {
  Serial.begin(115200);
  delay(1500);
  Serial.println("\n=== INMP441 DIAGNOSE (both channels) ===");
  i2s.setPins(PIN_SCK, PIN_WS, -1, PIN_SD);
  if (!i2s.begin(I2S_MODE_STD, SAMPLE_RATE, I2S_DATA_BIT_WIDTH_32BIT,
                 I2S_SLOT_MODE_STEREO, I2S_STD_SLOT_BOTH)) {
    Serial.println("FAIL: I2S did not start -> update esp32 board package to 3.x");
    while (true) delay(1000);
  }
}

// "Stuck" = the line was just sitting at 0 or 1 (nobody talking on it).
static bool isStuck(int32_t raw) {
  return raw == 0 || raw == -1 || raw == 1;
}

void loop() {
  long stuck[2] = {0, 0}, total[2] = {0, 0};
  double sumSq[2] = {0, 0};
  long peak[2] = {0, 0};

  for (int b = 0; b < 30; b++) {                       // ~0.5 s
    size_t got = i2s.readBytes((char*)buf, sizeof(buf));
    int n = got / 4;
    for (int i = 0; i < n; i++) {
      int ch = i % 2;                                  // 0 = left, 1 = right
      int32_t raw = buf[i];
      total[ch]++;
      if (isStuck(raw)) { stuck[ch]++; continue; }
      long s = raw >> 8;                               // 24-bit audio value
      sumSq[ch] += (double)s * s;
      if (labs(s) > peak[ch]) peak[ch] = labs(s);
    }
  }

  for (int ch = 0; ch < 2; ch++) {
    int stuckPct = total[ch] ? (int)(100 * stuck[ch] / total[ch]) : 100;
    long good = total[ch] - stuck[ch];
    long rms = good ? (long)sqrt(sumSq[ch] / good) : 0;
    Serial.print(ch == 0 ? "LEFT : " : "RIGHT: ");
    Serial.print("stuck "); Serial.print(stuckPct); Serial.print("%");
    Serial.print(" | level "); Serial.print(rms);
    Serial.print(" | peak "); Serial.print(peak[ch]);
    Serial.println(stuckPct > 80 ? "  -> STUCK - no usable data" : "  -> VARYING DATA - verify a repeatable quiet/speech response");
  }
  Serial.println("--");
}
