# Práctica 4. Interrupciones y temporizadores

**Instituto Politécnico Nacional · Escuela Superior de Cómputo**  
**Aplicaciones de Inteligencia Artificial en Sistemas Embebidos · 7BM1 · 27/1**  
**Alumna:** Valeria Patatuchi Vega  
**Profesor:** Ing. Rodrigo Ojeda Santillán  
**Sesión 18:** 5 de octubre de 2026 (fecha del enunciado)  
**Estado:** desarrollo digital y simulación; validación física pendiente.

## 1. Integrantes y roles

Valeria Patatuchi Vega: responsable identificada de la carpeta individual. No se han confirmado otros integrantes ni sus contribuciones. Los programas de los listados oficiales se adaptaron al nodo P2 y se generó un modelo numérico reproducible con asistencia de IA. Las pruebas de laboratorio no se han realizado en este entorno.

## 2. Objetivo

Comparar el sondeo con las interrupciones externas, caracterizar la latencia y el costo de CPU, establecer una base de tiempo por hardware, analizar la atomicidad de los datos compartidos e integrar el antirrebote y el muestreo en el nodo de iluminación de la P2. Diagnosticar reinicios y distinguir trampas, interrupciones y reinicios ordenados. En PostureAI, una base temporal estable es fundamental para que las ventanas de datos de la IMU tengan significado consistente.

## 3. Plataforma, conexiones y seguridad

Plataforma objetivo: ESP32-WROOM-32, Arduino-ESP32 3.3.x, monitor serie a 115200 baudios. Se conserva el circuito de P2: botón GPIO4 a tierra con pull-up, potenciómetro GPIO34, LDR GPIO35, lámpara PWM GPIO23, LED de modo GPIO19 y servo GPIO18. El servo se alimenta a 5 V con tierra común; el ADC recibe únicamente niveles de 0 a 3.3 V. Con la placa desconectada, añadir el puente GPIO25 (salida) a GPIO26 (entrada) con resistencia de 330 Ω. No unir dos salidas activas. El puente no es necesario en los experimentos de temporizador y carrera.

![Esquema conceptual del puente, no fotografía del montaje.](figuras/puente.png)

## 4. Desarrollo, decisiones y problemas

### Predicciones previas a la prueba física

- A 1 kHz durante 5 s hay 5 000 pulsos. Con 2 ms de trabajo por vuelta, el lazo realiza como máximo unas 500 lecturas/s y pierde la mayoría; la cuenta exacta depende de fase y carga.
- Una sección crítica de 100 µs que empieza antes del flanco añade aproximadamente 100 µs a la latencia normal.
- Con 100 Hz y bloqueo de hasta 3 ms, los periodos del sondeo pueden oscilar alrededor de 7–13 ms. Un temporizador mantiene los tics cercanos a 10 ms, pero no garantiza que el ADC lea en ese instante.

### Parte A. Sondeo e interrupción

El programa `firmware/p04_pulsos/p04_pulsos.ino` adapta el Listado 1 de la guía: PWM LEDC al 50 %, ventanas de 5 s, cuatro frecuencias y dos valores de CARGA_US (0 y 2000). La ISR incrementa un contador de 32 bits; el lazo cuenta transiciones de nivel. Ejecutar ambas configuraciones y guardar las ocho filas del monitor serie. Para la comparación modelada, el costo de una vuelta sin carga es 4 µs y el de una ISR 2 µs, ambos supuestos, no mediciones.

### Parte B. Latencia y costo

`p04_latencia` emite 500 flancos por grupo y mide desde el sello anterior al flanco hasta la entrada a la ISR. La medida real incluye las llamadas de GPIO y reloj, por lo cual es una cota superior. En el modelo la latencia es 2 µs más una variable exponencial de media 0.8 µs; la sección crítica agrega 100 µs. El registrador Python conserva los datos reales y los resúmenes en archivos separados. Calcular la fracción de CPU como 1 − it(f)/it(100 Hz), y dividirla por f para obtener segundos por interrupción.

### Parte C. Temporizador y jitter

`p04_temporizador` permite comparar USAR_TIMER=0 y 1 a 100 Hz y luego usar 1 kHz (TRAZA_CSV=false). Un contador de 1 MHz requiere 10 000 cuentas para 100 Hz y 1 000 para 1 kHz. La cola circular de 64 entradas admite 63 tics pendientes. El productor publica el sello y después su índice; el consumidor solo modifica su propio índice. La ISR no lee el ADC: la lectura se difiere al lazo. El modelo usa tics nominales con perturbación uniforme de 0–3 µs; cada 47 ms se introduce una pausa de 3 ms. Se supone que el servicio de ADC ocupa 20 µs y que el lazo vacía la cola antes de la siguiente pausa. No es una emulación de ciclos del ESP32.

