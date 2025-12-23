#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x2,16,2);
int ir=13;
int led=12;
int a;
void setup() {
  lcd.init();
  lcd.backlight();
  pinMode(led,OUTPUT);
}

void loop() {
  a=digitalRead(ir);
  if(a==1){
  lcd.println("Objected detected");
  digitalWrite(led,HIGH);
  }
  else {
    lcd.print("Objected is not detected");
    digitalWrite(led,LOW);
  }
}
