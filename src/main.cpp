#include <WiFi.h>
#include <PicoMQTT.h>

const char *ssid = "FIOUNAMBOTS";
const char *password = "fiounambots2025";

// Configure static IP to be on the same network as the broker
IPAddress local_IP(192, 168, 5, 10);    // IP different from broker (99)
IPAddress gateway(192, 168, 5, 1);      // Gateway
IPAddress subnet(255, 255, 255, 0);

PicoMQTT::Client mqtt(
  "192.168.5.99",   // Broker
  1883,             // Port
  "ESP32Station",   // Client ID
  "user1",          // Username
  "1234"            // Password
);

void setup() {
  Serial.begin(115200);
  
  if (!WiFi.config(local_IP, gateway, subnet)) {
    Serial.println("Failed to configure static IP");
  }
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  
  Serial.println("\nConnecting to WiFi with static IP...");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(100);
  }
  
  Serial.println("\nConnected to WiFi");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());

  mqtt.subscribe("robot/1/action", [](const char *topic, const char *payload) {
    Serial.printf("Received: '%s': %s\n", topic, payload);
  });

  mqtt.begin();
}

void loop() {
  mqtt.loop();
}