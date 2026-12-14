#include <Arduino.h>
// Adaptado de la guia oficial P4, listado 2.
// Práctica 4 · Latencia de una interrupción externa (puente: PIN_GEN → PIN_INT)
const int PIN_GEN = 25, PIN_INT = 26;
const uint32_t SECCIONES_US[] = {0, 100};   // duración de la sección crítica (0 = sin ella)
const int N = 500;                          // disparos por serie

portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
volatile uint32_t tIsr = 0;
volatile bool atendida = false;

void IRAM_ATTR isrFlanco() {
  tIsr = micros();                                        // lo primero: el sello de tiempo
  atendida = true;
}

void medirSerie(uint32_t seccionUs) {
  uint32_t minimo = UINT32_MAX, maximo = 0, validas = 0, fallidas = 0;
  uint64_t suma = 0;
  for (int i = 0; i < N && fallidas < 5; i++) {
    atendida = false;
    if (seccionUs) portENTER_CRITICAL(&mux);     // interrupciones deshabilitadas
    uint32_t tDisparo = micros();
    digitalWrite(PIN_GEN, HIGH);                 // el flanco pide la interrupción
    if (seccionUs) {
      delayMicroseconds(seccionUs);              // la petición espera aquí...
      portEXIT_CRITICAL(&mux);                   // ...y se atiende al salir
    }
    uint32_t t0 = millis();
    while (!atendida && millis() - t0 < 100) {} // espera a la ISR, 100 ms como máximo
    digitalWrite(PIN_GEN, LOW);
    if (!atendida) { fallidas++; continue; }
    uint32_t latencia = tIsr - tDisparo;         // incluye digitalWrite() y micros()
    Serial.printf("%lu,%lu\n", (unsigned long)seccionUs, (unsigned long)latencia);
    suma += latencia;
    minimo = min(minimo, latencia);
    maximo = max(maximo, latencia);
    validas++;
    delay(2);                                    // separa los disparos...
    delayMicroseconds(random(1000));             // ...con fase al azar frente al tic (1 ms)
  }





    if (validas == 0) {
      Serial.println("# sin interrupciones: revisa el puente PIN_GEN -> PIN_INT");
      return;
    }
    Serial.printf("# seccion=%lu us | n=%lu min=%lu media=%.1f max=%lu us\n",
                  (unsigned long)seccionUs, (unsigned long)validas, (unsigned long)minimo,
                  (double)suma / validas, (unsigned long)maximo);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_GEN, OUTPUT);
  digitalWrite(PIN_GEN, LOW);
  pinMode(PIN_INT, INPUT_PULLDOWN);
  attachInterrupt(digitalPinToInterrupt(PIN_INT), isrFlanco, RISING);
  Serial.println("# seccion_us,latencia_us");
}

void loop() {
  for (uint32_t s : SECCIONES_US) medirSerie(s);
  delay(3000);
}
