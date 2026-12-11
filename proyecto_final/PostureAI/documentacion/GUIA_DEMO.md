# Guion de exposición y demostración (12 minutos)

1. **0:00–1:00** — Problema: observar inclinaciones sostenidas sin enviar datos a la nube. No es un diagnóstico médico.
2. **1:00–2:00** — Objetivos y clases: vertical, frontal/trasera, lateral. Sensor fijo con +Y hacia arriba.
3. **2:00–3:30** — Arquitectura: MPU6050 → I²C → ventana de 25 lecturas → tres características → modelo lineal → LED.
4. **3:30–5:00** — Dataset: 3,000 ventanas sintéticas, división por sesión, recolección real necesaria. No confundir métricas sintéticas con métricas de personas.
5. **5:00–6:30** — Modelo: regresión logística, logits, argmax, cuantización INT8 e INT32. Diferencia entre núcleo Arduino y despliegue LiteRT Micro.
6. **6:30–8:00** — Resultados: 584 de 600 ventanas correctas, matriz de confusión, equivalencia C++/Python. Presentar mediciones físicas únicamente si se realizaron.
7. **8:00–10:00** — Demo: conectar USB, mostrar lectura de +Y, inclinar frontal y lateral, observar LED tras cuatro ventanas, regresar a vertical y comprobar apagado. Desconectar sensor con alimentación apagada y explicar manejo de error sin fingir lectura válida. Si no hay hardware, mostrar el simulador explícitamente como simulación.
8. **10:00–12:00** — Límites, uso de IA, trabajo futuro y preguntas.

## Video de respaldo (60–90 segundos, grabar con el hardware real)

Mostrar montaje y conexiones, placa encendida por USB, monitor serie, vertical, inclinación frontal, LED, lateral y retorno. Mostrar el archivo de firmware o la salida de ESP-IDF que acredita inferencia local y las métricas reales. No presentar una captura del simulador como video de placa física. Guardar enlace o archivo en `documentacion/video_demo.md` después de grabarlo.

## Preguntas de defensa

- ¿Por qué no usar solo un umbral? Un clasificador aprende una frontera multivariable; se debe comparar con umbral en futuras pruebas reales.
- ¿Qué aporta el borde? No se requiere red para clasificación ni alerta.
- ¿Por qué usar abs(x) y abs(z)? Para tratar inclinaciones simétricas sin duplicar clases.
- ¿Por qué agrupar por sesión? Reduce fuga de datos correlacionados entre entrenamiento y prueba.
- ¿Qué significa INT8? Pesos y características cuantizados, acumulación y sesgos INT32; argmax de logits, no probabilidad calibrada.
- ¿Qué diferencia hay entre 21 bytes y memoria de ejecución? Son solo parámetros, no firmware, arena, pila ni buffers.
- ¿Por qué cuatro ventanas? Reduce alertas por cambios breves, a cambio de aproximadamente dos segundos de demora.
- ¿Cuál es el límite? No detecta curvatura espinal, solo orientación local; montaje y movimiento alteran las mediciones.
