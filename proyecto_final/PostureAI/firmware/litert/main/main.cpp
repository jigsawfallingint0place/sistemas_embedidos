#include <cstdio>
#include <cmath>
#include <algorithm>
#include "driver/i2c.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/schema/schema_generated.h"
#include "modelo_tflite.h" // generado por scripts/exportar_litert.py
constexpr i2c_port_t BUS=I2C_NUM_0;constexpr gpio_num_t LED=GPIO_NUM_25;
alignas(16) static uint8_t arena[16*1024];
static bool reg(uint8_t r,uint8_t v){uint8_t data[]={r,v};return i2c_master_write_to_device(BUS,0x68,data,2,pdMS_TO_TICKS(20))==ESP_OK;}
static bool sample(float* v){uint8_t r=0x3B,d[6];if(i2c_master_write_read_device(BUS,0x68,&r,1,d,6,pdMS_TO_TICKS(20))!=ESP_OK)return false;for(int j=0;j<3;j++)v[j]=(int16_t)((d[2*j]<<8)|d[2*j+1])/16384.f;return true;}
extern "C" void app_main(){
  gpio_set_direction(LED,GPIO_MODE_OUTPUT);gpio_set_level(LED,0);i2c_config_t c={};c.mode=I2C_MODE_MASTER;c.sda_io_num=GPIO_NUM_21;c.scl_io_num=GPIO_NUM_22;c.sda_pullup_en=GPIO_PULLUP_ENABLE;c.scl_pullup_en=GPIO_PULLUP_ENABLE;c.master.clk_speed=100000;
  if(i2c_param_config(BUS,&c)!=ESP_OK||i2c_driver_install(BUS,c.mode,0,0,0)!=ESP_OK||!reg(0x6B,0)||!reg(0x1C,0)||!reg(0x1A,3)){puts("ERROR MPU");return;}
  const auto* model=tflite::GetModel(posture_model);if(model->version()!=TFLITE_SCHEMA_VERSION){puts("ERROR schema");return;}
  static tflite::MicroMutableOpResolver<1> resolver;if(resolver.AddFullyConnected()!=kTfLiteOk)return;
  static tflite::MicroInterpreter interp(model,resolver,arena,sizeof(arena));if(interp.AllocateTensors()!=kTfLiteOk){puts("ERROR arena");return;}
  auto* in=interp.input(0);auto* out=interp.output(0);if(in->type!=kTfLiteInt8||out->type!=kTfLiteInt8||in->bytes!=3||out->bytes!=3||in->params.scale<=0){puts("ERROR tensores");return;}
  printf("arena_reservada=%u arena_usada=%u\n",(unsigned)sizeof(arena),(unsigned)interp.arena_used_bytes());const char* labels[]={"vertical","frontal","lateral"};int bad=0,good=0;bool alarm=false;TickType_t t=xTaskGetTickCount();
  while(true){float sum[3]={};bool ok=true;for(int k=0;k<25;k++){float x[3];if(sample(x)){for(int j=0;j<3;j++)sum[j]+=x[j];}else ok=false;vTaskDelayUntil(&t,pdMS_TO_TICKS(20));}
    float f[]={fabsf(sum[0]/25),sum[1]/25,fabsf(sum[2]/25)};float norm=sqrtf(f[0]*f[0]+f[1]*f[1]+f[2]*f[2]);if(!ok||norm<.75f||norm>1.25f||f[1]<.3f){alarm=false;bad=good=0;gpio_set_level(LED,0);puts("ERROR lectura/orientacion");continue;}
    for(int j=0;j<3;j++)in->data.int8[j]=(int8_t)std::clamp((int)lroundf(f[j]/in->params.scale)+in->params.zero_point,-128,127);
    int64_t begin=esp_timer_get_time();if(interp.Invoke()!=kTfLiteOk){gpio_set_level(LED,0);bad=good=0;alarm=false;puts("ERROR invoke");continue;}int64_t elapsed=esp_timer_get_time()-begin;
    int cls=0;for(int j=1;j<3;j++)if(out->data.int8[j]>out->data.int8[cls])cls=j;
    if(cls==0){bad=0;good=std::min(good+1,2);if(good==2)alarm=false;}else{good=0;bad=std::min(bad+1,4);if(bad==4)alarm=true;}gpio_set_level(LED,alarm);printf("%.5f,%.5f,%.5f,%s,%d,%lld,%lu\n",f[0],f[1],f[2],labels[cls],alarm,(long long)elapsed,(unsigned long)esp_get_free_heap_size());
  }
}
