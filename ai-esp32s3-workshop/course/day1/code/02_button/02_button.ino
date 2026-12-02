// Day 1 - Lab 2: Button controls the LED (input -> decision -> output)
// Wiring:
//   LED:    GPIO 21 -> 220 ohm -> LED (+), LED (-) -> GND
//   Button: one leg -> GPIO 1, the opposite leg -> GND  (no resistor needed: we use the internal pull-up)

const int LED_PIN = 21;
const int BUTTON_PIN = 1;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);   // pin reads HIGH by itself; pressing the button connects it to GND -> LOW
}

void loop() {
  int state = digitalRead(BUTTON_PIN); // read the pin: HIGH (1) or LOW (0)

  if (state == LOW) {                  // LOW means the button IS pressed (pull-up logic is "upside down")
    digitalWrite(LED_PIN, HIGH);
    Serial.println("pressed");
  } else {
    digitalWrite(LED_PIN, LOW);
    Serial.println("released");
  }
  delay(50);                           // small pause so the Serial Monitor is readable
}
