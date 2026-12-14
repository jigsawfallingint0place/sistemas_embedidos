#include <Arduino.h>
// Adaptado de la guia oficial P4, listado 1.
// Práctica 4 · Contar pulsos por sondeo y por interrupción (puente: PIN_GEN → PIN_INT)
const int PIN_GEN = 25;                // salida: generador de pulsos con LEDC
const int PIN_INT = 26;                // entrada: aquí llega el puente
const uint32_t FRECUENCIAS[] = {100, 1000, 10000, 50000};   // Hz: una ventana con cada una
const uint32_t CARGA_US = 0;           // trabajo simulado por iteración: prueba 0 y 2000
const uint32_t VENTANA_US = 5000000;   // cada ventana dura 5 s

volatile uint32_t pulsosIsr = 0;       // la escribe la ISR y la lee el lazo: volatile
uint32_t tVentana = 0, isrInicio = 0, pulsosSondeo = 0, iteraciones = 0, indice = 0;
bool nivelAnterior = LOW;

void IRAM_ATTR isrPulso() {                               // ISR corta: sin Serial, sin delay, sin float
  pulsosIsr = pulsosIsr + 1;
}

void iniciarVentana() {
  uint32_t f = FRECUENCIAS[indice];
  uint8_t bits = (f > 10000) ? 8 : 10; // a mayor frecuencia, menos resolución disponible
  ledcDetach(PIN_GEN);                  // el generador se configura de nuevo en cada ventana
  if (!ledcAttach(PIN_GEN, f, bits)) Serial.println("# LEDC: f o bits no validos");
  ledcWrite(PIN_GEN, 1 << (bits - 1)); // ciclo de trabajo del 50 %
  delay(20);                            // deja que el generador se estabilice
  nivelAnterior = digitalRead(PIN_INT);
  pulsosSondeo = 0;
  iteraciones = 0;
  isrInicio = pulsosIsr;
  tVentana = micros();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_INT, INPUT_PULLDOWN);    // sin puente, la entrada se queda en 0 (no flota)
  attachInterrupt(digitalPinToInterrupt(PIN_INT), isrPulso, RISING);
  ledcAttach(PIN_GEN, FRECUENCIAS[0], 10);
  Serial.println("# f_Hz,carga_us,esperados,sondeo,interrupcion,iter_por_s");
  iniciarVentana();
}

void loop() {
  bool nivel = digitalRead(PIN_INT);   // sondeo: el pin solo se ve al pasar por aquí
  if (nivel && !nivelAnterior) pulsosSondeo++;
  nivelAnterior = nivel;
  iteraciones++;
  if (CARGA_US) delayMicroseconds(CARGA_US);   // simula un sensor lento o una inferencia

   uint32_t dt = micros() - tVentana;
   if (dt < VENTANA_US) return;
   uint32_t isrAhora = pulsosIsr;                         // una palabra de 32 bits se lee de forma atómica
   uint32_t f = FRECUENCIAS[indice];







    Serial.printf("%lu,%lu,%lu,%lu,%lu,%lu\n", (unsigned long)f, (unsigned long)CARGA_US,
                  (unsigned long)((uint64_t)f * dt / 1000000), (unsigned long)pulsosSondeo,
                  (unsigned long)(isrAhora - isrInicio),
                  (unsigned long)((uint64_t)iteraciones * 1000000 / dt));
    indice = (indice + 1) % (sizeof(FRECUENCIAS) / sizeof(FRECUENCIAS[0]));
    iniciarVentana();
}
