#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>
// Ejecutar dos veces: CON_CARGA=false y true. ESP32 clásico, núcleo 1.
constexpr bool CON_CARGA=false;
constexpr int N=100, CORE=1;
QueueHandle_t cola;
uint32_t intervalos[N];
TaskHandle_t lector;
void muestreo(void*) {
  TickType_t ref=xTaskGetTickCount();
  uint32_t anterior=micros();
  for(int i=0;i<=N;i++) {
    uint32_t ahora=micros();
    if(i) intervalos[i-1]=ahora-anterior;
    anterior=ahora;
    uint16_t v=analogRead(34); xQueueSend(cola,&v,0);
    if(i<N) vTaskDelayUntil(&ref,pdMS_TO_TICKS(10));
  }
  xTaskNotifyGive(lector); vTaskDelete(nullptr);
}
void filtro(void*) {
  uint16_t v; float ema=0;
  for(;;) if(xQueueReceive(cola,&v,portMAX_DELAY)==pdPASS){ema+=0.2f*(v-ema);digitalWrite(19,ema>2048);}
}
void carga(void*) {
  for(;;){uint32_t inicio=micros(); while((uint32_t)(micros()-inicio)<4000U) {asm volatile("nop");} vTaskDelay(pdMS_TO_TICKS(1));}
}
void resultados(void*) {
  ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
  Serial.println("muestra,periodo_us");
  for(int i=0;i<N;i++) Serial.printf("%d,%lu\n",i+1,(unsigned long)intervalos[i]);
  vTaskDelete(nullptr);
}
void setup(){
  Serial.begin(115200); pinMode(19,OUTPUT); analogReadResolution(12);
  cola=xQueueCreate(16,sizeof(uint16_t)); if(!cola)return;
  xTaskCreatePinnedToCore(resultados,"resultados",4096,nullptr,2,&lector,CORE);
  xTaskCreatePinnedToCore(filtro,"filtro",3072,nullptr,2,nullptr,CORE);
  if(CON_CARGA)xTaskCreatePinnedToCore(carga,"carga",2048,nullptr,1,nullptr,CORE);
  xTaskCreatePinnedToCore(muestreo,"muestreo",3072,nullptr,3,nullptr,CORE);
}
void loop(){vTaskDelay(portMAX_DELAY);}
