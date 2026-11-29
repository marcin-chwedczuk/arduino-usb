#include "keyboard.h"
#include "debounce.h"

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

// Buttons are on PC2..PC7: shifting PINC right by 2 puts them on bits 0..5,
// matching the KEY_* masks.
#define KEY_PINS_MASK  0xFC   // PC2..PC7
#define KEY_PINS_SHIFT 2

// Timer2 in CTC mode ("Clear Timer on Compare match"): it counts from 0 up to
// OCR2A, fires the compare interrupt, and starts again from 0.
// 16 MHz / 1024 prescaler = 15625 counts/s; 15625 / 200 Hz = 78 counts (4.99 ms).
#define TICK_HZ   200
#define TIMER2_OCR (F_CPU / 1024 / TICK_HZ - 1)
#if TIMER2_OCR > 255 || TIMER2_OCR < 1
#error "TIMER2_OCR out of range for an 8-bit timer, adjust prescaler or TICK_HZ"
#endif

// Shared between the interrupt and get_keyboard_state(). 'volatile' tells the
// compiler the value can change behind its back (in the ISR), so it must
// really read/write memory every time instead of caching it in a register.
static volatile uint8_t g_down;
static volatile uint8_t g_pressed;

// Only touched inside the ISR, so it doesn't need to be volatile.
static debounce_t g_debounce;

void keyboard_init(void) {
    debounce_init(&g_debounce, KEY_ARROWS);

    DDRC  &= (uint8_t)~KEY_PINS_MASK;   // PC2..PC7 as inputs
    PORTC |= KEY_PINS_MASK;             // writing 1 to PORTx of an input enables its pull-up

    // Arduino's init() set up Timer2 for PWM, so assign all registers fully.
    TCCR2A = _BV(WGM21);                          // CTC mode, OC2A/OC2B pins not used
    TCCR2B = _BV(CS22) | _BV(CS21) | _BV(CS20);   // prescaler 1024, starts the timer
    TCNT2  = 0;
    OCR2A  = TIMER2_OCR;
    TIMSK2 = _BV(OCIE2A);                         // enable the compare-match A interrupt
}

// ISR_NOBLOCK makes the compiler put 'sei' (enable interrupts) as the very
// first instruction. Normally the AVR blocks all interrupts while an ISR runs;
// later, V-USB's INT0 interrupt must be able to cut in within a few cycles,
// so every other ISR has to be interruptible.
ISR(TIMER2_COMPA_vect, ISR_NOBLOCK) {
    // Pins read 0 when pressed, so invert to get 1 = pressed.
    uint8_t raw = (uint8_t)(~PINC & KEY_PINS_MASK) >> KEY_PINS_SHIFT;

    uint8_t pressed = debounce_step(&g_debounce, raw);

    g_down = g_debounce.down;
    g_pressed |= pressed;    // accumulate until get_keyboard_state() reads them
}

keyboard_state_t get_keyboard_state(void) {
    keyboard_state_t state;

    // Read both values and clear 'pressed' without the ISR running in between,
    // otherwise a press arriving right then could be lost. Interrupts are off
    // for only a few instructions (and restored to their previous state after).
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        state.down.raw    = g_down;
        state.pressed.raw = g_pressed;
        g_pressed = 0;
    }
    return state;
}
