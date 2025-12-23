#include<Servo.h>
Servo myservo;
int mot=9,i;
void setup() {
  myservo.attach(9);

}

void loop() {
  for(i=0;i<=180;i++){
    myservo.write(i);
    delay(50);
  }
  for(i=180;i>=0;i--){
    myservo.write(i);
    delay(50);
  }
}