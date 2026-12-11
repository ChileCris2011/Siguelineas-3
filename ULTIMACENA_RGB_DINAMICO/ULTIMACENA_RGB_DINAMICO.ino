#include <QTRSensors.h>
#include "Pines.h"
#include <Wire.h>
#include <MPU6050_light.h>
#include <Adafruit_VL53L0X.h>
const uint8_t SensorCount = 8;
uint16_t sensorValues[SensorCount];
QTRSensors qtr;

float Kp = 0.5;
int umbral = 4000;
int velocidadBase = 40;
int ref = 0;
int error = 0;
void inicializarMotores();
void Motor(int velIzq, int velDer);
const int freq = 5000;
const int resolution = 8;

int derecha;
int izquierda;
int lineafrente;
String marcas = "";
bool cuadrado = false;

unsigned long tiempoAnterior = 0;
unsigned long tiempoActual = 0;
bool huboInterseccionCompleta = false;


MPU6050 mpu(Wire);  //Crea un objeto MPU6050 para la comunicación I2C

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Wire.begin();
  mpu.begin();  // Inicializa el MPU6050
  inicializarRGB();
  inicializarMotores();
  pinMode(LED, OUTPUT);
  pinMode(BOTON, INPUT);
  qtr.setTypeAnalog();
  qtr.setSensorPins((const uint8_t[]){
                      36, 39, 34, 35, 32, 33, 25, 26 },
                    SensorCount);
  qtr.setEmitterPin(27);

  while (digitalRead(BOTON) == LOW) delay(10);
  Motor(0, 0);
  delay(500);
}

const unsigned long avanceVerde = 120;  // ms de avance leyendo RGB.
unsigned long inicioVerde;
bool verdePendiente[2];

void loop() {
  if (detectarVerde()) return;

  qtr.read(sensorValues);
  seguirLinea(velocidadBase);
  detectar();
}

void seguirLinea(int velocidad) {
  for (uint8_t i = 0; i < SensorCount; i++) {
    if (sensorValues[i] < umbral) {
      sensorValues[i] = 0;
    }
  }
  int posicion = qtr.readLineBlack(sensorValues);
  posicion = map(posicion, 0, 7000, -255, 255);

  error = posicion - ref;
  int giro = 0;
  giro = Kp * error;
  int velIzq = 0;
  int velDer = 0;
  velIzq = constrain(velocidad + giro, -140, 140);
  velDer = constrain(velocidad - giro, -140, 140);
  Motor(velIzq, velDer);
}

void retroceder() {
  Motor(-40, -40);
  delay(600);
  Motor(0, 0);
}
