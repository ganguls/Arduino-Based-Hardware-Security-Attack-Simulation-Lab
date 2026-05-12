# Circuit Diagram & Hardware Setup

This document provides the wiring instructions for the Hardware Security Attack Simulation Lab.

## Part 1: Man-in-the-Middle (MITM) Setup

### 1.1 Connections Overview
We use three Arduinos: **Sender (A)**, **Relay (M)**, and **Receiver (B)**.

| Source Pin (From) | Destination Pin (To) | Description |
| :--- | :--- | :--- |
| **Sender (A)** Pin 3 (TX) | **Relay (M)** Pin 2 (RX) | Communication Link 1 |
| **Relay (M)** Pin 8 (TX) | **Receiver (B)** Pin 7 (RX) | Communication Link 2 |
| **GND (A)** | **GND (M)** | Common Ground (Required!) |
| **GND (M)** | **GND (B)** | Common Ground (Required!) |

### 1.2 Indicators (Relay Node)
Connect LEDs to the Relay Arduino to visualize the attack state:
- **Pin 4**: Yellow LED (Interception Active)
- **Pin 5**: Red LED (Tampering/Modification Active)
- **Pin 6**: Green LED (Forwarding Active)
- *All LEDs should have a 220-ohm resistor in series to GND.*

---

## Part 2: Side-Channel Attack Setup

### 2.1 Connections Overview
We use two Arduinos: **Source (Target)** and **Probe (Attacker)**.

| Source Pin (From) | Probe Pin (To) | Description |
| :--- | :--- | :--- |
| **Source** Pin 10 | **Probe** Pin A0 | "Power" Leakage Path |
| **GND** | **GND** | Common Ground |

### 2.2 Indicators (Source Node)
- **Pin 9**: Blue LED (Optical Leakage simulation)
- **Pin 13**: Built-in LED (Processing indicator)

### 2.3 Side-Channel Path Details
- **Timing**: Observed by the Probe monitoring how long Pin A0 stays high.
- **Power**: Observed by the Probe reading the analog voltage level on A0.
- **Optical**: Observed by the human eye or a photo-resistor (LDR) connected to the Probe.

---

## 2.4 Important Notes
1. **Common Ground**: Always ensure all Arduinos share a common Ground (GND) wire, otherwise serial signals will be floating and corrupted.
2. **Serial Ports**: When uploading code, disconnect Pin 0 and Pin 1 if you are using them (though this project uses `SoftwareSerial` to avoid this issue).
