#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
const char* ssid = "your-network-name";
const char* password = "00000000";
const int ledPin2 = 14;  // D5 on NodeMCU
const int ledPin1 = D6; // D6
ESP8266WebServer server(80);
void handleRoot() {
  String html = "<h1>LED Control</h1><br>";
  html += "<a href='/on'><button>ON</button></a>";
  html += "<a href='/off'><button>OFF</button></a>";
  server.send(200, "text/html", html);
}
void handleOn() {
  digitalWrite(ledPin1, HIGH);
  server.sendHeader("Location", "/");
  server.send(303);
}
void handleOff() {
  digitalWrite(ledPin1, LOW);
  server.sendHeader("Location", "/");
  server.send(303);
}
void handleRoot1() {
 String html = "<h1>LED Control</h1><br>";
  html += "<a href='/on'><button>ON</button></a>";
  html += "<a href='/off'><button>OFF</button></a>";
  server.send(200, "text/html", html);
}
void handleOn1() {
  digitalWrite(ledPin2, HIGH);
  server.sendHeader("Location", "/");
  server.send(303);
}
void handleOff1() {
  digitalWrite(ledPin2, LOW);
  server.sendHeader("Location", "/");
  server.send(303);
}
void setup1() {
  Serial.begin(115200);
  pinMode(ledPin2, OUTPUT);
  pinMode(ledPin1,OUTPUT);
  digitalWrite(ledPin2, LOW);
  digitalWrite(ledPin1, LOW);


  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected. IP address: ");
  Serial.println(WiFi.localIP());
  server.on("/", handleRoot);
  server.on("/", handleRoot1);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
   server.on("/on", handleOn1);
  server.on("/off", handleOff1);
  server.begin();
  Serial.println("Web server started");
}
void loop() {
  server.handleClient();
}