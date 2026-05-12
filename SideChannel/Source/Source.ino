/*
  Side-Channel Simulation - Target Device (Source)
  Hardware Security Attack Simulation Lab
  Educational Model
*/

const int PIN_LEAK_OPTICAL = 9;  // PWM LED for optical leakage
const int PIN_LEAK_POWER   = 10; // Simulated power fluctuation pin
const int PIN_PROCESSING   = 13; // Status LED

// The "Secret" to be leaked
byte secretKey = 0b10100110; 

void setup() {
  pinMode(PIN_LEAK_OPTICAL, OUTPUT);
  pinMode(PIN_LEAK_POWER, OUTPUT);
  pinMode(PIN_PROCESSING, OUTPUT);
  Serial.begin(9600);
  
  Serial.println("--- SIDE-CHANNEL LAB: SOURCE STARTING ---");
  Serial.println("Processing secret key...");
}

void loop() {
  Serial.print("Leaking secret key via Side-Channels...");
  
  for (int i = 7; i >= 0; i--) {
    bool bit = bitRead(secretKey, i);
    
    digitalWrite(PIN_PROCESSING, HIGH);
    
    // 1. Timing Side-Channel
    // Process '1' takes longer than '0'
    int delayTime = bit ? 150 : 50; 
    
    // 2. Optical Side-Channel (Intensity)
    // Bit '1' is slightly brighter or has a specific pattern
    analogWrite(PIN_LEAK_OPTICAL, bit ? 255 : 50);
    
    // 3. Simulated Power Side-Channel
    // Bit '1' causes higher "voltage drain" (simulated)
    analogWrite(PIN_LEAK_POWER, bit ? 200 : 20);

    delay(delayTime); 
    
    // Reset leakage signals
    analogWrite(PIN_LEAK_OPTICAL, 0);
    analogWrite(PIN_LEAK_POWER, 0);
    digitalWrite(PIN_PROCESSING, LOW);
    
    delay(200); // Inter-bit gap
  }
  
  Serial.println(" Cycle Complete.");
  delay(5000); // Wait before next leakage cycle
}
