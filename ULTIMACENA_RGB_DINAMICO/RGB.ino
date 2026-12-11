const uint8_t direccionRGB = 0x29;
const uint8_t integracionRGB = 0xD6;    // ATIME, 100,8 ms.
const uint8_t canalesRGB[] = { 4, 3 };  // Derecha, izquierda.
bool rgbActivo[2];

bool escribirRegistroRGB(uint8_t registro, uint8_t valor) {
  Wire.beginTransmission(direccionRGB);
  Wire.write(0x80 | registro);
  Wire.write(valor);
  return Wire.endTransmission() == 0;
}

bool leerRegistrosRGB(uint8_t registro, uint8_t *datos, uint8_t cantidad) {
  Wire.beginTransmission(direccionRGB);
  Wire.write(0xA0 | registro);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(direccionRGB, cantidad) != cantidad) return false;
  for (uint8_t i = 0; i < cantidad; i++) datos[i] = Wire.read();
  return true;
}

bool iniciarRGB(uint8_t canal) {
  uint8_t id;
  if (!seleccionarCanalTCA(canal) || !leerRegistrosRGB(0x12, &id, 1)) return false;
  if (id != 0x44 && id != 0x4D && id != 0x10) return false;
  if (!escribirRegistroRGB(0x00, 0x00) || !escribirRegistroRGB(0x01, integracionRGB) || !escribirRegistroRGB(0x0F, 0x00) ||  // Ganancia 1x.
      !escribirRegistroRGB(0x00, 0x01)) return false;
  delay(3);
  return escribirRegistroRGB(0x00, 0x03);  // Conversion continua.
}

void inicializarRGB() {
  for (uint8_t i = 0; i < 2; i++) {
    rgbActivo[i] = iniciarRGB(canalesRGB[i]);
    if (!rgbActivo[i]) Serial.printf("ERROR: RGB canal %u\n", unsigned(canalesRGB[i]));
  }
  apagarCanalesTCA();
}

bool leerRGB(uint8_t canal, uint16_t *datos) {
  uint8_t bytes[9];  // Estado y datos C, R, G, B.
  if (!seleccionarCanalTCA(canal) || !leerRegistrosRGB(0x13, bytes, 9) || !(bytes[0] & 0x01)) return false;
  for (uint8_t i = 0; i < 4; i++) {
    datos[i] = uint16_t(bytes[2 * i + 1]) | (uint16_t(bytes[2 * i + 2]) << 8);
  }
  return true;
}

// Criterio provisional obtenido de las muestras: comparar proporciones,
// no intensidades absolutas. El verde mas oscuro queda cerca del negro.
const int detectarVerdeRGB(const uint16_t *datos) {
  const uint32_t c = datos[0], r = datos[1], g = datos[2], b = datos[3];
  const uint32_t saturacion = min(65535u, (256u - integracionRGB) * 1024u);
  if (c == 0 || c >= saturacion || r >= saturacion || g >= saturacion || b >= saturacion) {
    return -1;  // Sin luz en C o algun canal saturado.
  }

  // G/C >= 43,5 %, G/R >= 1,50 y G/B >= 1,40.
  // Multiplicar en 32 bits evita divisiones y desbordamientos.
  const bool verde = g * 1000 >= c * 435 && g * 2 >= r * 3 && g * 5 >= b * 7;
  return verde ? 1 : 0;
}

bool lecturaRGB(bool *verde) {
  static bool verdeAnterior[2];
  bool coloresValidos = true;
  for (uint8_t i = 0; i < 2; i++) {
    uint16_t datos[4];
    if (!rgbActivo[i] || !leerRGB(canalesRGB[i], datos)) {
      coloresValidos = false;
      continue;
    }
    const int color = detectarVerdeRGB(datos);
    verde[i] = color > 0;
    if (color == -1) coloresValidos = false;
  }
  apagarCanalesTCA();
  if (!coloresValidos) return false;

  const bool girar = (verde[0] && !verdeAnterior[0]) || (verde[1] && !verdeAnterior[1]);
  verdeAnterior[0] = verde[0];
  verdeAnterior[1] = verde[1];
  return girar;
}
