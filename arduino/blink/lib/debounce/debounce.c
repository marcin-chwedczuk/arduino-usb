#include "debounce.h"

void debounce_init(debounce_t *d, uint8_t repeat_mask) {
    for (uint8_t i = 0; i < DEBOUNCE_SAMPLES; i++) {
        d->samples[i] = 0;
    }
    d->down = 0;
    d->repeat_mask = repeat_mask;
    d->repeat_ticks = 0;
}

uint8_t debounce_step(debounce_t *d, uint8_t raw) {
    // 1. Remember the last DEBOUNCE_SAMPLES raw samples (shift the history).
    for (uint8_t i = DEBOUNCE_SAMPLES - 1; i > 0; i--) {
        d->samples[i] = d->samples[i - 1];
    }
    d->samples[0] = raw;

    // 2. Find buttons that were stable in ALL recent samples.
    //    Each bit is one button, so all 8 buttons are handled at once:
    //    AND of the samples -> 1 where the button was down in every sample,
    //    AND of inverted samples -> 1 where it was up in every sample.
    uint8_t stable_down = 0xFF;
    uint8_t stable_up   = 0xFF;
    for (uint8_t i = 0; i < DEBOUNCE_SAMPLES; i++) {
        stable_down &= d->samples[i];
        stable_up   &= (uint8_t)~d->samples[i];
    }

    // 3. Update the debounced state: set stable-down bits, clear stable-up
    //    bits, keep the old value for buttons that are still bouncing.
    uint8_t old_down = d->down;
    d->down = (old_down | stable_down) & (uint8_t)~stable_up;

    // 4. Newly pressed = down now, but not before (a 0 -> 1 edge).
    uint8_t pressed = d->down & (uint8_t)~old_down;

    // 5. Auto-repeat for buttons in repeat_mask (one shared timer is enough:
    //    in practice you hold one arrow at a time).
    uint8_t repeating_down = d->down & d->repeat_mask;
    if (repeating_down == 0 || (pressed & d->repeat_mask) != 0) {
        d->repeat_ticks = 0;                 // nothing held, or a fresh press: restart
    } else if (++d->repeat_ticks >= REPEAT_DELAY_TICKS) {
        pressed |= repeating_down;           // emit a repeat "press"
        d->repeat_ticks = REPEAT_DELAY_TICKS - REPEAT_RATE_TICKS;  // next one sooner
    }

    return pressed;
}
