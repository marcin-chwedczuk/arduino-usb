// Unit tests for lib/debounce, run on the Mac:  pio test -e native
//
// The tests only use the public API (debounce_init / debounce_step / d.down),
// so they keep passing if the internals change (e.g. shift -> ring buffer).

#include <unity.h>
#include <debounce.h>

#define BTN_A  (1 << 0)   // auto-repeating button (like an arrow)
#define BTN_B  (1 << 1)   // auto-repeating button
#define BTN_C  (1 << 4)   // non-repeating button (like OK)
#define REPEAT_MASK (BTN_A | BTN_B)

static debounce_t d;

// Unity calls setUp() before every test.
void setUp(void) {
    debounce_init(&d, REPEAT_MASK);
}

void tearDown(void) {}

// Feed the same raw sample n times; return the OR of all reported presses.
static uint8_t feed(uint8_t raw, uint16_t n) {
    uint8_t pressed = 0;
    for (uint16_t i = 0; i < n; i++) {
        pressed |= debounce_step(&d, raw);
    }
    return pressed;
}

// Feed the same raw sample n times; return how many steps reported 'mask' pressed.
static uint16_t count_presses(uint8_t raw, uint16_t n, uint8_t mask) {
    uint16_t count = 0;
    for (uint16_t i = 0; i < n; i++) {
        if (debounce_step(&d, raw) & mask) {
            count++;
        }
    }
    return count;
}

// Get button C (non-repeating) into the debounced "down" state.
static void press_c_stable(void) {
    feed(BTN_C, DEBOUNCE_SAMPLES);
    TEST_ASSERT_EQUAL_HEX8(BTN_C, d.down);
}

// --- basic behaviour ---------------------------------------------------------

void test_initially_nothing_down(void) {
    TEST_ASSERT_EQUAL_HEX8(0, d.down);
    TEST_ASSERT_EQUAL_HEX8(0, feed(0, 100));
    TEST_ASSERT_EQUAL_HEX8(0, d.down);
}

void test_press_needs_all_samples(void) {
    // One sample short: not accepted yet.
    TEST_ASSERT_EQUAL_HEX8(0, feed(BTN_C, DEBOUNCE_SAMPLES - 1));
    TEST_ASSERT_EQUAL_HEX8(0, d.down);

    // The last required sample: reported exactly once, now down.
    TEST_ASSERT_EQUAL_HEX8(BTN_C, debounce_step(&d, BTN_C));
    TEST_ASSERT_EQUAL_HEX8(BTN_C, d.down);
}

void test_held_non_repeating_button_reports_once(void) {
    press_c_stable();
    TEST_ASSERT_EQUAL_UINT16(0, count_presses(BTN_C, 1000, BTN_C));
    TEST_ASSERT_EQUAL_HEX8(BTN_C, d.down);
}

void test_release_needs_all_samples(void) {
    press_c_stable();

    feed(0, DEBOUNCE_SAMPLES - 1);
    TEST_ASSERT_EQUAL_HEX8(BTN_C, d.down);   // still down

    debounce_step(&d, 0);
    TEST_ASSERT_EQUAL_HEX8(0, d.down);       // released
}

void test_release_reports_no_press(void) {
    press_c_stable();
    TEST_ASSERT_EQUAL_HEX8(0, feed(0, 100));
}

void test_press_release_press_reports_twice(void) {
    TEST_ASSERT_EQUAL_UINT16(1, count_presses(BTN_C, 20, BTN_C));
    TEST_ASSERT_EQUAL_UINT16(0, count_presses(0, 20, BTN_C));
    TEST_ASSERT_EQUAL_UINT16(1, count_presses(BTN_C, 20, BTN_C));
}

// --- bounce ------------------------------------------------------------------

void test_bouncing_press_reports_once(void) {
    // Contact bounce while closing, then stable.
    const uint8_t samples[] = {BTN_C, 0, BTN_C, BTN_C, 0, BTN_C, 0, BTN_C, BTN_C, BTN_C,
                               BTN_C, BTN_C, BTN_C, BTN_C, BTN_C, BTN_C};
    uint16_t presses = 0;
    for (uint16_t i = 0; i < sizeof samples; i++) {
        if (debounce_step(&d, samples[i]) & BTN_C) {
            presses++;
        }
    }
    TEST_ASSERT_EQUAL_UINT16(1, presses);
    TEST_ASSERT_EQUAL_HEX8(BTN_C, d.down);
}

void test_short_glitch_is_ignored(void) {
    // A single noisy sample shorter than the debounce time.
    TEST_ASSERT_EQUAL_HEX8(0, feed(BTN_C, 1));
    TEST_ASSERT_EQUAL_HEX8(0, feed(0, 20));
    TEST_ASSERT_EQUAL_HEX8(0, d.down);
}

void test_bouncing_release_keeps_button_down(void) {
    press_c_stable();
    // Bounce while opening: never DEBOUNCE_SAMPLES zeros in a row.
    const uint8_t samples[] = {0, BTN_C, 0, 0, BTN_C, 0, BTN_C};
    for (uint16_t i = 0; i < sizeof samples; i++) {
        TEST_ASSERT_EQUAL_HEX8(0, debounce_step(&d, samples[i]));
        TEST_ASSERT_EQUAL_HEX8(BTN_C, d.down);
    }
    feed(0, DEBOUNCE_SAMPLES);
    TEST_ASSERT_EQUAL_HEX8(0, d.down);
}

// --- several buttons ---------------------------------------------------------

