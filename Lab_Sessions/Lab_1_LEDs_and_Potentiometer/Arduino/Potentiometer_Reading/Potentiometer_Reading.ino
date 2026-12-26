double value;
double r1;
void setup() {
  Serial.begin(9600);
  pinMode (A5, INPUT);
}
void loop() {
  value=analogRead (A5);
  r1=map(value,0,1023,0,100000);
  Serial.print(" panj o vasati: ");
  Serial.print(r1/1000);
  Serial.print(" sefr o vasati: ");
  Serial.println((100000-r1)/1000);
  delay(1000);
}