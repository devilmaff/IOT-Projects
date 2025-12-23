#include <ESP8266WiFi.h>
#include <FirebaseESP8266.h>

// WiFi Credentials
#define WIFI_SSID "your-network-name"
#define WIFI_PASSWORD "00000000"

// Firebase
#define FIREBASE_HOST "your-firebase-link"
#define FIREBASE_AUTH  "your-firebase-link"

// LED pin
#define LED_PIN D4  // GPIO2 (PWM-capable)

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  analogWrite(LED_PIN, 0); // Start with 0 brightness

  // Connect to WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ WiFi Connected");

  // Initialize Firebase
  config.database_url = FIREBASE_HOST;
  config.signer.tokens.legacy_token = FIREBASE_AUTH;
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  // Set initial brightness to 0 in Firebase if not present
  if (!Firebase.getInt(fbdo, "/LED/Brightness")) {
    Serial.println("⚠️ Brightness not found, creating default 0...");
    Firebase.setInt(fbdo, "/LED/Brightness", 0);
  }
}

void loop() {
  if (Firebase.getInt(fbdo, "/LED/Brightness")) {
    int brightness = fbdo.intData();

    analogWrite(LED_PIN, brightness);
    Serial.print("🔆 Brightness set to: ");
    Serial.println(brightness);
  } else {
    Serial.print("❌ Error: ");
    Serial.println(fbdo.errorReason());
  }

  delay(2000);
}
