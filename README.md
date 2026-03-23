# Práctica 2B: Interrupciones por Temporizador (Timer) con ESP32

## Objetivo
[cite_start]El objetivo de esta práctica es comprender el funcionamiento de las interrupciones programadas mediante eventos de tiempo (Timers)[cite: 12, 44, 48]. Esto permite ejecutar tareas de forma periódica y muy precisa sin necesidad de bloquear el procesador utilizando funciones como `delay()`.

## Componentes Utilizados
* **Placa:** AZ-Delivery ESP32 Dev KitC V2 (ESP32-WROOM-32).
* **Conexiones físicas:** Ninguna. Esta práctica se ejecuta de forma completamente interna en el microcontrolador.

## Descripción del Funcionamiento
1. [cite_start]**Configuración del Temporizador:** El ESP32 cuenta con temporizadores de hardware basados en contadores de 64 bits y preescaladores de 16 bits[cite: 83]. [cite_start]La frecuencia base del reloj es de 80 MHz[cite: 84]. [cite_start]Al aplicar un preescalador de 80, conseguimos que el temporizador cuente exactamente en microsegundos[cite: 84, 145].
2. [cite_start]**Alarma e Interrupción:** Se configura una alarma para que se dispare al llegar a 1.000.000 de cuentas (es decir, 1 segundo exacto)[cite: 147]. [cite_start]Cuando esto ocurre, se levanta la interrupción y se ejecuta la rutina `onTimer()`[cite: 137].
3. [cite_start]**Secciones Críticas:** Dado que las interrupciones pueden ocurrir en cualquier momento, se utilizan variables especiales (`portMUX_TYPE`) y funciones de sección crítica (`portENTER_CRITICAL_ISR` y `portEXIT_CRITICAL_ISR`) dentro de la rutina de interrupción para modificar el contador de forma segura sin que el procesador se solape[cite: 136, 138, 140].
4. [cite_start]**Monitor Serie:** En el bucle principal (`loop`), el programa detecta cuándo el contador ha sido incrementado por la interrupción, lo descuenta de forma segura [cite: 149, 150][cite_start], y muestra el número total de interrupciones ocurridas a través del puerto serie[cite: 151, 155].
