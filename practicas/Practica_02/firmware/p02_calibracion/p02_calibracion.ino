#include <Arduino.h>
constexpr int POT=34; // Introducir tensión medida por multímetro en el CSV después de capturar
void setup(){Serial.begin(115200);analogReadResolution(12);analogSetPinAttenuation(POT,ADC_11db);Serial.println("t_ms,cuenta_media,mV_ideal,mV_calibrado_api");}
void loop(){uint32_t a=0,b=0;for(int i=0;i<64;i++){a+=analogRead(POT);b+=analogReadMilliVolts(POT);delay(2);}float x=a/64.0f;Serial.printf("%lu,%.3f,%.3f,%.3f\n",(unsigned long)millis(),x,x*3300.0f/4095.0f,b/64.0f);delay(350);}
