// Day 3 · Sketch 02 — MPU6050 motion stream (no library: we talk to the chip ourselves)
// WHY: a model can only learn from numbers. This sketch turns movement into
// 3 numbers (acceleration on X, Y, Z in m/s²), 50 times per second.
// Output, one line every 20 ms:   t,ax,ay,az   e.g.  1240,0.12,-0.05,9.79
//   t = board time in ms (always a multiple of 20; a jump of 40+ means a missed reading)
//   Lines starting with # are messages for humans; the collector ignores them.
//   Open collector.html (Chrome/Edge) → Connect → you see 3 live waves and can record CSV.
//   Close the Arduino Serial Monitor first: one USB port = one program.
// Settings must be IDENTICAL later in the gesture sketch: 50 Hz, ±4 g, m/s², order X,Y,Z.
#include <Wire.h>

const int SDA_PIN = 41, SCL_PIN = 42;
const uint8_t MPU = 0x68;               // I2C address (0x69 if AD0 is high)
const uint32_t PERIOD_US = 20000;       // 20 ms = 50 Hz
const float G = 9.80665f;
const float LSB_PER_G = 8192.0f;        // ±4 g range → 8192 counts per g (TDK datasheet)

void writeReg(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(MPU); Wire.write(reg); Wire.write(val); Wire.endTransmission();
}
int readReg(uint8_t reg) {
  Wire.beginTransmission(MPU); Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return -1;
  if (Wire.requestFrom(MPU, (uint8_t)1) != 1) return -1;
  return Wire.read();
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  Wire.begin(SDA_PIN, SCL_PIN, 400000);   // 400 kHz: fast enough for 50 Hz with room to spare
  int who = readReg(0x75);                // WHO_AM_I
  if (who < 0) {
    Serial.println("# ERROR: no answer at 0x68. Run 01_i2c_scan first.");
    while (true) delay(1000);
  }
  // Many cheap modules carry a different chip. It may work the same, but we must check, not assume.
  if (who != 0x68) Serial.printf("# CHECK: chip ID is 0x%02X, not 0x68. Show the trainer. Flat on the table must read about 9.8 on Z.\n", who);
  writeReg(0x6B, 0x01);   // PWR_MGMT_1: wake up (chip starts asleep), use gyro clock
  writeReg(0x1A, 0x04);   // CONFIG: low-pass filter ~21 Hz (below half of 50 Hz)
  writeReg(0x1C, 0x08);   // ACCEL_CONFIG: ±4 g
  delay(50);
  Serial.println("# MPU6050 ready: 50 Hz, +-4 g, m/s2. Columns: t,ax,ay,az");
}

void loop() {
  static uint32_t next = micros();
  static uint32_t tick = 0;                      // counts 20 ms ticks since start
  int32_t late = (int32_t)(micros() - next);
  if (late < 0) return;                          // wait for the next 20 ms tick
  uint32_t missed = late / PERIOD_US;            // if we were very late, skip ticks honestly
  tick += missed; next += (missed + 1) * PERIOD_US;
  uint32_t t_ms = tick * 20; tick++;

  Wire.beginTransmission(MPU); Wire.write(0x3B);              // ACCEL_XOUT_H
  if (Wire.endTransmission(false) != 0) return;
  if (Wire.requestFrom(MPU, (uint8_t)6) != 6) return;         // X,Y,Z = 6 bytes, high byte first
  int16_t raw[3];                                             // X, Y, Z
  for (int i = 0; i < 3; i++) {
    uint8_t high = Wire.read(), low = Wire.read();            // separate steps: high byte first, then low byte
    raw[i] = (int16_t)((high << 8) | low);
  }

  float ax = raw[0] / LSB_PER_G * G, ay = raw[1] / LSB_PER_G * G, az = raw[2] / LSB_PER_G * G;
  Serial.printf("%lu,%.3f,%.3f,%.3f\n", (unsigned long)t_ms, ax, ay, az);
}
