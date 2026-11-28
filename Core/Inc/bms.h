#pragma once
#include <stdint.h>
typedef enum { BMS_OK, BMS_UNDER, BMS_OVER, BMS_ERROR } bms_state;
uint32_t bms_mv(uint16_t raw);
bms_state bms_classify(uint32_t mv);
void bms_sample(void);
