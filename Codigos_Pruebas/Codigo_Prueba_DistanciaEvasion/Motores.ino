#include "Pines.h"

const int frecuenciaPWM = 5000;
const int resolucionPWM = 8;
const uint8_t canalIzquierdo = 0;
const uint8_t canalDerecho = 1;

void inicializarMotores() {
  pinMode(BIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  ledcSetup(canalIzquierdo, frecuenciaPWM, resolucionPWM);
  ledcAttachPin(PWMB, canalIzquierdo);

  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  ledcSetup(canalDerecho, frecuenciaPWM, resolucionPWM);
  ledcAttachPin(PWMA, canalDerecho);
}

void accionarMotor(uint8_t pinAdelante, uint8_t pinAtras, uint8_t canal, int velocidad) {
  if (velocidad >= 0) {
    digitalWrite(pinAdelante, HIGH);
    digitalWrite(pinAtras, LOW);
  } else {
    digitalWrite(pinAdelante, LOW);
    digitalWrite(pinAtras, HIGH);
    velocidad = -velocidad;
  }

  ledcWrite(canal, velocidad);
}

void Motor(int velocidadDerecha, int velocidadIzquierda) {
  accionarMotor(BIN1, BIN2, canalIzquierdo, velocidadIzquierda);
  accionarMotor(AIN1, AIN2, canalDerecho, velocidadDerecha);
}

void retroceder() {
  Motor(-40, -40);
  delay(600);
  Motor(0, 0);
}
