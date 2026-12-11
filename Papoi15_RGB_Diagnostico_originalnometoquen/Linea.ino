const uint8_t pinesSensoresLinea[SensorCount] = { 36, 39, 34, 35, 32, 33, 25, 26 };
const uint8_t pinEmisorLinea = 27;
const int velocidadBase = 40;
const float gananciaProporcional = 0.8;

const uint8_t pinAtrasDerecha = 13;
const uint8_t pinAtrasIzquierda = 14;
uint16_t atrasValues[2];
QTRSensors auras;

void inicializarSensoresLinea() {
  qtr.setTypeAnalog();
  qtr.setSensorPins(pinesSensoresLinea, SensorCount);
  qtr.setEmitterPin(pinEmisorLinea);

  auras.setTypeAnalog();
  auras.setSensorPins((const uint8_t[]){ pinAtrasIzquierda, pinAtrasDerecha }, 2);
}

void seguirLinea() {
  qtr.read(sensorValues);
  for (uint8_t i = 0; i < SensorCount; i++) {
    if (sensorValues[i] < umbral) {
      sensorValues[i] = 0;
    }
  }

  int posicion = qtr.readLineBlack(sensorValues);
  posicion = map(posicion, 0, 7000, -255, 255);

  const int giro = gananciaProporcional * posicion;
  const int velIzq = constrain(velocidadBase + giro, -140, 140);
  const int velDer = constrain(velocidadBase - giro, -140, 140);
  Motor(velIzq, velDer);
}

const int atrasUmbral = 4000;

void esperarLinea(int velIzq, int velDer) {
  auras.read(atrasValues);
  while (atrasValues[0] < atrasUmbral && atrasValues[1] < atrasUmbral) {
    auras.read(atrasValues);
    Serial.printf("ESPERARCRUCE | Izq: %i, Der %i\n", atrasValues[0], atrasValues[1]);
    Motor(velIzq, velDer);
  }
  Motor(0, 0);
  delay(200);
}