void led (int blinks) {
  int cant = 0;
  while (cant < blinks) {
    digitalWrite(LED, HIGH);
    delay(200);
    digitalWrite(LED, LOW);
    delay(200);
    cant++;
  }
}
