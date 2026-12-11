#include <Arduino.h>
#include <Wire.h>
#include "modelo_int8.h"
constexpr uint8_t MPU=0x68, LED=25;
constexpr int N=25; constexpr uint32_t PERIOD=20;
const char* labels[]={"vertical","frontal","lateral"};
float sums[3]={}; int count=0, bad=0, good=0; bool alarm=false;
uint32_t nextSample;
bool writeReg(uint8_t r,uint8_t v){Wire.beginTransmission(MPU);Wire.write(r);Wire.write(v);return Wire.endTransmission()==0;}
bool readAccel(float v[3]){Wire.beginTransmission(MPU);Wire.write(0x3B);if(Wire.endTransmission(false)!=0)return false;if(Wire.requestFrom(MPU,(uint8_t)6)!=(uint8_t)6)return false;for(int i=0;i<3;i++){uint16_t h=Wire.read(),l=Wire.read();v[i]=(int16_t)((h<<8)|l)/16384.0f;}return true;}
void setup(){Serial.begin(115200);pinMode(LED,OUTPUT);digitalWrite(LED,LOW);Wire.begin(21,22,100000);delay(100);if(!writeReg(0x6B,0)||!writeReg(0x1C,0)||!writeReg(0x1A,3)){Serial.println("ERROR MPU6050");while(true){delay(1000);}}Serial.println("ms,abs_x,y,abs_z,clase,alerta,latencia_us,heap_libre");nextSample=millis();}
void loop(){uint32_t now=millis();if((int32_t)(now-nextSample)<0){delay(1);return;}nextSample+=PERIOD;if((int32_t)(now-nextSample)>=0)nextSample=now+PERIOD;float v[3];if(!readAccel(v)){count=bad=good=0;for(float &s:sums)s=0;alarm=false;digitalWrite(LED,LOW);Serial.println("ERROR lectura; estado desconocido");return;}for(int i=0;i<3;i++)sums[i]+=v[i];if(++count<N)return;
float f[3]={fabsf(sums[0]/N),sums[1]/N,fabsf(sums[2]/N)};count=0;for(float &s:sums)s=0;float norm=sqrtf(f[0]*f[0]+f[1]*f[1]+f[2]*f[2]);if(norm<0.75f||norm>1.25f||f[1]<0.3f){bad=good=0;alarm=false;digitalWrite(LED,LOW);Serial.println("ERROR orientación/movimiento; estado desconocido");return;}
uint32_t start=micros();int cls=infer(f);uint32_t elapsed=micros()-start;
if(cls==0){bad=0;if(++good>=2){alarm=false;good=2;}}else{good=0;if(++bad>=4){alarm=true;bad=4;}}digitalWrite(LED,alarm?HIGH:LOW);
Serial.printf("%lu,%.5f,%.5f,%.5f,%s,%d,%lu,%u\n",(unsigned long)now,f[0],f[1],f[2],labels[cls],alarm,(unsigned long)elapsed,ESP.getFreeHeap());}
