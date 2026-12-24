// CircuitCore v0.4 | Uno R3 | standalone two-terminal test
// Use only the existing protected N1/N2 fixture (10k drive and 10k
// pulldown per node). One loose resistor or uncharged nonpolar capacitor
// across E10 and E15, or empty. No other power or components on test strips.
// Disconnect USB before changing parts. Close Serial Monitor before connecting the dashboard.
#include <Arduino.h>
#include <math.h>

const int D_A = 2, D_B = 3;
const float R_DIFF = 10000.0f;

int meanADC(int pin) {
  analogRead(pin);
  long sum = 0;
  for (int i = 0; i < 16; ++i) sum += analogRead(pin);
  return (sum + 8) / 16;
}

void setup() {
  Serial.begin(115200);
  pinMode(D_A, OUTPUT);
  pinMode(D_B, OUTPUT);
  digitalWrite(D_A, HIGH);
  digitalWrite(D_B, HIGH);
  Serial.println(F("CircuitCore v0.4 | AutoIdentify | N1-N2"));
}

void loop() {
  // Equalize, then capture the same A1 decay used by CapacitorTest.
  delay(200);
  int baseA = meanADC(A0);
  int baseB = meanADC(A1);
  digitalWrite(D_B, LOW);
  unsigned long t1 = micros();
  int v1 = analogRead(A1);
  unsigned long t2;
  int v2;
  do {
    t2 = micros();
    v2 = analogRead(A1);
  } while (v2 > v1 * 0.35 && t2 - t1 < 100000UL);
  unsigned long dt = t2 - t1;

  // Wait for the DC level even if the decay test timed out.
  delay(180);
  int b = meanADC(A1);
  int a = meanADC(A0);
  digitalWrite(D_B, HIGH);

  bool baselineOK = baseA >= 450 && baseA <= 570 &&
                    baseB >= 450 && baseB <= 570;
  if (!baselineOK || abs(a + b - baseA) > 30) {
    Serial.print(F("UNCERTAIN | check fixture"));
  } else if (b >= 40 && a > b && abs(v1 - b) <= 12) {
    // At DC, B has two 10k paths to ground in parallel.
    float ohms = (R_DIFF / 2) * (a - b) / b;
    if (ohms >= 800 && ohms <= 50000) {
      Serial.print(F("RESISTOR | "));
      Serial.print(ohms / 1000, 2);
      Serial.print(F(" kOhm"));
    } else {
      Serial.print(F("UNCERTAIN | resistance outside test range"));
    }
  } else if (b <= 5 && v1 >= 50 && v1 <= 320 &&
             v2 >= 5 && v2 < v1 && dt > 0 && dt < 100000UL) {
    float nF = 1000.0f * dt / (R_DIFF * log((float)v1 / v2));
    Serial.print(F("CAPACITOR | "));
    Serial.print(nF, 2);
    Serial.print(F(" nF"));
  } else if (b <= 5 && v1 <= 8 && v2 <= 8) {
    Serial.print(F("EMPTY | no measurable response"));
  } else {
    Serial.print(F("UNCERTAIN | check part or wiring"));
  }
  Serial.print(F(" | A=")); Serial.print(a);
  Serial.print(F(" B=")); Serial.print(b);
  Serial.print(F(" V1=")); Serial.print(v1);
  Serial.print(F(" V2=")); Serial.println(v2);
  delay(500);
}
