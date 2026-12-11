#include "Pines.h"
#include <QTRSensors.h>
#include <Adafruit_VL53L0X.h>
#include <Wire.h>
#include <MPU6050_light.h>

int D1 = 0;
int D2 = 0;
int D3 = 0;

unsigned long tiempoInicial = 0;
int t = 5000;

bool gap = false;

int obs = 0;
int pc = 0;
int gl;
bool lab = false;
bool ml = false;

const uint8_t SensorCount = 8;
uint16_t sensorValues[SensorCount];
QTRSensors qtr;
Adafruit_VL53L0X lox;
Adafruit_VL53L0X lox2;
Adafruit_VL53L0X lox3;

uint16_t laser1 = 8190;
uint16_t laser2 = 8190;
uint16_t laser3 = 8190;

/*
  float Kp = 0.45, Ki = 0.0005, Kd = 0.7;
  int lastError = 0, integral = 0;
  int umbral = 3500;
  const int velocidadBase = 100;
  const int baseGiros = 120;
*/

float Kp = 0.12, Ki = 0.00001, Kd = 58;
int lastError = 0, integral = 0;
int umbral = 4000;
int velocidadBase = 125;
const int baseGiros = 120;

//float Kp = 0.43, Ki = 0, Kd = 0.7;
//int lastError = 0, integral = 0;
//int umbral = 4000;
//const int velocidadBase = 180;
//const int baseGiros = 150;

const unsigned long tRetroceso = 350;
const unsigned long tScan = 1000;
unsigned long tInicioScan = 0;

float distancia;

MPU6050 mpu(Wire);
float yawZero = 0.0;
float pitchInicial = 0.0;

const int freq = 5000;
const int resolution = 8;

void inicializarMotores();
void Motor(int velIzq, int velDer);
void girarIzquierda(float grados);
void girarDerecha(float grados);
void PID(uint16_t position);
void guardarMarca();

void setup() {
  Serial.begin(115200);
  Wire.begin();
  inicializarMotores();
  Motor(0, 0); // Arranque con motores detenidos.
  pinMode(LED, OUTPUT);
  pinMode(BOTON, INPUT);
  calibracionSensores();
  led(1);
  calibracionGiroscopio();
  led(1);
  inicializarLasers();
  led(1);
}

void loop() {
 // mpu.update();
  //seguidor();
  //laser();
Serial.print("Distancia: ");
Serial.print(laser2);

}
