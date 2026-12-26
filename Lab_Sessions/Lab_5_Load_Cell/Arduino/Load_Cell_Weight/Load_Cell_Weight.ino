int Loadcell_Dout_Pin=2;
int Loadcell_SCK_Pin= 3;
#include <Q2HX711.h>
Q2HX711 hx711(Loadcell_Dout_Pin,Loadcell_SCK_Pin);
void setup() {
 Serial.begin(9600);
}

void loop() {
  long Reading_tare=hx711.read();
  long Calc_Weight=(Reading_tare-8650544.833)/201.2066667;

  Serial.println(Calc_Weight);
  //Serial.println(Reading_tare);
    delay(500);


}
