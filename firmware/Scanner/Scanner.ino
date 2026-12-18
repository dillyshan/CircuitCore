// CircuitCore V0.2
// Four-node electrical scanner

const int drivePins[] = {2, 3, 4, 5};
const int sensePins[] = {A0, A1, A2, A3};

const int nodes = 4;
int readings[4][4];

void releaseAll() {
  for (int i = 0; i < nodes; i++) {
    digitalWrite(drivePins[i], LOW);
    pinMode(drivePins[i], INPUT);
  }
}

int averageADC(int pin) {
  long total = 0;

  analogRead(pin);

  for (int i = 0; i < 16; i++) {
    total += analogRead(pin);
  }

  return (total + 8) / 16;
}

void setup() {
  Serial.begin(115200);
  releaseAll();

  Serial.println("CircuitCore V0.2");
}

void loop() {

  for (int i = 0; i < nodes; i++) {

    releaseAll();

    pinMode(drivePins[i], OUTPUT);
    digitalWrite(drivePins[i], HIGH);

    delay(5);

    for (int j = 0; j < nodes; j++) {
      readings[i][j] = averageADC(sensePins[j]);
    }

    releaseAll();
  }

  Serial.println("---------------------------");
  Serial.println("DRIVE\tN1\tN2\tN3\tN4");

  for (int i = 0; i < nodes; i++) {

    Serial.print("D");
    Serial.print(drivePins[i]);
    Serial.print("\t");

    for (int j = 0; j < nodes; j++) {
      Serial.print(readings[i][j]);
      Serial.print("\t");
    }

    Serial.println();
  }

  delay(1000);
}