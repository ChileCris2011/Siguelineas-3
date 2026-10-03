void calibracionSensores() {
  qtr.setTypeAnalog();
  qtr.setSensorPins((const uint8_t[]){
                      36, 39, 34, 35, 32, 33, 25, 26 },
                    SensorCount);
  qtr.setEmitterPin(27);

  while (digitalRead(BOTON) == LOW) {
    delay(10);
  }

  Serial.println("Calibrando QTR...");
  int vel = 50;
  for (uint16_t i = 0; i < 150; i++) {
    if ((i / 10) % 2 == 0) {
      Motor(-vel, vel);
    } else {
      Motor(vel, -vel);
    }

    qtr.calibrate();
    delay(10);
  }

  Motor(0, 0);
  Serial.println("Listo QTR.");
}

void calibracionGiroscopio() {
  while (digitalRead(BOTON) == LOW) {
    delay(10);
  }
  delay(200);
  byte status = mpu.begin();
  if (status != 0) {
    Serial.print("MPU init error: ");
    Serial.println(status);
    while (true) {
      digitalWrite(LED, HIGH);
      delay(500);
      digitalWrite(LED, LOW);
      delay(1000);
    }
  }
  Serial.println("Calibrando giroscopio...");
  mpu.calcGyroOffsets();
  mpu.update();
  pitchInicial = mpu.getAngleY();

  Serial.println("Listo MPU.");
}
