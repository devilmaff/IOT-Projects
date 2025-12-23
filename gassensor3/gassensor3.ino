// IR Sensor Value Display 
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
const char* ssid = "Akila";
const char* password = "12345671";
#define gas_PIN A0  // D1
ESP8266WebServer server(80);
// HTML page with JavaScript to fetch IR status every second
const char htmlPage[] PROGMEM = R"rawliteral(
<h2>GAS Sensor Status</h2>
<p>Status: <span id="status">...</span></p>

<script>
setInterval(() => {
  fetch('/gas')
    .then(res => res.text())
    .then(data => {
      document.getElementById("status").innerText = data;
    });
}, 1000);
</script>
)rawliteral";
void setup() {
  pinMode(gas_PIN, INPUT);
  int data=analogRead(gas_PIN);
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
  Serial.println(WiFi.localIP());
  server.on("/", HTTP_GET, []() {
    server.send_P(200, "text/html", htmlPage);
  });
  server.on("/gas", HTTP_GET, []() {
    int state = analogRead(gas_PIN);
    String result;
    result=state;
    server.send(200, "text/plain", result);
  });
  server.begin();
  Serial.println("Web server started");
}
void loop() {
  server.handleClient();
}