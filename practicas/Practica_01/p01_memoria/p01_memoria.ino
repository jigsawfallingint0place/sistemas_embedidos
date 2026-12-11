#include <Arduino.h>
#ifndef MODO_MEMORIA
#define MODO_MEMORIA 0
#endif
#if MODO_MEMORIA == 1
const int8_t pesos[16384] = {1,2,3};
#elif MODO_MEMORIA == 2
int8_t pesos[16384] = {1,2,3};
#elif MODO_MEMORIA == 3
int8_t pesos[16384];
#endif
void setup(){Serial.begin(115200); delay(400);}
void loop(){
#if MODO_MEMORIA != 0
 // La lectura volátil y la dirección impiden eliminar el arreglo.
 const volatile int8_t *p=pesos;
 int32_t suma=0;
 for(size_t i=0;i<sizeof(pesos);++i) suma+=p[i];
 Serial.printf("modo=%d direccion=%p bytes=%u suma=%ld\n",MODO_MEMORIA,(const void*)pesos,(unsigned)sizeof(pesos),(long)suma);
#else
 Serial.println("Base sin arreglo");
#endif
 Serial.printf("heap=%u max=%u\n",ESP.getFreeHeap(),ESP.getMaxAllocHeap());
 delay(1000);
}
