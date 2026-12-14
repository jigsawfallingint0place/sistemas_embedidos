#include "nodo_p4.h"
constexpr uint32_t BLOQUEO_MS=0; // repetir con 500
void setup(){Serial.begin(115200);setupP2();iniciarBaseDeTiempo();}
void loop(){
 static uint32_t bloqueo=0,informe=0;
 tareasP2(false);uint32_t ahora=millis();
 if(BLOQUEO_MS && ahora-bloqueo>=1000){bloqueo=ahora;delay(BLOQUEO_MS);}
 if(ahora-informe>=5000){informe=ahora;Serial.printf("# pulsaciones=%lu flancos=%lu tics=%lu perdidos=%lu\n",(unsigned long)pulsaciones,(unsigned long)flancos,(unsigned long)tics,(unsigned long)missed);}
}
