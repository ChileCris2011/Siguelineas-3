bool detectarVerde() {
  bool verde[2] = { false, false };  // [0] Derecha, [1] Izquierda.

  if (lecturaRGB(verde)) {
    if (!verdePendiente[0] && !verdePendiente[1]) {
      Motor(40, 40);
      inicioVerde = millis();
    }
    verdePendiente[0] |= verde[0];
    verdePendiente[1] |= verde[1];
  }

  if (verdePendiente[0] || verdePendiente[1]) {
    if (millis() - inicioVerde < avanceVerde) return true;
    digitalWrite(LED, HIGH);
    delay(1500);  // Avance adicional sin leer RGB.
    Motor(0, 0);
    if (verdePendiente[0] && verdePendiente[1]) {
      giroSal(1);
      delay(100);
      Motor(0, 0);
      delay(200);
      giroWhile(1);
      Motor(0, 0);
      delay(200);
      giroSal(1);
      delay(100);
      Motor(0, 0);
      delay(200);
      giroWhile(1);
    } else if (verdePendiente[0]) {
      giroSal(1);
      delay(100);
      Motor(0, 0);
      delay(200);
      giroWhile(1);
    } else if (verdePendiente[1]) {
      giroSal(0);
      delay(100);
      Motor(0, 0);
      delay(200);
      giroWhile(0);
    };

    retroceder();

    verdePendiente[0] = false;
    verdePendiente[1] = false;
    digitalWrite(LED, LOW);

    inicioVerde = 0;
    return true;
  }

  return inicioVerde != 0;
}