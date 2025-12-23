#include<Servo.h>
Servo myservo;
int mot=9,i;
void setup() {
  myservo.attach(9);

}

void loop() {
    myservo.write(0);
    delay(500);
    myservo.write(180);
    delay(500);
 
}