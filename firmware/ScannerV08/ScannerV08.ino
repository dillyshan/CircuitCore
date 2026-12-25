// CircuitCore v0.8 bench scanner | Arduino Uno R3 | 115200 baud
// USB only. Unplug before rewiring. First test with empty white board.
// D2-D5 via 10k, D6-D7 via 5.1k. Each node has a matching pull-down.
// Sense through 1k to A0-A5. Use only unpowered resistor networks.
// Each row drives one output HIGH and holds the other five LOW.
#include <Arduino.h>
const byte drivePins[6]={2,3,4,5,6,7};
const byte sensePins[6]={A0,A1,A2,A3,A4,A5};
int counts[6][6];

void setup(){
  for(byte p:drivePins){
    digitalWrite(p,LOW);
    pinMode(p,OUTPUT);
  }
  Serial.begin(115200);
  Serial.println(F("CircuitCore v0.8 | six-node ADC scanner"));
}

void loop(){
  for(byte i=0;i<6;i++){
    digitalWrite(drivePins[i],HIGH);
    delay(5);
    for(byte j=0;j<6;j++){
      analogRead(sensePins[j]); // discard after switching channels
      int sum=0;
      for(byte n=0;n<16;n++) sum+=analogRead(sensePins[j]);
      counts[i][j]=(sum+8)/16;
    }
    digitalWrite(drivePins[i],LOW);
    delay(2);
  }
  Serial.println(F("DRIVE\tN1\tN2\tN3\tN4\tN5\tN6"));
  for(byte i=0;i<6;i++){
    Serial.print('D');
    Serial.print(drivePins[i]);
    for(byte j=0;j<6;j++){
      Serial.print('\t');
      Serial.print(counts[i][j]);
    }
    Serial.println();
  }
  Serial.println();
  delay(900);
}
