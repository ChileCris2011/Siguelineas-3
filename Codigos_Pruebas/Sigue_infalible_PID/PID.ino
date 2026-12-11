

void PID(uint16_t position) {
  int error = position - 3500;
  integral += error;
  int derivative = error - lastError;
  int output = (Kp * error) + (Ki * integral) + (Kd * derivative);
  lastError = error;

  int vIzq = constrain(80 + output, -126, 180);
  int vDer = constrain(81 - output, -126, 180);
  Motor(vIzq, vDer);
}