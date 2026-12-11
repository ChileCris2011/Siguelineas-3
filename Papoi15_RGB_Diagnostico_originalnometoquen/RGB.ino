const uint8_t direccionRGB = 0x29;
const uint8_t integracionRGB = 0xEB;  // ATIME, 50,4 ms.
// Margen para que el sensor complete otra conversión antes de confirmar.
const unsigned long intervaloConfirmacionVerde = 60;
const unsigned long limiteConfirmacionVerde = 2 * intervaloConfirmacionVerde;
const uint8_t canalesRGB[] = { 4, 3 };  // Derecha, izquierda.
// Mínimo provisional de luz total por sensor, en cuentas del canal claro.
const uint16_t minimoClaroVerde[] = { 24, 24 };
const uint16_t minimoVerdePorMil[] = { 435, 457 };  // G/C en milésimas. Derecha, izquierda.
const unsigned long ventanaLecturaVerde = 150;
const unsigned long duracionAvanceVerde = 1200;
const int pwmAvanceVerde = 50;
bool rgbActivo[2];

struct MuestraRGB {
  unsigned long instante;
  uint16_t cuentas[4];
};

struct RegistroVerde {
  bool enConfirmacion;
  bool hayConfirmacionNueva;
  MuestraRGB primera;
  MuestraRGB segunda;
};

static RegistroVerde registrosVerde[2];
static MuestraRGB muestrasRGB[2];
static bool hayMuestraRGB[2];
static unsigned long instanteCapturaRGB;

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
  Serial.printf("Diagnostico RGB activo. G/C por mil: derecha=%u izquierda=%u | avance=%lu ms\n",
                unsigned(minimoVerdePorMil[0]), unsigned(minimoVerdePorMil[1]), duracionAvanceVerde);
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

// Lee la última conversión de cada sensor sin modificar el detector de verde.
void capturarLecturasRGB() {
  instanteCapturaRGB = millis();
  for (uint8_t i = 0; i < 2; i++) {
    hayMuestraRGB[i] = rgbActivo[i] && leerRGB(canalesRGB[i], muestrasRGB[i].cuentas);
    if (hayMuestraRGB[i]) {
      muestrasRGB[i].instante = millis();
    }
  }
  apagarCanalesTCA();
}

void imprimirLecturasRGB(const char *evento) {
  // Cada fila admite cuatro cuentas de hasta cinco dígitos, sus comas y el fin de cadena.
  char texto[2][24];
  for (uint8_t i = 0; i < 2; i++) {
    const uint16_t *datos = muestrasRGB[i].cuentas;
    if (hayMuestraRGB[i]) {
      snprintf(texto[i], sizeof(texto[i]), "%u,%u,%u,%u",
               unsigned(datos[0]), unsigned(datos[1]), unsigned(datos[2]), unsigned(datos[3]));
    } else {
      snprintf(texto[i], sizeof(texto[i]), "SIN DATO");
    }
  }

  Serial.printf("RGB %s t=%lu ms C,R,G,B derecha=%s izquierda=%s\n",
                evento, instanteCapturaRGB, texto[0], texto[1]);
}

// Criterio provisional obtenido de las muestras: comparar proporciones,
// no intensidades absolutas. El verde mas oscuro queda cerca del negro.
const char *detectarVerdeRGB(const uint16_t *datos, uint16_t verdePorMil) {
  const uint32_t c = datos[0], r = datos[1], g = datos[2], b = datos[3];
  const uint32_t saturacion = min(65535u, (256u - integracionRGB) * 1024u);
  if (c == 0 || c >= saturacion || r >= saturacion || g >= saturacion || b >= saturacion) {
    return "INDETERMINADO";  // Sin luz en C o algun canal saturado.
  }

  // G/C depende del sensor. G/R >= 1,50 y G/B >= 1,40.
  // Multiplicar en 32 bits evita divisiones y desbordamientos.
  const bool verde = g * 1000 >= c * verdePorMil && g * 2 >= r * 3 && g * 5 >= b * 7;
  return verde ? "SI" : "NO";
}

