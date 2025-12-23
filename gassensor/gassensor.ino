#define BLYNK_TEMPLATE_ID "TMPL3fK-P_vCJ"
#define BLYNK_TEMPLATE_NAME "nishanth"
#define BLYNK_AUTH_TOKEN "CPfoR-98RdvlGwXVF2Dt9TU7qZkZgkEX"
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
char ssid[] = "eps";       
char pass[] = "22222222";    
#define GAS_SENSOR A0
 const int ledPin = D1;  // Analog pin
BlynkTimer timer;
void sendSensorData() {
  int gasValue = analogRead(GAS_SENSOR);
  Serial.print("Gas Sensor Value: ");
  Serial.println(gasValue);
  Blynk.virtualWrite(V3, gasValue);  // Send to Blynk app
  if(gasValue <= 50){
  digitalWrite(ledPin,HIGH);
  }
  else{
    digitalWrite(ledPin,LOW);
  }
 
}
void setup() {

  Serial.begin(115200);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  Serial.println("Setup complete. Connecting...");  
  timer.setInterval(1000L, sendSensorData);  // Every 1 second
}
void loop() {
  
  Blynk.run();
  timer.run();
}