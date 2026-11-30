# Electronic Voting Demonstrator

An Arduino voting demonstrator with four candidate inputs, an I2C character display, and EEPROM-backed vote totals.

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

## Pin assignments

| Board | Signal | Pin | Notes |
| --- | --- | --- | --- |
| Arduino (board unspecified) | Candidate 1 input | Digital 2 | Input |
| Arduino (board unspecified) | Candidate 2 input | Digital 3 | Input |
| Arduino (board unspecified) | Candidate 3 input | Digital 4 | Input |
| Arduino (board unspecified) | Candidate 4 input | Digital 5 | Input |
| Arduino (board unspecified) | Buzzer | Digital 6 | Output |
| Arduino (board unspecified) | Activation button | Digital 7 | Input with internal pull-up |
| Arduino (board unspecified) | Reset-selector input | Digital 8 | Input with internal pull-up |
| Arduino (board unspecified) | Reset status LED | Digital 9 | Output |
| Arduino (board unspecified) | 20x4 LCD I2C bus | Board default | Address 0x27. SDA and SCL are not explicitly assigned in the sketch. |

## Setup and verification

1. Run this as a bench demonstration with dummy candidate inputs.
2. Activate the demonstration and check that each input increments only its corresponding count.
3. Power-cycle the demo to check that EEPROM-backed counts appear on the LCD.

## Configuration notes

- Uses the Arduino Wire and EEPROM libraries and an external LiquidCrystal_I2C library.
- This project is a tallying demonstrator. It has no documented election-security or election-use validation.

## Source files

- [source/firmware/ev_voting_system/ev_voting_system.ino](source/firmware/ev_voting_system/ev_voting_system.ino)
