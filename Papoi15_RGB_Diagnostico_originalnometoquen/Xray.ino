// MUX.ino contiene la direccion y los ayudantes del multiplexor compartido.
// Canales de los tres lasers: derecha, izquierda y frente.
const uint8_t canalLaser1 = 2;  //DE
const uint8_t canalLaser2 = 0;  //IZ
const uint8_t canalLaser3 = 1;  //CENTRAL


// Intentar cada sensor por separado y cerrar el MUX incluso si falla.
void inicializarLasers() {
  const auto iniciar = [&](Adafruit_VL53L0X &sensor, uint8_t numero,
                           uint8_t canal) -> bool {
    bool iniciado = false;
    if (!seleccionarCanalTCA(canal)) {
      Serial.printf("No se pudo seleccionar el canal %u para el laser %u\r\n",
                    unsigned(canal), unsigned(numero));
    } else {
      Wire.beginTransmission(0x29);
      if (Wire.endTransmission() != 0) {
        Serial.printf("Laser %u no encontrado en el canal %u\r\n",
                      unsigned(numero), unsigned(canal));
      } else if (!sensor.begin(0x29, false, &Wire)) {
        Serial.printf("No se pudo inicializar el laser %u en el canal %u\r\n",
                      unsigned(numero), unsigned(canal));
      } else if (!sensor.startRangeContinuous(50)) {
        Serial.printf("No se pudo iniciar la medicion del laser %u en el canal %u\r\n",
                      unsigned(numero), unsigned(canal));
      } else {
        iniciado = true;
        Serial.printf("Laser %u iniciado en el canal %u\r\n",
                      unsigned(numero), unsigned(canal));
      }
    }
    apagarCanalesTCA();
    return iniciado;
  };

  laser1Iniciado = iniciar(lox, 1, canalLaser1);
  laser2Iniciado = iniciar(lox2, 2, canalLaser2);
  laser3Iniciado = iniciar(lox3, 3, canalLaser3);
}

// Actualiza laser1, laser2 y laser3 sin esperar una conversion nueva.
void actualizarLasers() {
  static unsigned long ultimaLectura = 0;
  if (millis() - ultimaLectura < 25) return;
  ultimaLectura = millis();

  // No acceder a 0x29 si la seleccion fallo: tambien lo usan los RGB.
  if (laser1Iniciado && seleccionarCanalTCA(canalLaser1)) {
    if (lox.isRangeComplete()) {
      laser1 = lox.readRangeResult();
      laser1MedicionValida = lox.readRangeStatus() == 0 && laser1 != 0 && laser1 != 65535;
      laser1UltimaLectura = millis();
    }
  }
  if (laser2Iniciado && seleccionarCanalTCA(canalLaser2)) {
    if (lox2.isRangeComplete()) {
      laser2 = lox2.readRangeResult();
      laser2MedicionValida = lox2.readRangeStatus() == 0 && laser2 != 0 && laser2 != 65535;
      laser2UltimaLectura = millis();
    }
  }
  if (laser3Iniciado && seleccionarCanalTCA(canalLaser3)) {
    if (lox3.isRangeComplete()) {
      laser3 = lox3.readRangeResult();
      laser3MedicionValida = lox3.readRangeStatus() == 0 && laser3 != 0 && laser3 != 65535;
      laser3UltimaLectura = millis();
    }
  }
  apagarCanalesTCA();
}

void imprimirLasers() {
  static unsigned long ultimaImpresion = 0;
  if (millis() - ultimaImpresion < 250) return;
  ultimaImpresion = millis();

  Serial.print("Laser Derecha: ");
  Serial.print(laser1);
  Serial.print(" mm | Laser Izquierda");
  Serial.print(laser2);
  Serial.print(" mm | Laser adelante: ");
  Serial.print(laser3);
  Serial.println(" mm");
}

const int umbralLaser = 100;
const int errorLaser = 67;

const int PLaser = 1.5;

void laser() {
  actualizarLasers();
  if (laser3 > umbralLaser) return;

  crudoGiroscopio(90 * evadirHacia);

  if (evadirHacia < 0) {
    while (true) {
      int err = errorLaser - laser1;
      int corr = abs(err) * PLaser;
      if (err > 0) {
        Motor(40, 40 + corr);
        actualizarLasers();
        digitalWrite(LED, HIGH);
      } else if (err < 0) {
        Motor(40 + corr, 40);
        actualizarLasers();
        digitalWrite(LED, LOW);
      } else {
        Motor(40, 40);
        actualizarLasers();
        digitalWrite(LED, LOW);
      }
      actualizarLasers();
      qtr.read(sensorValues);

      if ((sensorValues[2] >= umbral) || (sensorValues[5] >= umbral)) {
        digitalWrite(LED, LOW);
        break;
      }
    }
  } else {
    while (true) {
      int err = errorLaser - laser2;
      int corr = abs(err) * PLaser;
      if (err < 0) {
        Motor(40, 40 + corr);
        actualizarLasers();
        digitalWrite(LED, HIGH);
      } else if (err > 0) {
        Motor(40 + corr, 40);
        actualizarLasers();
        digitalWrite(LED, LOW);
      } else {
        Motor(40, 40);
        actualizarLasers();
        digitalWrite(LED, LOW);
      }
      actualizarLasers();
      qtr.read(sensorValues);

      if ((sensorValues[2] >= umbral) || (sensorValues[5] >= umbral)) {
        digitalWrite(LED, LOW);
        break;
      }
    }
  }
  esperarLinea(40, 40);
  giroWhile(evadirHacia);
}