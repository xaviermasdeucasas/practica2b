#include <Arduino.h>

volatile int interruptCounter = 0;
int totalInterruptCounter = 0;

hw_timer_t * timer = NULL;
portMUX_TYPE timerMux = portMUX_INITIALIZER_UNLOCKED;

// Rutina de interrupción (ISR) del temporizador
void IRAM_ATTR onTimer() {
  portENTER_CRITICAL_ISR(&timerMux);
  interruptCounter++;
  portEXIT_CRITICAL_ISR(&timerMux);
}

void setup() {
  Serial.begin(115200);
  
  // Configurar el timer 0, con un prescaler de 80
  timer = timerBegin(0, 80, true);
  
  // Asociar la interrupción a la función onTimer
  timerAttachInterrupt(timer, &onTimer, true);
  
  // Establecer la alarma en 1.000.000 microsegundos (1 segundo)
  timerAlarmWrite(timer, 1000000, true);
  
  // Habilitar la alarma
  timerAlarmEnable(timer);
  
  Serial.println("Iniciando Práctica B - Timer...");
}

void loop() {
  if (interruptCounter > 0) {
    
    portENTER_CRITICAL(&timerMux);
    interruptCounter--;
    portEXIT_CRITICAL(&timerMux);
    
    totalInterruptCounter++;
    
    Serial.print("An interrupt has occurred. Total number: ");
    Serial.println(totalInterruptCounter);
  }
}