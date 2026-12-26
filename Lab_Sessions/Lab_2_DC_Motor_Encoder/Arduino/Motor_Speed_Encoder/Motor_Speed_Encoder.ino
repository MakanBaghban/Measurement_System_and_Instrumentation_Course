#include<TimerOne.h>
int ENA = 5;
int in1 = 1;
int in2 = 0;
const byte interruptPin = 2;
volatile int count = 0;
volatile int rev = 0;
volatile bool timerTriggered = false;
void setup() {
  Serial.begin(9600);
  pinMode(ENA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(interruptPin, INPUT_PULLUP);
  digitalWrite(ENA, HIGH);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  attachInterrupt(digitalPinToInterrupt(interruptPin),Counter,CHANGE);
  Timer1.initialize(100000);
  Timer1.attachInterrupt(printFun);

}

void loop() {
  
  Serial.print("Velocity: ");
  Serial.println(rev);

}
void Counter(){
 count++;
}
void printFun(void){
  rev = 60*(count/2)/20;
  count = 0;
}
