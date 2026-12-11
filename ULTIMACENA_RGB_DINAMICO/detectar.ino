void reset() {
  derecha = 0;
  izquierda = 0;
  lineafrente = 0;
  Serial.println(izquierda);
  Serial.println(derecha);
  Serial.println(lineafrente);
  Serial.println("-------------");
}
void blink() {
  Motor(0, 0);
  digitalWrite(LED, HIGH);
  delay(5);
  digitalWrite(LED, LOW);
}

void detectar() {
  if (sensorValues[0] > umbral || sensorValues[7] > umbral || sensorValues[6] > umbral || sensorValues[1] > umbral) {  //deteccion de giros
    while (sensorValues[0] > umbral || sensorValues[7] > umbral) {                                                     //busqueda de lados
      Motor(50, 50);
      if (sensorValues[0] > umbral) {
        izquierda = 1;
      }
      if (sensorValues[7] > umbral) {
        derecha = 1;
      }
      qtr.read(sensorValues);
    }
    qtr.read(sensorValues);
    if (sensorValues[2] > umbral || sensorValues[3] > umbral || sensorValues[4] > umbral || sensorValues[5] > umbral) {
      lineafrente = 1;
    }
    Serial.println(izquierda);
    Serial.println(derecha);
    Serial.println(lineafrente);
    Serial.println("-------------");
  }

  //--------------------------------------------------
  //decisiones
  //--------------------------------------------------


  if (izquierda == 1 && derecha == 0) {  //GIRO LADO IZQUIERDO
    Serial.println("estoy en giro izq");
    Motor(0, 0);
    delay(300);
    Serial.println("voy a avanzar");
    Motor(50, 50);
    delay(400);
    qtr.read(sensorValues);
    while (sensorValues[4] <= umbral) {
      Motor(-67, 90);
      qtr.read(sensorValues);
    }
    retroceder();
    reset();
    return;
  }

  if (izquierda == 0 && derecha == 1) {  //GIRO LADO DERECHO
    Serial.println("estoy en giro der");
    Motor(0, 0);
    delay(300);
    Serial.println("voy a avanzar");
    Motor(50, 50);
    delay(400);
    qtr.read(sensorValues);
    while (sensorValues[3] <= umbral) {
      Motor(90, -67);
      qtr.read(sensorValues);
    }
    retroceder();
    reset();
    return;
  }

  if (izquierda == 1 && derecha == 1) {  // inter completa
    tiempoAnterior = millis();
    huboInterseccionCompleta = true;
    Motor(50, 50);
    delay(100);
    reset();
    return;
  }
  izquierda = 0;
  derecha = 0;
  lineafrente = 0;
}
