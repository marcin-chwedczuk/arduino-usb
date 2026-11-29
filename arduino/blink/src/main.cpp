// Board test: 16x2 LCD + 6 debounced buttons + serial log.
//
// LCD line 1 shows which buttons are down right now, line 2 the last event.
// Every press (and auto-repeat of the arrows) is also printed to serial.
//
// LCD wiring (LCD pin -> MCU pin, DIP pin in brackets):
//   4  RS -> PD7 (21)      7  D0 -> PA0 (40)     11 D4 -> PA4 (36)
//   5  RW -> PD6 (20)      8  D1 -> PA1 (39)     12 D5 -> PA5 (35)
//   6  E  -> PD5 (19)      9  D2 -> PA2 (38)     13 D6 -> PA6 (34)
//                          10 D3 -> PA3 (37)     14 D7 -> PA7 (33)
//   3  V0 (contrast) -> wiper of a 10k pot between 5 V and GND.
//
// Buttons: see lib/keyboard/keyboard.h (PC2..PC7, each to GND when pushed).
//
// Serial: 57600 8N1 on UART0 (PD0 = RX, PD1 = TX) via the FTDI module.

#include <Arduino.h>
#include <LiquidCrystal.h>
#include <keyboard.h>

// MightyCore PIN_Pxn macros map port pins to Arduino pin numbers.
// The library drives RW low (write-only) and uses fixed delays instead of
// reading the LCD's busy flag.
LiquidCrystal lcd(PIN_PD7,  // RS: 0 = command, 1 = character data
                  PIN_PD6,  // RW: 0 = write to LCD, 1 = read from LCD
                  PIN_PD5,  // E:  falling edge latches the data bus
                  PIN_PA0, PIN_PA1, PIN_PA2, PIN_PA3,   // D0..D3
                  PIN_PA4, PIN_PA5, PIN_PA6, PIN_PA7);  // D4..D7

// Indexed by bit number (KEY_UP = bit 0, ...).
static const char *const KEY_NAMES[6] = {"UP", "DOWN", "LEFT", "RIGHT", "OK", "BACK"};
static const char KEY_SYMBOLS[6] = {'^', 'v', '<', '>', 'O', 'X'};

static uint16_t event_count = 0;
static uint8_t last_down = 0xFF;   // force the first redraw

// Line 1: "Down: ^v<>OX", with '-' for buttons that are up.
static void show_down(uint8_t down) {
    lcd.setCursor(0, 0);
    lcd.print(F("Down: "));
    for (uint8_t i = 0; i < 6; i++) {
        lcd.write((down & (1 << i)) ? KEY_SYMBOLS[i] : '-');
    }
}

// Line 2: "RIGHT      #  12"
static void show_event(uint8_t key_index) {
    char line[17];   // 16 chars + terminating '\0'
    snprintf(line, sizeof line, "%-10s #%4u", KEY_NAMES[key_index], event_count);
    lcd.setCursor(0, 1);
    lcd.print(line);
}

void setup() {
    Serial.begin(57600);
    Serial.println(F("1284 alive"));  // F() keeps the string in flash, not RAM

    lcd.begin(16, 2);                 // 16 columns, 2 rows; also clears the display
    lcd.setCursor(0, 1);
    lcd.print(F("Press a button"));

    keyboard_init();
}

void loop() {
    keyboard_state_t k = get_keyboard_state();

    if (k.down.raw != last_down) {    // redraw only on change (LCD writes are slow)
        show_down(k.down.raw);
        last_down = k.down.raw;
    }

    for (uint8_t i = 0; i < 6; i++) {
        if (k.pressed.raw & (1 << i)) {
            event_count++;
            show_event(i);
            Serial.print(F("pressed "));
            Serial.println(KEY_NAMES[i]);
        }
    }
}
