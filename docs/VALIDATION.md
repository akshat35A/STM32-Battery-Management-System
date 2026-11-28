# Validation plan
Host: cmake -S . -B build; cmake --build build; ctest --test-dir build --output-on-failure (Windows multi-config: add -C Debug).
| Test | Stimulus | Expected |
|---|---|---|
| Normal | 3.7 V | NORMAL |
| Low | 2.9 V for 3 samples | LOW |
| Low recovery | 3.05 V then 3.3 V | LOW then NORMAL after filter settles |
| High | 4.4 V for 3 samples | HIGH |
| High recovery | 4.15 V then 3.9 V | HIGH then NORMAL |
| ADC timeout | conversion unavailable | SENSOR_ERROR |
| UART busy | stalled transmitter | dropped counter increments |
Record DMM voltage, telemetry voltage, error, transition latency, date and firmware commit. No hardware measurements yet. Host test source provided; execution not yet verified. Sensor open/short detection is incomplete; no independent protection path. A voltage-only estimate cannot determine reliable SOC under load.
