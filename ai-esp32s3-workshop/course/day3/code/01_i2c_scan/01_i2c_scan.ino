// Day 3 · Sketch 01 — I2C scanner
// WHY: before reading the motion sensor, prove the two I2C wires work.
// Every I2C device answers to its own address. The MPU6050 should answer at 0x68.
// Wiring (Freenove ESP32-S3): VCC→3V3, GND→GND, SDA→GPIO41, SCL→GPIO42, AD0→GND (or unconnected on most GY-521 boards).
#include <Wire.h>

const int SDA_PIN = 41;
const int SCL_PIN = 42;

void setup() {
  Serial.begin(115200);
  delay(1500);                       // time to open the Serial Monitor
  Wire.begin(SDA_PIN, SCL_PIN, 100000);  // 100 kHz = standard, safest speed
  Serial.println("Scanning I2C bus (SDA=41, SCL=42)...");
}

void loop() {
  int found = 0;
  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {   // 0 = a device said "I'm here" (ACK)
      Serial.printf("  found device at 0x%02X", addr);
      if (addr == 0x68) Serial.print("  <- MPU6050 (AD0 low)");
      if (addr == 0x69) Serial.print("  <- MPU6050 (AD0 high)");
      Serial.println();
      found++;
    }
  }
  if (found == 0) Serial.println("  nothing found: check 3V3, GND, and that SDA/SCL are not swapped");
  Serial.println("---");
  delay(3000);
}