### Parte D. Carrera y sección crítica

`p04_carrera` actualiza el par (eventos, suma) a 10 kHz y verifica suma = 3 × eventos. Probar PROTEGER=0 y 1 durante tres ventanas de 5 s. La protección usa el mismo spinlock en la ISR y el lazo. El modelo usa 800 000 lecturas/s sin protección y 600 000 con protección, y una probabilidad hipotética de 0.2 por interrupción de coincidir con la lectura vulnerable. Los datos no prueban rendimiento de silicio.

### Parte E. Nodo integrado y diagnóstico

`p04_nodo_base` reproduce la P2 con un bloqueo de 500 ms por segundo. `p04_nodo` conserva la lógica manual y automática y añade un temporizador de 1 ms que confirma el botón tras 30 lecturas estables y genera un tic de muestreo cada 10 ms. El lazo consume pulsaciones y tics mediante contadores de un solo escritor; si tiene más de cinco tics pendientes, descarta el atraso y cuenta las pérdidas. No intenta reconstruir lecturas que nunca tomó. El modelo supone diez pulsaciones de 100 ms alternadas dentro y fuera de la pausa, seis flancos por pulsación, y 60 bloqueos completos de 500 ms en una ventana idealizada de 60 s. Los resultados ilustran esa secuencia, no un ensayo real.

`p04_trampas` adapta el Listado 7 oficial. Ejecutar únicamente en la placa de prueba, sin actuadores conectados, enviando un comando a la vez: n, d, i, r. Guardar el texto de pánico completo y la causa del siguiente arranque. Para el comando n, usar `xtensa-esp32-elf-addr2line -pfiaC -e programa.elf DIRECCIONES` con el ELF de la misma compilación. No se inventan direcciones ni líneas de pánico. Si hay un ciclo de reinicios, recargar el firmware normal con BOOT. No desplegar este sketch en PostureAI.

## 5. Resultados y análisis

**Todas las cifras siguientes son de un modelo sintético reproducible**, salvo las fórmulas y parámetros nominales. Las mediciones de ESP32 no se pudieron realizar porque no se dispone de la placa ni del montaje en este entorno. El Wi-Fi opcional no se modeló. Los CSV incluyen la marca `_modelo` y se generan con semilla 704. Sustituir las cifras por mediciones físicas al completar el laboratorio.

### Tabla 5. Pulsos en ventanas de 5 s (modelo)

| Hz | Carga (µs) | Esperados | Sondeo | ISR ideal | Iter/s |
| --- | --- | --- | --- | --- | --- |
| 100 | 0 | 500 | 499 | 500 | 249950 |
| 1000 | 0 | 5000 | 4999 | 5000 | 249500 |
| 10000 | 0 | 50000 | 49999 | 50000 | 245000 |
| 50000 | 0 | 250000 | 249999 | 250000 | 225000 |
| 100 | 2000 | 500 | 499 | 500 | 499 |
| 1000 | 2000 | 5000 | 19 | 5000 | 498 |
| 10000 | 2000 | 50000 | 1097 | 50000 | 489 |
| 50000 | 2000 | 250000 | 748 | 250000 | 449 |

El sondeo deja de ser fiable a 1 kHz con carga de 2 ms; a 10 y 50 kHz las cuentas dependen del aliasing. La ISR ideal registra todos los pulsos por hipótesis, no por verificación física. La primera transición puede quedar fuera de la ventana.

### Tabla 6. Latencia (µs, modelo)

| Condición | Mín | Media | P99 | Máx |
| --- | --- | --- | --- | --- |
| Sin sección | 2.00 | 2.75 | 5.90 | 7.70 |
| Sección 100 µs | 102.00 | 102.78 | 106.10 | 107.60 |
| Wi-Fi opcional | Sin prueba | Sin prueba | Sin prueba | Sin prueba |

![Histograma de latencia sintética, 500 muestras por grupo.](figuras/latencia.png)

### Tabla 7. Costo de CPU (modelo)

| Hz | Iter/s | CPU (%) | Costo (µs/ISR) |
| --- | --- | --- | --- |
| 100 | 249950 | No aplica | No aplica |
| 10000 | 245000 | 1.98 | 1.98 |
| 50000 | 225000 | 9.98 | 2.00 |

La referencia de 100 Hz ya consume algo de CPU; por ello el costo estimado no coincide exactamente con el supuesto de 2 µs. El cálculo a 500 kHz es una extrapolación, no una garantía de funcionamiento.

### Tabla 8. Periodos y retrasos (µs, modelo)

