#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "bms_config.h"
typedef enum { BMS_STARTUP, BMS_NORMAL, BMS_LOW, BMS_HIGH, BMS_SENSOR_ERROR } bms_status_t;
typedef struct {
 uint16_t samples[BMS_WINDOW]; uint32_t sum;
 uint8_t index,count,consecutive;
 bms_status_t status,candidate;
 uint32_t voltage_mv;
 uint8_t soc;
} bms_model_t;
void bms_model_init(bms_model_t *m);
void bms_model_step(bms_model_t *m, uint16_t raw, bool valid);
uint32_t bms_convert(uint16_t raw);
uint8_t bms_soc(uint32_t mv);
const char *bms_status_name(bms_status_t status);
