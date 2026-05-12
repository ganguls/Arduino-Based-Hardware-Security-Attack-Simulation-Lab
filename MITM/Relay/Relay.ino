/*
  MITM Simulation - Relay Node (Interception)
  Hardware Security Attack Simulation Lab
  Educational Model
*/

#include <SoftwareSerial.h>

// Pins for Communication
const int SENDER_RX = 2;
const int SENDER_TX = 3;
const int RECEIVER_RX = 7;
const int RECEIVER_TX = 8;

// Indicator Pins
const int LED_INTERCEPT = 4; // Yellow
const int LED_TAMPER    = 5; // Red
const int LED_FORWARD   = 6; // Green

SoftwareSerial senderSerial(SENDER_RX, SENDER_TX);
SoftwareSerial receiverSerial(RECEIVER_RX, RECEIVER_TX);

// Simulation State
enum MITM_MODE { PASS, MANIPULATE, BLOCK };
MITM_MODE currentMode = PASS;

void setup() {
  pinMode(LED_INTERCEPT, OUTPUT);
  pinMode(LED_TAMPER, OUTPUT);
  pinMode(LED_FORWARD, OUTPUT);
  
  Serial.begin(9600);         // Logs to PC (The "Attacker's" Screen)
  senderSerial.begin(9600);   // To Device A
  receiverSerial.begin(9600); // To Device B

  Serial.println("--- MITM LAB: RELAY (INTERCEPTOR) STARTING ---");
  Serial.println("Monitoring communication between Device A and Device B...");
  Serial.println("Type 'P' for PASS, 'M' for MANIPULATE, 'B' for BLOCK.");
}

void loop() {
  // Check for command from PC to change attack mode
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == 'P' || cmd == 'p') {
      currentMode = PASS;
      Serial.println("[!] MODE: PASS (Transparent Interception)");
    } else if (cmd == 'M' || cmd == 'm') {
      currentMode = MANIPULATE;
      Serial.println("[!] MODE: MANIPULATE (Active Tampering)");
    } else if (cmd == 'B' || cmd == 'b') {
      currentMode = BLOCK;
      Serial.println("[!] MODE: BLOCK (Denial of Service)");
    }
  }

  // Handle data from Sender (A) to Receiver (B)
  if (senderSerial.available()) {
    digitalWrite(LED_INTERCEPT, HIGH);
    String data = senderSerial.readStringUntil('\n');
    
    Serial.print("[INTERCEPTED]: ");
    Serial.println(data);

    if (currentMode == PASS) {
      digitalWrite(LED_FORWARD, HIGH);
      receiverSerial.println(data);
      Serial.println("[LOG]: Forwarded message unchanged.");
      delay(100);
      digitalWrite(LED_FORWARD, LOW);
    } 
    else if (currentMode == MANIPULATE) {
      digitalWrite(LED_TAMPER, HIGH);
      String tampered = data;
      tampered.replace("AUTH_CODE_9872", "MALICIOUS_CMD_ROOT");
      receiverSerial.println(tampered);
      Serial.print("[LOG]: Tampered and Forwarded: ");
      Serial.println(tampered);
      delay(100);
      digitalWrite(LED_TAMPER, LOW);
    } 
    else if (currentMode == BLOCK) {
      Serial.println("[LOG]: Blocked transmission.");
      // Do nothing
    }

    digitalWrite(LED_INTERCEPT, LOW);
  }
}
