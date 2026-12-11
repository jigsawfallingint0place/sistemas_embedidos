# PostureAI | TinyML para monitoreo de inclinación postural

**Valeria Patatuchi Vega · 7BM1 · ESCOM-IPN · Semestre 27/1**  
Aplicaciones de Inteligencia Artificial en Sistemas Embebidos

Prototipo académico no médico. Clasifica la inclinación del torso en tres clases (vertical, frontal/trasera y lateral), usando un MPU6050 y un ESP32. Al detectar cuatro ventanas consecutivas de inclinación se activa un LED. No usa nube ni Wi-Fi para inferencia. La orientación no equivale a una evaluación clínica de postura.

## Estado de validación

- Entrenamiento y evaluación ejecutados sobre **3,000 ventanas sintéticas** (1,800/600/600 por sesiones). Exactitud de prueba: float 97.50 %, INT8 97.33 % (584/600). No son datos de personas.
- Núcleo de inferencia C++ compilado y contrastado en anfitrión: 600/600 predicciones coincidentes con Python. Pesos y sesgos: 21 bytes. El tiempo de host se registra en `pruebas/host_cpp.txt`, no equivale a latencia ESP32.
- Firmware Arduino y ruta LiteRT Micro preparados; no compilados ni probados en una placa física aquí. El archivo `.tflite` se genera con el script de exportación (requiere TensorFlow, no disponible en el entorno de preparación). La ruta Arduino usa el mismo clasificador INT8 en C++ sin framework; para cumplir el framework que exige el profesor, usar la ruta LiteRT y validarla.
- Dataset real, aprobación docente, demo, video, aportes individuales e historial anterior: pendientes de completar con evidencia real.

## Archivos

| Recurso | Ubicación |
|---|---|
| Reporte técnico | [documentacion/Reporte_PostureAI.pdf](documentacion/Reporte_PostureAI.pdf) |
| Presentación | [documentacion/Presentacion_PostureAI.pptx](documentacion/Presentacion_PostureAI.pptx) |
| Propuesta | [documentacion/Propuesta.pdf](documentacion/Propuesta.pdf) |
| Firmware Arduino | [firmware/PostureAI](firmware/PostureAI/) |
| Firmware LiteRT Micro (ESP-IDF) | [firmware/litert](firmware/litert/) |
| Recolección | [firmware/recolector](firmware/recolector/) y [scripts](scripts/) |
| Dataset, modelo, métricas | [datos](datos/) · [modelo](modelo/) |
| Simulador | [simulacion/index.html](simulacion/index.html) |
| Bitácora | [bitacora.md](bitacora.md) |
| Guion y plan de prueba | [documentacion/GUIA_DEMO.md](documentacion/GUIA_DEMO.md) |

## Material y conexiones

ESP32 DevKit clásico, módulo GY-521/MPU6050 apto para 3.3 V, protoboard, cables, LED y resistencia de 330 Ω. USB para alimentación y serie. Conectar **con la alimentación desconectada**.

| ESP32 | Conexión |
|---|---|
| 3V3 | VCC del módulo |
| GND | GND del módulo y cátodo del LED |
| GPIO21 | SDA |
| GPIO22 | SCL |
| GPIO25 | resistencia 330 Ω → ánodo LED |
| GND | AD0 (si está accesible), dirección I²C 0x68 |

Fijar el módulo de forma segura con su eje +Y apuntando hacia arriba en postura vertical. Comprobar en serie que ay ≈ +1 g en reposo; si la orientación no coincide, girar el módulo físicamente. La clase frontal incluye inclinación hacia delante o atrás porque se usa valor absoluto. Evitar movimientos bruscos. No llevar cables sueltos al cuerpo ni usar el prototipo fuera de una prueba supervisada.

## 1. Simulación y entrenamiento

