# Hardware and integration
Target: STM32F103C8T6, ST-LINK SWD, 3.3 V USB UART adapter, two 10 kΩ 1% resistors, current-limited adjustable bench supply and DMM.
| Pin | Function |
|---|---|
| PA0 | ADC1 IN0 |
| PA9 | USART1 TX |
| PA10 | USART1 RX (optional) |
| PA13/PA14 | SWDIO/SWCLK |
| GND | Common reference |
Use the divider with top resistor from bench input to PA0, bottom resistor PA0 to ground. Verify voltage with DMM before connecting MCU; limit bench input to 4.5 V for this experiment. Never connect an actual battery pack directly or use the monitor for charging/protection.
CubeMX: ADC1 single rank IN0, software trigger, continuous disabled, right aligned, 55.5 cycles; ADC clock <=14 MHz. USART1 asynchronous 115200 8N1, enable USART1 global interrupt and ensure USART1_IRQHandler calls HAL_UART_IRQHandler(&huart1). Generate a HAL project, copy Core source/header files, call bms_app_init(&hadc1,&huart1) after peripheral initialization and bms_app_tick() continuously inside while(1). Do not call the legacy bms_sample concurrently. HAL configuration and generated startup files are supplied by CubeIDE, not this repository.
Calibrate voltage with a known bench input and measured VDDA/divider ratio; update bms_config.h. Do not assume nominal resistor tolerance suffices for precision measurement.
