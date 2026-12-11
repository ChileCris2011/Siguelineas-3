void l() {
  while (true) {
    //laser 2 -  3 -  1
    actualizarLasers();
    //----------------------------
    //PARED
    if (laser3 < 120) {
      actualizarLasers();
      if (laser2 > 200 && laser1 > 200) {
        if (VI == true) {
          crudoGiroscopio(-90);
          actualizarLasers();
        } else {
          crudoGiroscopio(90);
          actualizarLasers();
        }
      }
      actualizarLasers();
      if (laser2 > laser1) {
        crudoGiroscopio(-90);
        actualizarLasers();
      } else {
        crudoGiroscopio(90);
        actualizarLasers();
      }
    }
    //CORRECCIÓN
    //-------------------------
    int mist = 105 - laser1;
    if (mist > 0) {
      Motor(40, 40 + abs(mist));
      actualizarLasers();
      digitalWrite(LED, HIGH);
    } else if (mist < 0) {
      Motor(40 + abs(mist), 40);
      actualizarLasers();
      digitalWrite(LED, LOW);
    }
    actualizarLasers();
    digitalWrite(LED, HIGH);
    qtr.read(sensorValues);
    if ((sensorValues[2] >= umbral) || (sensorValues[5] >= umbral)) {
      break;
    }
  }
}