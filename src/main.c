#include <avr/io.h>
#include <util/delay.h>

// F_CPU definition is required for _delay_ms function.
// In PlatformIO, this is usually set in platformio.ini or via build_flags,
// but defining it here as well is a safe practice.
#ifndef F_CPU
#define F_CPU 16000000UL // 16 MHz
#endif

// Sets the PWM pin (OC1A - PB5 - Arduino D11) as an output
void setup_pwm_pin() {
    DDRB |= (1 << DDB5); // Set PB5 as an output
}

// Configures Timer1 in Fast PWM mode (Mode 14) for 50Hz frequency and 1.5ms pulse width
void init_pwm() {
    // 1. Set the PWM pin as an output
    setup_pwm_pin();

    // 2. Set Timer1 to Fast PWM mode (Mode 14: WGM13:1, WGM12:1, WGM11:1, WGM10:0)
    // We use TCCR1B for WGM13 and WGM12, and TCCR1A for WGM11 and WGM10.
    TCCR1A |= (1 << WGM11); // Fast PWM Mode 14 (WGM11)
    TCCR1B |= (1 << WGM13) | (1 << WGM12); // Fast PWM Mode 14 (WGM13, WGM12)
    

    // 3. Set the prescaler to 64 (CS11 and CS10 bits)
    TCCR1B |= (1 << CS11) | (1 << CS10); // Prescaler = 64

    // 4. Set the period (TOP value) for 50Hz (20ms)
    // F_PWM = F_CPU / (Prescaler * (1 + TOP))
    // 50 = 16,000,000 / (64 * (1 + TOP))
    // 1 + TOP = 16,000,000 / (50 * 64) = 5000
    // TOP = 4999
    ICR1 = 4999; // TOP value for 20ms period

    // 5. Enable non-inverting mode on OC1A pin (COM1A1 = 1, COM1A0 = 0)
    TCCR1A |= (1 << COM1A1);

    // 6. Set the initial pulse width for 90 degrees (1.5ms)
    // OCR1A value for 1.5ms pulse width:
    // (1.5ms / (1/F_CPU * Prescaler)) - 1
    // (0.0015 / (64 / 16,000,000)) - 1
    // (0.0015 / 0.000004) - 1 = 374
    // Note: Some sources use 375, the difference is negligible.
    // We will use 375, which gives a value very close to 1.5ms.
    OCR1A = 375; // Pulse width for 90-degree position (approx. 1.5ms)
}

int main(void) {
    init_pwm(); // Initialize PWM

    while (1) {
        // Since the servo motor remains at a fixed position, no other action is needed here.
        // If we wanted to change the motor's position, we would update the OCR1A value in this loop.
    }

    return 0; // This line is never reached
}
