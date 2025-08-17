#include <avr/io.h>
#include <util/delay.h>

void setServoPulse(uint16_t us) {
    // Each count = 0.5 µs (16MHz / 8 prescaler)
    OCR1A = us * 2;
}

int main(void) {
    // Set pin 9 (OC1A / PB1) as output
    DDRB |= (1 << PB1);

    // --- Timer1 setup ---
    // Fast PWM mode with TOP = ICR1
    TCCR1A = (1 << COM1A1) | (1 << WGM11);
    TCCR1B = (1 << WGM13) | (1 << WGM12) | (1 << CS11); // Prescaler = 8

    // Set TOP for 20 ms period → 50 Hz
    ICR1 = 39999;

    uint16_t pos = 1000;   // Start at 1 ms pulse (min position)
    uint16_t target = 2000; // Target 2 ms pulse (max position)

    while (1) {
        // Sweep servo slowly
        pos = 1000;
        while (pos < target) {
            setServoPulse(pos);
            pos += 50;         // Smaller step = slower speed
            _delay_ms(20);    // Delay between steps
        }

        // Sweep back
        while (pos > 1000) {
            setServoPulse(pos);
            pos -= 5;
            _delay_ms(20);
        }
    }
}
