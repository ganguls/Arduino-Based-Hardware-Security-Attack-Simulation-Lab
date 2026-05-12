# Security Analysis Report

**Project Title:** Arduino-Based Hardware Security Attack Simulation Lab
**Date:** 2026-05-12
**Classification:** Educational / Defensive Training

## 1. Vulnerability: Unauthenticated Serial Communication
- **Description**: The communication between Device A and Device B lacks any form of cryptographic authentication or integrity checking.
- **Impact**: High. An attacker (Relay) can read and modify all traffic.
- **Root Cause**: Trust is based on physical connection rather than identity verification.
- **Countermeasure**: Implement Message Authentication Codes (MAC) or Digital Signatures (e.g., using a library like `Crypto` for Arduino). Even a simple checksum would detect (but not prevent) accidental tampering.

## 2. Vulnerability: Cleartext Data Transmission
- **Description**: Sensitive data (`AUTH_CODE_9872`) is sent as plain text.
- **Impact**: Critical. Confidentiality is non-existent.
- **Root Cause**: Lack of encryption.
- **Countermeasure**: Use lightweight symmetric encryption (like AES-128 or ChaCha20) suitable for 8-bit microcontrollers.

## 3. Vulnerability: Variable-Time Execution (Side-Channel)
- **Description**: The time taken to process a bit depends on the bit's value.
- **Impact**: Medium to High (depending on physical access).
- **Root Cause**: Use of conditional logic (`if/else` or `bit ? x : y`) that affects execution flow and power draw.
- **Countermeasure**: **Constant-Time Programming**. Ensure that every operation takes the exact same number of clock cycles regardless of the input data. Avoid branching on secret data.

## 4. Vulnerability: Electromagnetic/Optical Leakage
- **Description**: Physical indicators (LEDs) and simulated power lines fluctuate in correlation with secret data.
- **Impact**: Low to Medium.
- **Root Cause**: Lack of hardware shielding and noise injection.
- **Countermeasure**: 
  - **Hardware**: Use Faraday cages or shielding.
  - **Software**: Use "Blinding" or "Masking" techniques where random noise is added to the signal to hide the correlation with the secret key.

---

## Conclusion
This lab demonstrates that "Security by Obscurity" (assuming no one is listening) is not a valid defense. True security must be built into the communication protocol and the implementation of algorithms to resist both logical and physical attacks.
