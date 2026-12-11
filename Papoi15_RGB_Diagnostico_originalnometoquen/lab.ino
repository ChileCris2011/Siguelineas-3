bool haDecidido = false;

void l() {
  while (true) {
    //laser 2 -  3 -  1
    actualizarLasers();
    //----------------------------
    //PARED
    if (laser3 < 120) {
      actualizarLasers();
      if (laser2 > 200 && laser1 > 200 && !haDecidido) {
        if (VI == true) {
          crudoGiroscopio(-90);
          actualizarLasers();
        } else {
          crudoGiroscopio(90);
          actualizarLasers();
        }
        continue;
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

    int mist = 110;

    if (laser1 < 200) {
      mist -= laser1;
      mist *= 1.5;
      if (mist > 0) {
        Motor(40, 40 + abs(mist));
        actualizarLasers();
      } else if (mist < 0) {
        Motor(40 + abs(mist), 40);
        actualizarLasers();
      }
      actualizarLasers();
      qtr.read(sensorValues);
    } else if (laser2 < 200) {
      mist -= laser2;
      if (mist > 0) {
        Motor(40 + abs(mist), 40);
        actualizarLasers();
      } else if (mist < 0) {
        Motor(40, 40 + abs(mist));
        actualizarLasers();
      }
      actualizarLasers();
      qtr.read(sensorValues);
    } else {
      if (laser3 < 400) {
        while (laser3 >= 120) {
          actualizarLasers();
          Motor(40, 42);
        }
        Motor(0, 0);
      }
    }

    if ((sensorValues[2] >= umbral) || (sensorValues[5] >= umbral)) {
      break;
    }
  }
}