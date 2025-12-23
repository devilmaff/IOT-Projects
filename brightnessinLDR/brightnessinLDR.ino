int ldr=A2;
int led1=9;
int b=0;
void setup() {
  pinMode(ldr,INPUT);
  pinMode(led1,OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int data= analogRead(ldr);
   Serial.println(data);
  analogWrite(led1,);
}