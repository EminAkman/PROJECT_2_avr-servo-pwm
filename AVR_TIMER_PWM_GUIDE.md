# Guide: Controlling Timers and PWM with ATmega Hardware Registers

This document explains what seemingly "magical" identifiers like `OCR1A` and `TCCR1A` mean and how they are used to generate PWM signals on AVR microcontrollers (like the ATmega2560).

## Arduino Functions vs. Registers

In Arduino, to turn on a pin, we write `digitalWrite(13, HIGH);`. This is an easy-to-understand function. However, in the background, this function actually writes specific values to the microcontroller's hardware **registers**.

*   **Register:** A small memory unit inside the microcontroller that controls a specific hardware feature (like the state of a port, the speed of a timer, etc.) or holds its status.

Programming registers directly means bypassing Arduino's abstraction layer and speaking directly to the microcontroller's hardware, saying, "Hello, do this job in exactly this way." This gives us **more control, more efficiency, and more speed**.

## The Big Picture: How a Timer Generates a PWM Signal

We can think of this process like a **stadium scoreboard**:

1.  **The Counter (`TCNT1`):** The main counter on the scoreboard. This counter continuously counts up from 0 at a specific speed.
2.  **Counting Speed (Prescaler - `CS` bits in `TCCR1B`):** Determines how fast the counter increments. We slow down the 16 MHz clock frequency by dividing it by 1, 8, 64, 256, or 1024. We chose **64**.
3.  **Reset Point (TOP - `ICR1`):** At what number will the counter reset to 0? This determines the **period (frequency)** of our PWM signal. In our example, the counter resets when it reaches **4999**. This gives us the 50Hz period.
4.  **Compare Value (`OCR1A`):** This is a special "alarm" number that we set. When the counter reaches this number, an event is triggered.
5.  **The Event (Pin Action - `COM` bits in `TCCR1A`):** What happens on the PWM pin when the counter matches the value in `OCR1A`? We said, "set the pin to LOW (0V)."

**How it works:**
*   The counter (`TCNT1`) starts counting from 0, and simultaneously the PWM pin goes HIGH (5V).
*   The counter continues to increment...
*   When the counter reaches the value in `OCR1A` (375 for us), the PWM pin goes LOW (0V).
*   The counter continues to increment...
*   When the counter reaches the value in `ICR1` (4999 for us), it resets to 0, and simultaneously the PWM pin goes HIGH (5V) again.
*   This cycle repeats 50 times per second, creating a PWM signal. We control the motor's angle by changing the **pulse width** (the value of `OCR1A`).

---

## Key Registers in Our Project

### 1. `TCCR1A` and `TCCR1B` (Timer/Counter Control Register 1A/1B)

These are the main control panels for Timer1. We manage almost everything from here.

*   **`WGM` bits (Waveform Generation Mode):** Determine which mode the timer will operate in. There are many modes like "Normal," "CTC," and "Fast PWM." We chose **Mode 14 (Fast PWM)**, which is ideal for servo control. For this setting, we set the `WGM13`, `WGM12`, and `WGM11` bits to '1'.
*   **`CS` bits (Clock Select):** Sets the **Prescaler** mentioned above, i.e., the speed of the counter. We selected a prescaler of **64** by setting the `CS11` and `CS10` bits to '1'.
*   **`COM1A` bits (Compare Output Mode for channel A):** Tells the `OC1A` (D11) pin what to do when a compare match with `OCR1A` occurs. We chose **"Non-inverting mode."** This mode sets the pin HIGH when the counter resets and sets it LOW on a compare match.

### 2. `ICR1` (Input Capture Register 1)

This register has multiple functions, but in "Mode 14" which we are using, it has one specific job: to hold the peak (`TOP`) value for the PWM period. The timer counter `TCNT1` resets when it reaches the value in this register. We wrote **4999** here to set the frequency to 50Hz.

### 3. `OCR1A` (Output Compare Register 1A)

This is the register where we set the pulse width (duty cycle). The moment the timer counter `TCNT1` reaches the value in this register, the event we specified in the `COM1A` bits (pin goes LOW) occurs. To change the servo motor's angle, all we need to do is change the value of this register (between 249 and 499 in our example). We wrote **375** here to move the motor to 90 degrees.

### 4. `DDRB` (Data Direction Register B)

This is not a Timer register, but a Port register. It determines the direction (input/output) of the pins on Port B. Since the `OC1A` pin is PB5, we set the 5th bit of `DDRB` to '1' to configure this pin as an **output** so the signal can get out.

---

## Conclusion

In short, what we did in the `init_pwm()` function is:
1.  Set the timer's operating mode, speed, and pin behavior with `TCCR1A/B`.
2.  Set the PWM signal's frequency with `ICR1`.
3.  Set the PWM signal's pulse width (and thus the motor's angle) with `OCR1A`.

Once we set these registers, the microcontroller's hardware does all the work **automatically**. We don't need to do anything in our `while(1)` loop. This frees up the processor (CPU) and allows it to perform other tasks simultaneously. This is the power of register-level programming!
