# STM32 battery voltage monitor
Reconstructed educational firmware; hardware validation pending. Not a protective BMS or charger.
## Architecture
Current-limited bench source -> 10k/10k divider -> PA0 ADC1 -> voltage conversion -> threshold classification -> USART1 terminal.
## Setup
STM32F103C8T6, CubeIDE/HAL. Configure ADC1 IN0 single conversion, 55.5 cycles, USART1 PA9 TX at 115200 8N1. Generate project, copy these files, include bms.h, call HAL_ADCEx_Calibration_Start(&hadc1) after initialization, then bms_sample() and HAL_Delay(500) in main loop. Use 3.3V UART adapter and common ground. Do not connect a pack directly; verify ADC input remains within supply limits. Use a current-limited bench supply for tests, not a live battery.
## Test plan
Apply 2.9, 3.7, 4.3 V at divider input and expect UNDER, OK, OVER respectively. Compare against multimeter; calibrate reference and divider ratio. No measured results claimed. Thresholds are illustrative for a single Li-ion cell; no balancing, current sensing or cutoff.
