void laser() {
  actualizarLasers();
  if (laser3 <= 90 && obs < 1) {
    Motor(0, 0);
    delay(50);
    Motor(-80, -80);
    delay(150);
    Motor(80, 80);
    delay(150);
    Motor(0, 0);
    delay(50);
    actualizarLasers();
    if (laser3 > 95) {
      Serial.println("Falso positivo");
      return;
    }
    Motor(-120, -120);
    delay(700);
    Motor(0, 0);
    delay(200);
    girarDerecha(84);
    delay(200);

    acomodar();

    Motor(50, 50);
    delay(2500);
    girarIzquierda(80);
    delay(200);
    Motor(50, 50);
    delay(4500);
    girarIzquierda(77);
    delay(200);
    qtr.read(sensorValues);
    while (sensorValues[3] < umbral || sensorValues[4] < umbral) {
      qtr.read(sensorValues);  // Avanza hasta detectar la línea
      Motor(50, 50);
    }
    Motor(0, 0);
    delay(200);
    Motor(50, 50);  // Avanza un poco para girar bien
    delay(666);
    qtr.read(sensorValues);
    while (sensorValues[4] < umbral) {
      qtr.read(sensorValues);
      girarCrudo(1);  // Gira hasta acomodarse en la línea
    }
    obs++;
  }
}

void acomodar() {

  while (true) {
    qtr.read(sensorValues);
    Motor(-50, -50);
    if (sensorValues[0] > 4000) {
      while (true) {
        qtr.read(sensorValues);
        Motor(0, -50);
        if (sensorValues[3] > 4000) {
          Motor(0, 0);
          break;
        }
      }
      break;
    }
    if (sensorValues[3] > 4000) {
      while (true) {
        qtr.read(sensorValues);
        Motor(-50, 0);
        if (sensorValues[0] > 4000) {
          Motor(0, 0);
          break;
        }
      }
      break;
    }
  }
  while (sensorValues[0] > 4000 && sensorValues[3] > 4000) {
    qtr.read(sensorValues);
    Motor(50, 50);
  }
}
