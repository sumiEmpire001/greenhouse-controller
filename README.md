# greenhouse-controller

A deterministic greenhouse control decision engine, not a physical actuator driver. Given temperature, soil moisture, previous fan/pump state and configurable thresholds, it returns new actuator commands. Hysteresis avoids rapid toggling. Invalid inputs fail both outputs OFF.

## Run Python tests

Python 3.10+ with no third-party packages:

```sh
python -m unittest discover -s tests -v
```

## Arduino / ESP32 C++ implementation

The existing Python decision engine is preserved. A separate C++11 core lives in `arduino/GreenhouseController/src/GreenhouseController.h`. The Arduino IndicatorDemo uses two potentiometers as simulated inputs and LEDs as indicators only. Uno analog inputs A0/A1 and LEDs D8/D9; classic ESP32 analog inputs GPIO34/35 and LEDs GPIO18/19.

`SensorFreshnessGuard.h` provides a rollover-safe freshness gate. Call `observe(millis(), true)` only after range and plausibility checks pass. Invalid samples do not refresh freshness. It now also rejects timestamp observations that move backward or are half-range ambiguous, preventing a stale timestamp from refreshing the watchdog. Normal uint32 millis rollover is accepted. `healthy()` fails closed when no good sample exists or the last sample is too old.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

GitHub Actions builds the C++ core with GCC and Clang and attempts board compilation. Host tests do not verify physical hardware. Potentiometers do not demonstrate real sensor-fault detection. Never connect unattended fans, heaters or pumps without independent hardware interlocks, sensor calibration, emergency stop and watchdog. Teaching prototype only.