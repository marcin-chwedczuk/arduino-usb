// Board test: 16x2 HD44780 LCD in 8-bit mode + "alive" messages over serial.
//
// Wiring (LCD pin -> MCU pin, DIP pin in brackets):
//   4  RS -> PD7 (21)      7  D0 -> PA0 (40)     11 D4 -> PA4 (36)
//   5  RW -> PD6 (20)      8  D1 -> PA1 (39)     12 D5 -> PA5 (35)
//   6  E  -> PD5 (19)      9  D2 -> PA2 (38)     13 D6 -> PA6 (34)
//                          10 D3 -> PA3 (37)     14 D7 -> PA7 (33)
//   3  V0 (contrast) -> wiper of a 10k pot between 5 V and GND.
//
// Serial: 57600 8N1 on UART0 (PD0 = RX, PD1 = TX) via the FTDI module.
// Serial keeps working with no LCD attached, so it tells you whether the
// chip is running even if the display stays blank.
//
// Troubleshooting the LCD:
//   top row of solid blocks, nothing else -> LCD powered but not initialised:
//                                            check RS/E/data wiring
//   nothing visible at all                -> turn the contrast pot
//   garbage characters                    -> data lines swapped / misordered

#include <Arduino.h>
#include <LiquidCrystal.h>

// MightyCore PIN_Pxn macros map port pins to Arduino pin numbers, so we
// never have to look up which Arduino number a physical pin has.
// The library drives RW low (write-only) and uses fixed delays instead of
// reading the LCD's busy flag.
LiquidCrystal lcd(PIN_PD7,  // RS: 0 = command, 1 = character data
                  PIN_PD6,  // RW: 0 = write to LCD, 1 = read from LCD
                  PIN_PD5,  // E:  falling edge latches the data bus
                  PIN_PA0, PIN_PA1, PIN_PA2, PIN_PA3,   // D0..D3
                  PIN_PA4, PIN_PA5, PIN_PA6, PIN_PA7);  // D4..D7

static unsigned long tick = 0;

void setup() {
    Serial.begin(57600);
    Serial.println(F("1284 alive"));  // F() keeps the string in flash, not RAM

    lcd.begin(16, 2);                 // 16 columns, 2 rows; also clears the display
    lcd.print(F("1284 alive"));
}

void loop() {
    lcd.setCursor(0, 1);              // column 0, row 1 (second line)
    lcd.print(F("tick "));
    lcd.print(tick);                  // the number only grows, so no need to clear old digits

    Serial.print(F("tick "));
    Serial.println(tick);

    tick++;
    delay(500);
}
