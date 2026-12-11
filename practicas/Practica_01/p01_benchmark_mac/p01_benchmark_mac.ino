#include <Arduino.h>
#include <esp_timer.h>
#include <esp32-hal-cpu.h>
constexpr int MAX_N=4096, REP=200;
float a[MAX_N],b[MAX_N]; int8_t x[MAX_N],y[MAX_N];
volatile float resultadoF; volatile int32_t resultadoI;
__attribute__((noinline)) float dotF(int n){float s=0; for(int i=0;i<n;i++)s+=a[i]*b[i]; return s;}
__attribute__((noinline)) int32_t dotI(int n){int32_t s=0; for(int i=0;i<n;i++)s+=int32_t(x[i])*y[i]; return s;}
void medir(int mhz,int n){
 if(!setCpuFrequencyMhz(mhz)){Serial.printf("Frecuencia no admitida: %d\n",mhz);return;}
 delay(100); int f=getCpuFrequencyMhz(); double ops=double(n)*REP;
 for(int tipo=0;tipo<2;tipo++){
   int64_t inicio=esp_timer_get_time();
   for(int k=0;k<REP;k++){
     asm volatile("" ::: "memory");
     if(tipo==0) resultadoF=dotF(n); else resultadoI=dotI(n);
   }
   double ns=(esp_timer_get_time()-inicio)*1000.0/ops;
   Serial.printf("MAC,%d,%d,%s,%.4f,%.4f\n",f,n,tipo==0?"float32":"int8",ns,ns*f/1000.0);
 }
}
void setup(){
 Serial.begin(115200); delay(500);
 for(int i=0;i<MAX_N;i++){x[i]=i%17-8;y[i]=i%13-6;a[i]=x[i];b[i]=y[i];}
 Serial.println("tipo,MHz,N,formato,ns_MAC,ciclos_MAC_estimados");
 medir(240,1024); medir(160,1024); medir(80,1024); medir(240,256); medir(240,4096); medir(240,512);
}
void loop(){delay(1000);}
