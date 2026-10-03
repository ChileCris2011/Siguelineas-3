void seguidor() {
  qtr.read(sensorValues);
  for (uint8_t i = 0; i < SensorCount; i++) {
    if (sensorValues[i] < 3500) sensorValues[i] = 0;
  }

  // Posición manual ponderada
  uint32_t sumaPesada = 0;
  uint32_t sumaTotal = 0;
  for (uint8_t i = 0; i < SensorCount; i++) {
    sumaPesada += (uint32_t)sensorValues[i] * (i * 1000);
    sumaTotal += sensorValues[i];
  }
  uint16_t position = (sumaTotal > 0) ? (sumaPesada / sumaTotal) : 0;

  if (sumaTotal == 0) {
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

      Motor(50, 50);
      delay(200);
      avancesRealizados++;
      qtr.read(sensorValues);
      lineaEncontrada = sensorValues[3] > 4000 || sensorValues[4] > 4000;
    }

    if (!lineaEncontrada) {
      Motor(-50, -50);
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

        Motor(50, 50);
        delay(200);
        qtr.read(sensorValues);
        lineaEncontrada = sensorValues[3] > 4000 || sensorValues[4] > 4000;
      }
    }
    gap = false;
    integral = 0;
    lastError = 0;
    return;
  }

  static int contadorCruce = 0;
  if (sensorValues[0] > 4000 || sensorValues[7] > 4000) {
    // -1: este cruce ya se resolvio; seguir con PID hasta salir de el.
    if (contadorCruce >= 0) contadorCruce++;
  } else contadorCruce = 0;

  if (contadorCruce > 3) {
    contadorCruce = 0;
    evaluarCruce(contadorCruce);
    return;
  }
  PID(position);
}

