// Day 1 - Lab 1: Blink
// Goal: prove the board, cable and Arduino IDE work.
// Wiring (POWER OFF while wiring):
//   GPIO 2 -> 220 ohm resistor -> LED long leg (+, anode). LED short leg (-, cathode) -> GND.
// GPIO 2 also drives the small on-board LED, so it blinks too (useful upload check).

const int LED_PIN = 2;           // named constant: the pin that drives the LED

void setup() {
  Serial.begin(115200);          // open the serial channel to the laptop
  pinMode(LED_PIN, OUTPUT);      // this pin will drive voltage out
  Serial.println("Hello from the ESP32-S3!");
}

void loop() {
  digitalWrite(LED_PIN, HIGH);   // 3.3 V on the pin -> LED on
  Serial.println("LED ON");
  delay(500);                    // wait 500 ms (half a second)

  digitalWrite(LED_PIN, LOW);    // 0 V on the pin -> LED off
  Serial.println("LED OFF");
  delay(500);
}
