#pragma once
#include "stm32f1xx_hal.h"
void bms_app_init(ADC_HandleTypeDef *adc, UART_HandleTypeDef *uart);
void bms_app_tick(void);
