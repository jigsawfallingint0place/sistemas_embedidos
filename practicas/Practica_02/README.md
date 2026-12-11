# Práctica 2 — Entradas y salidas (GPIO) mediante sensores y actuadores

**Alumna:** Valeria Patatuchi Vega  
**Grupo:** 7BM1  
**Institución:** ESCOM – IPN

## Objetivo
Diseñar un nodo ESP32 de captura, decisión y acción con antirrebote, ADC, filtrado, PWM, servo y control automático por histéresis.

## Archivos
- [Reporte técnico](Reporte_Practica_02.pdf)
- `firmware/`: cinco sketches independientes (Arduino-ESP32 3.x).
- `scripts/`: captura serie y generación reproducible del modelo.
- `datos/`: resultados de simulación y trazas CSV, no mediciones físicas.
- `figuras/`: gráficas generadas por Python.
- [Simulador HTML](simulacion/simulador_p02.html): descargar y abrir en navegador; no necesita servidor.

## Conexiones
| Elemento | GPIO | Conexión |
|---|---:|---|
| Pulsador | 4 | A GND; INPUT_PULLUP |
| Potenciómetro 10 kΩ | 34 | Cursor; extremos 3.3 V/GND |
| LDR | 35 | LDR a 3.3 V y resistencia 10 kΩ a GND |
| LED lámpara | 23 | Resistencia 220 Ω en serie; cátodo GND |
| LED modo | 19 | Resistencia 220 Ω en serie; cátodo GND |
| Servo SG90 | 18 | Señal; alimentación 5 V externa adecuada y GND común |

Añadir un capacitor de 470 µF en el bus de 5 V del servo, con polaridad correcta. No conectar 5 V al ADC. Verificar límites mecánicos antes de llevar el servo a los extremos.

## Reproducción
1. Instalar Arduino IDE y el paquete ESP32 de Espressif 3.x; seleccionar ESP32 Dev Module.
2. Abrir cada `.ino` en su carpeta, compilar, cargar y abrir monitor serie a 115200 baudios. No cargar los cinco simultáneamente.
3. En el ensayo ADC medir cada tensión con multímetro y registrar los valores de referencia junto con los datos serie.
4. Para capturar CSV del nodo, cerrar monitor serie y ejecutar `python scripts/p02_registro_serie.py PUERTO datos/nodo_real.csv --segundos 60` (sustituir PUERTO).
5. Para reproducir el análisis de software:
   ```sh
   python -m pip install -r scripts/requirements.txt
   python scripts/analisis_modelo.py
   ```
6. Abrir el HTML localmente. Probar modo manual, automático, ruido y cambio de filtro. Exportar CSV si se desea.

## Resultados y alcance
El script genera datos sintéticos de rebote, calibración, filtrado e histéresis con semilla fija 702. Las estimaciones PWM son cálculos ideales. No se han ejecutado los sketches en un ESP32; deben compilarse y validarse en hardware antes de reportar medidas físicas. Se recuperó el alcance temático, no el enunciado oficial completo; las preguntas adicionales del reporte son de repaso.

## Uso de IA
Se utilizó IA generativa como apoyo para crear la documentación, el código y el modelo reproducible. Revisar y comprender cada programa antes de usarlo.
