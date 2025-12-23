int led1=13,led2=12,led3=11,ir=8,a,i;
void setup() {
 pinMode(led1,OUTPUT);
  pinMode(led2,OUTPUT);
  pinMode(led3,OUTPUT);
  pinMode(ir,INPUT);
 

}

void loop() {
   a= digitalRead(ir);
   
  if (a == 0){
    digitalWrite(led1,HIGH);
    digitalWrite(led2,LOW);
    digitalWrite(led3,LOW);
    i=1;

  }
  
   else{
     digitalWrite(led1,LOW);
      if(i==1){
      digitalWrite(led2,HIGH);
      delay(1000);
      digitalWrite(led2,LOW);
      delay(1000);
     i++;
      }
      digitalWrite(led3,HIGH);
  }
}
