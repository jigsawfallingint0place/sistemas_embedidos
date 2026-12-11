#include <Arduino.h>
constexpr int LDR=35,POT=34;constexpr uint32_t TS=10000;
float ring[16]={},sum8=0,sum16=0,e20=0,e05=0;uint8_t idx=0;uint32_t next=0;
void setup(){Serial.begin(115200);analogReadResolution(12);analogSetPinAttenuation(LDR,ADC_11db);analogSetPinAttenuation(POT,ADC_11db);float v=analogReadMilliVolts(LDR);for(float &x:ring)x=v;sum8=8*v;sum16=16*v;e20=e05=v;next=micros();Serial.println("t_us,pot_mV,ldr_mV,ma8,ma16,ema20,ema05");}
void loop(){uint32_t t=micros();if((int32_t)(t-next)<0)return;next+=TS;if((int32_t)(t-next)>=0)next=t+TS;float v=analogReadMilliVolts(LDR);sum8+=v-ring[(idx+8)%16];sum16+=v-ring[idx];ring[idx]=v;idx=(idx+1)%16;e20+=.2f*(v-e20);e05+=.05f*(v-e05);Serial.printf("%lu,%lu,%.1f,%.2f,%.2f,%.2f,%.2f\n",(unsigned long)t,(unsigned long)analogReadMilliVolts(POT),v,sum8/8,sum16/16,e20,e05);}
