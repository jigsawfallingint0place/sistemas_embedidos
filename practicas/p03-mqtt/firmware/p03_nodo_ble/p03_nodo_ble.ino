#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLE2902.h>
#define UUID_SERVICIO "66d06bce-63f1-54cc-abda-4b29dde6ea66"
#define UUID_DATOS "08fd94b1-a013-5bfc-9a60-df87e3d7a364"
#define UUID_MODO "2db10021-fb07-5621-af0d-aa5cf4858fb0"
BLECharacteristic* ch; volatile bool connected=false; uint32_t seq=0,last=0;
class ServerCB:public BLEServerCallbacks{void onConnect(BLEServer* s) override{connected=true;}void onDisconnect(BLEServer* s) override{connected=false;s->startAdvertising();}};
class ModeCB:public BLECharacteristicCallbacks{void onWrite(BLECharacteristic* c) override{String m=c->getValue();if(m=="AUTO"||m=="MANUAL")Serial.printf("Modo BLE: %s\n",m.c_str());}};
void setup(){Serial.begin(115200);analogReadResolution(12);analogSetPinAttenuation(35,ADC_11db);BLEDevice::init("7BM1-EQ7");auto* s=BLEDevice::createServer();s->setCallbacks(new ServerCB());auto* svc=s->createService(UUID_SERVICIO);ch=svc->createCharacteristic(UUID_DATOS,BLECharacteristic::PROPERTY_READ|BLECharacteristic::PROPERTY_NOTIFY);ch->addDescriptor(new BLE2902());auto* m=svc->createCharacteristic(UUID_MODO,BLECharacteristic::PROPERTY_WRITE);m->setCallbacks(new ModeCB());svc->start();auto* adv=BLEDevice::getAdvertising();adv->addServiceUUID(UUID_SERVICIO);adv->setScanResponse(true);adv->start();}
void loop(){uint32_t now=millis();if(connected&&now-last>=1000){last=now;char b[24];snprintf(b,sizeof b,"%lu,%lu",(unsigned long)seq++,(unsigned long)analogReadMilliVolts(35));ch->setValue(b);ch->notify();}delay(5);}
