void girarDerecha(float grados) {
  mpu.update();
  float anguloInicio = mpu.getAngleZ();
  float anguloActual = anguloInicio;
  Motor(50, 50);
  delay(5);
  qtr.read(sensorValues);
  while ((anguloActual - anguloInicio) > -grados) {
    qtr.read(sensorValues);
    Motor(baseGiros, -baseGiros);  // izquierda
    mpu.update();
    anguloActual = mpu.getAngleZ();
    qtr.read(sensorValues);
    if ((sensorValues[3] > 4000 || sensorValues[4] > 4000) && gap == true) {
      break;
    }
  }
  qtr.read(sensorValues);
  Motor(0, 0);
  delay(100);
}

void girarIzquierda(float grados) {
  mpu.update();
  float anguloInicio = mpu.getAngleZ();
  float anguloActual = anguloInicio;
  Motor(50, 50);
  delay(5);
  qtr.read(sensorValues);
  while ((anguloActual - anguloInicio) < grados) {
    qtr.read(sensorValues);
    Motor(-baseGiros, baseGiros);  // derecha
    mpu.update();
    anguloActual = mpu.getAngleZ();
    qtr.read(sensorValues);
    if ((sensorValues[3] > 4000 || sensorValues[4] > 4000) && gap == true) {
      break;
    }
  }
  qtr.read(sensorValues);
  Motor(0, 0);
  delay(100);
}

void girar(int direccion) {
  if (direccion == 1) {
    girarDerecha(85);
  } else {
    girarIzquierda(85);
  }
}

void girarCrudo(int direccion) {
  if (direccion == 1) {
    Motor(baseGiros, -baseGiros);  // giro der
  } else {
    Motor(-baseGiros, baseGiros);  // giro izq
  }
} 

void giroWhile(int direccion) {
  mpu.update();
  float anguloInicio = mpu.getAngleZ();
  float diferencia = 0.0;

  qtr.read(sensorValues);
  while (sensorValues[((direccion == 1) ? 3 : 4)] < 3500) {
    qtr.read(sensorValues);
    girarCrudo(direccion);

    mpu.update();
    diferencia = mpu.getAngleZ() - anguloInicio;

    if (diferencia >= 110.0 || diferencia <= -110.0) {
      bool giroPositivo = diferencia > 0.0;
      int direccionRetorno = giroPositivo ? 1 : 0;

      // Volver al angulo de inicio usando solamente el giroscopio.
      do {
        girarCrudo(direccionRetorno);
        mpu.update();
        diferencia = mpu.getAngleZ() - anguloInicio;
      } while (giroPositivo ? (diferencia > 0.0) : (diferencia < 0.0));

      Motor(0, 0);
      qtr.read(sensorValues);
      return;
    }
  }
}
