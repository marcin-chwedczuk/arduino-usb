# ATmega1284 board test

```sh
pio run -t clean -e m1284 -e native   # clean
pio run                               # build
pio test -e native                    # run unit tests (on the Mac)
pio run -t upload                     # program the board (Atmel-ICE)
pio device monitor                    # serial monitor (57600 baud, Ctrl+C to quit)
```
