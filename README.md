# Project 3 – Digital Security System
Arduino-based Digital Security System using a 4x4 Keypad, 16x2 LCD, and PIR motion sensor, developed during the Soft Nexis Technology Embedded Systems Internship.

## Overview
This project implements two security tasks using an Arduino:
1. **Task 1 – Password Lock with Keypad & LCD**: User enters a 4-digit PIN on a keypad; LCD masks input with `*`; correct PIN grants access (Blue LED + "ACCESS GRANTED"), wrong PIN denies access (Red LED flash + "ACCESS DENIED").
2. **Task 2 – PIR Motion Alarm (Combined System)**: Adds a PIR sensor and buzzer on top of Task 1. When armed and motion is detected, the alarm triggers (buzzer + LCD alert); entering the correct PIN disarms it.

**Note:** The Arduino Uno R3 clone used for this build has a hardware fault — digital pin 13 is permanently latched HIGH and can't be driven LOW. This forced a pin reassignment for the Red LED; see `Write-Up.md` for full details on the issue and the fix.

## Hardware Used
- Arduino Uno R3 (clone)
- 4x4 Matrix Keypad
- 16x2 LCD Display (HD44780)
- 10kΩ Potentiometer (LCD contrast)
- PIR Motion Sensor (HC-SR501)
- Active Buzzer Module
- Blue LED (access granted indicator)
- Red LED (access denied / alarm indicator)
- 2x 220Ω resistors (for LEDs)
- Breadboard + jumper wires

## Task 1 – Password Lock (Keypad + LCD)
**File:** `Task-1.ino`

| From | To | Note |
|---|---|---|
| Keypad Pins 1–4 (Rows) | Arduino Pins 2, 3, 4, 5 | Row scan lines |
| Keypad Pins 5–8 (Cols) | Arduino Pins 6, 7, 8, 9 | Column scan lines |
| LCD RS | Arduino Pin 10 | Register select |
| LCD EN | Arduino Pin 11 | Enable clock |
| LCD D4–D7 | Arduino A0–A3 | 4-bit data lines |
| LCD V0 | Potentiometer wiper | Contrast control |
| Blue LED Anode (+) | Arduino Pin 12 via 220Ω resistor | Access granted indicator |
| Red LED Anode (+) | **Arduino Pin A4** via 220Ω resistor | Access denied indicator (moved from Pin 13 — see Known Issues) |

- **Password:** hardcoded 4-digit PIN, stored as a `String`
- **Confirm / Clear:** `#` submits entry, `*` clears entry
- **Logic:** Reads keypad input, masks digits with `*` on LCD; on `#`, compares entered PIN to stored password and drives the Blue/Red LED + LCD message accordingly.

## Task 2 – PIR Motion Alarm (Combined System)
**File:** `Task-2.ino`

| From | To | Note |
|---|---|---|
| PIR Sensor VCC | Arduino 5V | Power supply |
| PIR Sensor GND | Arduino GND | Ground |
| PIR Sensor OUT | Arduino Pin **A4** | Motion detection input |
| Buzzer Positive (+) | Arduino Pin A5 | Alarm sound trigger |
| Red LED Anode (+) | **Arduino Pin 13** via 220Ω resistor | Alarm indicator (see Known Issues — stays solid, doesn't flash) |
| *(Keypad, LCD, Blue LED wiring same as Task 1)* | | |

- **Armed state:** Blue LED steady ON, PIR actively monitored
- **Alarm trigger:** Motion detected → buzzer tone + LCD "! INTRUDER !" + Red LED
- **Disarm:** Correct PIN within alarm window silences alarm and re-arms system
- **Auto-timeout:** Alarm auto-clears after 10 seconds if not disarmed
- **Toggle:** `*` key arms/disarms the system manually

## Known Issues
- **Pin 13 stuck HIGH:** this board's pin 13 can't be driven LOW. Red LED was moved to A4 for Task 1. In Task 2, A4 is needed for the PIR sensor, so Red LED had to go back to pin 13 — it stays always lit during an alarm instead of flashing. Buzzer + LCD alert still fully communicate the alarm state. Full explanation in `Write-Up.md`.

**Required Libraries:** `Keypad` by Mark Stanley/Alexander Brevig, `LiquidCrystal` (built-in)

## Repository Structure
```
Project-3-Digital-Security-System/
├── README.md
├── Task-1.ino
├── Task-2.ino
├── Write-Up.md
└── Media/
    ├── Task-1/
    │   ├── Task-1_Image_1.jpg
    │   ├── Task-1_Image_2.jpg
    │   ├── Task-1_Image_3.jpg
    │   ├── Task-1_Image_4.jpg
    │   └── Task-1_Video.mp4
    └── Task-2/
        ├── Task-2_Image_1.jpg
        ├── Task-2_Image_2.jpg
        ├── Task-2_Video_1.mp4
        ├── Task-2_Video_2.mp4
        └── Task-2_Video_3.mp4
```
