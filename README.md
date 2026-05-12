# Arduino-Based Hardware Security Attack Simulation Lab

This lab provides a controlled, ethical environment for learning Man-in-the-Middle (MITM) and Side-Channel attack concepts using Arduino Uno.

## Project Contents

### 1. Man-in-the-Middle (MITM) Simulation
Located in `/MITM`:
- `Sender/`: Device A, sends sensitive data.
- `Relay/`: The Interceptor, can PASS, MANIPULATE, or BLOCK data.
- `Receiver/`: Device B, the target system.

### 2. Side-Channel Simulation
Located in `/SideChannel`:
- `Source/`: The target device leaking info via Timing, Optical, and Power channels.
- `Probe/`: The attacker device reconstructing the leaked secret.

### 3. Monitoring & Visualization
- `dashboard.py`: A Python-based CLI dashboard to monitor the MITM relay in real-time.

## Documentation
- [Circuit Diagram](docs/Circuit_Diagram.md): Hardware wiring guide.
- [Educational Explanation](docs/Explanation.md): Deep dive into the attack concepts.
- [Security Analysis](docs/Security_Analysis.md): Vulnerability report and countermeasures.

## How to Run
1. **Hardware Setup**: Follow the [Circuit Diagram](docs/Circuit_Diagram.md).
2. **Code Upload**: Upload the `.ino` files to the respective Arduino boards using the Arduino IDE.
3. **Serial Monitoring**:
   - Open the Serial Monitor for the **Relay** to see interception logs.
   - Run `python dashboard.py` for a visual experience (ensure `pyserial` and `rich` are installed).
4. **Interact**:
   - In the Relay Serial Monitor, type 'P', 'M', or 'B' to change the attack mode.

---
**Safety Warning**: This project is for educational purposes only. It operates in a closed environment and does not interact with external networks or real-world devices.
