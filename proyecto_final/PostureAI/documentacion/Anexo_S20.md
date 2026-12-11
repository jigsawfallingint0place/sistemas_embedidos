# Anexo: ejercicio 5 de la sesión 20 · diseño para PostureAI

Propuesta de arquitectura de tareas FreeRTOS para una evolución del prototipo. No corresponde al firmware secuencial actual ni a tiempos medidos. Se puede usar para adaptar el ejercicio 5 al proyecto real.

| Tarea | Prioridad propuesta | Periodo/activación | Pila estimada | Comunicación |
|---|---:|---|---:|---|
| Adquisición IMU | 4 | 20 ms | 2048 bytes | Cola de lecturas a procesamiento |
| Procesamiento | 3 | Cada 25 lecturas | 3072 bytes | Cola de características a inferencia |
| Inferencia INT8 | 3 | Cada ventana (500 ms) | 4096 bytes | Cola de clase y validez hacia alerta |
| Alerta | 2 | Cada resultado | 2048 bytes | Estado LED, notificación a registro |
| Registro serie | 1 | Cada resultado | 3072 bytes | Cola de telemetría, no bloquea adquisición |

Presupuesto de diseño: inferencia ≤ 20 ms, adquisición periódica de 50 Hz, alerta tras cuatro ventanas. Las pilas se verificarán con medidas de high-water mark y se ajustarán. Las tareas comparten datos por colas; la adquisición es dueña de I²C. Si hay saturación, registrar error y no interpretar muestras perdidas como lecturas válidas.
