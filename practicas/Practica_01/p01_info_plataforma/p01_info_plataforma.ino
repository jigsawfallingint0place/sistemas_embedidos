#include <Arduino.h>
#include <esp_arduino_version.h>
#include <esp_mac.h>
void setup(){
 Serial.begin(115200); delay(500);
 uint8_t mac[6]; esp_read_mac(mac, ESP_MAC_WIFI_STA);
 Serial.printf("Chip: %s, rev %u\n",ESP.getChipModel(),ESP.getChipRevision());
 Serial.printf("Nucleos: %u; MHz: %u\n",ESP.getChipCores(),ESP.getCpuFreqMHz());
 Serial.printf("Flash: %u B; heap total: %u B; libre: %u B; maximo: %u B\n",ESP.getFlashChipSize(),ESP.getHeapSize(),ESP.getFreeHeap(),ESP.getMaxAllocHeap());
 Serial.printf("PSRAM: %u B; sketch: %u B; espacio sketch: %u B\n",ESP.getPsramSize(),ESP.getSketchSize(),ESP.getFreeSketchSpace());
 Serial.printf("Arduino %s; IDF %s\n",ESP_ARDUINO_VERSION_STR,ESP.getSdkVersion());
 Serial.printf("MAC STA: %02X:%02X:%02X:%02X:%02X:%02X\n",mac[0],mac[1],mac[2],mac[3],mac[4],mac[5]);
}
void loop(){delay(1000);}
