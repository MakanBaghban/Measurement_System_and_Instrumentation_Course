#define pin 3
#define pinAnalog A1

void setup() {
  Serial.begin(9600);
  pinMode(A1,INPUT);
  pinMode(3,OUTPUT);
  analogWrite(3,127);
}

void loop() {
  Serial.println(analogRead(A1));

}
