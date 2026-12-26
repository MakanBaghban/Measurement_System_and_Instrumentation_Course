#include <math.h>

float T;
int R1 = 33; //Kiloohms
float Vss = 5;
float Vout;
float R0 = 10480;
float Beta = 3685;
float R_tc;
float T0 = 298.00;

void setup() {
  pinMode(A0,INPUT);
  Serial.begin(9600);
}

void loop() {
  Vout = analogRead(A0)*2.5/1023.00;
  R_tc = R1*Vout/(Vss-Vout);
  T = 1/((1/T0)+(log(R_tc*1000/R0)/Beta))-273.15;

  Serial.print("Temperature: ");
  Serial.print(T,4);
  Serial.print("   Resistance: ");
  Serial.println(R_tc,4);

}
