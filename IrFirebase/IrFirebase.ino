#include <ESP8266WiFi.h>
#include <FirebaseESP8266.h>

// WiFi
#define WIFI_SSID "network-name"
#define WIFI_PASSWORD "00000000"

// Firebase
#define FIREBASE_HOST ""
#define FIREBASE_AUTH  ""

// Pins
#define IR_PIN D5      // IR sensor OUT pin


FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

void setup() {
  Serial.begin(115200);

  pinMode(IR_PIN, INPUT);



  // Connect WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ WiFi Connected");

  // Firebase
  config.database_url = FIREBASE_HOST;
  config.signer.tokens.legacy_token = FIREBASE_AUTH;
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  // Check if path exists
  if (Firebase.getString(fbdo, "/Sensor/IR")) {
    Serial.println("📥 /Sensor/IR exists: " + fbdo.stringData());
  } else {
    Serial.println("⚠️ /Sensor/IR not found, creating with default...");
    if (Firebase.setString(fbdo, "/Sensor/IR", "No Motion")) {
      Serial.println("✅ Default IR state set to 'No Motion'");
    } else {
      Serial.println("❌ Failed to set default: " + fbdo.errorReason());
    }
  }
}

void loop() {
  int irValue = digitalRead(IR_PIN);

  if (irValue == LOW) {
   
    Serial.println("🚨 Motion Detected");
    Firebase.setString(fbdo, "/Sensor/IR", "Motion Detected");
  } else {
    Serial.println("✅ No Motion");
    Firebase.setString(fbdo, "/Sensor/IR", "No Motion");
  }

  delay(1000);
}
