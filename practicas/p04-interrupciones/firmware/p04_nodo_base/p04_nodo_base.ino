#include "nodo_p2.h"
void setup(){Serial.begin(115200);setupP2();}
void loop(){static uint32_t t=0;tareasP2(false);if(millis()-t>=1000){t=millis();delay(500);} }
