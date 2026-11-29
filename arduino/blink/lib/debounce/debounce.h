// Button debouncing + auto-repeat, as pure logic (no hardware access).
//
// Feed it one raw sample of up to 8 buttons (bit = 1 -> button reads as down)
// at a fixed rate, e.g. every 5 ms from a timer interrupt. It returns the
// buttons that were newly pressed in this step (debounced), plus auto-repeat
// "presses" for buttons held down long enough.
//
// No AVR headers here on purpose: this file can be compiled and unit-tested on
// the Mac (PlatformIO `native` environment).

#ifndef DEBOUNCE_H
#define DEBOUNCE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {   // functions here are compiled as C; tell C++ code not to mangle names
#endif

// A button state change is accepted only after this many identical samples
// in a row. At 5 ms per sample that's 15-20 ms, longer than typical bounce.
#define DEBOUNCE_SAMPLES   4

// Auto-repeat timing, in samples (ticks). At 5 ms per tick:
#define REPEAT_DELAY_TICKS 100   // first repeat after 500 ms held down
#define REPEAT_RATE_TICKS  30    // then one repeat every 150 ms

typedef struct {
    uint8_t samples[DEBOUNCE_SAMPLES];  // last raw samples, [0] = newest
    uint8_t down;          // debounced state: bit = 1 -> button is down
    uint8_t repeat_mask;   // which buttons auto-repeat (e.g. only the arrows)
    uint8_t repeat_ticks;  // how long the repeating buttons have been held
} debounce_t;

// Reset state (all buttons up) and choose which buttons auto-repeat.
void debounce_init(debounce_t *d, uint8_t repeat_mask);

// Process one raw sample. Returns a bit mask of buttons that were pressed
// in this step (new debounced press, or an auto-repeat).
// The current debounced state is available afterwards in d->down.
uint8_t debounce_step(debounce_t *d, uint8_t raw);

#ifdef __cplusplus
}
#endif

#endif // DEBOUNCE_H
