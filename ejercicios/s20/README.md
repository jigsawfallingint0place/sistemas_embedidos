# Sesión 20 — Sistemas operativos y tiempo real (RTOS)

**Valeria Patatuchi Vega · 7BM1 · ESCOM-IPN**

Tema 2.2.5: FreeRTOS y Zephyr. Resolución individual de los ejercicios 1–5 y preparación del reto opcional 6 del documento de la sesión 20. Fecha indicada en WhatsApp: 11 de noviembre de 2026; el PDF original indica 12 de octubre de 2026.

## Contenido

- [Reporte de ejercicios](Reporte_Sesion_20.pdf)
- [Firmware de dos tareas y cola](firmware/demo_rtos/demo_rtos.ino)
- [Firmware para medir jitter](firmware/jitter_rtos/jitter_rtos.ino)
- [Simulador interactivo](simulacion/simulador_s20.html) (descargar y abrir en navegador)
- [Modelo y análisis de datos](scripts/analisis.py)
- [Datos del modelo de cola](datos/cola_modelo.csv)

## Reproducción

ESP32 clásico DevKit, Arduino-ESP32 3.x. Potenciómetro de 10 kΩ entre 3.3 V y GND, cursor a GPIO34. LED desde GPIO19 a resistencia de 220 Ω y GND (ánodo hacia GPIO19). Monitor serie a 115200 baud. No aplicar 5 V al ADC.

1. Cargar `demo_rtos.ino`. Observar el LED y el registro CSV.
2. Cambiar `CAPACIDAD` a 1 y `RETARDO_FILTRO_MS` a 25 para el ejercicio 3. Cambiar prioridades por separado para observar el efecto.
3. Ejecutar `jitter_rtos.ino` con `CON_CARGA=false` y después con `true`. Copiar el encabezado y 100 filas de cada ejecución a dos CSV.
4. Ejecutar `python scripts/analisis.py reposo.csv carga.csv` desde esta carpeta.

El modelo Python y el simulador HTML son didácticos; no representan mediciones de hardware. El firmware no se ha compilado ni probado físicamente en esta reconstrucción. El ejercicio 5 es un ejemplo de nodo de iluminación inteligente, pendiente de adaptar al proyecto integrador real. El ejercicio 6 queda pendiente de captura experimental.

## Uso de IA

Se utilizó IA generativa para preparar explicaciones, código, diagramas y un modelo reproducible. Revisar y comprender los archivos antes de defenderlos.
