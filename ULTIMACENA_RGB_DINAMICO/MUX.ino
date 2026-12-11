// Multiplexor compartido por los RGB de los canales 3 y 4.
const uint8_t direccionMultiplexor = 0x70;

// Selecciona solamente un canal del multiplexor.
bool seleccionarCanalTCA(uint8_t canal) {
  Wire.beginTransmission(direccionMultiplexor);
  Wire.write(1 << canal);
  return Wire.endTransmission() == 0;
}

// Los dos RGB usan 0x29: desconectar todos los canales al terminar.
void apagarCanalesTCA() {
  Wire.beginTransmission(direccionMultiplexor);
  Wire.write(0);
  Wire.endTransmission();
}
