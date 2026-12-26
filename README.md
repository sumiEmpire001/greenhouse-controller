# greenhouse-controller

A deterministic greenhouse control decision engine, not a physical actuator driver. Temperature and moisture use hysteresis; invalid/non-finite readings fail both outputs OFF. The Python implementation remains preserved.

## C++ sensor freshness watchdog

`SensorFreshnessGuard.h` adds a rollover-safe freshness gate. Call `observe(millis(), true)` only after a sensor sample has passed its own range and plausibility checks. A failed sample does not refresh the timer. `healthy(millis())` becomes false when no valid sample has ever arrived or the last good sample exceeds the configured age. The maximum age must be between 1 and 2^31-1 ms so unsigned elapsed-time comparison remains unambiguous.

Host tests cover fresh/stale readings, rejected samples, invalid configuration and 32-bit timer rollover.

## Arduino / ESP32

The existing IndicatorDemo uses potentiometers and LEDs only: Uno A0/A1 and D8/D9; classic ESP32 GPIO34/35 and GPIO18/19. The watchdog header is Arduino-compatible and can be included alongside the existing controller. For real sensor integration, validate calibration/range before calling observe(), and force outputs OFF whenever healthy() is false.

## Tests

```sh
python -m unittest discover -s tests -v
cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure
```

C++ host tests and Arduino/ESP32 compile workflows are separate from physical testing. No fan, heater or pump should be driven directly from GPIO. Use independent thermal cut-outs, hardware interlocks, correctly rated drivers, sensor diagnostics and an emergency stop. The freshness watchdog is a software layer, not a safety-certified controller.
