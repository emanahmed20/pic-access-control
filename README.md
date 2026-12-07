# PIC-Based Access Control System

A microcontroller-based access control system: the user enters a three-digit
password on push buttons and the system grants or denies access.

Course project for CSE491 (team of four), third year of Computer Engineering,
Misr University for Science and Technology (MUST), 2026.

## How it works

- The password is entered with three push buttons.
- The user gets a maximum of three attempts.
- A 16x2 LCD shows the prompts and masked input.
- The remaining attempts are shown twice: in decimal on a 7-segment display,
  and in binary on an array of 8 LEDs.
- Entering the correct code turns on a dedicated status LED.
- After three failed attempts the system locks and ignores further input until
  the reset button is pressed.

## Hardware

- PIC microcontroller
- 16x2 alphanumeric LCD
- 7-segment display
- 8 LEDs
- Push buttons: three for the digits, one for reset
- Breadboard prototype with discrete resistors

## Project photos

### Breadboard prototype

![Breadboard prototype](./breadboard.jpg)

### Circuit schematic

![Circuit schematic](./schematic.jpg)

## Software and tools

- Firmware written in C with mikroC PRO for PIC
- Circuit designed and simulated in Proteus
- Tested on a breadboard after simulation

## Repository contents

- `main.c` - the firmware
- `README.md` - this file
- `breadboard.jpg` - breadboard prototype photo
- `schematic.jpg` - circuit schematic

## Notes

This is a student project built for learning embedded systems: reading digital
inputs, driving an LCD and a 7-segment display, keeping state between inputs,
and handling a lockout condition.
