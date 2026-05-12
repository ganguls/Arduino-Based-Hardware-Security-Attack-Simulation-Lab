/*
  MITM Simulation - Device B (Receiver)
  Hardware Security Attack Simulation Lab
  Educational Model
*/

#include <SoftwareSerial.h>

const int RX_PIN = 7;
const int TX_PIN = 8;
const int STATUS_LED = 13;

SoftwareSerial relaySerial(RX_PIN, TX_PIN);

void setup() {
  pinMode(STATUS_LED, OUTPUT);
  Serial.begin(9600);
  relaySerial.begin(9600);

  Serial.println("--- MITM LAB: RECEIVER (DEVICE B) STARTING ---");
  Serial.println("Waiting for data from Device A...");
}

void loop() {
  if (relaySerial.available()) {
    String incoming = relaySerial.readStringUntil('\n');
    
    Serial.print("Received Data: ");
    Serial.println(incoming);

    // Demonstration of trust failure
    if (incoming.indexOf("AUTH_CODE_9872") >= 0) {
      Serial.println("[TRUSTED]: Authentication successful.");
      blinkLED(2, 500);
    } else if (incoming.indexOf("MALICIOUS_CMD") >= 0) {
      Serial.println("[SECURITY ALERT]: Unauthorized command received!");
      blinkLED(5, 100);
    } else {
      Serial.println("[WARN]: Unknown or Corrupted message.");
    }
  }
}

void blinkLED(int count, int delayMs) {
  for (int i = 0; i < count; i++) {
    digitalWrite(STATUS_LED, HIGH);
    delay(delayMs);
    digitalWrite(STATUS_LED, LOW);
    delay(delayMs);
  }
}
