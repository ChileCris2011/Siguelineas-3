void laberinto() {
  while (true) {
    lab = true;
    actualizarLasers();
    if (((laser1 > 100 && laser1 < 120) && (laser2 > 100 && laser2 < 120)) && laser3 > 200) {
      Motor(100, 102);
    }
    actualizarLasers();
    if (laser1 < 100 || laser2 > 120 && laser3 > 200) {
      Motor(-100, 0);
    }
    actualizarLasers();
    if (laser1 > 120 || laser2 < 100 && laser3 > 200) {
      Motor(0, -100);
    }
    actualizarLasers();
    if (laser1 < 120 && laser2 < 120 && laser3 < 200) {
      girarIzquierda(173);
      delay(100);
    }
    actualizarLasers();
    if (laser1 > 120 && laser2 > 120 && laser3 < 200) {
      girarIzquierda(85);
      delay(100);
      actualizarLasers();
      while (laser2 > 120) {
        actualizarLasers();
        Motor(50, 50);
      }
    }
    actualizarLasers();
    if (laser1 > 120 && laser2 < 120 && laser3 < 200) {
      girarDerecha(85);
      actualizarLasers();
      while (laser1 > 120) {
        actualizarLasers();
        Motor(100, 102);
      }
    }
    actualizarLasers();
    if (laser1 < 120 && laser2 > 120 && laser3 < 200) {
      girarIzquierda(85);
      actualizarLasers();
      while (laser2 > 120) {
        actualizarLasers();
        Motor(100, 102);
      }
    }
    qtr.read(sensorValues);
    if ((sensorValues[2] >= umbral) || (sensorValues[5] >= umbral)) {
      break;
    } else {
      Motor(100, 102);
    }
  }
}
