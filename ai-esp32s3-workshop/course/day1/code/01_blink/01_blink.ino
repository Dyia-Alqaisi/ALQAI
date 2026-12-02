// Day 1 - Lab 1: Blink
// Goal: prove the board, cable and Arduino IDE work.
// Wiring: GPIO 21 -> 220 ohm resistor -> LED long leg (+). LED short leg (-) -> GND.

const int LED_PIN = 21;          // the pin that drives the LED

void setup() {
  Serial.begin(115200);          // open the text channel to the laptop (115200 bits per second)
  pinMode(LED_PIN, OUTPUT);      // this pin will SEND voltage out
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
