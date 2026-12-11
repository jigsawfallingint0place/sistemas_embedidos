#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>
#include <atomic>
// ESP32 clásico, Arduino-ESP32 3.x. Cambiar para ensayar el ejercicio 3.
constexpr int POT=34, LED=19, CORE=1;
constexpr int CAPACIDAD=16, RETARDO_FILTRO_MS=0;
constexpr int PRIO_MUESTREO=3, PRIO_FILTRO=2;
QueueHandle_t cola;
std::atomic<uint32_t> producidas{0}, descartadas{0}, procesadas{0};
void muestreo(void*) {
  TickType_t ref=xTaskGetTickCount();
  for (;;) {
    uint16_t v=analogRead(POT); ++producidas;
    if (xQueueSend(cola,&v,0)!=pdPASS) ++descartadas;
    vTaskDelayUntil(&ref,pdMS_TO_TICKS(10));
  }
}
void filtro(void*) {
  uint16_t v; float ema=0;
  for (;;) if (xQueueReceive(cola,&v,portMAX_DELAY)==pdPASS) {
    ema += 0.2f*(v-ema); digitalWrite(LED,ema>2048);
    if (RETARDO_FILTRO_MS) vTaskDelay(pdMS_TO_TICKS(RETARDO_FILTRO_MS));
    ++procesadas;
  }
}
void monitor(void*) {
  uint32_t p=0,d=0,c=0;
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(1000));
    uint32_t np=producidas.load(), nd=descartadas.load(), nc=procesadas.load();
    Serial.printf("%lu,%lu,%lu,%u\n",(unsigned long)(np-p),(unsigned long)(nd-d),(unsigned long)(nc-c),(unsigned)uxQueueMessagesWaiting(cola));
    p=np; d=nd; c=nc;
  }
}
void setup() {
  Serial.begin(115200); analogReadResolution(12); pinMode(LED,OUTPUT);
  cola=xQueueCreate(CAPACIDAD,sizeof(uint16_t));
  if (!cola) { Serial.println("Error cola"); return; }
  Serial.println("producidas,descartadas,procesadas,pendientes");
  xTaskCreatePinnedToCore(muestreo,"muestreo",3072,nullptr,PRIO_MUESTREO,nullptr,CORE);
  xTaskCreatePinnedToCore(filtro,"filtro",3072,nullptr,PRIO_FILTRO,nullptr,CORE);
  xTaskCreatePinnedToCore(monitor,"monitor",3072,nullptr,1,nullptr,CORE);
}
void loop(){vTaskDelay(portMAX_DELAY);}
