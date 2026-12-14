# Práctica 03 — Transferencia de datos por Wi-Fi/BLE con mensajería MQTT

**Instituto Politécnico Nacional · Escuela Superior de Cómputo**  
**Aplicaciones de Inteligencia Artificial en Sistemas Embebidos · 7BM1 · 27/1**  
**Valeria Patatuchi Vega** · Profesor: Ing. Rodrigo Ojeda Santillán

> **Estado del trabajo:** reconstrucción técnica a partir del enunciado oficial, con código y análisis preparados. Las cifras de modelos son sintéticas o calculadas; no constituyen mediciones de un ESP32, Raspberry Pi, broker ni sensor físico. Las pruebas pendientes se indican expresamente. Fecha de actualización documental: 12 de diciembre de 2026.

## 1. Integrantes y rol

Valeria Patatuchi Vega: responsable del repositorio personal y de revisar, ejecutar y validar los programas. No se atribuyen contribuciones ni pruebas a otros integrantes. La modalidad oficial es de 3–4 integrantes; confirmar autorización y registrar las contribuciones reales.

## 2. Objetivo
Conectar el nodo GPIO de P2 a un broker Mosquitto autenticado en Raspberry Pi, publicar telemetría y recibir comandos, evaluar LWT, QoS, sesiones persistentes, RTT y BLE mediante gateway.

## 3. Plataforma y arquitectura
ESP32 clásico con ADC1, botón, pot, LDR, dos LED y servo de P2. Raspberry Pi 4/5 con Mosquitto, cliente Python Paho 2.x, BLE con Bleak. Segunda placa ESP32 opcional: si no hay, recargar el firmware BLE tras finalizar Wi-Fi. Wi-Fi de 2.4 GHz. Se usa eq7 como supuesto por las exposiciones del Equipo 7; confirmar número real antes de ejecutar. No se publican contraseñas.

![Arquitectura de red](figuras/arquitectura.png)


| Tópico (prefijo 7bm1/eq7/) | QoS | Retenido | Contenido |
| --- | --- | --- | --- |
| nodo1/estado | 0; LWT 1 | Sí | online/offline |
| nodo1/telemetria | 0 | No | seq,t,luz_mV,ema_mV,modo,lampara,rssi,heap |
| nodo1/cmd/modo | 1 | No | AUTO/MANUAL |
| nodo1/cmd/umbral | 1 | No | 900,1200 |
| nodo1/cmd/prueba | 0 o 1 | No | Texto |
| nodo1/cmd/rtt | 1 | No | 100 |
| nodo1/eco | 0 | No | Secuencia RTT |
| nodo1-ble/telemetria | 0 | No | seq,luz_mV,t_gw |

## 4. Desarrollo, decisiones y problemas
**Preparación.** En Raspberry Pi, ejecutar `bash config/instalar_broker.sh` (solicita contraseña, no crea credenciales en Git). Instalar Python en venv y `pip install -r scripts/requirements.txt`. Arduino IDE con ESP32 3.3.x y PubSubClient 2.8. Copiar `secretos.example.h` a `secretos.h` local, completar SSID/clave/IP y verificar exclusión por `.gitignore`. No exponer puerto 1883 en internet. En equipo local usar mismo segmento de red.

**Parte A.** Abrir `firmware/p03_nodo_mqtt/p03_nodo_mqtt.ino`; incluye el mismo `nodo_p2.h` de P2. Monitor 115200, registrar IP/RSSI/canal y tiempos. Usar cliente Mosquitto con autenticación; no guardar clave en historial. En terminal, definir IP del broker, leer la contraseña sin eco:

```bash
read -r -p 'IP broker: ' IP
read -r -s -p 'Contraseña: ' P; echo
mosquitto_sub -h "$IP" -u eq7 -P "$P" -t '7bm1/eq7/#' -v
```

En otra terminal con variables equivalentes enviar `mosquitto_pub -h "$IP" -u eq7 -P "$P" -q 1 -t '7bm1/eq7/nodo1/cmd/modo' -m AUTO` y `cmd/umbral` con `900,1200`. El registrador `python scripts/p03_registro.py IP --segundos 300` pide clave interactivamente. Comparar secuencias por nodo; reinicios pueden reiniciar seq; los huecos de extremos no se detectan solo con diferencias.

**Parte B.** Apagar alimentación sin cierre MQTT. Medir desde corte hasta offline (tres veces keepalive 15 s y 5 s). Reconectar y comprobar online retenido con suscriptor nuevo. El límite teórico es 1.5K desde último paquete, no necesariamente desde corte. TCP puede detectar antes.

**Parte C.** Con ID fijo y CLEAN_SESSION=false, conectar/suscribir, apagar nodo y publicar cinco mensajes QoS 0 y cinco QoS 1 en cmd/prueba. Reconectar, contar mensajes. Repetir CLEAN_SESSION=true (limpia sesión antigua); broker por defecto no encola QoS 0. Ejemplo de bucle:

```bash
T=7bm1/eq7/nodo1/cmd/prueba
for i in 1 2 3 4 5; do
  mosquitto_pub -h "$IP" -u eq7 -P "$P" -q 0 -t "$T" -m "q0-$i"
  mosquitto_pub -h "$IP" -u eq7 -P "$P" -q 1 -t "$T" -m "q1-$i"
done
```

**Parte D.** Si Raspberry Pi usa Wi-Fi, `sudo iw dev wlan0 set power_save off`. Abrir `python scripts/capturar_rtt.py PUERTO datos/rtt_local_sleep_real.csv`, enviar 100 a cmd/rtt; esperar CSV. Repetir WIFI_SLEEP=false y broker público sin credenciales, con prefijo único y datos de prueba; opcional público con ahorro. Analizar `python scripts/analizar_rtt.py datos/rtt_*_real.csv`. El ensayo RTT bloquea deliberadamente la adquisición, por lo que debe ejecutarse aparte. Reintentos cada ≥5 s; connect puede bloquear aproximadamente hasta 3 s más DNS/overhead, no garantiza 100 Hz durante fallas. No utilizar broker público con datos personales.

**Parte E.** Cargar `p03_nodo_ble` (mismo LDR GPIO35). En nRF Connect buscar 7BM1-EQ7, suscribir datos, escribir AUTO en característica de modo; desconectar app. Ejecutar `python scripts/p03_gateway_ble.py` en Pi y registrador en laptop. Medir 120 s y RSSI a 1/5 m. El gateway informa mensajes aceptados por Paho, no garantiza recepción QoS 0; verificar registro. Para BLE únicamente se registra comando de modo, como en el Listado 6.

Problemas: no se dispone de ESP32, Raspberry Pi, interfaz BLE ni broker físico en este entorno; no se ha verificado compilación del firmware ni comunicación de red. Se ejecutó un modelo independiente para validar cálculos y generar datos de prueba, con supuestos explícitos.

## 5. Resultados
### Tabla 3. Conectividad

| Dato | Valor |
| --- | --- |
| SSID, banda y canal | Pendiente (sin hardware/red) |
| IP nodo y Pi | Pendiente (sin hardware/red) |
| RSSI dBm | Pendiente (sin hardware/red) |
| Conexión Wi-Fi ms | Pendiente (sin hardware/red) |
| Conexión MQTT ms | Pendiente (sin hardware/red) |
| ID cliente real | Pendiente (sin hardware/red) |
| Carga de telemetría | 96 B ejemplo; media 101.48 B/s a 1 Hz (modelo) |

### Tabla 4. Detección LWT — modelo de fase, no cronómetro real

| Keepalive (s) | Intento 1 | Intento 2 | Intento 3 | Promedio (s) | 1.5K (s) |
| --- | --- | --- | --- | --- | --- |
| 15 | 9.57 | 16.73 | 12.74 | 13.01 | 22.5 |
| 5 | 4.46 | 6.7 | 4.14 | 5.1 | 7.5 |

Simula edad del último paquete uniforme entre 0 y K, y detección exactamente a 1.5K desde dicho paquete. Las seis mediciones reales están pendientes.

### Tabla 5. QoS y sesión persistente — comportamiento esperado

| Configuración | QoS 0 pub/rec | QoS 1 pub/rec | Observaciones |
| --- | --- | --- | --- |
| false | 5/0 | 5/5 | Sesión existente; broker guarda QoS 1 |
| true | 5/0 | 5/0 | Sin sesión previa retenida |

No se verificó con broker real; QoS 1 puede duplicar mensajes.

### Tabla 6. RTT (100 muestras sintéticas por configuración)

| Configuración | Media ms | p50 ms | p95 ms | Máx ms | Perdidos |
| --- | --- | --- | --- | --- | --- |
| local_sleep | 56.658 | 56.222 | 95.749 | 106.28 | 0 |
| local_sin_sleep | 6.223 | 5.969 | 8.948 | 11.259 | 0 |
| publico_sin_sleep | 64.035 | 61.792 | 83.758 | 95.992 | 2 |
| publico_sleep | 115.766 | 114.789 | 161.901 | 173.456 | 3 |

El modelo fija base 4 ms local y 48 ms internet, agrega jitter gamma y espera uniforme 0–100 ms con ahorro. Pérdidas sintéticas 0,0,2,3. Las cifras no representan un broker real. Estadísticas excluyen pérdidas.

![Distribución RTT sintética](figuras/rtt_modelo.png)

### Tabla 7. Nodo BLE y gateway

| Dato | Valor |
| --- | --- |
| Nombre y UUID servicio | 7BM1-EQ7 / 66d06bce-63f1-54cc-abda-4b29dde6ea66 |
| Notificaciones esperadas/reenviadas en 120 s | 120/120 modelo ideal; medición pendiente |
| Pérdidas registrador | 0 modelo ideal; medición pendiente |
| RSSI BLE 1m/5m | Pendiente |
| RSSI Wi-Fi 1m/5m | Pendiente |

