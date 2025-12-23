int led=13;
void setup() {
  pinMode(led,OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int data = Serial.read();
  if(data =='A'){
    digitalWrite(led,HIGH);
  }
  if(data =='B'){
    digitalWrite(led,LOW);
  }
}
