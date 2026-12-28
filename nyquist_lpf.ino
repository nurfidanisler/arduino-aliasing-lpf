int v[403];  // raw samples

void setup() {
  Serial.begin(115200);
  analogReference(INTERNAL);                      // 1.1 V reference
  for (int i = 0; i < 20; i++) analogRead(A0);    // discard first readings
}

// Amplitude at 1000 Hz after decimating to 4000 Hz
float measure(bool useFilter) {
  float s1 = 0, s2 = 0;
  for (int i = 0; i < 400; i += 2) {
    float x = v[i+2];
    if (useFilter) x = (v[i] + 4.0*v[i+1] + 6.0*v[i+2] + 4.0*v[i+3] + v[i+4]) / 16.0;
    float s0 = x - s2;  // Goertzel step (coefficient is 0 at fs/4)
    s2 = s1;
    s1 = s0;
  }
  return 2 * sqrt(s1*s1 + s2*s2) / 200;
}

void loop() {
  unsigned long t = micros();
  for (int i = 0; i < 403; i++) {
    while (micros() - t < 125);  // 8000 Hz sampling
    t += 125;
    v[i] = analogRead(A0);
  }
  Serial.print("unfiltered: ");
  Serial.print(measure(false));
  Serial.print("   filtered: ");
  Serial.println(measure(true));
  delay(500);
}
