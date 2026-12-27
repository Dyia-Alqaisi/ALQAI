// Day 4 · Sketch 03 — Offline voice controller (Espressif ESP-SR, pre-trained, NO training)
// Say "Hi ESP" → the small LED (GPIO2) lights = listening → say a command → the RGB LED changes.
//
// WHO TRAINED WHAT
//  Espressif trained the models (already inside the esp32 core 3.3.8):
//    WakeNet9 "Hi ESP" (wake word) · MultiNet7 English (commands) · VADNet (is someone speaking?)
//  WE design the commands (plain English text below), connect the hardware, and TEST it.
//
// Arduino Tools menu (all required):
//   Board: ESP32S3 Dev Module · PSRAM: OPI PSRAM · Flash Size: 16MB
//   Partition Scheme: "ESP SR 16M (3MB APP/6MB SPIFFS/3.9MB MODEL)"
//   WHY: this partition has a "model" area; Upload copies the speech models (srmodels.bin) there.
//
// Wiring (INMP441, power OFF while wiring; unplug the Day 3 servo from GPIO2 first)
//   VDD→3V3, GND→GND, L/R→GND (= left channel), SCK→GPIO1, WS→GPIO47, SD→GPIO21
#include <Arduino.h>
#include "ESP_I2S.h"
#include "ESP_SR.h"

const int PIN_SCK = 1, PIN_WS = 47, PIN_SD = 21;
const int PIN_RGB = 48;          // onboard RGB LED = the "light" we control
const int PIN_LISTEN = 2;        // onboard small LED = "I'm listening for a command"

I2SClass i2s;

// 1) One ID per ACTION (what the board does)
//    WHY "= 1": Espressif's MultiNet docs say command IDs start from 1, never 0.
enum { ACT_RED = 1, ACT_GREEN, ACT_BLUE, ACT_OFF };
const char *ACT_NAME[] = {"none", "red", "green", "blue", "off"};

// 2) The sentences that trigger each action. Plain English, 2–6 words, no digits.
//    Lab C: change ONE sentence or add ONE extra sentence (alias) for an action.
static const sr_cmd_t commands[] = {
  {ACT_RED,   "Turn on the red light"},
  {ACT_GREEN, "Turn on the green light"},
  {ACT_BLUE,  "Turn on the blue light"},
  {ACT_OFF,   "Turn off the light"},
  // {ACT_OFF, "Lights off"},          // example alias: same action, another sentence
};
const int NUM_COMMANDS = sizeof(commands) / sizeof(sr_cmd_t);

void setColor(uint8_t r, uint8_t g, uint8_t b) { rgbLedWrite(PIN_RGB, r, g, b); }

// 3) What happens when ESP-SR hears something. Lines start with a word you can count:
//    WAKE / TIMEOUT / ACTION. Use them on the test sheet.
void onSrEvent(sr_event_t event, int command_id, int phrase_id) {
  switch (event) {
    case SR_EVENT_WAKEWORD:
      Serial.printf("%8lu ms  WAKE     \"Hi ESP\" heard -> say a command\n", millis());
      digitalWrite(PIN_LISTEN, HIGH);
      ESP_SR.setMode(SR_MODE_COMMAND);
      break;
    case SR_EVENT_TIMEOUT:
      Serial.printf("%8lu ms  TIMEOUT  no command -> say \"Hi ESP\" again\n", millis());
      digitalWrite(PIN_LISTEN, LOW);
      ESP_SR.setMode(SR_MODE_WAKEWORD);
      break;
    case SR_EVENT_COMMAND:
      // WHY command_id (not phrase_id): several sentences can share one action.
      if (command_id < ACT_RED || command_id > ACT_OFF) {
        Serial.printf("%8lu ms  IGNORED  unknown command id %d\n", millis(), command_id);
      } else {
        Serial.printf("%8lu ms  ACTION   %-5s  (heard phrase #%d)\n", millis(), ACT_NAME[command_id], phrase_id);
        switch (command_id) {
          case ACT_RED:   setColor(60, 0, 0); break;
          case ACT_GREEN: setColor(0, 60, 0); break;
          case ACT_BLUE:  setColor(0, 0, 60); break;
          case ACT_OFF:   setColor(0, 0, 0);  break;
        }
      }
      // One action per wake word: back to waiting for "Hi ESP" (fewer accidental actions)
      digitalWrite(PIN_LISTEN, LOW);
      ESP_SR.setMode(SR_MODE_WAKEWORD);
      break;
    default:
      break;
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  pinMode(PIN_LISTEN, OUTPUT);
  digitalWrite(PIN_LISTEN, LOW);
  setColor(0, 0, 0);
  if (!psramFound()) { Serial.println("FAIL: no PSRAM. Tools > PSRAM must be 'OPI PSRAM'."); while (true) delay(1000); }

  // The INMP441 sends 24-bit sound inside 32-bit slots; ESP-SR wants 16-bit, 16 kHz, mono.
  i2s.setTimeout(1000);
  i2s.setPins(PIN_SCK, PIN_WS, -1, PIN_SD);
  if (!i2s.begin(I2S_MODE_STD, 16000, I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_MONO, I2S_STD_SLOT_LEFT)) {
    Serial.println("FAIL: I2S did not start (check the mic wires)"); while (true) delay(1000);
  }
  if (!i2s.configureRX(16000, I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_MONO, I2S_RX_TRANSFORM_32_TO_16)) {
    Serial.println("FAIL: 32->16 bit conversion not available"); while (true) delay(1000);
  }

  Serial.printf("Requested phrases (%d), before registration:\n", NUM_COMMANDS);
  for (int i = 0; i < NUM_COMMANDS; i++)
    Serial.printf("  phrase #%d -> %-5s : \"%s\"\n", i, ACT_NAME[commands[i].command_id], commands[i].str);

  ESP_SR.onEvent(onSrEvent);
  bool ok = ESP_SR.begin(i2s, commands, NUM_COMMANDS, SR_CHANNELS_MONO, SR_MODE_WAKEWORD, "M");
  if (!ok) {
    Serial.println("FAIL: ESP-SR did not start. Check: Partition = ESP SR 16M, PSRAM = OPI, then Upload again.");
    while (true) delay(1000);
  }
  Serial.println("Ready. Say \"Hi ESP\". The list above shows requested phrases. Check the registration log and test every phrase.");
}

void loop() { delay(100); }
