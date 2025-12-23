int trig=9,echo=10,Time,dist;
void setup() {
  pinMode(trig,OUTPUT);
  pinMode(echo,INPUT);
  Serial.begin(9600);
}

void loop() {
  digitalWrite(trig,LOW);
  delay(2);
  digitalWrite(trig,HIGH);
  delay(10);
  digitalWrite(trig,LOW);
  Time=pulseIn(echo,HIGH);
    dist = Time/58;
  Serial.println(dist);
  delay(500);
}
