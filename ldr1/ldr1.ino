int ldr=A2;
int led1=13;
void setup() {
  pinMode(ldr,INPUT);
  pinMode(led1,OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int data= analogRead(ldr);
  Serial.println(data);
  delay(1000);
  if(data>200){
    digitalWrite(led1,HIGH);
  }else{
    digitalWrite(led1,LOW);
  }
}
