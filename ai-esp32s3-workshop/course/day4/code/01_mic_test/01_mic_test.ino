// Step 2 - Is the microphone working? (INMP441 + Freenove ESP32-S3)
// Open Tools > Serial Monitor at 115200 baud and read the messages.
// Needs: Arduino IDE, "esp32" board package by Espressif v3.x (has ESP_I2S.h).
//
// Wiring (INMP441 -> ESP32-S3)
//   VDD -> 3V3   (NOT 5V)
//   GND -> GND
//   L/R -> GND   (= left channel)
//   SCK -> GPIO 1    (clock)
//   WS  -> GPIO 47   (word select)
//   SD  -> GPIO 21   (sound data)

#include <ESP_I2S.h>

const int PIN_SCK = 1;
const int PIN_WS  = 47;
const int PIN_SD  = 21;

const int SAMPLE_RATE = 16000;   // 16,000 samples per second
const int BLOCK       = 256;     // 256 samples = 16 ms of sound

// Loudness above this = "sound heard". Change it if your room is noisy.
const long LOUD_LEVEL = 2000;

I2SClass i2s;
int32_t buf[BLOCK];

void setup() {
  Serial.begin(115200);
  delay(1500);
  Serial.println();
  Serial.println("=== INMP441 microphone test ===");

  i2s.setPins(PIN_SCK, PIN_WS, -1, PIN_SD);   // (clock, word select, out = none, in)
  if (!i2s.begin(I2S_MODE_STD, SAMPLE_RATE, I2S_DATA_BIT_WIDTH_32BIT,
                 I2S_SLOT_MODE_MONO, I2S_STD_SLOT_LEFT)) {
    Serial.println("FAIL: I2S did not start.");
    Serial.println("  -> Update the esp32 board package to version 3.x");
    while (true) delay(1000);
  }
  Serial.println("I2S started. Stay quiet, then talk, then clap...");
  Serial.println();
}

void loop() {
  // Collect about 0.5 s of sound, then give one verdict.
  long peak = 0;
  int32_t minS = INT32_MAX, maxS = INT32_MIN;
  int blocksRead = 0;
  double sumAbs = 0;
  long count = 0;

  for (int b = 0; b < 30; b++) {              // 30 blocks x 16 ms = ~0.5 s
    size_t got = i2s.readBytes((char*)buf, sizeof(buf));
    int n = got / 4;
    if (n == 0) continue;
    blocksRead++;
    for (int i = 0; i < n; i++) {
      int32_t s = buf[i] >> 14;               // 24-bit audio inside 32 bits -> normal number
      if (s < minS) minS = s;
      if (s > maxS) maxS = s;
      if (abs(s) > peak) peak = abs(s);
      sumAbs += abs(s);
      count++;
    }
  }
  long avg = count ? (long)(sumAbs / count) : 0;

  // Raw numbers straight from the mic (hex), to help find wiring problems.
  Serial.print("raw: ");
  for (int i = 0; i < 6; i++) { Serial.print(buf[i], HEX); Serial.print(" "); }
  Serial.print("| avg = "); Serial.print(avg);
  Serial.print(" | min = "); Serial.print(minS);
  Serial.print(" | max = "); Serial.println(maxS);

  if (blocksRead == 0) {
    Serial.println("FAIL: no data from the mic.");
    Serial.println("  -> Check SCK -> GPIO 1 and WS -> GPIO 47, then press RST");
  } else if (maxS == minS) {
    // Same number every time = the mic is not sending real sound.
    Serial.print("FAIL: mic is silent (stuck at ");
    Serial.print(maxS);
    Serial.println(").");
    Serial.println("  -> Check SD -> GPIO 21, L/R -> GND, VDD -> 3V3, and the solder joints");
  } else if (avg > 30000) {
    // Real sound is small most of the time. Huge values ALL the time can mean loud sound, clipping or a loose wire.
    Serial.println("CHECK: large average level. Check quiet-versus-speech response, wiring and clipping.");
    Serial.println("  -> Mic probably has no power, or SD / L/R is loose.");
    Serial.println("  -> Check VDD -> 3V3, GND, L/R -> GND, SD -> 21, and the solder joints");
  } else if (peak >= LOUD_LEVEL) {
    Serial.print("Varying signal detected. Repeat quiet, speech, quiet to check the microphone. loudness = ");
    Serial.println(peak);
  } else {
    Serial.print("Small steady signal (quiet?). Now speak: it should rise. loudness = ");
    Serial.println(peak);
  }
}
