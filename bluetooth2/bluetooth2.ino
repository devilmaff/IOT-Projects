int led1=13;
int led2=12;
int led3=11;
void setup() {
  pinMode(led1,OUTPUT);
  pinMode(led2,OUTPUT);
  pinMode(led3,OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int data = Serial.read();
  if(data =='A'){
    digitalWrite(led1,HIGH);
  }
  if(data =='C'){
    digitalWrite(led2,HIGH);
  }
  if(data =='E'){
    digitalWrite(led3,HIGH);
  }
  if(data =='B'){
    digitalWrite(led1,LOW);
  }
  if(data =='D'){
    digitalWrite(led2,LOW);
  }
  if(data =='F'){
    digitalWrite(led3,LOW);
  }
}
