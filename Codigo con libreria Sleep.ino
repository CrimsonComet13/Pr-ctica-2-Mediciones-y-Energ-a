#include <avr/sleep.h>
#include <avr/interrupt.h>

volatile bool despertar = false;

void despertarArduino() {
  despertar = true;  // Solo cambia una bandera
}

void setup() {
  pinMode(2, INPUT);      
  pinMode(13, OUTPUT);

  attachInterrupt(digitalPinToInterrupt(2), despertarArduino, CHANGE);
}

void loop() {

  // Leer y reflejar estado
  int valor = digitalRead(2);
  digitalWrite(13, valor);

  // Configurar modo sleep
  set_sleep_mode(SLEEP_MODE_PWR_DOWN);  
  sleep_enable();

  despertar = false;

  sleep_cpu();   // Aquí el Arduino se duerme

  // Cuando hay interrupción, continúa aquí
  sleep_disable();
}
