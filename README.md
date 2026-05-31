# ⛑️ Smart Mining Helmet — Hazardous Event Detection System

An IoT-based smart helmet for real-time safety monitoring of underground 
mine workers. Detects hazardous gases, temperature anomalies, person fall, 
and helmet removal — sending instant GSM alerts to supervisors at the 
base station.

**Published at ICEI-2022** — International Conference on Engineering 
Innovation, Jain Institute of Technology, Davangere, India.

---

## 🔍 Problem

Every year thousands of miners die in underground accidents due to:
- Hazardous gas explosions (LPG, Butane, CO)
- High temperature environments
- Falls and loss of consciousness
- Not wearing protective equipment

No real-time monitoring system existed to alert supervisors immediately.

---

## ✅ Solution

A wearable smart helmet with embedded sensors that continuously monitors 
the miner's environment and sends SMS alerts via GSM when any threshold 
is exceeded.

---

## 🏗️ System Architecture
Sensors (Gas, Temp, Accelerometer, Limit Switch)
│
Arduino Uno
│
┌───────────┴───────────┐
APR33A3                  SIM800L
Voice Kit                 GSM Module
(local alert)         (SMS to supervisor)
│                      │
"GAS DETECTED"    Alert SMS to base station

---

## 🔥 Features

- **Gas Detection** — MQ6 sensor detects LPG and Butane above threshold
- **Temperature Monitoring** — DHT11 sensor triggers alert above 35°C
- **Fall Detection** — ADXL335 3-axis accelerometer detects miner falls
- **Helmet Removal Detection** — Limit switch detects if helmet is removed
- **GSM Alerts** — SIM800L sends SMS to up to 4 supervisor numbers
- **Voice Alerts** — APR33A3 plays pre-recorded audio messages locally
- **LCD Display** — Real-time sensor readings on 16x2 I2C LCD

---

## 🛠️ Hardware Components

| Component | Purpose | Cost (INR) |
|-----------|---------|-----------|
| Arduino Uno (ATmega328P) | Main microcontroller | ₹585 |
| SIM800L GSM Module | SMS alerts to base station | ₹1399 |
| ADXL335 Accelerometer | 3-axis fall detection | — |
| DHT11 Temperature Sensor | Temperature monitoring | ₹270 |
| MQ6 Gas Sensor | LPG/Butane detection | ₹265 |
| APR33A3 Voice Kit | Local voice alerts | ₹500 |
| Limit Switch | Helmet removal detection | ₹150 |
| 16x2 I2C LCD Display | Real-time display | — |
| Speaker | Audio output | ₹179 |
| **Total** | | **₹4,557** |

---

## ⚙️ Tech Stack

| Layer | Technology |
|-------|-----------|
| Microcontroller | Arduino Uno (ATmega328P) |
| Language | Embedded C (Arduino IDE) |
| Communication | GSM/GPRS (SIM800L), AT Commands |
| Sensors | DHT11, MQ6, ADXL335, LM35 |
| Display | 16x2 I2C LCD |

---

## 🚨 Alert Triggers

| Event | Sensor | Threshold | Alert |
|-------|--------|-----------|-------|
| Gas detected | MQ6 | GSVal ≥ 30 | SMS + Voice |
| High temperature | DHT11 | Temp ≥ 35°C | SMS + Voice |
| Person fall (H) | ADXL335 | XVal ≤ 30 or ≥ 45 | SMS + Voice |
| Person fall (V) | ADXL335 | YVal ≥ 45 or ≤ 33 | SMS + Voice |

---

## 🚀 How to Run

1. Install Arduino IDE
2. Install libraries: `LiquidCrystal_I2C`, `DHT`, `SoftwareSerial`
3. Open `helmet_system.ino`
4. Update supervisor phone numbers in the code:
```cpp
#define MGMTNum1 "+91XXXXXXXXXX"
#define MGMTNum2 "+91XXXXXXXXXX"
```
5. Upload to Arduino Uno
6. Insert SIM card into SIM800L module
7. Power on — system initializes and sends "All is Well" SMS

---

## 📁 Project Structure
smart-mining-helmet/
├── helmet_system.ino    # Main Arduino code
├── README.md
└── docs/
└── circuit_diagram.png   # Add your circuit diagram image

---

## 📄 Publication

Published at **ICEI-2022** (International Conference on Engineering 
Innovation), organized by Jain Institute of Technology, Davangere, 
India, June 3, 2022.

Authors: Chetan H.R., Akhila A.R., Adithi S. Renake, 
Bhoomika M.N., Priyanka K.