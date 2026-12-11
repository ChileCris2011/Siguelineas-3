// Girar hacia la derecha
void giroDerecha(float grados) {
  actualizarGiro();
  mpu.update();
  float anguloInicial = mpu.getAngleZ();
  const int giroMinimo = grados == 180 ? 140 : 60;

  while (true) {
    mpu.update();

    float giro = abs(mpu.getAngleZ() - anguloInicial);
    qtr.read(sensorValues);
    if (giro >= giroMinimo && sensorValues[3] > umbral) {
      break;
    }

    Motor(50, -50);
  }

  Motor(0, 0);
  delay(250);
}

// Girar hacia la izquierda
void giroIzquierda(float grados) {
  actualizarGiro();
  mpu.update();
  float anguloInicial = mpu.getAngleZ();
  const int giroMinimo = grados == 180 ? 140 : 60;

  while (true) {
    mpu.update();
    qtr.read(sensorValues);
    float giro = abs(mpu.getAngleZ() - anguloInicial);

    if (giro >= giroMinimo && sensorValues[4] > umbral) {
      break;
    }

    Motor(-50, 50);
  }

  Motor(0, 0);
  delay(250);
}

void girarCrudo(int direccion) {
  if (direccion == 1) {
    Motor(50, -50);  // giro der
  } else {
    Motor(-50, 50 );  // giro izq
  }
}

void giroWhile(int direccion) {
  qtr.read(sensorValues);
  while (sensorValues[((direccion == 1) ? 3 : 4)] < umbral) {
    qtr.read(sensorValues);
    girarCrudo(direccion);
  }
}

void giroSal(int direccion) {
  qtr.read(sensorValues);
  while (sensorValues[3] > umbral || sensorValues[4] > umbral) {
    qtr.read(sensorValues);
    girarCrudo(direccion);
  }
}

void actualizarGiro() {
  mpu.update();                   // Actualizar los datos del sensor
  int anguloZ = mpu.getAngleZ();  //Obtiene el ángulo actual del eje solicitado
}
