int led=13;
int ir=12;
int ldr=A2;
void setup() {
    pinMode(led,OUTPUT);
    pinMode(ir,INPUT);
    pinMode(ldr,INPUT);
  Serial.begin(9600);

}

void loop() {
  int i = digitalRead(ir);
  int l = analogRead(ldr);
  Serial.println(l);
  delay(1000);
  if(l <= 500 & i==1){
     digitalWrite(led,HIGH);
  }
  else{
      digitalWrite(led,LOW);

  }
}
