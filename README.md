[README-2.md](https://github.com/user-attachments/files/35706939/README-2.md)
# The Smart Backpack

An Arduino-based packing reminder system that tracks RFID-tagged school supplies and alerts the user when items are missing at a scheduled time.

Built for the May 2023 CIJE project showcase at Mesivta Ateres Yaakov.

## How it works

Three RFID tags represent a textbook, binder, and pencil case. Scanning a recognized tag toggles that item's status between packed and missing. The LCD displays the scanned and missing item counts.

The user sets a reminder time using physical buttons. When that time arrives, if any items are marked missing, the system displays their names and activates a buzzer and flashing LED.

Tracking is scan-based: the system records the user's scans rather than continuously detecting whether an item is physically inside the backpack.

## Features

- RFID UID matching for three registered items
- Per-item packed/missing state tracking
- LCD display of the date, time, alarm status, and item counts
- User-configurable reminder time
- Audible and visual missing-item alerts
- Physical controls for setting and enabling/disabling the alarm
- Custom enclosure for the assembled electronics

## Hardware

- Arduino Uno-compatible board
- MFRC522 RFID reader and three RFID tags
- DS1302 real-time clock
- I²C character LCD; the photographed unit is a 20×4 display
- Five push buttons with 10 kΩ resistors
- Buzzer
- LED with an appropriate current-limiting resistor
- Wiring, prototyping hardware, power source, and enclosure

## Software

The Arduino C++ sketch uses:

- `Wire.h`
- `LiquidCrystal_I2C.h`
- `ThreeWire.h`
- `RtcDS1302.h`
- `toneAC.h`
- `MFRC522.h`
- `Arduino.h`

Install the external libraries through Arduino IDE's Library Manager or their respective repositories. Library versions were not recorded with the original project.

## Pin assignments

The following assignments reflect the archived source code.

| Component | Connection |
|---|---|
| Button 1: decrease alarm minute | A2 |
| Button 2: increase alarm minute | A0 |
| Button 3: decrease alarm hour | A1 |
| Button 4: increase alarm hour | A3 |
| Button 5: alarm control | D8 |
| LED | D3 |
| Buzzer | D2 |
| RFID SDA / SS | D10 |
| RFID SCK | D13 |
| RFID MOSI | D11 |
| RFID MISO | D12 |
| RFID RST | D9 |
| RFID power | 3.3V |
| RTC CLK | D4 |
| RTC DAT | D5 |
| RTC RST / CE | D6 |
| RTC power | 5V |
| LCD SDA | Uno SDA / A4 |
| LCD SCL | Uno SCL / A5 |

Components share a common ground. The original button wiring notes specify 10 kΩ resistors; the sketch uses `INPUT` rather than internal pull-up mode.

**Documentation discrepancy:** The original website lists the buzzer on D4, while the source assigns it to D2 and uses D4 for the RTC clock. The surviving photos do not resolve the actual buzzer connection.

## Setup

1. Open `SmartBackpack.ino` in Arduino IDE.
2. Install the required libraries.
3. Select the appropriate board and serial port.
4. Replace `book1UID`, `book2UID`, and `book3UID` with the UIDs of your tags.
5. Update the item names if needed.
6. Check the wiring and LCD configuration against your hardware.
7. Compile and upload the sketch.

On every startup, the sketch resets the RTC to the sketch’s compilation date and time.

## Controls and usage

1. Scan an item's tag to mark it packed.
2. Scan it again to mark it missing.
3. Use the minute and hour buttons to configure the reminder time.
4. Use the alarm-control button to enable or disable the reminder.
5. At the scheduled time, missing items trigger the LCD message, buzzer, and LED.
6. Press the alarm-control button to stop an active alert.

Only registered tag UIDs affect item status.

## Source and preservation notes

This repository preserves source code recovered from the original project website. Photos document the assembled, powered project.

The recovered source has not been compile-tested or revalidated on the original hardware. Known details to review before rebuilding include:

- The photographed LCD is 20×4, while the archived sketch initializes it as 16×4.
- One comment was split across lines on the website; the continuation beginning `chars: index 0=OFF, index 1=ON` must remain commented.
- The website's buzzer pin differs from the source, as noted above.
- Blocking delays limit responsiveness during display updates and alerts.
- The three item UIDs and names are configured in the source rather than through an enrollment interface.

## Project portfolio

The original website includes project background, design notes, and photographs:

[Smart Backpack project website](https://sites.google.com/view/smrtpack)

## Team and acknowledgements

**Team:** Adam Babayev, Yacov Goldblatt, and Avi Traube.

- **Adam Babayev:** Led development, including firmware, electronics integration, and system functionality.
- **Avi Traube:** Designed and 3D-printed the enclosure.

Acknowledgements: Mr. Dmitry Babayev and Mr. Pinchas Fiber.