Desde la carpeta `PostureAI`:

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install -r requirements.txt
python scripts/entrenar.py
g++ -O2 -std=c++17 pruebas/test_modelo.cpp -o /tmp/posture_test
/tmp/posture_test datos/test_vectores.csv
```

Abrir `simulacion/index.html` con doble clic. El simulador empaqueta los pesos INT8 iniciales; si se reentrena con datos reales, debe actualizarse el objeto `model` del HTML a partir de `modelo/modelo.json`. El script genera las métricas y el encabezado de firmware Arduino. Para cambiar el modelo, conservar una copia de los resultados iniciales antes de ejecutar.

## 2. Prueba rápida Arduino (núcleo INT8 independiente)

Instalar Arduino IDE y el paquete **esp32 by Espressif Systems** 3.3.x. Abrir `firmware/PostureAI/PostureAI.ino`, seleccionar ESP32 Dev Module, elegir puerto USB y cargar. Abrir monitor serie a 115200. Verificar orientación vertical y después inclinación frontal/lateral sostenida. El LED se activa aproximadamente tras 2 s de ventanas inclinadas; se apaga tras 1 s vertical. El tiempo exacto depende de alineación de ventana. Si falla I²C o la norma sale de rango, muestra error y apaga LED (estado desconocido, no postura correcta).

## 3. Datos reales

Cargar `firmware/recolector/recolector.ino`; cerrar monitor serie antes de ejecutar el script. En Mac, localizar puerto con `ls /dev/cu.*`. Ejemplo:

```bash
python scripts/recolectar.py /dev/cu.usbserial-0001 R01 train vertical --n 30
python scripts/recolectar.py /dev/cu.usbserial-0001 R01 train frontal --n 30
python scripts/recolectar.py /dev/cu.usbserial-0001 R01 train lateral --n 30
```

Repetir con tomas independientes, alternando inclinaciones, montaje y participantes voluntarios (sin identificadores personales). Mínimo sugerido: 6 sesiones train, 2 val, 2 test; las tres clases en cada sesión. No compartir una sesión entre particiones. Registrar etiquetas manualmente según protocolo, no según predicción. Reentrenar:

```bash
python scripts/entrenar.py --csv datos/dataset_real.csv
```

## 4. Despliegue con LiteRT Micro (ruta conforme al framework solicitado)

En un entorno separado Python 3.11 con TensorFlow compatible:

```bash
python -m pip install -r requirements-litert.txt
python scripts/exportar_litert.py
# si se reentrenó con datos reales, usar en cambio:
# python scripts/exportar_litert.py --csv datos/dataset_real.csv
```

El script genera `modelo/posture_int8.tflite`, `firmware/litert/main/modelo_tflite.h` y métricas de LiteRT del conjunto de prueba. Verificar que el modelo utiliza FULLY_CONNECTED con entrada/salida int8. Instalar ESP-IDF 5.x y activar su entorno según documentación oficial. Desde `firmware/litert`:

```bash
idf.py set-target esp32
idf.py build
idf.py -p /dev/cu.usbserial-0001 flash monitor
```

El componente `espressif/esp-tflite-micro` se descarga mediante el gestor de componentes al compilar. Si hay incompatibilidad, revisar versión del componente y API del ejemplo hello_world oficial. Registrar versión efectiva, salida de compilación y uso de arena. La ruta no fue validada aquí porque no había TensorFlow ni toolchain ESP-IDF. No sustituir esta comprobación por los resultados del núcleo independiente.

## 5. Pruebas físicas y evidencia

Recoger al menos 30 ventanas por clase de sesiones no usadas al entrenar. Copiar al CSV `datos/mediciones_fisicas_plantilla.csv` la etiqueta observada, predicción, latencia y heap libre, renombrarlo a `mediciones_fisicas.csv`. Ejecutar `python scripts/mediciones.py datos/mediciones_fisicas.csv`. La memoria total de firmware se obtiene del resumen de compilación; arena usada de LiteRT se muestra en serie; heap libre no es sinónimo de memoria total usada. Conservar salida original y grabar una demo sin cortes engañosos. Completar el reporte con esas mediciones antes de considerarlo final.

## Referencias y uso de IA

- [Espressif: componente TFLite Micro](https://github.com/espressif/esp-tflite-micro)
- [ESP-IDF: I²C](https://docs.espressif.com/projects/esp-idf/en/v5.2/esp32/api-reference/peripherals/i2c.html)
- [LiteRT: cuantización post-entrenamiento](https://ai.google.dev/edge/litert/models/post_training_quantization)
- [Scikit-learn: LogisticRegression](https://scikit-learn.org/stable/modules/generated/sklearn.linear_model.LogisticRegression.html)
- Lineamientos del proyecto integrador AISE 7BM1, semestre 27/1, ESCOM-IPN (documento docente).

Se utilizó ChatGPT para generar y revisar código, documentación, simulaciones y pruebas locales. La alumna deberá verificar, explicar y modificar el código, completar datos reales, documentar aportes y validar el hardware. No se atribuyen a la alumna pruebas físicas o avances históricos que no se han acreditado.
