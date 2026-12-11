#include <MPU6050_light.h>

MPU6050 mpu(Wire);

void inicializarGiros() {
  mpu.begin();
}

void actualizarGiro() {
  mpu.update();
  int anguloZ = mpu.getAngleZ();
}

float tomarReferenciaDeGiro() {
  actualizarGiro();
  mpu.update();
  return mpu.getAngleZ();
}

void detenerGiro() {
  Motor(0, 0);
  delay(250);
}

void giroDerecha(float grados) {
  if (grados == 90) {
    capturarLecturasRGB();
  }
  const float anguloInicial = tomarReferenciaDeGiro();
  const int giroMinimo = grados == 180 ? 140 : 60;

  while (true) {
    mpu.update();
    const float giro = abs(mpu.getAngleZ() - anguloInicial);
    qtr.read(sensorValues);
    if (giro >= giroMinimo && sensorValues[3] > umbral) {
      break;
    }

    Motor(50, -50);
  }

  detenerGiro();
  if (grados == 90) {
    imprimirLecturasRGB("GIRO 90 DERECHA VERDE");
  }
}

void giroIzquierda(float grados) {
  if (grados == 90) {
    capturarLecturasRGB();
  }
  const float anguloInicial = tomarReferenciaDeGiro();
  const int giroMinimo = grados == 180 ? 140 : 60;

  while (true) {
    mpu.update();
    qtr.read(sensorValues);
    const float giro = abs(mpu.getAngleZ() - anguloInicial);
    if (giro >= giroMinimo && sensorValues[4] > umbral) {
      break;
    }

    Motor(-50, 50);
  }

  detenerGiro();
  if (grados == 90) {
    imprimirLecturasRGB("GIRO 90 IZQUIERDA VERDE");
  }
}

void crudoGiroscopio(float angulo) {
  if (angulo == 0) return;

  const bool giroDe90 = abs(angulo) == 90;
  if (giroDe90) {
    capturarLecturasRGB();
  }
  const float anguloInicial = tomarReferenciaDeGiro();
  const float objetivo = abs(angulo);

  if (angulo > 0) {
    // Giro a la derecha
    Motor(40, -40);

    while (true) {
      mpu.update();

      float giro = abs(mpu.getAngleZ() - anguloInicial);

      if (giro >= objetivo) {
        break;
      }
    }

  } else {
    // Giro a la izquierda
    Motor(-40, 40);

    while (true) {
      mpu.update();

      float giro = abs(mpu.getAngleZ() - anguloInicial);

      if (giro >= objetivo) {
        break;
      }
    }
  }

  detenerGiro();
  if (giroDe90) {
    imprimirLecturasRGB(angulo > 0 ? "GIRO 90 DERECHA LABERINTO" : "GIRO 90 IZQUIERDA LABERINTO");
  }
}

void girarDerecha(float grados) {
  mpu.update();
  float anguloInicio = mpu.getAngleZ();
  float anguloActual = anguloInicio;
  Motor(50, 50);
  delay(5);
  qtr.read(sensorValues);
  while ((anguloActual - anguloInicio) > -grados) {
    qtr.read(sensorValues);
    Motor(100, -100);  // izquierda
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
    Motor(-100, 100);  // derecha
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

void girarCrudo(int direccion) {
  if (direccion == 1) {
    Motor(50, -50);  // giro der
  } else {
    Motor(-50, 50);  // giro izq
  }
}

void giroWhile(int direccion) {
  qtr.read(sensorValues);
  while (sensorValues[((direccion == 1) ? 3 : 4)] < 3500) {
    qtr.read(sensorValues);
    girarCrudo(direccion);
  }
}