void test_buttons_are_independent(void) {
    press_c_stable();

    // Press A while C stays down: only A is reported.
    TEST_ASSERT_EQUAL_HEX8(BTN_A, feed(BTN_A | BTN_C, DEBOUNCE_SAMPLES));
    TEST_ASSERT_EQUAL_HEX8(BTN_A | BTN_C, d.down);

    // Release C while A stays down.
    TEST_ASSERT_EQUAL_HEX8(0, feed(BTN_A, DEBOUNCE_SAMPLES));
    TEST_ASSERT_EQUAL_HEX8(BTN_A, d.down);
}

void test_simultaneous_press_reports_both(void) {
    TEST_ASSERT_EQUAL_HEX8(BTN_A | BTN_C, feed(BTN_A | BTN_C, DEBOUNCE_SAMPLES));
}

void test_all_eight_bits_work(void) {
    TEST_ASSERT_EQUAL_HEX8(0xFF, feed(0xFF, DEBOUNCE_SAMPLES));
    TEST_ASSERT_EQUAL_HEX8(0xFF, d.down);
    feed(0, DEBOUNCE_SAMPLES);
    TEST_ASSERT_EQUAL_HEX8(0x00, d.down);
}

// --- auto-repeat -------------------------------------------------------------

void test_repeat_timing(void) {
    // Step on which the press is first reported.
    TEST_ASSERT_EQUAL_HEX8(0, feed(BTN_A, DEBOUNCE_SAMPLES - 1));
    TEST_ASSERT_EQUAL_HEX8(BTN_A, debounce_step(&d, BTN_A));

    // First repeat exactly REPEAT_DELAY_TICKS steps after the press.
    TEST_ASSERT_EQUAL_HEX8(0, feed(BTN_A, REPEAT_DELAY_TICKS - 1));
    TEST_ASSERT_EQUAL_HEX8(BTN_A, debounce_step(&d, BTN_A));

    // Then every REPEAT_RATE_TICKS steps.
    for (uint8_t r = 0; r < 5; r++) {
        TEST_ASSERT_EQUAL_HEX8(0, feed(BTN_A, REPEAT_RATE_TICKS - 1));
        TEST_ASSERT_EQUAL_HEX8(BTN_A, debounce_step(&d, BTN_A));
    }
}

void test_no_repeat_for_non_repeating_button(void) {
    press_c_stable();
    TEST_ASSERT_EQUAL_UINT16(0, count_presses(BTN_C, REPEAT_DELAY_TICKS * 3, BTN_C));
}

void test_release_stops_repeat(void) {
    feed(BTN_A, DEBOUNCE_SAMPLES + REPEAT_DELAY_TICKS);       // repeating now
    TEST_ASSERT_EQUAL_UINT16(0, count_presses(0, REPEAT_DELAY_TICKS * 3, BTN_A));
}

void test_repeat_timer_restarts_on_new_press(void) {
    // Hold A, then press B shortly before A would repeat: B's press restarts
    // the timer, so the next repeat comes a full delay after B's press.
    feed(BTN_A, DEBOUNCE_SAMPLES);
    feed(BTN_A, REPEAT_DELAY_TICKS - 10);
    TEST_ASSERT_EQUAL_HEX8(BTN_B, feed(BTN_A | BTN_B, DEBOUNCE_SAMPLES));

    // Nothing for (almost) a full delay, then both repeat together.
    uint16_t quiet = REPEAT_DELAY_TICKS - 1;
    TEST_ASSERT_EQUAL_HEX8(0, feed(BTN_A | BTN_B, quiet));
    TEST_ASSERT_EQUAL_HEX8(BTN_A | BTN_B, debounce_step(&d, BTN_A | BTN_B));
}

void test_repeat_does_not_need_a_release_after_bounce(void) {
    // A held through a bounce shorter than the debounce time keeps repeating
    // on schedule (the bounce doesn't count as a release).
    feed(BTN_A, DEBOUNCE_SAMPLES);                            // press reported, tick 0
    feed(BTN_A, 50);                                          // tick 50
    TEST_ASSERT_EQUAL_HEX8(0, debounce_step(&d, 0));          // one noisy sample, tick 51
    TEST_ASSERT_EQUAL_HEX8(BTN_A, d.down);
    TEST_ASSERT_EQUAL_HEX8(0, feed(BTN_A, REPEAT_DELAY_TICKS - 52));   // tick 99
    TEST_ASSERT_EQUAL_HEX8(BTN_A, debounce_step(&d, BTN_A));  // tick 100: first repeat
}

int main(void) {
    UNITY_BEGIN();

    RUN_TEST(test_initially_nothing_down);
    RUN_TEST(test_press_needs_all_samples);
    RUN_TEST(test_held_non_repeating_button_reports_once);
    RUN_TEST(test_release_needs_all_samples);
    RUN_TEST(test_release_reports_no_press);
    RUN_TEST(test_press_release_press_reports_twice);

    RUN_TEST(test_bouncing_press_reports_once);
    RUN_TEST(test_short_glitch_is_ignored);
    RUN_TEST(test_bouncing_release_keeps_button_down);

    RUN_TEST(test_buttons_are_independent);
    RUN_TEST(test_simultaneous_press_reports_both);
    RUN_TEST(test_all_eight_bits_work);

    RUN_TEST(test_repeat_timing);
    RUN_TEST(test_no_repeat_for_non_repeating_button);
    RUN_TEST(test_release_stops_repeat);
    RUN_TEST(test_repeat_timer_restarts_on_new_press);
    RUN_TEST(test_repeat_does_not_need_a_release_after_bounce);

    return UNITY_END();
}
