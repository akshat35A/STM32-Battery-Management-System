#include "main.h"
#include "bms.h"
#include <stdio.h>
extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart1;
/* Example single-cell monitor, 10k/10k divider, nominal 3.3V reference. */
uint32_t bms_mv(uint16_t raw) { return (uint32_t)raw * 6600u / 4095u; }
bms_state bms_classify(uint32_t mv) {
 if(mv < 3000u) return BMS_UNDER;
 if(mv > 4200u) return BMS_OVER;
 return BMS_OK;
}
void bms_sample(void) {
 char msg[80]; int n;
 if(HAL_ADC_Start(&hadc1)!=HAL_OK) return;
 if(HAL_ADC_PollForConversion(&hadc1,100)!=HAL_OK) {
  HAL_ADC_Stop(&hadc1);
  const char err[]="ADC ERROR\r\n";
  HAL_UART_Transmit(&huart1,(uint8_t*)err,sizeof(err)-1,100); return;
 }
 uint32_t mv=bms_mv(HAL_ADC_GetValue(&hadc1));
 HAL_ADC_Stop(&hadc1);
 const char *states[]={"OK","UNDER","OVER","ERROR"};
 n=snprintf(msg,sizeof(msg),"Battery: %lu mV, %s\r\n",(unsigned long)mv,states[bms_classify(mv)]);
 if(n>0 && n<(int)sizeof(msg)) HAL_UART_Transmit(&huart1,(uint8_t*)msg,n,100);
}
