// Day 1 - Lab 4: Parking-sensor alarm = Sense -> Think (a threshold RULE) -> Act
//   0 < cm < 10   : alarm on (continuous)
//   10 <= cm < 40 : beep, faster when closer
//   cm >= 40      : quiet
//   no echo       : SENSOR ERROR -> LED blinks fast, buzzer OFF
//                   (no echo does NOT prove the path is clear!)
//
// Wiring = Lab 1 LED + Lab 3 sensor, plus the buzzer:
//   Buzzer (+) -> GPIO 14, buzzer (-) -> GND
//   This sketch drives the buzzer with a steady HIGH, so it needs an ACTIVE buzzer.
//   Wire it exactly as the trainer shows for your kit's part: the trainer checks the
//   part's datasheet before class, and adds a transistor driver if the part needs one.

const int LED_PIN = 2;
const int BUZZER_PIN = 14;
const int TRIG_PIN = 47;
const int ECHO_PIN = 21;

const int NEAR_CM = 10;
const int WARN_CM = 40;

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;
  return duration * 0.0343 / 2.0;
}

void setOutputs(bool on) {
  digitalWrite(LED_PIN, on ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, on ? HIGH : LOW);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  float cm = readDistanceCm();

  if (cm < 0) {                                  // INVALID READING
    Serial.println("SENSOR ERROR: no echo");
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, HIGH); delay(50);      // fast LED blink = fault
    digitalWrite(LED_PIN, LOW);  delay(50);
    return;
  }

  Serial.print("distance_cm:");
  Serial.println(cm);

  if (cm < NEAR_CM) {                            // RULE 1: 0 < cm < 10
    setOutputs(true);
    delay(100);
  } else if (cm < WARN_CM) {                     // RULE 2: 10 <= cm < 40
    int pauseMs = map((int)cm, NEAR_CM, WARN_CM, 60, 600);   // map() uses whole numbers
    setOutputs(true);  delay(60);
    setOutputs(false); delay(pauseMs);
  } else {                                       // RULE 3: cm >= 40
    setOutputs(false);
    delay(100);
  }
}
