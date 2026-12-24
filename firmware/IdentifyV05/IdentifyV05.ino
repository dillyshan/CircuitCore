// CircuitCore v0.5 bench prototype. Uno R3, Serial Monitor 115200.
// Use the existing protected fixture only: each node has a 10k drive,
// 10k pull-down and 1k sense resistor. USB only. Unplug before any swap.
// E10/E15: empty or ONE loose resistor, uncharged nonpolar ceramic capacitor
// or ordinary two-lead indicator LED. No external connections or supplies.
#include <Arduino.h>
#include <math.h>
const int leftDrive = 2, rightDrive = 3;

int averagePin(int pin) {
  analogRead(pin);
  long sum = 0;
  for (int i=0; i<16; i++) sum += analogRead(pin);
  return (sum+8)/16;
}

void pairOut(int a, int b) {
  Serial.print(a); Serial.print(','); Serial.print(b);
}

void setup() {
  digitalWrite(leftDrive,LOW);
  digitalWrite(rightDrive,LOW);
  pinMode(leftDrive,OUTPUT);
  pinMode(rightDrive,OUTPUT);
  Serial.begin(115200);
  Serial.println(F("CircuitCore v0.5 | pairs in E10,E15 order | raw ADC"));
}

void loop() {
  // Reference point with both drivers low. Never assume the part is absent.
  delay(180);
  int za=averagePin(A0), zb=averagePin(A1);
  digitalWrite(leftDrive,HIGH);
  digitalWrite(rightDrive,HIGH);
  delay(180);
  int hiA=averagePin(A0)-za, hiB=averagePin(A1)-zb;

  // Acquire the first transient on A1 without changing the ADC channel.
  digitalWrite(rightDrive,LOW);
  unsigned long start=micros();
  int first=analogRead(A1)-zb;
  int last;
  unsigned long dt;
  do {
    dt=micros()-start;
    last=analogRead(A1)-zb;
  } while (last>0.35f*first && dt<100000UL);

  // DC checks in both directions, after the 105M has had time to settle.
  delay(180);
  int b=averagePin(A1)-zb, a=averagePin(A0)-za;
  digitalWrite(leftDrive,LOW);
  delay(180);
  digitalWrite(rightDrive,HIGH);
  delay(180);
  int c=averagePin(A0)-za, d=averagePin(A1)-zb;
  digitalWrite(rightDrive,LOW);

  Serial.print(F("LOW=")); pairOut(za,zb);
  Serial.print(F(" D2=")); pairOut(a+za,b+zb);
  Serial.print(F(" D3=")); pairOut(c+za,d+zb);
  Serial.print(F(" V1,V2=")); pairOut(first+zb,last+zb);
  Serial.print(F(" | "));
  // Provisional thresholds, in counts above each pin's LOW reference.
  bool ok=za<=12 && zb<=12 && hiA>=450 && hiA<=570 && hiB>=450 && hiB<=570 &&
    abs(a+b-hiA)<=30 && abs(c+d-hiB)<=30 && b>=-5 && c>=-5 && a+5>=b && d+5>=c;
  if (!ok) {
    Serial.println(F("UNCERTAIN - check fixture"));
  } else if ((b>=12 && c<=5) || (c>=12 && b<=5)) {
    bool fwd=b>=12;
    float vf=(fwd ? a-b : d-c)*5.0f/1023.0f;
    if (vf<0.15f) Serial.println(F("UNCERTAIN - low drop"));
    else {
      Serial.print(F("DIODE-LIKE | "));
      if (fwd) Serial.print(F("Anode E10 | Cathode E15"));
      else Serial.print(F("Anode E15 | Cathode E10"));
      Serial.print(F(" | Vf ~ ")); Serial.print(vf,2); Serial.println(F(" V"));
    }
  } else if (b>=40 && c>=40 && abs(b-c)<=15 && abs(first-b)<=15) {
    float k=2.5f*((float)(a-b)/b+(float)(d-c)/c);
    if (k>=0.8f && k<=50.0f) {
      Serial.print(F("RESISTOR | ")); Serial.print(k,2); Serial.println(F(" kOhm"));
    } else Serial.println(F("UNCERTAIN - resistance outside range"));
  } else if (b<=5 && c<=5) {
    if (first>=50 && first<=320 && last>=5 && last<first && dt>0 && dt<100000UL) {
      float nf=dt/(10.0f*log((float)first/last));
      Serial.print(F("CAPACITOR | ")); Serial.print(nf,2); Serial.println(F(" nF"));
    } else if (abs(first)<=8 && abs(last)<=8) {
      Serial.println(F("EMPTY | no measurable response"));
    } else Serial.println(F("UNCERTAIN - transient"));
  } else if (b<12 && c<12) {
    Serial.println(F("UNCERTAIN - weak response"));
  } else Serial.println(F("UNCERTAIN - mixed response"));
  delay(250);
}
