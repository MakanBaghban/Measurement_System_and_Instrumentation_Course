// include the library code: 
#include <LiquidCrystal.h> //library for LCD 

// initialize the library with the numbers of the interface pins 
LiquidCrystal lcd(12,11,10,9,8,13);

// Measuring Voltage
#include "EmonLib.h"   // Include Emon Library
EnergyMonitor emon1;   // Create an instance

const int RIGHT_BUTTON = 1;
const int LEFT_BUTTON = 0;

const int OhmMeter = A0; //Connect resistance sensor with A0 of Arduino
const int CapacitanceMeter = A1; //Connect capacitance sensor with A1 of Arduino
const int VoltMeter = A2; //Connect voltage sensor with A2 of Arduino
const int Ammeter = A3; //Connect current sensor with A3 of Arduino

int Charge_Pin = 2;
int Discharge_Pin = 3;
int Resistor_Value = 10000;

unsigned long startTime;
unsigned long elapsedTime;

float R = 0.00; 
float V1 = 0.00;
float V2 = 0.00;
float I = 0.00; 
float C = 0.00; 

float microFarads;
//float nanoFarads;

boolean is_select = false;
int navigator = 0; 
int flag = 0; 
// boolean nano = false; 
// boolean kilo = false; 
// boolean mili = false;

const int R3 = 4; 
const int R4 = 5; 
const int R5 = 6; 

void setup(){
  Serial.begin(9600);

  pinMode(Charge_Pin, OUTPUT);
  digitalWrite(Charge_Pin, LOW);

  pinMode(RIGHT_BUTTON, INPUT_PULLUP); 
  pinMode(LEFT_BUTTON, INPUT_PULLUP);

  lcd.begin(16, 2); // set up the LCD's number of columns and rows:
  lcd.setCursor(0,0);
  lcd.print("   MULTIMETER   ");
}

// A function to calculate the Voltage
void calculate_voltage() {
  float R1 = 190000.00;  
  float R2 = 10000.00;  
  float Vcc = 5.00;               // The reference Voltage for the adc input
  float R_ratio = 0.00;           // Ratio of Resistances
  float adc = 0.00;               // adc input signal
  float voltage = 0.00;         
  R_ratio = (R2 / (R1 + R2));     // Calculating Resistance Ratio (R_ratio)
  for (int i = 0; i < 20 ; i++)   // To reduce the effect of sudden signal changes, we measure the voltage for 20 times
  { 
    adc = adc + analogRead(A2);   // Sum of all voltage measurement signals
    delay(5);                     // 5 ms delay
  } 
  adc = adc / 20;                 // Averaging the adc signals
  voltage = ((adc * Vcc) / 1023); // Map the voltage from 0 to 5
  V1 = (voltage / R_ratio)-0.03;        // Calculate the V_in using the V_out and R_ratio
  V2 = 0.9502*V1+0.01911;
}

// A function to calculate the Resistance
void calculate_resistor() { 
  float v_ref = 4.94; 
  float r3 = 0.00; 
  float r_ref3 = 1000.00; 
  float adc_3 = 0.00;
  float voltage3 = 0.00; 
  float r4 = 0.00; 
  float r_ref4 = 10000.00;
  float adc_4 = 0.00;
  float voltage4 = 0.00; 
  float r5 = 0.00; 
  float r_ref5 = 100000.00; 
  float adc_5 = 0.00;
  float voltage5 = 0.00;

  pinMode(R3, OUTPUT); 
  pinMode(R4, INPUT); 
  pinMode(R5, INPUT); 
  digitalWrite(R3, HIGH); 
  for (int i = 0; i < 40 ; i++){ 
    adc_3 = adc_3 + analogRead(OhmMeter); 
    delay(3); 
  } 
  adc_3 = adc_3 / 40;
  if (adc_3 < 1022.90){ 
    voltage3 = ((adc_3 * v_ref) / 1024); 
    r3 = (voltage3 * r_ref3) / (v_ref - voltage3); 
  }

  pinMode(R3, INPUT); 
  pinMode(R4, OUTPUT); 
  pinMode(R5, INPUT); 
  digitalWrite(R4, HIGH); 
  for (int i = 0; i < 40 ; i++){ 
    adc_4 = adc_4 + analogRead(OhmMeter); 
    delay(3); 
  } 
  adc_4 = adc_4 / 40; 
  if (adc_4 < 1022.90){ 
    voltage4 = ((adc_4 * v_ref) / 1024); 
    r4 = (voltage4 * r_ref4) / (v_ref - voltage4); 
  }

  pinMode(R3, INPUT); 
  pinMode(R4, INPUT); 
  pinMode(R5, OUTPUT); 
  digitalWrite(R5, HIGH); 
  for (int i = 0; i < 40 ; i++){ 
    adc_5 = adc_5 + analogRead(OhmMeter); 
    delay(3); 
  } 
  adc_5 = adc_5 / 40; 
  if (adc_5 < 1022.90){ 
    voltage5 = ((adc_5 * v_ref) / 1024); 
    r5 = (voltage5 * r_ref5) / (v_ref - voltage5); 
  }

  r3 = r3 / 1000;
  r4 = r4 / 1000;
  r5 = r5 / 1000;

  if (r3 < 2 && r4 < 101 && r5 < 1001) R = 0.001262*(r3*1000)*(r3*1000)+0.9405*(r3*1000)+4.947e-09; 
  else if (r3 > 2 && r4 < 101 && r5 < 1001) R = 0.001262*(r4)*(r4)+0.9405*(r4)+4.947e-09; 
  else if (r3 > 2 && r4 > 101 && r5 < 2000) R = 0.001262*(r5)*(r5)+0.9405*(r5)+4.947e-09; 
  else R = 0.00; 
} 

