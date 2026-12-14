#include <Arduino.h>
// Adaptado de la guia oficial P4, listado 4.
// Práctica 4 · Base de tiempo del muestreo: millis() o temporizador de hardware
#define USAR_TIMER 0                   // 0 = millis(), como en la P2; 1 = temporizador
const uint32_t F_MUESTREO_HZ = 100;    // prueba 100 y 1000 (a 1000 Hz, sin traza)
const uint32_t CARGA_US = 3000;        // bloqueo cada 47 ms en las ventanas "con carga"
const bool TRAZA_CSV = true;           // por muestra: carga_us,periodo_us,retraso_us
const int LDR_PIN = 35;                // pin del ADC1 (ESP32-S3: 2; ESP32-C3: 1)
const uint32_t PERIODO_US = 1000000 / F_MUESTREO_HZ;

// Cola circular ISR → lazo: un solo productor (la ISR) y un solo consumidor (el lazo)
const uint32_t TAM = 64;               // potencia de 2
volatile uint32_t marca[TAM];          // sello de tiempo de cada tic, en µs
volatile uint32_t cabeza = 0;          // índice de escritura: solo lo modifica la ISR
volatile uint32_t cola = 0;            // índice de lectura: solo lo modifica el lazo
volatile uint32_t desbordes = 0;       // tics que no cupieron: el lazo iba muy atrasado
hw_timer_t *temporizador = nullptr;
uint32_t tMuestra = 0;                 // solo para la variante con millis()
uint32_t cargaActual = 0;              // alterna sola: 10 s sin carga, 10 s con carga

void IRAM_ATTR isrTic() {
  uint32_t siguiente = (cabeza + 1) & (TAM - 1);
  if (siguiente == cola) { desbordes = desbordes + 1; return; }
  marca[cabeza] = micros();
  cabeza = siguiente;                  // se publica al final: el lazo no ve datos a medias
}

bool hayTic(uint32_t &t) {             // ¿toca muestrear? Devuelve el instante del tic
#if USAR_TIMER
  if (cola == cabeza) return false;    // cola vacía
  t = marca[cola];
  cola = (cola + 1) & (TAM - 1);
  return true;
#else
  if (millis() - tMuestra < PERIODO_US / 1000) return false;
  tMuestra += PERIODO_US / 1000;
  t = micros();





  return true;
#endif
}

void procesarMuestra(uint32_t t) {
  static uint32_t tAnterior = 0, n = 0, minimo = UINT32_MAX, maximo = 0, retrasoMax = 0;
  static uint32_t desbordesAntes = 0;
  static bool primera = true;
  static double suma = 0, suma2 = 0, sumaLuz = 0;
  uint32_t retraso = USAR_TIMER ? micros() - t : 0;    // espera del tic (con millis: 0)
  uint32_t luz = analogReadMilliVolts(LDR_PIN);     // el trabajo real de cada muestra
  uint32_t periodo = t - tAnterior;
  tAnterior = t;
  if (primera) { primera = false; return; }         // la primera no tiene periodo
  n++;
  sumaLuz += luz;
  suma += periodo;
  suma2 += (double)periodo * periodo;
  minimo = min(minimo, periodo);
  maximo = max(maximo, periodo);
  retrasoMax = max(retrasoMax, retraso);
  if (TRAZA_CSV) Serial.printf("%lu,%lu,%lu\n", (unsigned long)cargaActual,
                                (unsigned long)periodo, (unsigned long)retraso);
  if (n < 10 * F_MUESTREO_HZ) return;               // resumen cada 10 s
  double media = suma / n, sigma = sqrt(max(0.0, suma2 / n - media * media));
  uint32_t d = desbordes, nuevos = d - desbordesAntes;
  desbordesAntes = d;
  Serial.printf("# %s f=%lu Hz carga=%lu us | n=%lu media=%.1f sigma=%.1f min=%lu max=%lu",
                 USAR_TIMER ? "temporizador" : "millis", (unsigned long)F_MUESTREO_HZ,
                 (unsigned long)cargaActual, (unsigned long)n, media, sigma,
                 (unsigned long)minimo, (unsigned long)maximo);
  Serial.printf(" us | retraso max=%lu us | desbordes=%lu | luz media=%.0f mV\n",
                 (unsigned long)retrasoMax, (unsigned long)nuevos, sumaLuz / n);
  n = 0; suma = 0; suma2 = 0; sumaLuz = 0; minimo = UINT32_MAX; maximo = 0; retrasoMax = 0;
  cargaActual = cargaActual ? 0 : CARGA_US;         // la siguiente ventana cambia
  Serial.flush();                                   // imprimir también bloquea: espera a que
  cola = cabeza;                                    // salga el texto, descarta los tics que
  tMuestra = millis();                              // llegaron mientras tanto y empieza de
  primera = true;                                   // nuevo
}

void setup() {
  Serial.begin(115200);
  Serial.println("# carga_us,periodo_us,retraso_us");
  analogReadMilliVolts(LDR_PIN);                   // la primera lectura configura el ADC
#if USAR_TIMER
  temporizador = timerBegin(1000000);              // contador a 1 MHz: una cuenta = 1 µs
  if (temporizador == nullptr) { Serial.println("# sin temporizador libre"); return; }
  timerAttachInterrupt(temporizador, &isrTic);
  timerAlarm(temporizador, PERIODO_US, true, 0);   // alarma periódica: al llegar a
#endif                                             // PERIODO_US, el contador vuelve a 0
  tMuestra = millis();
}

void loop() {
  static uint32_t tCarga = 0;
  uint32_t t;
  while (hayTic(t)) procesarMuestra(t);
  if (cargaActual && millis() - tCarga >= 47) {                             // 47 ms: no es múltiplo del periodo
    tCarga = millis();
    delayMicroseconds(cargaActual);                                         // simula una inferencia o un connect()
  }
}
