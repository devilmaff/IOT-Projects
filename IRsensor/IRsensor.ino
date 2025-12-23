int led=12,ir=13,a;
void setup() {
 pinMode(led,OUTPUT);
 pinMode(ir,INPUT);
 

}

void loop() {
   a= digitalRead(ir);
  if (a == 1){
    digitalWrite(led,HIGH);
  }
  else{
    digitalWrite(led,LOW);
  }
}
