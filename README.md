# Smart Sustainable Greenhouse Assistant

Automated mini greenhouse on **ESP8266 (NodeMCU)**. Reads temperature, humidity, soil moisture, and light; runs pump, fan, and grow light through relays. Control via **Blynk** (auto or manual) with live status on a **16×2 I2C LCD**.

## How it works

| Condition | Action |
|-----------|--------|
| Soil dry | Pump ON |
| Temp > 30°C | Fan ON |
| Light < 30% | Grow light ON |

**Auto mode** — rules above run automatically.  
**Manual mode** — toggle pump, fan, and light from the Blynk app.

## Wiring

| Part | Pin |
|------|-----|
| DHT11 | D3 |
| Soil sensor | D4 |
| Light sensor | A0 |
| Relay pump | D5 |
| Relay fan | D6 |
| Relay light | D7 |
| LCD (I2C) | `0x27` |

Relays: `LOW` = ON, `HIGH` = OFF.

## Blynk pins

| Pin | Data |
|-----|------|
| V0 | Temperature |
| V1 | Humidity |
| V2 | Light % |
| V3 | Manual pump |
| V4 | Manual fan |
| V5 | Manual light |
| V6 | Auto / manual |
| V7 | Soil state |

## Setup

1. [Arduino IDE](https://www.arduino.cc/en/software) + **NodeMCU 1.0 (ESP-12E)** board.
2. Libraries: **Blynk**, **DHT**, **LiquidCrystal I2C**.
3. Copy `firmware/greenhouse_assistant/config.example.h` → `config.h` and add Wi‑Fi + Blynk token.
4. Open `firmware/greenhouse_assistant/greenhouse_assistant.ino` and upload.

## Repo contents

```
firmware/greenhouse_assistant/   Arduino sketch
README.md
```

Reports and course documents stay on your PC — not in this repo.

## Stack

ESP8266 · DHT11 · Blynk · Arduino
