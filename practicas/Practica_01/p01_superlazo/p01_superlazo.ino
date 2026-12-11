#include <Arduino.h>
#ifndef MODO_PRUEBA
#define MODO_PRUEBA 0
#endif
constexpr uint8_t LED=2;
constexpr uint32_t T_LED=250, T_REPORTE=1000;
uint32_t tLed,tReporte,cuenta=0,ultimoFlanco=0,periodo=0;
bool estado=false,hayFlanco=false;
void setup(){
 Serial.begin(115200); pinMode(LED,OUTPUT); digitalWrite(LED,LOW);
 tLed=tReporte=millis();
}
void loop(){
 uint32_t ahora=millis(); ++cuenta;
 if(uint32_t(ahora-tLed)>=T_LED){
   // Si se perdió más de un intervalo, recuperar fase sin ráfagas de pulsos.
   uint32_t pasos=(ahora-tLed)/T_LED; tLed+=pasos*T_LED;
   if(pasos%2){estado=!estado; digitalWrite(LED,estado);
     if(estado){uint32_t us=micros(); if(hayFlanco) periodo=us-ultimoFlanco; ultimoFlanco=us; hayFlanco=true;}}
 }
 if(uint32_t(ahora-tReporte)>=T_REPORTE){
   uint32_t dt=ahora-tReporte;
   Serial.printf("REPORTE,%lu,%lu,%lu,%u\n",(unsigned long)ahora,(unsigned long)cuenta,(unsigned long)periodo,ESP.getFreeHeap());
   tReporte+=(dt/T_REPORTE)*T_REPORTE; cuenta=0;
 }
#if MODO_PRUEBA == 1
 delay(1);
#elif MODO_PRUEBA == 2
 Serial.printf("i=%lu\n",(unsigned long)cuenta);
#endif
}
