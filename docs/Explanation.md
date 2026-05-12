# Simulation Explanation Document

This document explains the technical concepts demonstrated in the Hardware Security Lab.

## 1. Man-in-the-Middle (MITM) Concepts

### The "Trust" Vulnerability
In this simulation, **Device B** trusts any data arriving on its Serial port. It assumes the data came directly and securely from **Device A**. 
However, the **Relay** sits physically in the middle.

### Attack Phases Demonstrated:
1. **Passive Interception (PASS)**: The Relay reads every byte (Logging) but forwards it unchanged. Device A and B have no idea a third party is listening. *This is a breach of Confidentiality.*
2. **Active Tampering (MANIPULATE)**: The Relay identifies a specific string (`AUTH_CODE_9872`) and replaces it with a command (`MALICIOUS_CMD`). Device B executes the command thinking it was authorized by Device A. *This is a breach of Integrity.*
3. **Denial of Service (BLOCK)**: The Relay stops forwarding traffic entirely. *This is a breach of Availability.*

---

## 2. Side-Channel Attack (SCA) Concepts

### Physical Information Leakage
Most computer systems leak information indirectly through physical properties. This simulation demonstrates three types:

#### 2.1 Timing Attacks
The code in `Source.ino` uses a conditional delay:
```cpp
int delayTime = bit ? 150 : 50; 
```
The **Probe** measures the duration of the signal. By seeing that a pulse lasts 150ms, it "knows" the secret bit is a `1` without ever reading the internal memory of the Source Arduino.

#### 2.2 Power Analysis (Simulated)
Hardware uses more power when performing complex operations (like processing a `1` vs a `0`). 
```cpp
analogWrite(PIN_LEAK_POWER, bit ? 200 : 20);
```
We simulate this by outputting different voltage levels. The **Probe** uses `analogRead()` to see these fluctuations. Even if the data was "encrypted," the power fluctuation might still reveal the key.

#### 2.3 Optical Side-Channel
LEDs often blink or change intensity based on data processing. 
```cpp
analogWrite(PIN_LEAK_OPTICAL, bit ? 255 : 50);
```
An attacker with a high-speed camera or light sensor could reconstruct the data from across the room.

---

## Educational Goal
The purpose of these simulations is to show that **physical proximity** and **unencrypted communication** are major security risks. It teaches students that security must be implemented at the protocol level (encryption/signatures) and the hardware level (constant-time code/shielding).
