// CircuitCore v0.1 | Two-node scanner
// Uno R3. Passive two-node fixture only. See hardware/first-test.md.
const byte leftDrive = 2, rightDrive = 3;

void releaseDrive(byte pin) {
  digitalWrite(pin, LOW);
  pinMode(pin, INPUT); // internal pull-up disabled
}

int averageADC(byte pin) {
  analogRead(pin); // discard first conversion after channel change
  int total = 0;
  for (byte i = 0; i < 8; ++i) total += analogRead(pin);
  return (total + 4) / 8;
}

void measure(byte drive, int &n1, int &n2) {
  pinMode(drive, OUTPUT);
  digitalWrite(drive, HIGH);
  delay(5);
  n1 = averageADC(A0);
  n2 = averageADC(A1);
  releaseDrive(drive);
}

void setup() {
  releaseDrive(leftDrive);
  releaseDrive(rightDrive);
  Serial.begin(115200);
  Serial.println("D2_N1,D2_N2,D3_N1,D3_N2,result");
}

void loop() {
  int a, b, c, d;
  measure(leftDrive, a, b);
  measure(rightDrive, c, d);
  Serial.print(a); Serial.print(',');
  Serial.print(b); Serial.print(',');
  Serial.print(c); Serial.print(',');
  Serial.print(d); Serial.print(',');
  // KCL predicts twice the driven count plus the received count near 1024.
  if (abs(2*a+b-1024)>85 || abs(2*d+c-1024)>85 ||
      abs(a-d)>35 || abs(b-c)>35 || b>a+10 || c>d+10) {
    Serial.println("CHECK WIRING");
  } else if (b<10 && c<10) {
    Serial.println("OPEN OR DISCONNECTED");
  } else if (b<10 || c<10) {
    Serial.println("UNCERTAIN");
  } else if (abs(a-b)<10 && abs(d-c)<10) {
    Serial.println("LOW RESISTANCE");
  } else {
    float forward = 10000.0f * (a-b) / b;
    float reverse = 10000.0f * (d-c) / c;
    if (forward<=0 || reverse<=0 ||
        abs(forward-reverse)>0.1f*(forward+reverse)) {
      Serial.println("UNCERTAIN");
    } else {
      Serial.print((forward+reverse)/2, 0);
      Serial.println(" ohms estimated");
    }
  }
  delay(500);
}
