// CircuitCore v0.5 bench test | Arduino Uno R3 | Serial Monitor 115200
// Existing N1/N2 fixture ONLY: each node has a 10k drive resistor,
// 10k pull-down and 1k ADC sense resistor. No external power.
// Single ordinary two-lead LED on small board E10/E15. No other parts.
// Unplug USB before changing parts. No dashboard connection required.
#include <Arduino.h>
const int driveA = 2, driveB = 3;
const float referenceV = 5.0f;  // nominal USB-powered Uno ADC reference

int samplePin(int pin) {
  analogRead(pin);
  long sum = 0;
  for (int i = 0; i < 16; ++i) sum += analogRead(pin);
  return (sum + 8) / 16;
}

void setup() {
  digitalWrite(driveA, LOW);
  digitalWrite(driveB, LOW);
  pinMode(driveA, OUTPUT);
  pinMode(driveB, OUTPUT);
  Serial.begin(115200);
  Serial.println(F("CircuitCore v0.5 | LED test | ADC pairs are E10,E15"));
}

void loop() {
  // Short pulses with a zero-drive interval between directions.
  digitalWrite(driveA, HIGH);
  delay(12);
  int a = samplePin(A0), b = samplePin(A1);
  digitalWrite(driveA, LOW);
  delay(25);
  digitalWrite(driveB, HIGH);
  delay(12);
  int c = samplePin(A0), d = samplePin(A1);
  digitalWrite(driveB, LOW);

  Serial.print(F("D2=")); Serial.print(a); Serial.print(','); Serial.print(b);
  Serial.print(F(" | D3=")); Serial.print(c); Serial.print(','); Serial.print(d);
  Serial.print(F(" | "));
  // Receiver rises only in the conducting direction. Provisional cutoffs.
  bool valid = a+b>=450 && a+b<=570 && c+d>=450 && c+d<=570 &&
               a+5>=b && d+5>=c;
  bool forward = b>=12 && c<=5;
  bool reverse = c>=12 && b<=5;
  if (!valid) Serial.println(F("CHECK FIXTURE"));
  else if (forward || reverse) {
    int difference = forward ? a-b : d-c;
    float vf = difference * referenceV / 1023.0f;
    if (vf < 0.15f) Serial.println(F("UNCERTAIN"));
    else {
      Serial.print(F("ONE-WAY | "));
      if (forward) Serial.print(F("Anode E10 | Cathode E15"));
      else Serial.print(F("Anode E15 | Cathode E10"));
      Serial.print(F(" | Vf ~ ")); Serial.print(vf, 2); Serial.println(F(" V"));
    }
  } else if (b<=5 && c<=5) Serial.println(F("NO RESPONSE | open or insufficient test voltage"));
  else if (b>=12 && c>=12) Serial.println(F("BOTH DIRECTIONS"));
  else Serial.println(F("UNCERTAIN"));
  delay(950);
}
