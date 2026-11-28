# STM32 Battery Management & Diagnostics System

**Embedded firmware | ARM Cortex-M3 | ADC | UART interrupts | Fault diagnostics**

## Overview
A modular single-cell battery voltage monitoring prototype for STM32F103C8T6. The firmware acquires analog voltage, converts raw ADC counts into millivolts, smooths measurement noise, estimates resting-voltage state of charge and reports diagnostic states to a PC over UART. The project separates portable application logic from vendor-specific peripheral code so threshold behavior can be exercised on a desktop without an MCU.

This revision reconstructs and extends the original project concept. It is a diagnostic prototype, not a certified battery protection system.

## Features
| Subsystem | Implementation |
|---|---|
| Acquisition | 12-bit ADC, 20 ms sampling, conversion timeout |
| Signal processing | Eight-sample integer moving average |
| Calibration | Configurable reference, divider ratio and voltage offset |
| Diagnostics | Startup, normal, undervoltage, overvoltage, ADC error |
| Fault stability | Three-sample debounce, 100 mV recovery hysteresis |
| Estimation | Piecewise-linear illustrative voltage-to-SOC mapping |
| Scheduling | HAL tick-driven cooperative state machine |
| Communication | Interrupt-driven UART, sequence and dropped-frame counters |
| Host tools | Python console monitor and timestamped CSV logging |
| Verification | Portable C model and CMake/CTest assertions |

## System architecture
```mermaid
flowchart LR
    A[Bench voltage source] --> B[Resistive divider]
    B --> C[STM32 ADC]
    C --> D[Calibration and moving average]
    D --> E[SOC estimate]
    C --> F[Fault state machine]
    D --> F
    E --> G[UART telemetry]
    F --> G
    G --> H[Python monitor and CSV]
```

## Firmware architecture
```text
Core/
  Inc/
    bms_config.h      Configuration constants
    bms_model.h       Portable state and API
    bms_app.h         STM32 integration interface
  Src/
    bms_model.c       Scaling, filtering, SOC, diagnostics
    bms_app.c         ADC scheduling and UART telemetry
tests/test_model.c    Host assertions
tools/monitor.py      Serial logger
docs/                 Hardware and validation guides
CMakeLists.txt        Host build and test target
```
The earlier bms.c/bms.h files are retained as the original minimal demonstration; the new application uses bms_app instead.

## Engineering design
The 12-bit ADC resolves 4096 quantization levels. With nominal 3.3 V reference and a 1:1 resistor divider, the reconstructed input is approximately raw × 6600 / 4095 mV. The moving average maintains a rolling sum instead of recomputing eight values each cycle. Fault entry uses instantaneous readings while recovery also considers the filtered measurement. This allows diagnostic response without excessive state oscillation.

| Parameter | Default |
|---|---:|
| ADC sampling period | 20 ms |
| UART reporting period | 500 ms |
| Undervoltage threshold | 3000 mV |
| Overvoltage threshold | 4200 mV |
| Recovery hysteresis | 100 mV |
| Fault debounce | 3 samples |
| UART baud | 115200 |

These are illustrative single-cell bench thresholds, not universal lithium battery limits.

## Getting started
1. Create a STM32F103C8T6 HAL project in STM32CubeIDE.
2. Configure ADC1 IN0 and USART1 interrupt support as explained in [hardware guide](docs/HARDWARE.md).
3. Copy the new Core files into the generated project.
4. Include bms_app.h and call bms_app_init(&hadc1, &huart1) after initialization.
5. Call bms_app_tick() in the main loop. Do not use the legacy sampling routine concurrently.
6. Build and flash with ST-LINK; use a current-limited bench source for input.

The CubeMX-generated startup, clock and vendor HAL files are not bundled. Follow the hardware guide to generate them.

## Desktop monitoring
Install dependencies and launch the serial logger:
```sh
python -m pip install -r tools/requirements.txt
python tools/monitor.py COM3 --output telemetry.csv
```
Replace COM3 with your adapter port.

Illustrative frame (not measured output):
```text
12,6000,3710,37,NORMAL,0
```
Fields: sequence, MCU tick in milliseconds, filtered voltage in millivolts, estimated SOC percent, diagnostic state, dropped transmissions.

## Host tests
```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```
For multi-config generators add -C Debug to ctest. Tests cover conversion, thresholds, hysteresis, invalid samples, recovery and SOC endpoints. Build/test execution has not yet been independently verified.

## Documentation
- [Hardware setup and CubeMX configuration](docs/HARDWARE.md)
- [Validation matrix](docs/VALIDATION.md)
- [Engineering references](docs/REFERENCES.md)

## Limitations and roadmap
No hardware results are claimed for this revision. The voltage-only SOC estimate is illustrative and not reliable under load. There is no current/temperature sensing, balancing, cutoff, redundant sensing, watchdog or independent protection hardware. Future work includes calibrated current sensing, coulomb counting, temperature monitoring and hardware-in-loop verification. Do not use this firmware as the sole protection for a battery.

## References
Design inspiration includes foxBMS 2 layered architecture and public STM32 monitoring examples; implementation is newly authored. See the references guide for links.
