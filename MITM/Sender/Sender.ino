/*
  MITM Simulation - Device A (Sender)
  Hardware Security Attack Simulation Lab
  Educational Model
*/

#include <SoftwareSerial.h>

// Communication pins
const int RX_PIN = 2;
const int TX_PIN = 3;
const int STATUS_LED = 13;

SoftwareSerial relaySerial(RX_PIN, TX_PIN);

void setup() {
  pinMode(STATUS_LED, OUTPUT);
  Serial.begin(9600);      // Debugging to PC
  relaySerial.begin(9600); // Communication to Relay
  
  Serial.println("--- MITM LAB: SENDER (DEVICE A) STARTING ---");
  Serial.println("Sending periodic messages to Device B via Relay...");
}

void loop() {
  // Simulate a sensitive data packet
  String secretMessage = "TX_SEC_DATA: AUTH_CODE_9872";
  
  digitalWrite(STATUS_LED, HIGH);
  Serial.print("Sending: ");
  Serial.println(secretMessage);
  
  relaySerial.println(secretMessage);
  
  digitalWrite(STATUS_LED, LOW);
  
  // Wait for 3 seconds before next transmission
  delay(3000);
}
