int gas=A2,led1=13,led2=12,led3=11;
void setup() {
  pinMode(gas,INPUT);
  pinMode(led1,OUTPUT);
  pinMode(led2,OUTPUT);
  pinMode(led3,OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int data = analogRead(gas);
  if(data<=100){
    digitalWrite(led3,HIGH);
    digitalWrite(led1,LOW);
    digitalWrite(led2,LOW);
  }
  
  else if(100<data<200){
    digitalWrite(led2,HIGH);
    digitalWrite(led1,LOW);
    digitalWrite(led3,LOW);
  }if(data>200){
    digitalWrite(led1,HIGH);
    digitalWrite(led2,LOW);
    digitalWrite(led3,LOW);
    Serial.println("GAS dedected");
  }
  
  Serial.println(data);
  delay(1000);
}