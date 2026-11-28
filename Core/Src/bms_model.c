#include "bms_model.h"
#include <string.h>
uint32_t bms_convert(uint16_t raw) {
 int32_t mv=(int32_t)((uint64_t)raw*BMS_REFERENCE_MV*BMS_DIVIDER_NUM/(BMS_ADC_MAX*BMS_DIVIDER_DEN))+BMS_OFFSET_MV;
 return mv>0?(uint32_t)mv:0;
}
void bms_model_init(bms_model_t *m) { memset(m,0,sizeof(*m)); m->status=BMS_STARTUP; }
uint8_t bms_soc(uint32_t mv) {
 /* Illustrative resting-voltage curve, not a chemistry-calibrated estimator. */
 static const uint16_t v[]={3000,3500,3700,3800,4000,4200};
 static const uint8_t p[]={0,10,35,60,85,100};
 if(mv<=v[0]) return 0;
 for(unsigned i=1;i<6;i++) if(mv<=v[i]) return p[i-1]+(mv-v[i-1])*(p[i]-p[i-1])/(v[i]-v[i-1]);
 return 100;
}
void bms_model_step(bms_model_t *m,uint16_t raw,bool valid) {
 if(!valid || raw>=BMS_ADC_MAX) { bms_model_init(m); m->status=BMS_SENSOR_ERROR; return; }
 if(m->count==BMS_WINDOW) m->sum-=m->samples[m->index]; else m->count++;
 m->samples[m->index]=raw; m->sum+=raw; m->index=(m->index+1)%BMS_WINDOW;
 m->voltage_mv=bms_convert(m->sum/m->count); m->soc=bms_soc(m->voltage_mv);
 uint32_t instant=bms_convert(raw);
 bms_status_t next=BMS_NORMAL;
 if(instant<BMS_UV_MV || (m->status==BMS_LOW && m->voltage_mv<BMS_UV_MV+BMS_HYST_MV)) next=BMS_LOW;
 else if(instant>BMS_OV_MV || (m->status==BMS_HIGH && m->voltage_mv>BMS_OV_MV-BMS_HYST_MV)) next=BMS_HIGH;
 if(next!=m->candidate){m->candidate=next;m->consecutive=1;}
 else if(m->consecutive<BMS_DEBOUNCE)m->consecutive++;
 if(m->consecutive>=BMS_DEBOUNCE)m->status=next;
}
const char *bms_status_name(bms_status_t s) {
 static const char *names[]={"STARTUP","NORMAL","LOW","HIGH","SENSOR_ERROR"};
 return (unsigned)s<5?names[s]:"UNKNOWN";
}
