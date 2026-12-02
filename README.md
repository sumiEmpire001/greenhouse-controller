# greenhouse-controller

A deterministic greenhouse control **decision engine**, not a physical actuator driver. The Python implementation remains unchanged. The C++11 library provides temperature/soil-moisture hysteresis and rejects invalid or non-finite readings by returning both outputs OFF.

## Python tests

Python 3.10+ with no third-party packages:

```sh
python -m unittest discover -s tests -v
```

## Arduino / ESP32 examples

Install `arduino/GreenhouseController` as an Arduino library.

- `IndicatorDemo`: two potentiometers simulate temperature and moisture; LEDs are indicators only.
- `SafetyIndicatorDemo`: adds a latched software safety supervisor, stale-sensor and loop-heartbeat timeouts, an emergency-stop input, and a separate manual reset.

Example pins:

| Signal | Arduino Uno | Classic ESP32 |
|---|---:|---:|
| Temperature potentiometer | A0 | GPIO34 |
| Moisture potentiometer | A1 | GPIO35 |
| Fan indicator LED | D8 | GPIO18 |
| Pump indicator LED | D9 | GPIO19 |
| Normally-closed E-stop contact to GND | D2 | GPIO25 |
| Normally-open reset button to GND | D3 | GPIO26 |

Use current-limiting resistors for LEDs. The E-stop example uses `INPUT_PULLUP` and expects a **normally-closed contact to GND**: an open wire reads HIGH and trips the software latch. The reset input is a separate normally-open button to GND.

## Safety supervisor behavior

`GreenhouseSafety.h` validates timeout configuration, sensor freshness, loop-heartbeat freshness, the upstream decision and the E-stop state. Any fault latches both outputs OFF. A healthy, explicit reset is required to clear the latch. Tick comparisons use unsigned subtraction and are safe across `millis()` rollover for timeouts below half the 32-bit range.

The supervisor is **not a certified safety controller**. It runs inside the same MCU loop and cannot turn outputs off if the MCU hangs, power circuitry fails, a relay welds, or wiring bypasses the input. Use an independent hardware watchdog, normally-deenergized actuator drivers, fuses, physical overflow/dry-run protection, calibrated sensors and a hardwired safety circuit before any real actuator is connected. Both examples drive LEDs only.

## Host C++ tests

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

GitHub Actions runs GCC/Clang host tests and compiles both Arduino examples for Uno and classic ESP32. A successful host test does not prove board behavior or physical hardware safety.
