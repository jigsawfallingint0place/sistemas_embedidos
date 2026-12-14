# Aplicaciones de Inteligencia Artificial en Sistemas Embebidos

![ESP32](https://img.shields.io/badge/ESP32-Espressif-E7352C?style=for-the-badge)
![Python](https://img.shields.io/badge/Python-3776AB?style=for-the-badge&logo=python&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus)
![Arduino](https://img.shields.io/badge/Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![TinyML](https://img.shields.io/badge/TinyML-Edge_AI-orange?style=for-the-badge)

## Información académica

| Dato | Información |
| --- | --- |
| Institución | Instituto Politécnico Nacional |
| Escuela | Escuela Superior de Cómputo (ESCOM) |
| Carrera | Ingeniería en Inteligencia Artificial |
| Asignatura | Aplicaciones de Inteligencia Artificial en Sistemas Embebidos |
| Alumna | Valeria Patatuchi Vega |
| Grupo | 7BM1 |
| Profesor | Rodrigo Ojeda Santillán |
| Semestre | 27/1 |
| Año | 2026 |

## Descripción

Repositorio académico que reúne las actividades, exposiciones,
prácticas de laboratorio, ejercicios y proyecto integrador
correspondientes a la asignatura de Aplicaciones de Inteligencia
Artificial en Sistemas Embebidos.

El contenido aborda el diseño, programación y análisis de sistemas
embebidos, desde la arquitectura de microcontroladores y la
adquisición de señales hasta la implementación de modelos de
aprendizaje automático en dispositivos con recursos limitados.

## Objetivos

- Comprender la arquitectura y funcionamiento de los sistemas embebidos.
- Implementar firmware para microcontroladores.
- Integrar sensores, actuadores y protocolos de comunicación.
- Analizar restricciones de memoria, procesamiento y tiempo real.
- Aplicar técnicas de inteligencia artificial en dispositivos de borde.
- Desarrollar sistemas reproducibles mediante documentación y control de versiones.

## Índice general

| Sección | Contenido | Acceso |
| --- | --- | --- |
| Presentaciones | Exposiciones de las unidades I, II y III | [Consultar](./Presentaciones/) |
| Prácticas | Firmware, reportes, simulaciones y análisis | [Consultar](./practicas/) |
| Ejercicios | Resolución de problemas y actividades | [Consultar](./ejercicios/) |
| Proyecto integrador | PostureAI | [Consultar](./proyecto/PostureAI/) |

## Presentaciones

Material de exposición correspondiente al Equipo 7.

### Unidad I. Fundamentos de sistemas embebidos

- 1.2.1 Sistemas dinámicos continuos.
- 1.3.3 Modos de operación del sistema embebido.

### Unidad II. Arquitectura y programación de sistemas embebidos

- 2.1.4 Sensores y actuadores.
- 2.2.2 Plataformas de desarrollo.
- 2.3.1 Simulación en alto nivel y emuladores.

### Unidad III. Inteligencia artificial en sistemas embebidos

- 3.1.3 Frameworks.
- 3.2.1 Sistemas con interfaz gráfica de usuario dedicada.

[Consultar todas las presentaciones](./Presentaciones/)

## Prácticas de laboratorio

| No. | Práctica | Documentación |
| --- | --- | --- |
| 01 | Plataforma de desarrollo: microcontrolador/SBC, toolchain y primer firmware | [Ver práctica](./practicas/p01-plataforma/) |
| 02 | Entradas y salidas (GPIO) mediante sensores y actuadores | [Ver práctica](./practicas/p02-gpio/) |
| 03 | Transferencia de datos por Wi-Fi/BLE con mensajería MQTT | [Ver práctica](./practicas/p03-mqtt/) |
| 04 | Interrupciones y temporizadores dentro de un microcontrolador | [Ver práctica](./practicas/p04-interrupciones/) |

Cada práctica incluye documentación técnica, código fuente,
cuestionarios, diagramas, tablas, gráficas, scripts de análisis
y material de simulación.

Los resultados simulados se identifican por separado de las
mediciones experimentales realizadas sobre hardware físico.

## Ejercicios y actividades

| Sesión | Tema | Documentación |
| --- | --- | --- |
| 20 | Sistemas operativos y tiempo real: RTOS (FreeRTOS y Zephyr) | [Ver actividad](./ejercicios/s20/) |

### Temas abordados

- Sistemas operativos de tiempo real.
- Planificación Rate-Monotonic.
- Utilización del procesador.
- Prioridades y comunicación entre tareas.
- Colas, semáforos y mutex.
- Inversión y herencia de prioridad.
- Latencia y jitter.

## Proyecto integrador: PostureAI

### Sistema embebido inteligente de monitoreo postural mediante TinyML

PostureAI es un prototipo orientado a la clasificación de
inclinaciones corporales mediante un sensor inercial y un
modelo de aprendizaje automático diseñado para ejecutarse
localmente en un microcontrolador ESP32.

El sistema busca identificar tres estados:

- Posición vertical.
- Inclinación frontal.
- Inclinación lateral.

La propuesta integra adquisición de datos, preprocesamiento,
inferencia local y generación de alertas, sin depender de
servicios de procesamiento en la nube.

### Arquitectura del sistema

    MPU6050
        |
        v
    Adquisición de datos
        |
        v
    Preprocesamiento
        |
        v
    ESP32 + Modelo INT8
        |
        v
    Clasificación de inclinación
        |
        v
    Indicador de alerta

### Componentes principales

- Microcontrolador ESP32.
- Sensor MPU6050.
- Modelo de clasificación cuantizado a INT8.
- Indicador LED.
- Firmware en C/C++.
- Herramientas de entrenamiento y análisis en Python.

### Resultados de evaluación digital

| Métrica | Resultado |
| --- | --- |
| Ventanas de datos sintéticos | 3,000 |
| Muestras de prueba | 600 |
| Exactitud del modelo INT8 | 97.33 % |
| Predicciones correctas | 584 de 600 |
| Reducción de memoria de parámetros | 56.25 % |

Estos resultados corresponden a la evaluación del modelo
con datos sintéticos. La validación sobre el dispositivo
físico y con datos reales permanece pendiente.

### Documentación del proyecto

- [Proyecto completo](./proyecto/PostureAI/)
- [Reporte final](./proyecto/PostureAI/documentacion/Reporte_PostureAI.pdf)
- [Presentación](./proyecto/PostureAI/documentacion/Presentacion_PostureAI.pptx)
- [Propuesta](./proyecto/PostureAI/documentacion/Propuesta.pdf)
- [Firmware](./proyecto/PostureAI/firmware/)
- [Modelo de IA](./proyecto/PostureAI/modelo/)
- [Dataset](./proyecto/PostureAI/datos/)
- [Simulador](./proyecto/PostureAI/simulacion/)
- [Bitácora del proyecto](./proyecto/PostureAI/bitacora.md)

## Tecnologías utilizadas

| Categoría | Tecnologías |
| --- | --- |
| Microcontroladores | ESP32 |
| Computadoras de placa única | Raspberry Pi |
| Sensores | MPU6050, LDR, potenciómetro |
| Actuadores | LED, servomotor |
| Programación | C, C++, Python |
| Comunicación | Wi-Fi, BLE, MQTT, I2C, UART |
| Sistemas operativos | FreeRTOS |
| Inteligencia artificial | TinyML, cuantización INT8 |
| Análisis de datos | NumPy, Matplotlib |
| Simulación | HTML, CSS, JavaScript |
| Control de versiones | Git y GitHub |

## Estructura del repositorio

    Repositorio/
    |
    |-- Presentaciones/
    |   |-- README.md
    |
    |-- practicas/
    |   |-- p01-plataforma/
    |   |-- p02-gpio/
    |   |-- p03-mqtt/
    |   |-- p04-interrupciones/
    |   |-- README.md
    |
    |-- ejercicios/
    |   |-- s20/
    |   |-- README.md
    |
    |-- proyecto/
    |   |-- PostureAI/
    |   |-- README.md
    |
    |-- README.md

## Reproducibilidad

Las carpetas individuales contienen las instrucciones de
configuración, ejecución y análisis correspondientes a cada
actividad.

Los programas están orientados al núcleo Arduino-ESP32 3.x.
Los scripts de análisis y entrenamiento utilizan Python 3.

Los simuladores HTML pueden ejecutarse directamente en un
navegador compatible.

## Uso de inteligencia artificial generativa

Se utilizó ChatGPT como herramienta de apoyo para la
organización de documentación, desarrollo de código,
resolución de ejercicios, diseño de simulaciones, análisis
de datos y generación de material técnico.

Los resultados calculados, sintéticos y simulados se
identifican en sus respectivos documentos.

La validación experimental, revisión del código y comprobación
del funcionamiento sobre hardware físico son necesarias
para verificar los resultados del desarrollo.

## Referencias generales

- Espressif Systems.
  [Documentación de ESP32](https://docs.espressif.com/)

- Arduino.
  [Documentación oficial](https://docs.arduino.cc/)

- FreeRTOS.
  [Documentación oficial](https://www.freertos.org/)

- Raspberry Pi.
  [Documentación oficial](https://www.raspberrypi.com/documentation/)

- MQTT.
  [Documentación del protocolo](https://mqtt.org/)

- Lee, E. A. y Seshia, S. A.
  Introduction to Embedded Systems: A Cyber-Physical
  Systems Approach.

- Warden, P. y Situnayake, D.
  TinyML: Machine Learning with TensorFlow Lite.

## Autora

**Valeria Patatuchi Vega**

Ingeniería en Inteligencia Artificial  
Escuela Superior de Cómputo  
Instituto Politécnico Nacional

---

Repositorio desarrollado con fines académicos.

**ESCOM · IPN | 7BM1 | 2026**
