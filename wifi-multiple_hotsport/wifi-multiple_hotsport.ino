#include <ESP8266WiFi.h>
#include <ESP8266WiFiMulti.h>

extern "C" {
  #include "user_interface.h"
}

// List of fake WiFi names (SSIDs)
const char* fakeSSIDs[] = {
  "Free_WiFi",
  "Hotel_WiFi",
  "Coffee_Shop_WiFi",
  "MyHome_5G",
  "Public_Network",
  "HackersLab"
};

const int numSSIDs = sizeof(fakeSSIDs) / sizeof(fakeSSIDs[0]);

void setup() {
  Serial.begin(115200);

  // Set Wi-Fi to Access Point mode
  WiFi.mode(WIFI_AP);

  // Start broadcasting multiple fake SSIDs
  for (int i = 0; i < numSSIDs; i++) {
    bool result = wifi_softap_set_ssid(fakeSSIDs[i]); // Not officially documented
    Serial.print("Started fake WiFi: ");
    Serial.println(fakeSSIDs[i]);

    // Little delay between setups
    delay(500);
  }
}

void loop() {
  // Keep running so Wi-Fi signals stay alive
}