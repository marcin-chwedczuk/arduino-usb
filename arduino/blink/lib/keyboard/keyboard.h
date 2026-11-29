// 6-button keyboard on PC2..PC7, debounced in a 5 ms Timer2 interrupt.
//
// Wiring: each button connects its pin to GND when pushed; the internal
// pull-ups keep the pin high otherwise (so the pin reads 0 = pressed).
//   PC2 (DIP 24) Up      PC4 (DIP 26) Left     PC6 (DIP 28) OK (green)
//   PC3 (DIP 25) Down    PC5 (DIP 27) Right    PC7 (DIP 29) Back (red)
//
// Uses Timer2. Does not depend on the Arduino framework.

#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Bit masks, same order as the fields in keys_t below.
#define KEY_UP     (1 << 0)
#define KEY_DOWN   (1 << 1)
#define KEY_LEFT   (1 << 2)
#define KEY_RIGHT  (1 << 3)
#define KEY_OK     (1 << 4)
#define KEY_BACK   (1 << 5)
#define KEY_ARROWS (KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT)

// One bit per button. The union gives two views of the same byte:
//   k.ok       -> one button
//   k.raw      -> all buttons as a byte (e.g. "if (k.raw)" = any button)
// avr-gcc assigns bit fields starting from the lowest bit, so 'up' is bit 0.
typedef union {
    struct {
        uint8_t up    : 1;
        uint8_t down  : 1;
        uint8_t left  : 1;
        uint8_t right : 1;
        uint8_t ok    : 1;
        uint8_t back  : 1;
    };
    uint8_t raw;
} keys_t;

typedef struct {
    keys_t down;      // debounced: button is down right now
    keys_t pressed;   // went down (or auto-repeated) since the last call
} keyboard_state_t;

// Enable pull-ups on PC2..PC7 and start the 5 ms Timer2 interrupt.
// Interrupts must be enabled globally (the Arduino framework already does that).
void keyboard_init(void);

// Return the current state and clear the 'pressed' events.
keyboard_state_t get_keyboard_state(void);

#ifdef __cplusplus
}
#endif

#endif // KEYBOARD_H
