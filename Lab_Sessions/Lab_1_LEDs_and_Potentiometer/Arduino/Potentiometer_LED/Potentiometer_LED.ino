double value;
double r1;

void setup() {
  Serial.begin(9600);
  pinMode (A5, INPUT);
  pinMode(3, OUTPUT);
}

void loop() {
  value=analogRead (A5);
  r1=map(value,0,1023,0,255);
  analogWrite(3,r1);
}