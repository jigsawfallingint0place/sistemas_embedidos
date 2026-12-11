#include <Arduino.h>
constexpr uint8_t BTN=4,POT=34,LDR=35,LAMP=23,MODE=19,SERVO=18;
constexpr uint32_t PERIOD=10000,DEBOUNCE=30;
constexpr float LOW_MV=900,HIGH_MV=1200,ALPHA=.2f;
bool automatico=false, encendida=false, candidate=HIGH, stable=HIGH;
uint32_t changed=0,next=0,transitions=0,missed=0;float ema=0;
uint32_t servoDuty(float a){return lroundf((500+2000*constrain(a,0.0f,180.0f)/180)*16383/20000);}
void updateButton(){bool x=digitalRead(BTN);uint32_t t=millis();if(x!=candidate){candidate=x;changed=t;}if(candidate!=stable && t-changed>=DEBOUNCE){stable=candidate;if(!stable){automatico=!automatico;digitalWrite(MODE,automatico);}}}
void setup(){Serial.begin(115200);pinMode(BTN,INPUT_PULLUP);pinMode(MODE,OUTPUT);digitalWrite(MODE,LOW);analogReadResolution(12);analogSetPinAttenuation(POT,ADC_11db);analogSetPinAttenuation(LDR,ADC_11db);if(!ledcAttach(LAMP,5000,10)||!ledcAttach(SERVO,50,14)){Serial.println("Error LEDC");while(true)delay(1000);}ema=analogReadMilliVolts(LDR);candidate=stable=digitalRead(BTN);changed=millis();next=micros();Serial.println("t_us,pot_mV,ldr_mV,ema_mV,auto,duty,angle,conmutaciones,periodos_omitidos");}
void loop(){updateButton();uint32_t t=micros();if((int32_t)(t-next)<0)return;uint32_t late=(t-next)/PERIOD;missed+=late;next+=(late+1)*PERIOD;
  uint32_t pot=analogReadMilliVolts(POT),raw=analogReadMilliVolts(LDR);ema+=ALPHA*(raw-ema);
  uint32_t duty;float angle;
  if(automatico){bool old=encendida;if(ema<LOW_MV)encendida=true;else if(ema>HIGH_MV)encendida=false;if(old!=encendida)++transitions;duty=encendida?1023:0;angle=encendida?0:90;}
  else{float f=constrain((pot-150.0f)/2850.0f,0.0f,1.0f);duty=lroundf(1023*f);angle=180*f;}
  ledcWrite(LAMP,duty);ledcWrite(SERVO,servoDuty(angle));
  if(Serial.availableForWrite()>=64)Serial.printf("%lu,%lu,%lu,%.1f,%d,%lu,%.1f,%lu,%lu\n",(unsigned long)t,(unsigned long)pot,(unsigned long)raw,ema,automatico,(unsigned long)duty,angle,(unsigned long)transitions,(unsigned long)missed);
}
