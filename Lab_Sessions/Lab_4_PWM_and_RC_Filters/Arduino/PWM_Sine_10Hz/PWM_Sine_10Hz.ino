#include <TimerOne.h>

#define pin 3
#define pinAnalog A1
#define f 10
#define Ts 1000 //fs=1000 Hz
const float pi=3.1415;
int s;

void setup() {
  TCCR2B = TCCR2B & B11111000 | B00000001;
  Timer1.initialize(Ts);
  Timer1.attachInterrupt(sample);
  Serial.begin(9600);
}

void loop() {
  //Serial.println(s);
  Serial.println(analogRead(A1));

}
void sample(){
  s=sin(2*pi*f*millis()/Ts)*(255/2)+(255/2);
  analogWrite(pin,s);

}
