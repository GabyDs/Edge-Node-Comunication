#include <Arduino.h>
#include <WiFi.h>
#include <PicoMQTT.h>
#include <movement.h>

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

  // Init motors
  setupMotors();

  // Connect wifi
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

  // Subscribe to topics
  mqtt.subscribe("robot/1/action", [](const char *topic, const char *payload) {
    String command = String(payload);
    if (command == "Off"){
      stopMotors();
    } else if (command == "Forward") {
      moveForward(255);
    } else if (command == "Right") {
      turnRight(255);
    } else if (command == "Left") {
      turnLeft(255);
    } else if (command == "Backward") {
      moveBackward(255);
    }
  });

  mqtt.begin();
}

void loop() {
  mqtt.loop();
}