void evaluarCruce(int &contadorCruce) {

  const int TH_LADO = 4000;
  const int TH_CENTRO = 3200;

  bool vioIzq = false, vioDer = false, vioCentroDuranteScan = false;

  while ((sensorValues[0] > umbral) || (sensorValues[7] > umbral)) {
    qtr.read(sensorValues);
    if (sensorValues[0] > TH_LADO) vioIzq = true;
    if (sensorValues[7] > TH_LADO) vioDer = true;

    for (int i = 2; i <= 4; i++) {
      if (sensorValues[i] > TH_CENTRO) {
        vioCentroDuranteScan = true;
        break;
      }
    }
    if (vioIzq && vioDer) {
      Motor(40, 40);
      delay(200);
      if (millis() - tiempoInicial >= t) {
        tiempoInicial = millis();
      }
    }
    Motor(40, 40);
    delay(10);
  }

  Motor(0, 0);
  delay(100);

  qtr.read(sensorValues);
  bool hayLineaFinal = false;
  for (int i = 2; i <= 4; i++) {
    if (sensorValues[i] > TH_CENTRO) {
      hayLineaFinal = true;
      break;
    }
  }
  qtr.read(sensorValues);
  if ((vioIzq || vioDer) && pc == 0) {
    if (vioIzq && vioDer) {
      qtr.read(sensorValues);
      while ((sensorValues[0] < umbral) || (sensorValues[7] < umbral)) {
        qtr.read(sensorValues);
        Motor(-50, -50);
      }
    }
    //Agregar condicion de color aca
    Motor(0, 0);
    // Leer ambos RGB al entrar, sin esperar el boton.
    if (lecturaRGB() && vioIzq && vioDer && hayLineaFinal) {
      // Cruce completo, linea adelante y ambos RGB sin verde: seguir recto.
      Motor(40, 40);
      delay(200);
      contadorCruce = -1;
      return;
    }
  }

  if (vioIzq ^ vioDer) {
    if (hayLineaFinal) {
      if (vioIzq) {
        if (D1 == 10 && D2 == -10) {
          D2 = 10;
          Motor(50, 45);
          delay(425);
          Motor(-130, 100);
          delay(200);
          giroWhile(0);  // girarIzquierda(85);
        } else if (D1 == -10) {
          D1 = 10;
          Motor(50, 45);
          delay(425);
          Motor(-130, 100);
          delay(200);
          giroWhile(0);  // girarIzquierda(85);
        } else if (D2 == 0 && D1 != 0 && D1 != -10 && (millis() - tiempoInicial <= t) && (millis() - tiempoInicial > 0)) {
          tiempoInicial = millis();
          D2 = -1;
          Motor(0, 0);
        } else if (D1 == 0 && (millis() - tiempoInicial <= t) && (millis() - tiempoInicial > 0)) {
          tiempoInicial = millis();
          D1 = -1;
          Motor(0, 0);
        }
      }

      if (vioDer) {
        if (D1 == 10 && D2 == -10) {
          D2 = 10;
          Motor(50, 45);
          delay(425);
          Motor(100, -130);
          delay(200);
          giroWhile(1);  // girarDerecha(80);
        } else if (D1 == -10) {
          D1 = 10;
          Motor(50, 45);
          delay(425);
          Motor(100, -130);
          delay(200);
          giroWhile(1);  // girarDerecha(80);
        } else if (D2 == 0 && D1 != 0 && D1 != -10 && (millis() - tiempoInicial <= t) && (millis() - tiempoInicial > 0)) {
          D2 = 1;
          Motor(0, 0);
        } else if (D1 == 0 && (millis() - tiempoInicial <= t) && (millis() - tiempoInicial > 0)) {
          D1 = 1;
          Motor(0, 0);
        }
      }

      qtr.read(sensorValues);
      while ((sensorValues[0] > umbral) || (sensorValues[7] > umbral)) {
        qtr.read(sensorValues);
        Motor(40, 40);
      }
      return;
    }

    else {
      Motor(40, 40);
      delay(600);
      if (vioIzq) {
        girarCrudo(0);
        delay(333);
        giroWhile(0);
        Motor(0, 0);
        delay(200);
        return;
        if (pc == 0) {
          pc == -1;
        }
      }
      if (vioDer) {
        girarCrudo(1);
        delay(333);
        giroWhile(1);
        Motor(0, 0);
        delay(200);
        return;
        if (pc == 0) {
          pc == 1;
        }
      }
    }
    return;
  }

  if (vioIzq && vioDer) {
    if (hayLineaFinal == false) {
      Motor(0, 0);
      delay(0);
      //actualizarLasers();
      //if ((laser3 < 5000) && (lab == false)) {
      //laberinto();
      //return;
      //}
      if (D1 == 10 && (D2 == 10 || D2 == 0) && (D3 == 10 || D3 == 0)) {
        Motor(60, 60);
        delay(50);
        qtr.read(sensorValues);
        Motor(0, 0);
        delay(1000);
        led(3);
        while (true) {
          // hehe
          while (digitalRead(BOTON) == LOW) delay(10);
        }
      }
      if (D2 == -1 && D1 == 10) {
        D2 = -10;
        Motor(40, 40);
        delay(600);
        giroWhile(0);  // girarIzquierda(90);
        Motor(-40, -40);
        delay(200);
        return;
      } else if (D1 == -1) {
        D1 = -10;
        Motor(40, 40);
        delay(600);
        giroWhile(0);  // girarIzquierda(90);
        Motor(-40, -40);
        delay(200);
        return;
      } else if (D2 == 1 && D1 == 10) {
        D2 = -10;
        Motor(40, 40);
        delay(600);
        giroWhile(1);  // girarDerecha(85);
        Motor(-40, -40);
        delay(200);
        return;
      } else if (D1 == 1) {
        D1 = -10;
        Motor(40, 40);
        delay(600);
        giroWhile(1);  // girarDerecha(85);
        Motor(-40, -40);
        delay(200);
        return;
      }
    }
  }
  Motor(0, 0);
  delay(140);
}
