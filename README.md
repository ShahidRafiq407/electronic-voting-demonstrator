# Electronic Voting Demonstrator

An Arduino voting demonstrator with four candidate inputs, an I2C character display, and EEPROM-backed vote totals.

**Full build guide:** wiring, parts list, firmware notes and bench photos are in the [complete Electronic Voting Demonstrator guide on SMB Robotics](https://smbrobotic.com/robotics-build-guides/electronic-voting-demonstrator/).

**Stage** · Firmware demonstrator

## System overview

```mermaid
flowchart TD
    n0["Four candidate inputs"] --> n1["Activation and tally logic"]
    n1["Activation and tally logic"] --> n2["EEPROM totals"]
    n2["EEPROM totals"] --> n3["I2C display"]
```

## Project notes

- The display shows counts, percentages, and the overall total.
- The firmware defines an activation step and a separate reset state for the demonstration.

## Components

| Component | Use | Verified model or detail |
| --- | --- | --- |
| Arduino Uno | Tally controller | Visible on the photographed prototype |
| Four touch sensor modules | Candidate inputs | Visible on the photographed prototype. Exact module model is unmarked. |
| 20 × 4 I2C character LCD | Displays counts and percentages | Address 0x27 in the sketch |
| Activation button | Enables tallying | Digital input with internal pull-up |
| Selector switch | Reset input | Digital input with internal pull-up |
| Buzzer and status LED | Local feedback | Separate digital outputs |

## Pin assignments

| Board | Signal | Pin | Notes |
| --- | --- | --- | --- |
| Arduino Uno (photographed prototype) | Candidate 1 input | Digital 2 | Input |
| Arduino Uno (photographed prototype) | Candidate 2 input | Digital 3 | Input |
| Arduino Uno (photographed prototype) | Candidate 3 input | Digital 4 | Input |
| Arduino Uno (photographed prototype) | Candidate 4 input | Digital 5 | Input |
| Arduino Uno (photographed prototype) | Buzzer | Digital 6 | Output |
| Arduino Uno (photographed prototype) | Activation button | Digital 7 | Input with internal pull-up |
| Arduino Uno (photographed prototype) | Reset-selector input | Digital 8 | Input with internal pull-up |
| Arduino Uno (photographed prototype) | Reset status LED | Digital 9 | Output |
| Arduino Uno (photographed prototype) | 20x4 LCD I2C bus | Board default | Address 0x27. SDA and SCL are not explicitly assigned in the sketch. |

## Setup and verification

1. Run this as a bench demonstration with dummy candidate inputs.
2. Activate the demonstration and check that each input increments only its corresponding count.
3. Power-cycle the demo to check that EEPROM-backed counts appear on the LCD.

## Configuration notes

- Uses the Arduino Wire and EEPROM libraries and an external LiquidCrystal_I2C library.
- This project is a tallying demonstrator. It has no documented election-security or election-use validation.

## Source files

- [source/firmware/ev_voting_system/ev_voting_system.ino](source/firmware/ev_voting_system/ev_voting_system.ino)

## Release notes

- The photo establishes the Arduino Uno and four touch-input modules. The sketch remains an educational tallying demonstrator.

## Project images

![Arduino Uno bench prototype with four touch inputs, selector switch, and the LCD tally display.](assets/media/tallying-bench-prototype.webp)
*Arduino Uno bench prototype with four touch inputs, selector switch, and the LCD tally display.*

![Bench voting demonstrator with four inputs and the LCD count display.](assets/voting-demo.webp)
*Bench voting demonstrator with four inputs and the LCD count display.*

## Built by SMB Robotics

This project was built and tested by [SMB Robotics](https://smbrobotic.com/), an engineering team in Pakistan. Browse more open builds in our [ESP32 project ideas we have actually built](https://smbrobotic.com/esp32-project-ideas/). Need a custom version? See our [custom robotics services](https://smbrobotic.com/custom-robotics-services/) and [custom PCB design services](https://smbrobotic.com/custom-pcb-design-services/).
