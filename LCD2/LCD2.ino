#include <LiquidCrystal.h>
const int rs=2,en=3,d4=4,d5=5,d6=6,d7=7;
LiquidCrystal lcd(rs,en,d4,d5,d6,d7);
int gas=A2;
int led=13;
void setup() {
  lcd.begin(16,2);
  pinMode(gas,INPUT);
  pinMode(led,OUTPUT);
}
void loop() {
  int a = analogRead(gas); 
  lcd.setCursor(0,0);
  lcd.print("Gas Value :");
   lcd.setCursor(0,1);
  lcd.print(a);
  if (a==20){
    digitalWrite(led,HIGH);
  }
  else{
    digitalWrite(led,LOW);
  }
  
}
