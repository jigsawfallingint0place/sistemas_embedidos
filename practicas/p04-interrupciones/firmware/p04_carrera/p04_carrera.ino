#include <Arduino.h>
// Adaptado de la guia oficial P4, listado 5.
// Práctica 4 · Condición de carrera entre una ISR y el lazo, y la sección crítica
#define PROTEGER 0                     // 0 = sin protección; 1 = con sección crítica

portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
hw_timer_t *temporizador = nullptr;
volatile uint32_t eventos = 0, suma = 0;   // invariante: siempre suma == 3 * eventos
uint32_t lecturas = 0, inconsistentes = 0, eventosInicio = 0, tVentana = 0;

void IRAM_ATTR isrTic() {                                 // 10 000 veces por segundo
#if PROTEGER
  portENTER_CRITICAL_ISR(&mux);                           // hace falta si el otro núcleo usa estos datos
#endif
  eventos = eventos + 1;
  suma = suma + 3;
#if PROTEGER
  portEXIT_CRITICAL_ISR(&mux);
#endif
}

void setup() {
  Serial.begin(115200);
  temporizador = timerBegin(1000000);
  if (!temporizador) { Serial.println("Sin temporizador"); return; }
     timerAttachInterrupt(temporizador, &isrTic);
  timerAlarm(temporizador, 100, true, 0);          // una interrupción cada 100 µs
  Serial.println("# protegido,eventos_por_s,lecturas_por_s,inconsistentes");
  tVentana = millis();
}

void loop() {
#if PROTEGER
  portENTER_CRITICAL(&mux);             // la ISR espera mientras se copia la pareja
#endif
  uint32_t e = eventos;                 // si la ISR entra entre estas dos lecturas, la copia
  uint32_t s = suma;                    // mezcla un valor viejo con uno nuevo
#if PROTEGER
  portEXIT_CRITICAL(&mux);
#endif
  lecturas++;
  if (s != 3 * e) inconsistentes++;
  if ((lecturas & 0xFFFF) != 0) return;             // consulta el reloj cada 65 536 lecturas

   uint32_t dt = millis() - tVentana;
   if (dt < 5000) return;
   Serial.printf("%d,%lu,%lu,%lu\n", PROTEGER,
                 (unsigned long)((uint64_t)(e - eventosInicio) * 1000 / dt),






                  (unsigned long)((uint64_t)lecturas * 1000 / dt),
                  (unsigned long)inconsistentes);
    eventosInicio = e;
    lecturas = 0;
    inconsistentes = 0;
    tVentana = millis();
}
