static int izquierda;
static int derecha;
static int lineafrente;
static unsigned long tiempoAnterior;
static bool huboInterseccionCompleta;

static void mostrarDeteccion() {
  Serial.println(izquierda);
  Serial.println(derecha);
  Serial.println(lineafrente);
  Serial.println("-------------");
}

static void restablecerDeteccion() {
  derecha = 0;
  izquierda = 0;
  lineafrente = 0;
}

static void buscarSalidas() {
  const bool hayExtremoActivo = sensorValues[0] > umbral || sensorValues[7] > umbral;
  if (!hayExtremoActivo && sensorValues[6] <= umbral && sensorValues[1] <= umbral) {
    return;
  }
  if (hayExtremoActivo) {
    digitalWrite(LED, LOW);
  }

  while (sensorValues[0] > umbral || sensorValues[7] > umbral) {
    Motor(40, 40);
    if (sensorValues[0] > umbral) {
      izquierda = 1;
    }
    if (sensorValues[7] > umbral) {
      derecha = 1;
    }
    qtr.read(sensorValues);
  }
  Motor(50, 50);
  delay(100);
  qtr.read(sensorValues);
  if (sensorValues[2] > umbral || sensorValues[3] > umbral || sensorValues[4] > umbral || sensorValues[5] > umbral) {
    lineafrente = 1;
  }
  mostrarDeteccion();
}

static void girarEnCruce(const char *mensaje, const char *eventoRGB, int sensorCentral,
                         int primeraConsigna, int segundaConsigna) {
  Serial.println(mensaje);
  Motor(0, 0);
  imprimirLecturasRGB(eventoRGB);
  delay(300);
  Serial.println("voy a avanzar");

  esperarLinea(50, 50);  // usar sensores de atras para centrarse en la linea

  qtr.read(sensorValues);

  while (sensorValues[sensorCentral] <= umbral) {
    Motor(primeraConsigna, segundaConsigna);
    qtr.read(sensorValues);
  }
  retroceder();
}

static void avanzarEnCruceCompleto() {
  tiempoAnterior = millis();
  huboInterseccionCompleta = true;
  Motor(50, 50);
  delay(100);
}

void detectar() {
  buscarSalidas();
  if (izquierda == 1 && derecha == 1 && lineafrente == 0) {  //Int completa sin linea al frente
    imprimirLecturasRGB("CRUCE T");
    actualizarLasers();
    if (laser3 < 1000) {
      l();
    } else {
      Motor(0, 0);
      delay(10000);
    }
    restablecerDeteccion();
    return;
  } else if (izquierda == 1 && derecha == 0 && lineafrente == 0) {  //giro izq
    girarEnCruce("estoy en giro izq", "GIRO 90 IZQUIERDA LINEA", 4, -67, 90);
    restablecerDeteccion();
  } else if (izquierda == 0 && derecha == 1 && lineafrente == 0) {  //giro der
    girarEnCruce("estoy en giro der", "GIRO 90 DERECHA LINEA", 3, 90, -67);
    restablecerDeteccion();
  } else if (izquierda == 1 && derecha == 1 && lineafrente == 1) {  //int completa con linea
    avanzarEnCruceCompleto();
    restablecerDeteccion();
    imprimirLecturasRGB("CRUCE COMPLETO");
    return;
  } else {
    avanzarEnCruceCompleto();
    restablecerDeteccion();
    return;
  }

  restablecerDeteccion();
  mostrarDeteccion();
}
