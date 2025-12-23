#include <ESP8266WiFi.h>
#include <FirebaseESP8266.h>

// WiFi
#define WIFI_SSID "your-network-name"
#define WIFI_PASSWORD "00000000"

// Firebase
#define FIREBASE_HOST "your-firebase-link"
#define FIREBASE_AUTH  "your-firebase-link"


// Inbuilt LED pin
#define LED_PIN D4  // GPIO2

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);  // LED OFF initially (inverted logic)

  // WiFi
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

  // 🔍 Check if /LED/State exists
  if (Firebase.getString(fbdo, "/LED/State")) {
    Serial.println("📥 Firebase LED State found: " + fbdo.stringData());
  } else {
    Serial.println("⚠️ /LED/State not found, creating it with default OFF...");
    if (Firebase.setString(fbdo, "/LED/State", "OFF")) {
      Serial.println("✅ /LED/State set to OFF by default");
    } else {
      Serial.println("❌ Failed to create /LED/State: " + fbdo.errorReason());
    }
  }
}

void loop() {
  // Regular LED control
  if (Firebase.getString(fbdo, "/LED/State")) {
    String state = fbdo.stringData();
    Serial.println("📥 Firebase LED State: " + state);

    if (state == "ON") {
      digitalWrite(LED_PIN, HIGH);  // ON
      Serial.println("💡 LED ON");
    } else if (state == "OFF") {
      digitalWrite(LED_PIN, LOW);  // OFF
      Serial.println("💡 LED OFF");
    } else {
      Serial.println("⚠️ Unknown state, expected ON or OFF");
    }
  } else {
    Serial.println("❌ Error reading /LED/State: " + fbdo.errorReason());
  }

  delay(2000);
}
