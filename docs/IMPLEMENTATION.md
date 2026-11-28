# Implementation guide
The modular version supersedes the initial blocking ADC/UART demonstration.
Start with [hardware setup](HARDWARE.md), then follow [validation](VALIDATION.md).
The portable model handles conversion, rolling filter, SOC and diagnostics. The HAL adapter handles peripheral scheduling and UART telemetry. The legacy bms.c remains only for comparison and must not be called together with the modular application.
