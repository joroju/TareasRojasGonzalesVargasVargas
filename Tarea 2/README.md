# Tarea 2 — Raspberry Pi y Threading

**Tecnológico de Costa Rica**  
Escuela de Ingeniería Mecatrónica  
MT-7003 — Microprocesadores y Microcontroladores  
Verano 2026

## Integrantes

- Jorge Rojas Umaña
- Fernanda Gonzales Mora
- Maikol Vargas Carrillo
- Melani Vargas Abarca

## 1. Objetivo

Implementar y comparar dos programas desarrollados en C++ sobre una
Raspberry Pi 5: uno con ejecución secuencial y otro con dos hilos
de trabajo concurrentes.

Ambos programas realizan las siguientes tareas:

1. Escribir los números del 0 al 100 en un archivo de texto,
   dejando una pausa de 100 ms entre cada escritura.
2. Imprimir los números del 0 al 100 en la terminal,
   dejando una pausa de 100 ms entre cada impresión.

La ejecución comienza mediante un pulsador conectado a un GPIO.
Al finalizar ambas tareas, se enciende un LED y se muestra el
tiempo total de ejecución.

## 2. Entorno de desarrollo

| Elemento | Especificación |
|---|---|
| Plataforma | Raspberry Pi 5 Model B |
| Sistema operativo | Raspberry Pi OS (64-bit) |
| Base del sistema | Debian 13 (Trixie) |
| Arquitectura | ARM64 (aarch64) |
| Lenguaje | C++17 |
| Compilador | GCC/G++ 14.2.0 |
| Biblioteca GPIO | libgpiod 2.2.1 |
| Acceso remoto | SSH |
| Editor utilizado | Nano |
| Control de versiones | GitHub |

Se utilizó Raspberry Pi Imager para instalar Raspberry Pi OS,
según la autorización brindada por el profesor, debido a la
descontinuación de NOOBS y su falta de soporte oficial para
Raspberry Pi 5.

## 3. Componentes electrónicos

- Raspberry Pi 5.
- Tarjeta microSD.
- Fuente de alimentación.
- Pulsador normalmente abierto.
- LED.
- Resistencia de 330 Ω.
- Protoboard.
- Cables Dupont.

## 4. Conexiones GPIO

| Componente | GPIO | Pin físico | Configuración |
|---|---|---|---|
| Pulsador | GPIO22 | 15 | Entrada con pull-up interno |
| LED | GPIO23 | 16 | Salida digital |
| Tierra | GND | 9 | Referencia común |

### Pulsador

El pulsador se conecta entre GPIO22 y GND.

Se utiliza una configuración activa en bajo (active-low):

- Pulsador liberado: HIGH.
- Pulsador presionado: LOW.

El programa incorpora una comprobación adicional de 30 ms
para reducir los efectos del rebote mecánico.

### LED

El GPIO23 se conecta al ánodo del LED mediante una resistencia
de 330 Ω. El cátodo se conecta a GND.

El LED permanece apagado mientras el programa espera o ejecuta
las tareas y se enciende cuando ambas finalizan correctamente.

Al presionar Enter en la terminal, el LED se apaga y termina
el programa.

**Precaución:** los GPIO de Raspberry Pi operan con lógica
de 3,3 V. No deben conectarse directamente a 5 V.

## 5. Instalación de dependencias

Desde la terminal de Raspberry Pi OS:

```bash
sudo apt update
sudo apt install g++ pkg-config libgpiod-dev
```

Verificar la instalación:

```bash
g++ --version
pkg-config --modversion libgpiod
pkg-config --modversion libgpiodcxx
```

## 6. Compilación y ejecución

### Programa secuencial

Compilar:

```bash
g++ -std=c++17 -Wall -Wextra secuencial_gpio.cpp -o secuencial_gpio -pthread $(pkg-config --cflags --libs libgpiodcxx)
```

Ejecutar:

```bash
./secuencial_gpio
```

### Programa paralelo

Compilar:

```bash
g++ -std=c++17 -Wall -Wextra paralelo_gpio.cpp -o paralelo_gpio -pthread $(pkg-config --cflags --libs libgpiodcxx)
```

Ejecutar:

```bash
./paralelo_gpio
```

En ambos casos, el programa espera una señal física mediante
el pulsador antes de comenzar la ejecución.

## 7. Implementación del software

### Ejecución secuencial

El hilo principal realiza ambas tareas consecutivamente.

1. Espera la señal de inicio.
2. Inicia el cronómetro.
3. Escribe los números en el archivo.
4. Imprime los números en la terminal.
5. Detiene el cronómetro.
6. Enciende el LED.

### Ejecución paralela

El hilo principal crea dos hilos de trabajo mediante
`std::thread`.

- Hilo 1: escritura del archivo.
- Hilo 2: impresión de números.

Se utiliza `join()` para que el hilo principal espere la
finalización de ambos hilos antes de detener el cronómetro
y encender el LED.

### Sincronización y recursos compartidos

No se utilizan mutex ni locks porque las tareas de escritura
e impresión utilizan recursos independientes.

Las excepciones de los hilos se almacenan por separado y
se comprueban después de los `join()`, evitando accesos
concurrentes no sincronizados a estas variables.

## 8. Medición del tiempo

Se utiliza `std::chrono::steady_clock` para medir el tiempo
transcurrido durante la ejecución de ambas tareas.

La espera del pulsador y el tiempo durante el cual permanece
encendido el LED no se incluyen en la medición.

## 9. Resultados experimentales

| Implementación | Tiempo teórico | Tiempo experimental |
|---|---:|---:|
| Secuencial | 20 s | 20,0126 s |
| Paralela | 10 s | 10,0067 s |

### Comparación

- Tiempo ahorrado: 10,0059 s.
- Reducción del tiempo: aproximadamente 50,00 %.
- Aceleración (speedup): aproximadamente 2,00.

La ejecución concurrente permite superponer los intervalos de
espera de ambas tareas, reduciendo considerablemente el tiempo
total sin modificar los resultados generados.

### Verificación de los resultados

Cada programa genera un archivo con 101 números, desde el
0 hasta el 100 inclusive.

Después de ejecutar ambos programas, los archivos pueden
compararse mediante:

```bash
diff numeros_secuencial_gpio.txt numeros_paralelo_gpio.txt
```

Si no se muestran diferencias, ambos archivos tienen
contenido idéntico.

Los archivos de resultados respaldados se encuentran en
el directorio [Resultados](Resultados/).

## 10. Evidencias

Las fotografías del montaje físico y los enlaces a los videos
de funcionamiento se encuentran en:

[Evidencias de funcionamiento](Evidencias/README.md)