| Método/Hz | Carga µs | Media | σ | Mín | Máx | Retr. máx | Desb. |
| --- | --- | --- | --- | --- | --- | --- | --- |
| millis/100 | 0 | 10000.00 | 1.52 | 9997.00 | 10003.00 | No aplica | No aplica |
| millis/100 | 3000 | 10000.00 | 766.82 | 6998.00 | 13002.00 | No aplica | No aplica |
| timer/100 | 0 | 10000.00 | 1.59 | 9997.00 | 10003.00 | 20.00 | 0 |
| timer/100 | 3000 | 10000.00 | 1.53 | 9997.00 | 10003.00 | 3020.00 | 0 |
| timer/1000 | 0 | 1000.00 | 1.58 | 997.00 | 1003.00 | 20.00 | 0 |
| timer/1000 | 3000 | 1000.00 | 1.58 | 997.00 | 1003.00 | 3020.00 | 0 |

![Histogramas de periodo a 100 Hz, modelo.](figuras/periodos.png)

El temporizador separa el instante de la petición del instante de la lectura. El modelo conserva el periodo nominal, pero admite retrasos de hasta unos 3 ms. A 1 kHz se acumulan hasta cuatro peticiones durante una pausa, muy por debajo de las 63 posiciones disponibles.

### Tabla 9. Copias compartidas (modelo, promedio de tres ventanas)

| Caso | Eventos/s | Lecturas/s | Inconsist./5 s | Costo ns |
| --- | --- | --- | --- | --- |
| Sin protección | 10000 | 800000 | 10035.33 | No aplica |
| Con sección crítica | 10000 | 600000 | 0 | 416.67 |

### Tabla 10. Nodo bloqueado (modelo)

| Caso | Cambios/10 | Aceptadas | Flancos | Tics perdidos/60 s |
| --- | --- | --- | --- | --- |
| P2 + 500 ms | 5 | No aplica | No aplica | No aplica |
| P4 sin bloqueo | 10 | 10 | 60 | 0 |
| P4 + 500 ms | 10 | 10 | 60 | 2940 |

Con 50 peticiones por pausa y consumo de la última, el modelo descarta 49 por bloqueo. La detección de botones se conserva; la lectura ADC no.

### Tabla 11. Trampas y reinicios (predicciones, no registros de pánico)

| Comando | Pánico esperado | Causa esperada | Función/línea real | Reinicios reales |
| --- | --- | --- | --- | --- |
| n | StoreProhibited | ESP_RST_PANIC | Pendiente | Pendiente |
| d | IntegerDivideByZero (Xtensa) | ESP_RST_PANIC | No aplica | Pendiente |
| i | Interrupt wdt timeout | ESP_RST_INT_WDT o PANIC, según configuración | No aplica | Pendiente |
| r | Sin pánico | ESP_RST_SW | No aplica | Pendiente |

Los códigos numéricos y el contador real se leen de `esp_reset_reason()` al ejecutar. El diagnóstico exacto depende de la compilación y la configuración del watchdog. En RISC-V el caso de división por cero no necesariamente produce excepción.

## 6. Cuestionario oficial — análisis con el modelo

### 1. Sondeo y Nyquist

Con 2 ms, a 1 kHz el modelo tiene 498 iteraciones/s, insuficientes para una señal cuadrada de 1 kHz. El límite de Nyquist para la fundamental es aproximadamente 249 Hz y los flancos pueden requerir aún más resolución. La señal de dato listo de la IMU de PostureAI y pulsos breves del botón pueden perderse durante una operación bloqueante.

### 2. Conteo y costo a 500 kHz

La ISR ideal coincide con 500, 5 000, 50 000 y 250 000 pulsos por hipótesis; una placa puede perder eventos por latencia, enmascaramiento o saturación. El costo calculado a 50 kHz es 1.996 µs. Extrapolar a 500 kHz da aproximadamente 99.8 % de CPU, dejando poco margen; si se alcanza o supera 100 %, la hipótesis lineal deja de valer.

### 3. Latencia

La media modelada sin protección es 2.75 µs y el máximo 7.7 µs; con sección crítica, 102.78 y 107.6 µs. El incremento medio es aproximadamente 100 µs porque la petición espera a que se habiliten las interrupciones. El CPU termina la instrucción, guarda contexto y selecciona el manejador.

### 4. Atomicidad

Un contador alineado de 32 bits tiene lectura atómica en este ESP32 y un único escritor (la ISR). El lazo toma una instantánea; volatile evita que el compilador la reutilice. Un entero de 64 bits puede leerse en dos accesos y quedar partido; requeriría protección o un mecanismo de instantánea coherente.

### 5. Periodo, retraso y PostureAI

