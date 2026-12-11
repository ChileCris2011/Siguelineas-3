#include <QTRSensors.h>
#include <Wire.h>
#include <Adafruit_VL53L0X.h>
#include <MPU6050_light.h>
#include "Pines.h"

int evadirHacia = -1;  // -1 izquierda, 1 derecha

const bool evadirIgual = true;  // evade hacia el mismo lado del primer 90

bool leyoprimero = false;  // poner en true para deshabilitar autogiro
bool necesitaLaberinto = true;

Adafruit_VL53L0X lox;
Adafruit_VL53L0X lox2;
Adafruit_VL53L0X lox3;

bool gap = false;
bool VI = false;

uint16_t laser1 = 8190;  // Laser Derecho
uint16_t laser2 = 8190;  // Laser Izquierdo
uint16_t laser3 = 8190;  // Laser Frontal
int lado = 0;

// Estado de inicialización de los láseres
bool laser1Iniciado = false;
bool laser2Iniciado = false;
bool laser3Iniciado = false;

// Estado de validez de las mediciones
bool laser1MedicionValida = false;
bool laser2MedicionValida = false;
bool laser3MedicionValida = false;

// Momento de la última lectura válida
unsigned long laser1UltimaLectura = 0;
unsigned long laser2UltimaLectura = 0;
unsigned long laser3UltimaLectura = 0;

const uint8_t SensorCount = 8;
const int umbral = 3800;
uint16_t sensorValues[SensorCount];
QTRSensors qtr;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  apagarCanalesTCA();
  inicializarGiros();
  inicializarRGB();
  inicializarMotores();

  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  pinMode(BOTON, INPUT);
  inicializarSensoresLinea();
  inicializarLasers();
  esperarInicio();
}

void loop() {
  if (atenderMarcaVerde()) {
    return;
  }
  laser();
  detectar();
  gapito();
  seguirLinea();
}