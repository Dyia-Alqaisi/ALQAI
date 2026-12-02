// Day 1 - Lab 3: Measure distance with the HC-SR04 ultrasonic sensor
// Open Tools -> Serial Plotter to see the distance as a live graph.
//
// Wiring (HC-SR04 needs 5 V):
//   VCC  -> 5V pin of the board
//   GND  -> GND
//   TRIG -> GPIO 47
//   ECHO -> 1 kOhm -> GPIO 48, and GPIO 48 -> 2 kOhm -> GND   (voltage divider: 5 V becomes ~3.3 V)
//   No 2 kOhm resistor? Use two 1 kOhm in series.
//   NEVER connect ECHO straight to the ESP32: its pins accept max 3.3 V.

const int TRIG_PIN = 47;
const int ECHO_PIN = 48;

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);        // a 10 microsecond pulse tells the sensor: "send a sound burst now"
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // ECHO stays HIGH for as long as the sound took to go AND come back.
  // Timeout 30000 us (~5 m) so the program never freezes if nothing echoes back.
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;        // no echo: too far, or a wiring problem

  // Sound travels 0.0343 cm per microsecond. Divide by 2 because the sound went there AND back.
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
    Serial.println("no echo");
  } else {
    Serial.print("distance_cm:");      // "name:value" format -> the Serial Plotter draws a labelled line
    Serial.println(cm);
  }
  delay(100);                          // about 10 readings per second
}
