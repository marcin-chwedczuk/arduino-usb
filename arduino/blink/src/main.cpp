// Board bring-up test: blink one LED and print to serial.
//
// Wiring: PA0 (DIP pin 40) -> 2k2 resistor -> LED anode, LED cathode -> GND.
// Serial: 57600 8N1 on UART0 (PD0 = RX, PD1 = TX) via the FTDI module.
//
// How to read the result:
//   LED toggles every 500 ms and text is clean -> clock + fuses are correct.
//   LED ~8x too slow / garbled text           -> CKDIV8 fuse still set, or
//                                                F_CPU doesn't match the crystal.

#include <Arduino.h>
#include <avr/io.h>

// On AVR every I/O port has three 8-bit registers:
//   DDRx  - data direction: bit = 1 makes the pin an output
//   PORTx - output value (or enables the pull-up when the pin is an input)
//   PINx  - reads the pin; WRITING a 1 to a PINx bit toggles that output pin
// _BV(n) is just (1 << n).
#define LED_DDR  DDRA
#define LED_PIN  PINA
#define LED_BIT  PA0

static unsigned long tick = 0;

void setup() {
    LED_DDR |= _BV(LED_BIT);   // PA0 -> output (starts low = LED off)

    Serial.begin(57600);
    Serial.println(F("1284 alive"));  // F() keeps the string in flash, not RAM
}

void loop() {
    LED_PIN = _BV(LED_BIT);    // toggle PA0 (hardware toggle via PINx write)

    Serial.print(F("tick "));
    Serial.println(tick++);

    delay(500);
}
