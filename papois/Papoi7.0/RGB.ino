const uint8_t direccionRGB = 0x29;
const uint8_t canalRGBDerecha = 6;
const uint8_t canalRGBIzquierda = 7;

// Comprobar errores I2C y lecturas incompletas antes de imprimir datos.
bool escribirRegistroRGB(uint8_t registro, uint8_t valor) {
  Wire.beginTransmission(direccionRGB);
  Wire.write(0x80 | registro);
  Wire.write(valor);
  const uint8_t error = Wire.endTransmission();
  if (error != 0) {
    Serial.printf("ERROR: escritura registro 0x%02X; codigo I2C=%u", registro, error);
    return false;
  }
  return true;
}

bool leerRegistrosRGB(uint8_t registro, uint8_t *datos, uint8_t cantidad) {
  Wire.beginTransmission(direccionRGB);
  Wire.write(0xA0 | registro);  // Comando con autoincremento de registros.
  const uint8_t error = Wire.endTransmission(false);
  if (error != 0) {
    Serial.printf("ERROR: solicitud registro 0x%02X; codigo I2C=%u", registro, error);
    return false;
  }
  const size_t recibidos = Wire.requestFrom(direccionRGB, cantidad);
  if (recibidos != cantidad) {
    Serial.printf("ERROR: transferencia registro 0x%02X; recibidos %u de %u bytes",
                  registro, unsigned(recibidos), cantidad);
    return false;
  }
  for (uint8_t i = 0; i < cantidad; i++) datos[i] = Wire.read();
  return true;
}

// Una muestra nueva por canal. Orden de salida: C, R, G, B (16 bits).
bool leerRGB(uint8_t canal, uint16_t *datos) {
  if (!seleccionarCanalTCA(canal)) {
    Serial.print("ERROR: no se pudo seleccionar el canal del mux 0x70");
    return false;
  }

  Wire.beginTransmission(direccionRGB);
  const uint8_t error = Wire.endTransmission();
  if (error != 0) {
    Serial.printf("ERROR: sensor 0x29 no responde; codigo I2C=%u", error);
    return false;
  }

  uint8_t id;
  if (!leerRegistrosRGB(0x12, &id, 1)) return false;
  // Mismos IDs compatibles que admite la biblioteca Adafruit TCS34725.
  if (id != 0x44 && id != 0x4D && id != 0x10) {
    Serial.printf("ERROR: ID no compatible 0x%02X; esperados 0x44, 0x4D o 0x10", id);
    return false;
  }
  if (!escribirRegistroRGB(0x00, 0x00) ||              // ENABLE: detener conversiones.
      !escribirRegistroRGB(0x01, 0xC0) ||              // ATIME: 64 ciclos = 153,6 ms nominales.
      !escribirRegistroRGB(0x0F, 0x00) ||              // CONTROL: ganancia fija 1x.
      !escribirRegistroRGB(0x00, 0x01)) return false;  // PON.
  delay(3);
  if (!escribirRegistroRGB(0x00, 0x03)) return false;  // PON + AEN.

  const unsigned long inicio = millis();
  // Margen para arranque y tolerancia del reloj: no aceptar una muestra anterior.
  delay(180);
  uint8_t estado;
  do {
    if (millis() - inicio >= 1000) {
      Serial.print("ERROR: tiempo agotado esperando conversion (1000 ms)");
      return false;
    }
    if (!leerRegistrosRGB(0x13, &estado, 1)) return false;
    if (estado & 0x01) break;  // AVALID: conversion terminada.
    delay(2);
  } while (true);

  // Deshabilitar el ADC antes de recuperar los ocho bytes C/R/G/B.
  if (!escribirRegistroRGB(0x00, 0x01)) return false;
  uint8_t bytes[8];
  if (!leerRegistrosRGB(0x14, bytes, 8)) return false;
  for (uint8_t i = 0; i < 4; i++) {
    datos[i] = uint16_t(bytes[2 * i]) | (uint16_t(bytes[2 * i + 1]) << 8);
  }
  return true;
}

// Criterio provisional obtenido de las muestras: comparar proporciones,
// no intensidades absolutas. El verde mas oscuro queda cerca del negro.
const char *detectarVerdeRGB(const uint16_t *datos) {
  const uint32_t c = datos[0], r = datos[1], g = datos[2], b = datos[3];
  if (c == 0 || c == 65535 || r == 65535 || g == 65535 || b == 65535) {
    return "INDETERMINADO";  // Sin luz en C o algun canal saturado.
  }

  // G/C >= 43,5 %, G/R >= 1,50 y G/B >= 1,40.
  // Multiplicar en 32 bits evita divisiones y desbordamientos.
  const bool verde = g * 1000 >= c * 435 && g * 2 >= r * 3 && g * 5 >= b * 7;
  return verde ? "SI" : "NO";
}

// Una llamada = una lectura de cada lado, sin esperar el boton.
// Tras leer ambos lados, realizar un solo giro segun el verde detectado.
// Devuelve true solo si ambos sensores dieron una lectura valida sin verde.
bool lecturaRGB() {
  const uint8_t canales[] = { canalRGBDerecha, canalRGBIzquierda };
  bool verde[2] = { false, false };  // [0] derecha; [1] izquierda.
  bool coloresValidos = true;
  for (uint8_t i = 0; i < 2; i++) {
    Serial.print(i == 0 ? "DERECHA (canal 6): " : "IZQUIERDA (canal 7): ");
    uint16_t datos[4];
    bool lecturaValida = leerRGB(canales[i], datos);
    // Apagar solo si se pudo leer.
    if (lecturaValida) lecturaValida = escribirRegistroRGB(0x00, 0x00);
    apagarCanalesTCA();

    if (!lecturaValida) {
      coloresValidos = false;
      Serial.println();
      continue;
    }
    const char *color = detectarVerdeRGB(datos);
    verde[i] = color[0] == 'S';                   // "SI".
    if (color[0] == 'I') coloresValidos = false;  // "INDETERMINADO".
    Serial.print("R=");
    Serial.print(datos[1]);
    Serial.print(" G=");
    Serial.print(datos[2]);
    Serial.print(" B=");
    Serial.print(datos[3]);
    Serial.print(" C=");
    Serial.print(datos[0]);
    Serial.print(" | VERDE=");
    Serial.println(color);
  }

  // Giros con giroscopio; ambos verdes tienen prioridad sobre un solo lado.
  if (coloresValidos) {
    if (verde[0] && verde[1]) girarDerecha(180);
    else if (verde[0]) {
      Motor(40, 40);
      delay(600);
      girarCrudo(1);
      delay(333);
      giroWhile(1);
    } 
    else if (verde[1]) {
      Motor(40, 40);
      delay(600);
      girarCrudo(0);
      delay(333);
      giroWhile(0);
    }
  }
  return coloresValidos && !verde[0] && !verde[1];
}
