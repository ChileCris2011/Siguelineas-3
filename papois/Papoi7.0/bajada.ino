enum EstadoRampa {
  PLANO,
  SUBIENDO_RAMPA,
  SEGUNDO_PISO,
  BAJANDO_RAMPA
};

EstadoRampa estadoRampa = PLANO;

// Velocidades para SUBIENDO_RAMPA y BAJANDO_RAMPA.
const int velocidadLentaRampa = 40;
const int velocidadRapidaRampa = 130;
const int velocidadRectaRampa = 100;

// Velocidades para SEGUNDO_PISO.
const int velocidadLentaSegundoPiso = -50;
const int velocidadRapidaSegundoPiso = 130;
const int velocidadRectaSegundoPiso = 100;


void seguidorRampa(int velocidadLenta, int velocidadRapida, int velocidadRecta) {
  qtr.read(sensorValues);

  if (sensorValues[0] > umbral || sensorValues[1] > umbral ) {
    Motor(velocidadLenta, velocidadRapida);
  }
  else if (sensorValues[6] > umbral || sensorValues[7] > umbral) {
    Motor(velocidadRapida, velocidadLenta);
  }
  else {
    Motor(velocidadRecta, velocidadRecta);
  }
}


bool tobogan() {
  const float inclinacionSubida = 18.0;
  const float inclinacionBajada = -18.0;
  const float margenPlano = 10.0;

  float diferencia = mpu.getAngleY() - pitchInicial;

  switch (estadoRampa) {
    case PLANO:
      if (diferencia > inclinacionSubida) {
        estadoRampa = SUBIENDO_RAMPA;
      }
      break;

    case SUBIENDO_RAMPA:
      if (diferencia < margenPlano) {
        estadoRampa = SEGUNDO_PISO;
      }
      break;

    case SEGUNDO_PISO:
      if (diferencia < inclinacionBajada) {
        estadoRampa = BAJANDO_RAMPA;
      }
      break;

    case BAJANDO_RAMPA:
      if (diferencia > -margenPlano) {
        estadoRampa = PLANO;
      }
      break;
  }

  if (estadoRampa == PLANO) {
    digitalWrite(LED, LOW);
    return false;
  }

  digitalWrite(LED, HIGH);

  if (estadoRampa == SEGUNDO_PISO) {
    seguidorRampa(velocidadLentaSegundoPiso, velocidadRapidaSegundoPiso, velocidadRectaSegundoPiso);
  }
  else {
    seguidorRampa(velocidadLentaRampa, velocidadRapidaRampa, velocidadRectaRampa);
  }

  return true;
}
