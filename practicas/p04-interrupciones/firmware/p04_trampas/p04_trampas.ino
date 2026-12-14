#include <Arduino.h>
// Adaptado de la guia oficial P4, listado 7.
// Práctica 4 · Trampas y perro guardián: provoca la falla desde el monitor serie
#include "esp_system.h"

RTC_NOINIT_ATTR uint32_t reinicios;    // memoria RTC: sobrevive a un reinicio sin apagar
hw_timer_t *temporizador = nullptr;
volatile bool atorarIsr = false;
volatile uint32_t *sinDestino = nullptr;   // un apuntador que nadie inicializó

const char *causa(esp_reset_reason_t r) {
  switch (r) {
    case ESP_RST_POWERON: return "encendido o boton EN";
    case ESP_RST_SW:       return "reinicio por software";
    case ESP_RST_PANIC:    return "panico: trampa no atendida";
    case ESP_RST_INT_WDT: return "perro guardian de interrupciones";
    case ESP_RST_TASK_WDT: return "perro guardian de tareas";
    case ESP_RST_WDT:      return "otro perro guardian";
    case ESP_RST_BROWNOUT: return "caida de voltaje (brownout)";
    default:               return "otra";
  }
}







void IRAM_ATTR isrTic() {
  while (atorarIsr) {}                                    // una ISR que no regresa: nada más puede ejecutarse
}

void setup() {
  Serial.begin(115200);
  delay(500);
  esp_reset_reason_t r = esp_reset_reason();
  bool sinApagar = r == ESP_RST_SW || r == ESP_RST_PANIC || r == ESP_RST_INT_WDT ||
                   r == ESP_RST_TASK_WDT || r == ESP_RST_WDT;
  reinicios = sinApagar ? reinicios + 1 : 0;
  Serial.printf("\nArranque. Causa del reinicio (%d): %s. Reinicios sin apagar: %lu\n",
                (int)r, causa(r), (unsigned long)reinicios);
  Serial.println("Comandos: n = apuntador nulo | d = division entre cero | i = ISR atorada"
                 " | r = reinicio por software");
  temporizador = timerBegin(1000000);
  if (!temporizador) { Serial.println("Sin temporizador"); return; }
     timerAttachInterrupt(temporizador, &isrTic);
  timerAlarm(temporizador, 10000, true, 0);
}

void loop() {
  if (!Serial.available()) return;
  char c = Serial.read();
  if (c == 'n') *sinDestino = 42;                         // trampa: escritura en la dirección 0
  if (c == 'd') {                                         // trampa solo en Xtensa: división entre cero
    volatile int a = 10, b = 0;
    Serial.println(a / b);
  }
  if (c == 'i') atorarIsr = true;                         // la ISR del temporizador ya no regresa
  if (c == 'r') ESP.restart();                            // reinicio ordenado por software
}