// A function to calculate the Capacitance
void calculate_capacitor() { 

  digitalWrite(Charge_Pin, HIGH);
  startTime = millis();

  while(analogRead(CapacitanceMeter)<648){
  }
  elapsedTime = millis()-startTime;
  microFarads = ((float)elapsedTime/Resistor_Value)*1000;

  C = microFarads-0.3;
  
  digitalWrite(Charge_Pin, LOW);
  pinMode(Discharge_Pin,OUTPUT);
  digitalWrite(Discharge_Pin, LOW);
  while(analogRead(CapacitanceMeter)>0){
  }

  pinMode(Discharge_Pin, INPUT);
}

// A function to calculate the Current
void calculate_current() { 
  float sensitivity = 185; 
  int adc = 0; 
  float v_ref = 4.94; 
  float voltage = 0.00; 
  float pure_voltage = 0.00; 
  float offset_voltage = 2.47; 
  for (int i = 0; i < 50 ; i++){ 
    adc = adc + analogRead(Ammeter); 
    delay(2); 
  } 
  adc = adc / 50; 
  voltage = ((adc * v_ref) / 1024); 
  pure_voltage = voltage - offset_voltage; 
  pure_voltage = pure_voltage * 1000; 
  I = (pure_voltage*1000 / sensitivity)-(26.08+26.07);
} 
   
int cnt=0;
void loop()
{
  if(cnt==0){
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("   MULTIMETER   ");
    delay(2000);
    cnt=1;
  }
  if (digitalRead(RIGHT_BUTTON) == 0){ 
    navigator++; 
    while (digitalRead(RIGHT_BUTTON) == 0); 
    delay(5); 
    if (navigator > 3) navigator = 0; 
    Serial.println(navigator); 
  } 
  if ( digitalRead(LEFT_BUTTON) == 0){ 
    is_select = true; 
    while ( digitalRead(LEFT_BUTTON) == 0); 
  }

  //************************* Measure Resistance ******************************************
  
  if (navigator == 0){ 
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("    Resistor    ");
    while (is_select){
      calculate_resistor();
      delay(250);
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("   Resistance   ");
      lcd.setCursor(0,1);
      lcd.print("R= ");
      lcd.print(R,2);
      lcd.print(" KOhm");

      if ( digitalRead(LEFT_BUTTON) == 0){ 
        is_select = false; 
        while ( digitalRead(LEFT_BUTTON) == 0); 
      } 
    } 
  } 

  //************************* Measure Capacitance ******************************************
  
  if (navigator == 1){ 
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("   Capacitor    ");
    while (is_select){
      calculate_capacitor();
      delay(250);
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("  Capacitance   ");
      lcd.setCursor(0,1);
      lcd.print("C= ");
      lcd.print(C,2);
      lcd.print(" uF");

      if ( digitalRead(LEFT_BUTTON) == 0){ 
        is_select = false; 
        while ( digitalRead(LEFT_BUTTON) == 0); 
      } 
    }
  }

  //************************* Measure Voltage ******************************************

  if (navigator == 2){ 
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("    Voltage     ");
    while (is_select){
      calculate_voltage();
       delay(250);
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("    Voltage     ");
      lcd.setCursor(0,1);
      lcd.print("V= ");
      lcd.print(V2,2);
      lcd.print(" Volt");

      if ( digitalRead(LEFT_BUTTON) == 0){ 
        is_select = false; 
        while ( digitalRead(LEFT_BUTTON) == 0); 
      } 
    }
  }

  //************************* Measure Current ******************************************

  if (navigator == 3){ 
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("    Current     ");
    while (is_select){
      calculate_current();
      delay(250);
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("    Current     ");
      lcd.setCursor(0,1);
      lcd.print("I= ");
      lcd.print(I,2);
      lcd.print(" mA");

      if ( digitalRead(LEFT_BUTTON) == 0){ 
        is_select = false; 
        while ( digitalRead(LEFT_BUTTON) == 0); 
      } 
    }
  }


  delay(500);
}
