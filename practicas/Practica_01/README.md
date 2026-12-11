# Práctica 1 — Plataforma de desarrollo y primer firmware

**Valeria Patatuchi Vega** · 7BM1 · ESCOM-IPN

Aplicaciones de Inteligencia Artificial en Sistemas Embebidos

## Objetivo
Configurar el entorno ESP32, analizar el mapa de memoria, implementar un superlazo con dos periodos independientes y comparar el costo de multiplicación-acumulación con una SBC.

## Archivos
| Carpeta | Contenido |
|---|---|
| `p01_info_plataforma` | Diagnóstico de hardware |
| `p01_memoria` | Comparación base, const, data y bss |
| `p01_superlazo` | LED de 2 Hz, reporte a 1 Hz y circuito Wokwi |
| `p01_benchmark_mac` | Pruebas float32/int8 |
| `sbc` | Diagnóstico y benchmark Python/NumPy |
| `datos` | Plantillas de resultados y gráfica generable |

## Reproducción
1. Instala Arduino IDE y el paquete ESP32 de Espressif (3.x); elige ESP32 Dev Module, 4 MB y partición Default. Abre cada sketch por separado. Monitor serie: 115200.
2. Para memoria, cambia `MODO_MEMORIA` entre 0, 1, 2 y 3. Activa compilación detallada y localiza ELF, BIN y MAP. Usa el ejecutable `xtensa-esp32-elf-size -A` del toolchain y busca `pesos` en MAP. Registra bytes y dirección en CSV. Los tamaños del programa base de diagnóstico y del sketch de memoria pueden diferir; usa modo 0 como control del arreglo.
3. Para Wokwi crea un proyecto ESP32, copia el sketch de superlazo como `sketch.ino` y el `diagram.json`. Ejecuta modos 0, 1 y 2 por separado. Registra varios periodos y reportes, descartando arranque. Comprueba 500 ms entre flancos ascendentes. Para 5 Hz cambia T_LED a 100; para otra tarea añade una marca independiente y un periodo de 3000 ms.
4. Ejecuta el benchmark MAC en ESP32 físico para comparar frecuencias. Copia las líneas MAC al CSV sin el prefijo MAC. Los ciclos/MAC son estimados desde tiempo y frecuencia, no lectura de contador. Ejecuta `python graficar_mac.py` con matplotlib instalado cuando estén completos los datos.
5. En Raspberry Pi OS de 64 bits habilita SSH, configura zona horaria y usuario; copia la carpeta sbc y ejecuta `bash sbc/comandos_sbc.sh` desde la raíz del proyecto (instala python3-venv si hace falta).

## Estado y uso de IA
Implementación nueva preparada con ChatGPT. No se ha compilado para ESP32 ni ejecutado en hardware o Wokwi en esta sesión. Los CSV vacíos son registros pendientes, no mediciones. El benchmark Python se verificó en el entorno anfitrión; no sustituye la Raspberry Pi. Los cálculos teóricos del reporte no son evidencia de laboratorio. Completar pruebas y verificar cada resultado antes de entregar.

## Versión ampliada
- `Reporte_Practica_01.pdf`: reporte con anexos, tablas y gráficas.
- `simulacion/simulador_p01.html`: abrir directamente en el navegador.
- `simulacion/modelo.py`: genera los resultados **modelados**, no mediciones.
- `simulacion/memoria_host.sh`: ensayo real de secciones ELF en Linux (requiere GCC, size y nm).
- `datos/prueba_sbc_actualizada.txt`: salida del benchmark ejecutado en el anfitrión, no en Raspberry Pi.
- `figuras/`: gráficas correspondientes a los modelos y prueba de memoria.

Los modelos no sustituyen la ejecución del firmware. El enunciado completo no se recuperó; la estructura cubre los incisos identificados.