### Trazas y reproducibilidad
`python scripts/modelo_red.py` genera CSV de 300 mensajes, 120 notificaciones, LWT, QoS y cuatro RTT. Los nombres contienen `_modelo`. El HTML [simulador](simulacion/simulador_p03.html) permite desconectar, variar keepalive, probar sesión y producir RTT ilustrativos. No ejecuta MQTT real.

## 6. Análisis y cuestionario oficial
1. **Secuencia MQTT.** Cliente → CONNECT con LWT; broker → CONNACK; cliente → SUBSCRIBE; broker → SUBACK; PUBLISH QoS 0 sin confirmación MQTT; PUBLISH QoS 1 con packet identifier y PUBACK. Garantía al menos una vez (puede duplicar). PubSubClient publica QoS 0; para QoS 1 se usa cliente externo, incluida prueba de comandos.

![Secuencia MQTT](figuras/secuencia.png)

2. **Keepalive:** en el modelo, 15 s da promedio 13.01 s desde corte frente a límite 22.5 s desde último paquete, 5 s da 5.10 s frente a 7.5 s. Un intervalo pequeño aumenta intercambios PINGREQ/PINGRESP y consumo de radio cuando no hay otros paquetes. Confirmar cronómetro físico.
3. **QoS:** sesión persistente conserva suscripciones y mensajes QoS1 pendientes; QoS efectivo es el menor entre publicación/suscripción. ID fijo identifica sesión. Para PostureAI, alerta QoS1 con cliente compatible y deduplicación; telemetría periódica QoS0 tolera pérdidas. No depender de red para LED local.
4. **Ahorro:** en el modelo aumenta media local 50.435 ms (56.658−6.223) por espera de radio; dejarlo activo para telemetría no urgente si batería manda, desactivarlo si latencia interactiva importa. Pendiente medir.
5. **Borde/nube:** sin ahorro p50 local 5.969 y público 61.792 ms (diferencia 55.823); p95 8.948 y 83.758 (74.810 ms de diferencia entre percentiles, no percentil de diferencias). Es RTT sintético, no latencia de inferencia. En nube se agrega red, servidor y posibles fallas; borde conserva privacidad y reacción local aun sin enlace.
6. **Ancho de banda:** ejemplo JSON de 96 B a 1 Hz =96 B/s (768 bit/s) sin encabezados; promedio modelado 101.48 B/s. Solo una lectura uint16 requiere 2 B/s (97.92 % menos frente a 96), pero no equivale al JSON completo: pierde secuencia, modo, tiempo, RSSI y heap. Una trama binaria equivalente necesita esquema, campos y endianidad.
7. **Callback:** copiar y levantar banderas evita reentrancia y bloqueos. connect puede detener el lazo 3 s, omitiendo unas 300 muestras de 10 ms; no se pueden recuperar retrospectivamente. Separar tareas FreeRTOS, muestreo de mayor prioridad y red con cola de tamaño acotado; medir jitter.
8. **BLE vs Wi-Fi:** BLE generalmente consume menos en notificaciones pequeñas y requiere gateway para MQTT; Wi-Fi conecta directamente a IP. RSSI físico pendiente y no es distancia exacta. PostureAI puede funcionar totalmente local, BLE para configuración/telemetría de corto alcance y Wi-Fi opcional para dashboard.
9. **Seguridad:** 1883 sin TLS expone datos/credenciales; usar TLS 8883 con CA validada para despliegue. No subir secretos.h, rotar credenciales si se exponen. Broker público no admite datos personales; BLE sin autenticación permite escrituras no autorizadas, usar emparejamiento/autorización cuando corresponda.

Reto TLS opcional no implementado; se documenta como extensión, no evidencia realizada.

## 7. Conclusión individual

La arquitectura conserva la decisión local y añade comunicación desacoplada. El modelo ilustra cómo persistencia, ahorro energético y distancia del broker modifican comportamiento; falta verificar con broker, ESP32 y BLE físicos.

## 8. Uso de IA

ChatGPT apoyó la elaboración del código, la organización del reporte, los cálculos y el análisis de modelos sintéticos. Se revisaron los requisitos del enunciado oficial y se ejecutaron los scripts de simulación donde se indica. La autora debe verificar la compilación, interpretar sus resultados, realizar las mediciones pendientes y poder modificar los programas. No se atribuyen pruebas físicas que no se realizaron.

## 9. Referencias

- Guía oficial de la asignatura, Práctica 3, semestre 27/1, ESCOM-IPN (documento proporcionado por el docente).
- Lee y Seshia, *Introduction to Embedded Systems: A Cyber-Physical Systems Approach*, 2.ª ed., 2017. https://leeseshia.org/
- Espressif Systems, documentación de Arduino-ESP32: https://docs.espressif.com/projects/arduino-esp32/
- OASIS MQTT 3.1.1: https://docs.oasis-open.org/mqtt/mqtt/v3.1.1/os/mqtt-v3.1.1-os.html
- Mosquitto: https://mosquitto.org/documentation/
- PubSubClient: https://pubsubclient.knolleary.net/
- Paho MQTT: https://eclipse.dev/paho/files/paho.mqtt.python/html/
- Bleak: https://bleak.readthedocs.io/
