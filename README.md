# 📡 Custom Serial Communication Protocol (Embedded System Simulation)

## 🚀 Overview
This project implements a **custom serial communication protocol** using a **Finite State Machine (FSM)** in an embedded system environment.

Built and tested using Tinkercad, it simulates how real embedded devices:
- Receive structured data packets  
- Validate and parse incoming data  
- Execute commands  
- Respond with acknowledgements or errors  

---

## 🎯 Features

- 📦 Packet Framing using `< >`  
- 🔍 Input Validation  
  - Length check  
  - Character check  
- 🔐 Checksum Verification  
- 🧠 Finite State Machine (FSM)  
  - IDLE  
  - RUNNING  
  - ERROR  
- ⚙️ Command Execution  
- 📩 Structured Responses  
  - `<ACK>`  
  - `<ERR:LEN>`  
  - `<ERR:CHAR>`  
  - `<ERR:CHK>`  
  - `<ERR:CMD>`  
- 🧩 Modular Code Design  

---

## 🧠 Protocol Format

<ID><CMD><DATA><CHK>

### Example Packet:
<1012>

### Breakdown:

| Field | Description |
|------|------------|
| ID   | Device ID |
| CMD  | Command |
| DATA | Data value |
| CHK  | Checksum |

---

## 🔢 Checksum Logic

(ID + CMD + DATA) % 10

### Example:
1 + 0 + 1 = 2 → Packet: <1012>

---

## ⚙️ Command Mapping

| CMD | Action |
|-----|--------|
| 0   | IDLE |
| 1   | RUNNING |
| 2   | ERROR |

---

## 🔄 System Flow

Input → Packet Detection → Validation → Parsing → Execution → Response

---

## 🧪 Sample Inputs & Outputs

### ✅ Valid Packet
Input:  <1113>  
Output:  
<ACK>  
STATE: RUNNING  
![Output](valid Packet.png)
---

### ❌ Invalid Checksum
Input:  <1115>  
Output:  
<ERR:CHK>  
STATE: ERROR  

---

### ❌ Invalid Length
Input:  <11>  
Output:  
<ERR:LEN>  

---

### ❌ Invalid Characters
Input:  <1a13>  
Output:  
<ERR:CHAR>  
STATE: ERROR  

---

### ❌ Invalid Command
Input:  <1911>  
Output:  
<ERR:CMD>  

---

## 🛠️ Technologies Used

- Embedded C / C++  
- Arduino Framework  
- Serial Communication (UART)  
- Tinkercad  

---

## 👨‍💻 Author

Rushikesh Gaikwad

---
