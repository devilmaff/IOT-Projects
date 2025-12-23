#include <ESP8266WiFi.h>
extern "C" {
  #include "user_interface.h"
}

// List of fake Wi-Fi names
const char* ssids[] = {"HackNet_1", "pass"};
const int ssidCount = sizeof(ssids) / sizeof(ssids[0]);

void setup() {
  Serial.begin(115200);
  wifi_set_opmode(STATION_MODE);  // required for fake beacon mode
}

void loop() {
  for (int i = 0; i < ssidCount; i++) {
    wifi_send_fake_beacon(ssids[i]);
    delay(100); // short delay
  }
}

// Function to send fake beacon (simplified)
void wifi_send_fake_beacon(const char* ssid) {
  uint8_t packet[128] = {0};
  // Build custom beacon frame with SSID
  // (Full frame code is long – available in ESP8266 deauther repos)
  Serial.print("Broadcasting SSID: ");
  Serial.println(ssid);
}