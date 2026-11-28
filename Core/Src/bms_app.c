#include "bms_app.h"
#include "bms_model.h"
#include <stdio.h>
static ADC_HandleTypeDef *adc;
static UART_HandleTypeDef *uart;
static bms_model_t model;
static uint32_t sample_at,report_at,started_at,sequence,dropped;
static bool pending,calibrated;
static char tx[128];
void bms_app_init(ADC_HandleTypeDef *a,UART_HandleTypeDef *u){
 adc=a;uart=u;bms_model_init(&model);
 calibrated=HAL_ADCEx_Calibration_Start(adc)==HAL_OK;
 if(!calibrated)bms_model_step(&model,0,false);
 sample_at=report_at=HAL_GetTick();pending=false;
}
void bms_app_tick(void){
 uint32_t now=HAL_GetTick();
 if(pending){
  if(__HAL_ADC_GET_FLAG(adc,ADC_FLAG_EOC)){
   uint16_t raw=HAL_ADC_GetValue(adc);HAL_ADC_Stop(adc);
   pending=false;bms_model_step(&model,raw,true);
  }else if(now-started_at>=BMS_TIMEOUT_MS){
   HAL_ADC_Stop(adc);pending=false;bms_model_step(&model,0,false);
  }
 }
 if(calibrated && !pending && now-sample_at>=BMS_SAMPLE_MS){
  sample_at=now;started_at=now;
  pending=HAL_ADC_Start(adc)==HAL_OK;
  if(!pending)bms_model_step(&model,0,false);
 }
 if(now-report_at>=BMS_REPORT_MS){
  report_at=now;sequence++;
  if(uart->gState!=HAL_UART_STATE_READY){dropped++;return;}
  int n=snprintf(tx,sizeof(tx),"%lu,%lu,%lu,%u,%s,%lu\r\n",(unsigned long)sequence,(unsigned long)now,(unsigned long)model.voltage_mv,(unsigned)model.soc,bms_status_name(model.status),(unsigned long)dropped);
  if(n>0 && n<(int)sizeof(tx) && HAL_UART_Transmit_IT(uart,(uint8_t*)tx,(uint16_t)n)==HAL_OK)return;
  dropped++;
 }
}
