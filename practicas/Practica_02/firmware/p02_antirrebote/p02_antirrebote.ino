#include <Arduino.h>
constexpr uint8_t BTN=4;
constexpr uint32_t T_REBOTE=30; // Cambiar a 0, 5, 30, 100 ms y repetir ensayo
bool candidato=HIGH, estable=HIGH;
uint32_t cambio=0, crudos=0, validos=0;
void setup(){Serial.begin(115200);pinMode(BTN,INPUT_PULLUP);candidato=estable=digitalRead(BTN);cambio=millis();Serial.println("t_ms,raw,stable,falling_raw,falling_valid");}
void loop(){
  uint32_t t=millis();bool x=digitalRead(BTN);
  if(x!=candidato){if(!x) ++crudos;candidato=x;cambio=t;}
  if(candidato!=estable && t-cambio>=T_REBOTE){estable=candidato;if(!estable) ++validos;Serial.printf("%lu,%d,%d,%lu,%lu\n",(unsigned long)t,x,estable,(unsigned long)crudos,(unsigned long)validos);}
  static uint32_t last=0;if(t-last>=100){last=t;Serial.printf("%lu,%d,%d,%lu,%lu\n",(unsigned long)t,x,estable,(unsigned long)crudos,(unsigned long)validos);}
}
