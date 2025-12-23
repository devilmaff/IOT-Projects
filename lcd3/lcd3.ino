#include <LiquidCrystal.h>
const int rs=2,en=3,d4=4,d5=5,d6=6,d7=7;
LiquidCrystal lcd(rs,en,d4,d5,d6,d7);
int led=13;
void setup() {
  lcd.begin(16,2);
  pinMode(led,OUTPUT);
  
}

void loop() {
    lcd.setCursor(0,0);
    for (int i=0;i<25;i++){
    if(i == 20){
      digitalWrite(led,HIGH);
    }
    else{
      digitalWrite(led,LOW);

    }
    lcd.println(i);
  
    delay(1000);
    lcd.clear();
    
}


}