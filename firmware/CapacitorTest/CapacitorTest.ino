const int drive1 = 2;
const int drive2 = 3;
const int sense = A1;

const float R_eff = 10000.0;

void setup() {
  Serial.begin(115200);

  pinMode(drive1, OUTPUT);
  pinMode(drive2, OUTPUT);

  digitalWrite(drive1, HIGH);
  digitalWrite(drive2, HIGH);

  Serial.println("CircuitCore V0.4");
  Serial.println("Improved Capacitor Test");
}

void loop() {
  digitalWrite(drive2, HIGH);
  delay(200);

  int baseline = analogRead(sense);

  digitalWrite(drive2, LOW);

  unsigned long t1 = micros();
  int v1 = analogRead(sense);

  unsigned long t2;
  int v2;

  do {
    t2 = micros();
    v2 = analogRead(sense);
  } while (v2 > v1 * 0.35 && t2 - t1 < 100000UL);

  digitalWrite(drive2, HIGH);

  unsigned long elapsed = t2 - t1;

  if (baseline < 450 || baseline > 570 ||
      v1 < 50 || v2 < 5 || v2 >= v1 ||
      elapsed >= 100000UL) {

    Serial.println("OUT OF RANGE OR CHECK WIRING");

  } else {

    float capacitance =
      elapsed / (R_eff * log((float)v1 / v2));

    Serial.print("Baseline: ");
    Serial.print(baseline);

    Serial.print(" | V1: ");
    Serial.print(v1);

    Serial.print(" | V2: ");
    Serial.print(v2);

    Serial.print(" | Time: ");
    Serial.print(elapsed);

    Serial.print(" us | Capacitance: ");
    Serial.print(capacitance * 1000.0, 2);

    Serial.println(" nF");
  }

  delay(1000);
}