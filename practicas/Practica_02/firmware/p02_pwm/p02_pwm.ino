#include <Arduino.h>
constexpr int LED=23,SERVO=18;
uint32_t servoDuty(int angle){return lroundf((500.0f+2000.0f*angle/180.0f)*16383.0f/20000.0f);}
void setup(){Serial.begin(115200);if(!ledcAttach(LED,5000,10)||!ledcAttach(SERVO,50,14)){Serial.println("Error LEDC");while(true)delay(1000);}Serial.println("duty_pct,cuenta,promedio_ideal_V");for(int d:{0,25,50,75,100}){int q=lroundf(d*1023.0f/100);ledcWrite(LED,q);Serial.printf("%d,%d,%.4f\n",d,q,3.3*q/1023.0);delay(3000);}Serial.println("angulo,duty14,pulso_ideal_us");for(int a:{90,0,90,180,90}){uint32_t q=servoDuty(a);ledcWrite(SERVO,q);Serial.printf("%d,%lu,%.2f\n",a,(unsigned long)q,20000.0*q/16383.0);delay(2000);}ledcWrite(LED,0);}
void loop(){delay(1000);}
