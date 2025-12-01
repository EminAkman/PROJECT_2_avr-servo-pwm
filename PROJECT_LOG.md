# Project Log: PWM Servo Motor Control with AVR C

This file documents the challenges faced, solutions found, new information learned, and important decisions made during the project's development process.

## Milestone 0: Project Setup (Date: 2025-12-01)
- Established project goals: Control a servo motor using PWM with AVR C.
- Created the project structure using PlatformIO (`PROJECT_2_avr-servo-pwm`).
- Defined the complete project roadmap, including requirements, BOM, software architecture, and development milestones in `README.md`.
- Created an educational guide (`AVR_TIMER_PWM_GUIDE.md`) explaining the hardware registers (`TCCR1A`, `ICR1`, `OCR1A`, etc.) for Timer1-based PWM generation.
- Configured `platformio.ini` for the ATmega2560 board.
- Added initial `main.c` with a blinky test to verify the toolchain.

## Milestone 1: Fixed PWM Signal (Date: 2025-12-01)
- Replaced the blinky code in `main.c` with the PWM generation logic.
- Wrote the `init_pwm()` function to configure Timer1 in Fast PWM Mode 14.
- Set the prescaler to 64 and `ICR1` to 4999 to achieve a 50Hz (20ms) period.
- Set `OCR1A` to 375 to generate a 1.5ms pulse width, corresponding to a 90-degree servo position.
- Successfully compiled and uploaded the code to the ATmega2560.
- Resolved an upload issue by correcting the `upload_port` in `platformio.ini` from a Linux-style path (`/dev/ttyUSB0`) to the correct Windows COM port.
- The servo motor correctly moved to and held the 90-degree position, validating the implementation.

## Milestone 2: Dynamic Position Control (Date: YYYY-MM-DD)
- ...