bool confirmarLecturaVerde(uint8_t sensor, bool verdeCandidato,
                           unsigned long tiempoLectura, const uint16_t *datos) {
  RegistroVerde &registro = registrosVerde[sensor];
  if (!verdeCandidato) {
    registro.enConfirmacion = false;
    return false;
  }

  const unsigned long transcurrido = tiempoLectura - registro.primera.instante;
  const MuestraRGB actual = { tiempoLectura, { datos[0], datos[1], datos[2], datos[3] } };
  if (!registro.enConfirmacion || transcurrido >= limiteConfirmacionVerde) {
    registro.enConfirmacion = true;
    registro.primera = actual;
    return false;
  }

  if (transcurrido < intervaloConfirmacionVerde) {
    return false;
  }

  registro.enConfirmacion = false;
  registro.segunda = actual;
  registro.hayConfirmacionNueva = true;
  return true;
}

void imprimirConfirmacionesVerde() {
  for (uint8_t i = 0; i < 2; i++) {
    RegistroVerde &registro = registrosVerde[i];
    if (!registro.hayConfirmacionNueva) {
      continue;
    }
    registro.hayConfirmacionNueva = false;

    const uint16_t *primera = registro.primera.cuentas;
    const uint16_t *segunda = registro.segunda.cuentas;
    Serial.printf("VERDE RGB %s t=%lu ms dt=%lu ms C,R,G,B=%u,%u,%u,%u -> %u,%u,%u,%u\n",
                  i == 0 ? "derecha" : "izquierda",
                  registro.segunda.instante, registro.segunda.instante - registro.primera.instante,
                  unsigned(primera[0]), unsigned(primera[1]), unsigned(primera[2]), unsigned(primera[3]),
                  unsigned(segunda[0]), unsigned(segunda[1]), unsigned(segunda[2]), unsigned(segunda[3]));
  }
}

bool lecturaRGB(bool *verde) {
  static bool verdeAnterior[2];
  capturarLecturasRGB();
  bool coloresValidos = true;
  for (uint8_t i = 0; i < 2; i++) {
    if (!hayMuestraRGB[i]) {
      coloresValidos = false;
      continue;
    }
    const uint16_t *datos = muestrasRGB[i].cuentas;
    const char *color = detectarVerdeRGB(datos, minimoVerdePorMil[i]);
    verde[i] = color[0] == 'S' && datos[0] >= minimoClaroVerde[i];
    if (color[0] == 'I') coloresValidos = false;
  }

  bool girar = false;
  for (uint8_t i = 0; i < 2; i++) {
    const bool verdeLeido = coloresValidos && verde[i];
    const MuestraRGB &muestra = muestrasRGB[i];
    const bool nuevoVerde = confirmarLecturaVerde(i, verdeLeido && !verdeAnterior[i],
                                                  muestra.instante, muestra.cuentas);
    verde[i] = verdeLeido && (verdeAnterior[i] || nuevoVerde);
    if (coloresValidos) {
      verdeAnterior[i] = verde[i];
    }
    girar |= nuevoVerde;
  }

  digitalWrite(LED, (verde[0] || verde[1]) ? HIGH : LOW);
  return girar;
}

void girarPorMarcaVerde(const bool *verdePendiente) {
  if (verdePendiente[0] && verdePendiente[1]) {
    giroDerecha(180);
  } else if (verdePendiente[0]) {
    giroDerecha(90);
  } else if (verdePendiente[1]) {
    giroIzquierda(90);
  }
}

bool atenderMarcaVerde() {
  static unsigned long inicioVerde;
  static bool verdePendiente[2];
  bool verde[2] = {};

  if (lecturaRGB(verde)) {
    if (!verdePendiente[0] && !verdePendiente[1]) {
      Motor(pwmAvanceVerde, pwmAvanceVerde);
      inicioVerde = millis();
    }
    verdePendiente[0] |= verde[0];
    verdePendiente[1] |= verde[1];
    imprimirLecturasRGB("VERDE");
    imprimirConfirmacionesVerde();
  }

  if (!verdePendiente[0] && !verdePendiente[1]) {
    return false;
  }

  if (millis() - inicioVerde < ventanaLecturaVerde) {
    return true;
  }

  digitalWrite(LED, LOW);

  esperarLinea(pwmAvanceVerde, pwmAvanceVerde);

  Motor(0, 0);
  if (necesitaLaberinto) {
    girarPorMarcaVerde(verdePendiente);
    const unsigned long tiempoAvance = millis() - inicioVerde;
    retroceder();
    Serial.printf("AVANCE VERDE PWM %d,%d durante %lu ms (configurado %lu ms)\n",
                  pwmAvanceVerde, pwmAvanceVerde, tiempoAvance, duracionAvanceVerde);
  } else {
    VI = verdePendiente[1];
  }

  verdePendiente[0] = false;
  verdePendiente[1] = false;
  return true;
}
