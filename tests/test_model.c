#include "bms_model.h"
#include <assert.h>
#include <stdio.h>
static void feed(bms_model_t *m,unsigned mv,unsigned n){
 for(unsigned i=0;i<n;i++)bms_model_step(m,(uint16_t)(mv*4095u/6600u),true);
}
int main(void){
 bms_model_t m;bms_model_init(&m);
 assert(m.status==BMS_STARTUP);assert(bms_convert(4095)==6600);
 feed(&m,3700,8);assert(m.status==BMS_NORMAL);
 feed(&m,2900,3);assert(m.status==BMS_LOW);
 feed(&m,3050,12);assert(m.status==BMS_LOW);
 feed(&m,3300,12);assert(m.status==BMS_NORMAL);
 feed(&m,4400,3);assert(m.status==BMS_HIGH);
 feed(&m,4150,12);assert(m.status==BMS_HIGH);
 feed(&m,3900,12);assert(m.status==BMS_NORMAL);
 bms_model_step(&m,0,false);assert(m.status==BMS_SENSOR_ERROR);
 feed(&m,3700,8);assert(m.status==BMS_NORMAL);
 assert(bms_soc(3000)==0 && bms_soc(4200)==100);
 puts("Model tests passed");return 0;
}
