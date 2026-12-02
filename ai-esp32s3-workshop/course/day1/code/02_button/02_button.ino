// Day 1 - Lab 2: Button controls the LED (input -> decision -> output)
// Wiring (POWER OFF while wiring):
//   LED:    GPIO 2 -> 220 ohm -> LED (+), LED (-) -> GND        (same as Lab 1)
//   Button: across the breadboard's centre gap. One leg -> GPIO 1,
//           the DIAGONALLY opposite leg -> GND. No resistor: we use the internal pull-up.

const int LED_PIN = 2;
const int BUTTON_PIN = 1;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);   // pin reads HIGH by itself; pressing connects it to GND -> LOW
}

void loop() {
  int state = digitalRead(BUTTON_PIN); // HIGH or LOW

  if (state == LOW) {                  // == means "is equal to". LOW = pressed (pull-up logic)
    digitalWrite(LED_PIN, HIGH);
    Serial.println("pressed");
  } else {
    digitalWrite(LED_PIN, LOW);
    Serial.println("released");
  }
  delay(50);                           // small pause so the Serial Monitor is readable
}
