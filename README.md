# Project 2: PWM Servo Motor Control with AVR C

This project aims to control the position of a standard servo motor by generating a PWM (Pulse Width Modulation) signal using an ATmega2560 microcontroller and pure C.

## 1. Requirements

### Functional Requirements
- The system will generate a PWM signal at a frequency of 50Hz (20ms period).
- The pulse width of the PWM signal will be adjustable between 1ms and 2ms.
- The pulse width will control the motor's position approximately between 0 and 180 degrees (1ms = 0°, 1.5ms = 90°, 2ms = 180°).
- Initially, the motor will be set to the 90-degree position (1.5ms pulse width).

### Hardware Requirements
- An ATmega2560-based development board (e.g., Arduino Mega 2560).
- A standard 3-pin servo motor (e.g., SG90).
- Jumper wires.
- An external 5V power supply (optional, but recommended, especially for multiple motors).

## 2. Bill of Materials (BOM)

| Component          | Description                                 | Rationale                                                                    |
| ------------------ | ------------------------------------------- | ---------------------------------------------------------------------------- |
| **Microcontroller**| Arduino Mega 2560                           | Has the ATmega2560 chip, plenty of Timers and PWM pins, suitable for prototyping.|
| **Actuator**       | SG90 or MG996R Servo Motor                  | A common, inexpensive servo motor that operates on a standard 50Hz PWM signal. |
| **Power Supply**   | 5V, min 1A adapter (optional)               | Ensures stable motor operation without straining the MCU's power circuit.    |
| **Connecting Wires**| Male-to-Female Jumper Wires                 | To connect the board to the motor.                                           |

## 3. Software & Toolchain

| Tool        | Description                               | Rationale                                                                    |
| ----------- | ----------------------------------------- | ---------------------------------------------------------------------------- |
| **IDE**     | VS Code + PlatformIO Extension            | Provides a modern development environment, library management, and easy compilation.|
| **Compiler**| `avr-gcc` (managed by PlatformIO)         | The standard C/C++ compiler for AVR microcontrollers.                        |
| **Framework**| `arduino` (within PlatformIO)             | Provides a hardware abstraction layer, but we will aim for pure C and register-level control. |
| **Language**| C                                         | The standard language for embedded systems for resource management and hardware control. |

## 4. Architectural Design

The software will generate a PWM signal using one of the ATmega2560's hardware Timer/Counter modules. The **Timer1** module is ideal for this task because it has 16-bit resolution and allows us to precisely set the period (TOP value) using the ICR1 (Input Capture Register) in "Fast PWM" mode.

- **Timer1 Configuration:**
    - **Mode:** Fast PWM (Mode 14: WGM13, WGM12, WGM11 = 1, WGM10 = 0).
    - **Period (Frequency):** Will be set to 50Hz (20ms). With a 16MHz system clock and a 64 prescaler, the `ICR1` register is set to `4999` to achieve a 20ms period.
        - `F_PWM = F_CPU / (Prescaler * (1 + TOP))`
        - `50Hz = 16,000,000 / (64 * (1 + 4999))`
    - **Pulse Width (Duty Cycle):** The `OCR1A` (or B/C) register will be used to set the pulse width.
        - The `OCR1A` value will vary between `(1ms / (Prescaler / F_CPU)) - 1` and `(2ms / (Prescaler / F_CPU)) - 1`.
        - For 1ms, `OCR1A` ≈ 249
        - For 1.5ms, `OCR1A` ≈ 375
        - For 2ms, `OCR1A` ≈ 499
- **Pin Configuration:** One of the PWM pins connected to Timer1 (e.g., `OC1A` -> Arduino D11 pin) will be set as an output.
- **Main Loop (`main.c`):**
    - A `setup()`-like initialization function (`init_pwm()`) will configure the PWM.
    - A `loop()`-like main loop will change the servo position at certain intervals (e.g., 0 -> 90 -> 180 degrees) with delays in between.

## 5. Phased Development Plan

**Milestone 0: Project Setup and "Blinky" Test**
1.  Create the PlatformIO project and configure the `platformio.ini` file.
2.  Write simple code in `src/main.c` to blink an LED to verify that the compilation and upload process works. (We can skip this step as it was done in the previous project).

**Milestone 1: Fixed Position PWM Signal Generation**
1.  Write the `init_pwm()` function. This function will configure Timer1 in Fast PWM mode with a 64 prescaler and a 50Hz period.
2.  Set the `OCR1A` register to the value corresponding to 90 degrees (approximately 375).
3.  Set the PWM output pin (e.g., D11) as an output.
4.  Compile, upload the code, and verify with an oscilloscope or logic analyzer that there is a 50Hz signal with a 1.5ms pulse width on pin D11. Observe that the servo motor moves to the middle position.

**Milestone 2: Changing Servo Position**
1.  Write a function (`set_servo_angle()` or `set_servo_pulse()`) that takes the servo angle (0-180) or pulse width (1-2ms) and converts it to the corresponding `OCR1A` value.
2.  In the main loop, use this function to move the motor to different positions (e.g., 0, 45, 90, 135, 180 degrees) sequentially. Add a delay (`_delay_ms()`) between each position.

**Milestone 3: Code Refinement and Documentation**
1.  Convert "magic numbers" in the code to named constants using `define` directives (e.g., `MIN_PULSE_WIDTH`, `MAX_PULSE_WIDTH`).
2.  Add comments explaining what the functions and critical code blocks do.
3.  Log the project's progress and what was learned in the `PROJECT_LOG.md` file.
