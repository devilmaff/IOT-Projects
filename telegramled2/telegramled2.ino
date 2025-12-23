#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
//ir detected ,
const char* ssid = "your-network-name";           // 🔁 Replace with your WiFi
const char* password = "00000000";   // 🔁 Replace with your WiFi password

const char* botToken = "your-telegram-token"; // ✅ Your bot token
String chat_id = "your-telegram-id"; // ✅ Your Telegram Chat ID

const int ledPin = D1;
const int ledPin1 = D2;

WiFiClientSecure client;
UniversalTelegramBot bot(botToken, client);

unsigned long lastCheck = 0;

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  pinMode(ledPin1, OUTPUT);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
  client.setInsecure(); // Accept all SSL certs

  bot.sendMessage(chat_id, "🤖 Bot is online and ready!", "");
}

void loop() {
  if (millis() - lastCheck > 500) {
    int messages = bot.getUpdates(bot.last_message_received + 1);
    Serial.println(messages);
    while (messages) {
      for (int i = 0; i < messages; i++) {
        String text = bot.messages[i].text;
        String from = bot.messages[i].chat_id;
        Serial.println(text); 
        if (from == chat_id) {
          if (text == "/redon") {
            digitalWrite(ledPin, HIGH);
            digitalWrite(ledPin1, LOW);
            bot.sendMessage(chat_id, "💡 LED turned ON", "");
          } else if (text == "/redoff") {
            digitalWrite(ledPin, LOW);
            bot.sendMessage(chat_id, "🔌 LED turned OFF", "");
          } else {
            bot.sendMessage(chat_id, "Use /on or /off", "");
          }
        }
        if (from == chat_id) {
          if (text == "/yellowon") {
            digitalWrite(ledPin1, HIGH);
            digitalWrite(ledPin, LOW);
            bot.sendMessage(chat_id, "💡 LED turned ON", "");
          } else if (text == "/yellowoff") {
            digitalWrite(ledPin1, LOW);
            bot.sendMessage(chat_id, "🔌 LED turned OFF", "");
          } else {
            bot.sendMessage(chat_id, "Use /on or /off", "");
          }
        }
      }
      messages = bot.getUpdates(bot.last_message_received + 1);
    }
    lastCheck = millis();
  }
}
