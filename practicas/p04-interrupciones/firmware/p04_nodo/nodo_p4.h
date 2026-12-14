#pragma once
#include <Arduino.h>
constexpr uint8_t BTN_PIN=4,POT_PIN=34,LDR_PIN=35,LAMP_PIN=23,LED_MODO_PIN=19,SERVO_PIN=18;
constexpr uint32_t TS_US=10000,DEBOUNCE_MS=30;
enum Modo { MANUAL,AUTO };
Modo modo=MANUAL;
float U_ENCIENDE_MV=900,U_APAGA_MV=1200,ema=0;
uint32_t luz_mV=0, pot_mV=0, nextSample=0, missed=0, transitions=0;
bool lamparaEncendida=false, candidate=HIGH, stable=HIGH;
uint32_t changed=0;
uint32_t servoDuty(float a){return lroundf((600+1800*constrain(a,0.0f,180.0f)/180)*16383/20000);}
void setModo(Modo m){modo=m;digitalWrite(LED_MODO_PIN,m==AUTO);}
bool setUmbrales(float lo,float hi){if(!isfinite(lo)||!isfinite(hi)||lo<0||hi>3300||lo>hi)return false;U_ENCIENDE_MV=lo;U_APAGA_MV=hi;return true;}
void setupP2(){
 pinMode(BTN_PIN,INPUT_PULLUP);pinMode(LED_MODO_PIN,OUTPUT);setModo(MANUAL);
 analogReadResolution(12);analogSetPinAttenuation(POT_PIN,ADC_11db);analogSetPinAttenuation(LDR_PIN,ADC_11db);
 if(!ledcAttach(LAMP_PIN,5000,10)||!ledcAttach(SERVO_PIN,50,14)){Serial.println("Error LEDC");while(true)delay(1000);}
 ema=analogReadMilliVolts(LDR_PIN);candidate=stable=digitalRead(BTN_PIN);changed=millis();nextSample=micros();
}
// Listado 6, integrado con nodo P2. ISR: solo enteros y lectura GPIO.
volatile uint32_t tics=0,pulsaciones=0,flancos=0;
uint32_t ticsVistos=0,pulsacionesVistas=0;
hw_timer_t* baseTiempo=nullptr;
void IRAM_ATTR contarFlanco(){flancos=flancos+1;}
void IRAM_ATTR cadaMs(){
 static uint32_t fase=0,iguales=0; static bool ultimo=HIGH,confirmado=HIGH;
 if (++fase==10){fase=0;tics=tics+1;}
 bool x=digitalRead(BTN_PIN);
 if(x!=ultimo){ultimo=x;iguales=0;}
 else if(iguales<30 && ++iguales==30 && x!=confirmado){confirmado=x;if(!x)pulsaciones=pulsaciones+1;}
}
void iniciarBaseDeTiempo(){
 attachInterrupt(digitalPinToInterrupt(BTN_PIN),contarFlanco,CHANGE);
 baseTiempo=timerBegin(1000000);if(!baseTiempo){Serial.println("Sin timer");return;}
 timerAttachInterrupt(baseTiempo,cadaMs);timerAlarm(baseTiempo,1000,true,0);
}

void tareasP2(bool traza=false){
 while (pulsacionesVistas != pulsaciones) { ++pulsacionesVistas; setModo(modo==AUTO?MANUAL:AUTO); }
 uint32_t t=micros(); uint32_t pedidos=tics, pendientes=pedidos-ticsVistos;
 if (!pendientes) return;
 if (pendientes>5) { missed+=pendientes-1; ticsVistos=pedidos-1; }
 ++ticsVistos;
 pot_mV=analogReadMilliVolts(POT_PIN);luz_mV=analogReadMilliVolts(LDR_PIN);ema+=.2f*(luz_mV-ema);
 uint32_t duty;float angle;bool old=lamparaEncendida;
 if(modo==AUTO){if(ema<U_ENCIENDE_MV)lamparaEncendida=true;else if(ema>U_APAGA_MV)lamparaEncendida=false;duty=lamparaEncendida?1023:0;angle=lamparaEncendida?0:90;}
 else{float f=constrain((pot_mV-150.0f)/2850.0f,0.0f,1.0f);duty=lroundf(1023*f);angle=180*f;lamparaEncendida=duty>0;}
 if(old!=lamparaEncendida)++transitions;
 ledcWrite(LAMP_PIN,duty);ledcWrite(SERVO_PIN,servoDuty(angle));
 if(traza && Serial.availableForWrite()>=64)Serial.printf("%lu,%lu,%lu,%.1f,%d,%lu,%.1f,%lu,%lu\n",(unsigned long)t,(unsigned long)pot_mV,(unsigned long)luz_mV,ema,modo==AUTO,(unsigned long)duty,angle,(unsigned long)transitions,(unsigned long)missed);
}
