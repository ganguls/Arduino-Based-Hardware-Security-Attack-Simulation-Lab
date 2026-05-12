/*
  Side-Channel Simulation - Attacker Device (Probe)
  Hardware Security Attack Simulation Lab
  Educational Model
*/

const int PROBE_ANALOG_PIN = A0; // Connect to Source PIN 10
const int THRESHOLD = 100;      // Decision threshold for Power leakage

void setup() {
  Serial.begin(9600);
  Serial.println("--- SIDE-CHANNEL LAB: PROBE (ATTACKER) STARTING ---");
  Serial.println("Monitoring physical signals for information leakage...");
}

void loop() {
  int sensorValue = analogRead(PROBE_ANALOG_PIN);
  
  // Wait for a signal burst
  if (sensorValue > 10) {
    unsigned long startTime = millis();
    String recoveredBits = "";
    
    // Attempt to capture 8 bits
    for(int i=0; i<8; i++) {
      // Sample during the pulse
      int activeSample = analogRead(PROBE_ANALOG_PIN);
      unsigned long pulseStart = millis();
      
      // Wait for pulse to end to measure timing
      while(analogRead(PROBE_ANALOG_PIN) > 10) {
        // Just wait
      }
      unsigned long pulseDuration = millis() - pulseStart;
      
      // Analysis:
      // If pulseDuration > 100ms -> likely a '1' (Timing Analysis)
      // If activeSample > THRESHOLD -> likely a '1' (Power Analysis)
      
      if (pulseDuration > 100 || activeSample > THRESHOLD) {
        recoveredBits += "1";
      } else {
        recoveredBits += "0";
      }
      
      // Wait for next pulse
      unsigned long gapStart = millis();
      while(analogRead(PROBE_ANALOG_PIN) < 10 && (millis() - gapStart < 1000)) {
        // Just wait
      }
    }
    
    Serial.print("[RECOVERED]: ");
    Serial.println(recoveredBits);
    
    // Educational note
    if (recoveredBits == "10100110") {
      Serial.println("[!] SUCCESS: Secret Key fully leaked and reconstructed.");
    } else {
      Serial.println("[?] Partial capture. Signal noise or misalignment.");
    }
    
    delay(2000); // Wait for next cycle
  }
}
