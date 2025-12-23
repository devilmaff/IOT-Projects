#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "your-network-name";
const char* password = "00000000";

#define LED_PIN 14  // D5 on NodeMCU 

ESP8266WebServer server(80);
int ledState = LOW;
int brightness = 0;

const char MAIN_page[] PROGMEM = R"=====(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body {
      font-family: Arial;
      text-align: center;
      margin: 0;
      padding: 20px;
      background: #f4f4f4;
    }
    h2 {
      font-size: 2.5rem;
    }
    .button {
      background-color: #4CAF50;
      border: none;
      color: white;
      padding: 15px 40px;
      text-align: center;
      font-size: 20px;
      margin: 20px;
      cursor: pointer;
      border-radius: 10px;
    }
    .slider {
      width: 80%%;
    }
    .card {
      background: white;
      padding: 30px;
      border-radius: 15px;
      box-shadow: 0px 0px 10px #aaa;
      display: inline-block;
    }
  </style>
</head>
<body>
  <div class="card">
    <h2>ESP8266 Web Controller</h2>
    <button class="button" onclick="toggleLED()">Toggle LED</button>
    <p><strong>Brightness</strong></p>
    <input type="range" min="0" max="1023" value="0" class="slider" id="brightnessSlider" oninput="setBrightness(this.value)">
    <p>Value: <span id="val">0</span></p>
  </div>
<script>
  function toggleLED() {
    fetch("/toggleLED");
  }

  function setBrightness(val) {
    document.getElementById("val").innerText = val;
    fetch("/setBrightness?value=" + val);
  }
</script>
</body>
</html>
)=====";

void setup() {
  pinMode(LED_PIN, OUTPUT);
  analogWrite(LED_PIN, brightness);

  Serial.begin(115200);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", HTTP_GET, []() {
    server.send_P(200, "text/html", MAIN_page);
  });

  server.on("/toggleLED", HTTP_GET, []() {
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);
    digitalWrite(D4, ledState);

    server.send(200, "text/plain", ledState ? "ON" : "OFF");
  });

  server.on("/setBrightness", HTTP_GET, []() {
    if (server.hasArg("value")) {
      brightness = server.arg("value").toInt();
      analogWrite(LED_PIN, brightness);
    }
    server.send(200, "text/plain", "Brightness set");
  });

  server.begin();
  Serial.println("Server started");
}

void loop() {
  server.handleClient();
}