// IR Sensor Value Display 
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
const char* ssid = "your-network-name";
const char* password = "00000000";
#define IR_PIN 5  // D1
ESP8266WebServer server(80);
// HTML page with JavaScript to fetch IR status every second
const char htmlPage[] PROGMEM = R"rawliteral(
<h2>IR Sensor Status</h2>
<p>Status: <span id="status">...</span></p>
<script>
setInterval(() => {
  fetch('/ir')
    .then(res => res.text())
    .then(data => {
      document.getElementById("status").innerText = data;
    });
}, 1000);
</script>
)rawliteral";
void setup() {
  pinMode(IR_PIN, INPUT);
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
  server.on("/ir", HTTP_GET, []() {
    int state = digitalRead(IR_PIN);
    String result;
    if (state == LOW) {
      result = "DETECTED";
    } else {
      result = "NOT DETECTED";
    }
    server.send(200, "text/plain", result);
  });
  server.begin();
  Serial.println("Web server started");
}
void loop() {
  server.handleClient();
}