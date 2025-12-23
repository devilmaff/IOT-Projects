#include <LiquidCrystal.h>
const int rs=2,en=3,d4=4,d5=5,d6=6,d7=7;
LiquidCrystal lcd(rs,en,d4,d5,d6,d7);
int h=0,m=0,s=0;
void setup() {
  lcd.begin(16,2);

  
}
void loop() {
  

  if(s == 59){
    s=0;
    m++;
  }
  if(m == 59){
    m=0;
    h++;
  }
  s++;
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("h     m     s");
  lcd.setCursor(0,1);
  lcd.print(h);
  lcd.print("     ");
  lcd.print(m);
  lcd.print("     "); 
  lcd.print(s);

 delay(100);
  

}
