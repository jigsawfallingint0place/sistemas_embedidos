#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "esp_mac.h"
#include "secretos.h"
#include "nodo_p2.h"
#define BASE "7bm1/" EQUIPO "/nodo1"
WiFiClient red; PubSubClient mqtt(red);
char clientId[32]; uint32_t retry=0,wifiStart=0,tele=0,seq=0,rxTest=0;
int rttN=0, rttExpected=-1; bool echo=false, wifiReported=false; uint32_t sent=0,rttUs=0;
void onMessage(char* topic,byte* payload,unsigned int len){
 char msg[80]; len=min(len,(unsigned int)sizeof(msg)-1); memcpy(msg,payload,len);msg[len]=0;
 if(!strcmp(topic,BASE "/eco")){char* end;long n=strtol(msg,&end,10);if(*msg && !*end && n==rttExpected){rttUs=micros()-sent;echo=true;}return;}
 if(!strcmp(topic,BASE "/cmd/modo")){if(!strcmp(msg,"AUTO"))setModo(AUTO);else if(!strcmp(msg,"MANUAL"))setModo(MANUAL);}
 if(!strcmp(topic,BASE "/cmd/umbral")){float lo,hi;if(sscanf(msg,"%f,%f",&lo,&hi)==2)setUmbrales(lo,hi);}
 if(!strcmp(topic,BASE "/cmd/prueba"))++rxTest;
 if(!strcmp(topic,BASE "/cmd/rtt"))rttN=constrain(atoi(msg),0,100);
 Serial.printf("CMD,%s,%s,%lu\n",topic,msg,(unsigned long)rxTest);
}
bool connectBroker(){uint32_t t=millis();const char* u=strlen(MQTT_USER)?MQTT_USER:nullptr;
 bool ok=mqtt.connect(clientId,u,u?MQTT_PASS:nullptr,BASE "/estado",1,true,"offline",CLEAN_SESSION);
 if(ok){mqtt.subscribe(BASE "/cmd/#",1);mqtt.subscribe(BASE "/eco",0);mqtt.publish(BASE "/estado","online",true);}
 Serial.printf("MQTT,%d,%d,%lu\n",ok,mqtt.state(),(unsigned long)(millis()-t));return ok;}
void medirRTT(int n){ // ensayo separado: suspende la adquisición, como en el enunciado
 int lost=0;Serial.println("i,rtt_us");for(int i=0;i<n;i++){
 char msg[16];snprintf(msg,sizeof msg,"%d",i);rttExpected=i;echo=false;sent=micros();
 if(mqtt.publish(BASE "/eco",msg)){uint32_t t=millis();while(!echo&&mqtt.connected()&&millis()-t<2000){mqtt.loop();delay(1);}}
 if(echo)Serial.printf("%d,%lu\n",i,(unsigned long)rttUs);else{Serial.printf("%d,\n",i);lost++;}delay(50);
 }rttExpected=-1;Serial.printf("# perdidos: %d\n",lost);
}
void setup(){Serial.begin(115200);setupP2();WiFi.mode(WIFI_STA);WiFi.setAutoReconnect(true);WiFi.setSleep(WIFI_SLEEP);
 uint8_t mac[6];esp_read_mac(mac,ESP_MAC_WIFI_STA);snprintf(clientId,sizeof clientId,"7bm1-%s-%02x%02x%02x",EQUIPO,mac[3],mac[4],mac[5]);
 Serial.printf("CLIENT_ID,%s\n",clientId);wifiStart=millis();WiFi.begin(WIFI_SSID,WIFI_PASS);
 mqtt.setServer(MQTT_HOST,MQTT_PORT);mqtt.setCallback(onMessage);mqtt.setBufferSize(512);mqtt.setKeepAlive(KEEPALIVE_S);red.setConnectionTimeout(1000);mqtt.setSocketTimeout(2);retry=millis()-5000;
}
void loop(){tareasP2();uint32_t now=millis();
 if(WiFi.status()!=WL_CONNECTED){if(wifiReported){wifiReported=false;wifiStart=now;}return;}
 if(!wifiReported){wifiReported=true;Serial.printf("WIFI,%s,%d,%ld,%lu\n",WiFi.localIP().toString().c_str(),WiFi.RSSI(),(long)WiFi.channel(),(unsigned long)(now-wifiStart));}
 if(!mqtt.connected()&&now-retry>=5000){retry=now;connectBroker();}
 if(!mqtt.connected())return;mqtt.loop();now=millis();
 if(now-tele>=1000){tele=now;char json[192];snprintf(json,sizeof json,"{\"seq\":%lu,\"t\":%lu,\"luz_mV\":%lu,\"ema_mV\":%.1f,\"modo\":\"%s\",\"lampara\":%d,\"rssi\":%d,\"heap\":%lu}",(unsigned long)seq++,(unsigned long)now,(unsigned long)luz_mV,ema,modo==AUTO?"AUTO":"MANUAL",lamparaEncendida,WiFi.RSSI(),(unsigned long)ESP.getFreeHeap());mqtt.publish(BASE "/telemetria",json);}
 if(rttN){int n=rttN;rttN=0;medirRTT(n);}
}
