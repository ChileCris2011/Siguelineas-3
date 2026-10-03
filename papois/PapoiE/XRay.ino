// Dirección I2C del multiplexor.
const uint8_t direccionMultiplexor = 0x70;

// Canales de los tres láseres.
const uint8_t canalLaser1 = 2;
const uint8_t canalLaser2 = 4;
const uint8_t canalLaser3 = 5;

// Estado de inicialización.
bool laser1Iniciado = false;
bool laser2Iniciado = false;
bool laser3Iniciado = false;


// Selecciona solamente un canal del multiplexor.
bool seleccionarCanalTCA(uint8_t canal) {
  Wire.beginTransmission(direccionMultiplexor);
  Wire.write(1 << canal);

  return Wire.endTransmission() == 0;
}


// Inicializa los tres láseres.
void inicializarLasers() {
  // ==========================================================
  // LÁSER 1: CANAL 2
  // ==========================================================

  if (!seleccionarCanalTCA(canalLaser1)) {
    Serial.println("No se pudo seleccionar el canal 2");
    return;
  }

  Wire.beginTransmission(0x29);

  if (Wire.endTransmission() != 0) {
    Serial.println("Laser 1 no encontrado en el canal 2");
    return;
  }

  laser1Iniciado = lox.begin(0x29, false, &Wire);

  if (!laser1Iniciado) {
    Serial.println("No se pudo inicializar el laser 1");
    return;
  }

  lox.startRangeContinuous(50);

  Serial.println("Laser 1 iniciado en el canal 2");


  // ==========================================================
  // LÁSER 2: CANAL 4
  // ==========================================================

  if (!seleccionarCanalTCA(canalLaser2)) {
    Serial.println("No se pudo seleccionar el canal 4");
    return;
  }

  Wire.beginTransmission(0x29);

  if (Wire.endTransmission() != 0) {
    Serial.println("Laser 2 no encontrado en el canal 4");
    return;
  }

  laser2Iniciado = lox2.begin(0x29, false, &Wire);

  if (!laser2Iniciado) {
    Serial.println("No se pudo inicializar el laser 2");
    return;
  }

  lox2.startRangeContinuous(50);

  Serial.println("Laser 2 iniciado en el canal 4");


  // ==========================================================
  // LÁSER 3: CANAL 5
  // ==========================================================

  if (!seleccionarCanalTCA(canalLaser3)) {
    Serial.println("No se pudo seleccionar el canal 5");
    return;
  }

  Wire.beginTransmission(0x29);

  if (Wire.endTransmission() != 0) {
    Serial.println("Laser 3 no encontrado en el canal 5");
    return;
  }

  laser3Iniciado = lox3.begin(0x29, false, &Wire);

  if (!laser3Iniciado) {
    Serial.println("No se pudo inicializar el laser 3");
    return;
  }

  lox3.startRangeContinuous(50);

  Serial.println("Laser 3 iniciado en el canal 5");
  apagarCanalesTCA();
}


// Actualiza laser1, laser2 y laser3.
void actualizarLasers() {
  static unsigned long ultimaLectura = 0;

  // Consulta cada 25 ms sin utilizar delay().
  if (millis() - ultimaLectura < 25) {
    return;
  }

  ultimaLectura = millis();


  // Leer el láser del canal 2.
  if (laser1Iniciado) {
    seleccionarCanalTCA(canalLaser1);

    if (lox.isRangeComplete()) {
      laser1 = lox.readRangeResult();
    }
  }


  // Leer el láser del canal 4.
  if (laser2Iniciado) {
    seleccionarCanalTCA(canalLaser2);

    if (lox2.isRangeComplete()) {
      laser2 = lox2.readRangeResult();
    }
  }


  // Leer el láser del canal 5.
  if (laser3Iniciado) {
    seleccionarCanalTCA(canalLaser3);

    if (lox3.isRangeComplete()) {
      laser3 = lox3.readRangeResult();
    }
  }
  apagarCanalesTCA();
}


// Imprime las tres lecturas.
void imprimirLasers() {
  static unsigned long ultimaImpresion = 0;

  if (millis() - ultimaImpresion < 250) {
    return;
  }

  ultimaImpresion = millis();

  Serial.print("Laser canal 2: ");
  Serial.print(laser1);
  Serial.print(" mm | Laser canal 4: ");
  Serial.print(laser2);
  Serial.print(" mm | Laser canal 5: ");
  Serial.print(laser3);
  Serial.println(" mm");
}

void apagarCanalesTCA() {
  Wire.beginTransmission(direccionMultiplexor);
  Wire.write(0);
  Wire.endTransmission();
}