Con carga, el modelo del sondeo tiene σ=766.82 µs frente a 1.53 µs del timer a 100 Hz; el retraso de atención alcanza 3020 µs. El jitter altera el eje temporal de la ventana, el retraso desplaza la lectura y las pérdidas crean huecos que sesgan medias, energías y espectros. Una tarea prioritaria o captura por DMA/FIFO puede mejorar la adquisición.

### 6. Cola circular

La ISR escribe cabeza y el lazo cola, en una arquitectura con productor y consumidor únicos y publicación ordenada. Si la cola se llena se incrementa desbordes y se descarta el tic nuevo. A 1 kHz durante 200 ms llegan 200 tics; una cola que reserva una posición necesita al menos 201 entradas, o 256 si se mantiene potencia de dos. Añadir margen por ocupación previa y tiempo de servicio.

### 7. Carrera

El modelo da 10035.3 copias inconsistentes por ventana, una fracción de 0.251 %. Si el lazo lee eventos=e, la ISR actualiza eventos=e+1 y suma=3e+3, y después el lazo lee suma, se rompe la relación. Solo falla si la ISR interrumpe la copia. El costo supuesto de protección es 416.7 ns por lectura.

### 8. Un solo escritor

La ISR incrementa tics y pulsaciones; el lazo solo modifica contadores vistos. Si ambos modificaran tics, un decremento del lazo podría sobrescribir el incremento ocurrido entre su lectura y escritura, perdiendo un evento. La resta de contadores sin signo permite manejar el desbordamiento.

### 9. Rebote

La secuencia sintética usa 60 flancos para 10 pulsaciones, es decir, seis por pulsación. Un botón rebota al abrir y cerrar; el antirrebote acepta cambios estables. Un encoder óptico o señal digital de dato listo suele generar transiciones limpias, aunque también requiere validar niveles y ancho de pulso.

### 10. Trampas y watchdog

n y d son excepciones síncronas del CPU (d en Xtensa); i es un bloqueo de ISR detectado por un temporizador watchdog, y r un reinicio solicitado por software. El watchdog espera su intervalo configurado, aproximadamente 300 ms según el enunciado, para distinguir un bloqueo de una operación breve. PostureAI debe registrar el motivo, poner salidas en estado seguro y reinicializar sensor y modelo; si se repite, entrar en modo de diagnóstico.

## 7. Conclusión individual (borrador para revisión de la alumna)

El análisis permite distinguir la precisión del reloj de la oportunidad real de la lectura. El sondeo es suficiente para señales lentas, pero con carga pierde eventos; las interrupciones separan su detección del procesamiento. Una ISR breve y un diseño de un solo escritor simplifican la sincronización. Para PostureAI, los tics regulares no sustituyen la validación del instante de adquisición del MPU6050: deben medirse jitter, pérdidas y latencia antes de confiar en las ventanas de inferencia. Los resultados de esta práctica son ilustrativos hasta ejecutar el montaje.

## 8. Uso de IA y reproducción

ChatGPT se utilizó para adaptar los listados de la guía oficial, preparar un modelo matemático, generar gráficas y redactar el reporte. Se ejecutó el script de simulación en Python. No se compiló el firmware ESP32 ni se realizó la prueba física; la alumna debe verificarlo, modificarlo y explicar sus decisiones. No se simularon fotos, videos ni registros de pánico reales.

Desde la carpeta de la práctica: `python -m pip install -r scripts/requirements.txt` y `python scripts/modelo.py`. Abrir cada sketch por separado con Arduino IDE y el núcleo 3.3.x. Para latencia: `python scripts/p04_histograma.py PUERTO 30 latencia`; para periodos: `python scripts/p04_histograma.py PUERTO 45 periodo_millis` o `periodo_timer`; repetir con columna 2 para retraso. Cerrar el monitor serie antes de abrir el registrador. En la prueba de 1 kHz guardar los resúmenes sin traza CSV. Ver [evidencias](evidencias/README.md) para el video y fotos pendientes. El simulador HTML es una demostración conceptual de la diferencia entre tic y atención.

## 9. Referencias

- Guía oficial del curso AISE 7BM1, Práctica 4: Interrupciones y temporizadores dentro de un microcontrolador, secciones 3, 6–10 (2026).
- Lee, E. A. y Seshia, S. A. (2017). Introduction to Embedded Systems, 2.ª ed., sección 10.2. https://leeseshia.org/
- White, E. (2024). Making Embedded Systems, 2.ª ed., capítulos 4 y 5.
- Espressif. Documentación Arduino-ESP32, GPIO y Timer API. https://docs.espressif.com/projects/arduino-esp32/
- Espressif. ESP-IDF Programming Guide, Fatal Errors y Watchdogs. https://docs.espressif.com/
