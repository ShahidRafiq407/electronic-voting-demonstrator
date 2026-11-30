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
