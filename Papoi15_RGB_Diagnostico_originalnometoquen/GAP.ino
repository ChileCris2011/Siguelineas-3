void gapito() {
  qtr.read(sensorValues);
  if (sensorValues[2] < 4000 && sensorValues[3] < 4000 && sensorValues[4] < 4000 && sensorValues[5] < 4000) {
    GAP();
  }
}
void GAP() {
  qtr.read(sensorValues);
  gap = true;
  bool lineaEncontrada = sensorValues[3] > 4000 || sensorValues[4] > 4000;
  int avancesRealizados = 0;

  for (int ciclo = 0; ciclo < 2 && !lineaEncontrada; ciclo++) {
    qtr.read(sensorValues);
    girarIzquierda(30);
    qtr.read(sensorValues);
    lineaEncontrada = sensorValues[3] > 4000 || sensorValues[4] > 4000;
    if (lineaEncontrada) break;

    girarDerecha(60);
    qtr.read(sensorValues);
    lineaEncontrada = sensorValues[3] > 4000 || sensorValues[4] > 4000;
    if (lineaEncontrada) break;

    girarIzquierda(30);
    qtr.read(sensorValues);
    lineaEncontrada = sensorValues[3] > 4000 || sensorValues[4] > 4000;
    if (lineaEncontrada) break;

    Motor(80, 80);
    delay(200);
    avancesRealizados++;
    qtr.read(sensorValues);
    lineaEncontrada = sensorValues[3] > 4000 || sensorValues[4] > 4000;
  }

  if (!lineaEncontrada) {
    Motor(-80, -80);
    delay(avancesRealizados * 300);
    Motor(0, 0);

    while (!lineaEncontrada) {
      girarIzquierda(75);
      qtr.read(sensorValues);
      lineaEncontrada = sensorValues[3] > 4000 || sensorValues[4] > 4000;
      if (lineaEncontrada) break;

      girarDerecha(150);
      qtr.read(sensorValues);
      lineaEncontrada = sensorValues[3] > 4000 || sensorValues[4] > 4000;
      if (lineaEncontrada) break;

      girarIzquierda(75);
      qtr.read(sensorValues);
      lineaEncontrada = sensorValues[3] > 4000 || sensorValues[4] > 4000;
      if (lineaEncontrada) break;

      Motor(80, 80);
      delay(200);
      qtr.read(sensorValues);
      lineaEncontrada = sensorValues[3] > 4000 || sensorValues[4] > 4000;
    }
  }
  gap = false;
  return;
}
