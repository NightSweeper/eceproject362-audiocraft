#include <math.h>
#include "pico/stdlib.h"
#include "hardware/pio.h"
#include "hardware/clocks.h"
#include "i2s.pio.h"
#include <stdio.h>

#define PIN_DIN 30
#define PIN_BCK 31
#define SAMPLE_RATE 48000
#define NOTE_HZ 440.0f // A4
#define AMPLITUDE 2000000.0f

int notes_freq[7] = {261, 294, 329, 349, 392, 440, 493}; // C4 to B4
// 0 - C4
// 1 - D4
// 2 - E4
// 3 - F4
// 4 - G4
// 5 - A4
// 6 - B4

int main(void) {
    PIO pio = pio0;
    uint sm = 0;
    pio_set_gpio_base(pio, 16);
    uint offset = pio_add_program(pio, &i2s_program);
    i2s_program_init(pio, sm, offset, PIN_DIN, PIN_BCK, SAMPLE_RATE);

    const float two_pi = 2.0f * (float)M_PI;
    const float phase_step = two_pi * NOTE_HZ / SAMPLE_RATE;
    float phase = 0.0f;

    while (true) {
        int32_t sample = (int32_t)(AMPLITUDE * sinf(phase));
        phase += phase_step;
        if (phase >= two_pi) phase -= two_pi;

        uint32_t word = (uint32_t)sample << 8;

        pio_sm_put_blocking(pio, sm, word);
        pio_sm_put_blocking(pio, sm, word);

    }
}