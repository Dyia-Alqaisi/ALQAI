// Day 1 - Lab 4 (challenge): Parking-sensor alarm  = Sense -> Think (a RULE) -> Act
// The closer the object, the faster the buzzer beeps. Under 10 cm it beeps non-stop.
//
// Wiring = Lab 2 LED + Lab 3 sensor, plus:
//   Active buzzer (+) -> GPIO 14, buzzer (-) -> GND
//   (active buzzer = the one with a sealed top / sticker; it beeps when it simply gets HIGH)

const int LED_PIN = 21;
const int BUZZER_PIN = 14;
const int TRIG_PIN = 47;
const int ECHO_PIN = 48;

const float NEAR_CM = 10.0;    // closer than this: continuous alarm
const float WARN_CM = 40.0;    // closer than this: beeping starts

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;
  return duration * 0.0343 / 2.0;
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
  Serial.print("distance_cm:");
  Serial.println(cm);

  if (cm > 0 && cm < NEAR_CM) {                  // RULE 1: very close -> always on
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
    delay(100);
  } else if (cm > 0 && cm < WARN_CM) {           // RULE 2: close -> beep; pause grows with distance
    int pauseMs = map((int)cm, (int)NEAR_CM, (int)WARN_CM, 60, 600);
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
    delay(60);
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    delay(pauseMs);
  } else {                                        // RULE 3: far or no echo -> quiet
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    delay(100);
  }
}
