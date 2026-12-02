// Day 1 - Lab 3: Measure distance with the HC-SR04 ultrasonic sensor
// Serial Monitor: readable text. Serial Plotter: live graph of distance_cm.
//
// Wiring (POWER OFF while wiring, trainer checks the divider before power-on):
//   VCC  -> 5V pin of the board          (the sensor needs 5 V)
//   GND  -> GND
//   TRIG -> GPIO 47
//   ECHO -> 1 kOhm -> junction -> GPIO 21
//           junction -> 2 kOhm -> GND     (voltage divider: 5 V becomes ~3.3 V)
//   No 2 kOhm resistor? Use two 1 kOhm in series.
//   Never connect ECHO directly to a GPIO: direct 5 V can damage the pin.
//   Do NOT use GPIO 48: on this board it drives the on-board RGB LED.

const int TRIG_PIN = 47;
const int ECHO_PIN = 21;

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);        // a 10 microsecond pulse = "measure now"
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // ECHO stays HIGH while the sound travels there AND back.
  // Timeout 30000 us (~5 m) so the program never waits forever.
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;        // no echo received

  // Sound: about 0.0343 cm per microsecond in air at 20 C. Divide by 2: there and back.
  return duration * 0.0343 / 2.0;
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  float cm = readDistanceCm();
  if (cm < 0) {
    Serial.println("no echo");         // out of range, soft/angled object, or wiring problem
  } else {
    Serial.print("distance_cm:");      // "name:value" -> the Serial Plotter labels the line
    Serial.println(cm);
  }
  delay(100);                          // ~10 readings per second (datasheet: >= 60 ms apart)
}
