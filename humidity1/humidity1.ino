#include<Servo.h>
Servo myservo;
int a=A2;
void setup() {
  myservo.attach(9);
  pinMode(a,INPUT);
  Serial.begin(9600);
}

void loop() {
  
  int b = analogRead(a);
  Serial.println(b);
  delay(1000);
  if(b<100){
     myservo.write(180);
  }
  else {
    myservo.write(0);
    }
 
}
