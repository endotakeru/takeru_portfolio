#include <IRremote.hpp>
#define IR_RECEIVE_PIN 2
#define RELAY_PIN 8

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // relay off at start
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
}

void loop() {
  if (IrReceiver.decode()) {
    // Simulate a button press: close the contacts briefly
    digitalWrite(RELAY_PIN, HIGH);
    delay(300); // "press" duration
    digitalWrite(RELAY_PIN, LOW);
    Serial.print("Command: 0x");
    Serial.println(IrReceiver.decodedIRData.command, HEX);
    IrReceiver.resume();
  }
}