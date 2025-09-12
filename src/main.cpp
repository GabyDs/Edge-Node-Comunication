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
  // Init motors
  setupMotors();

  // Connect wifi
  WiFi.config(local_IP, gateway, subnet);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  // Subscribe to topics
  mqtt.subscribe("robot/1/action", [](const char *topic, const char *payload) {
    String command = String(payload);
    if (command == "Off"){
      moveMotors(0, 0);
    } else if (command == "Forward") {
      moveMotors(255, 255);
    } else if (command == "Backward") {
      moveMotors(-255, -255);
    } else if (command == "Left") {
      moveMotors(-150, 150);
    } else if (command == "Right") {
      moveMotors(150, -150);
    }
  });

  mqtt.begin();
}

void loop() {
  mqtt.loop();
  
  // Publicar datos de encoders periódicamente (cada 2 segundos)
  static unsigned long lastPublishTime = 0;
  if (millis() - lastPublishTime > 2000) {
    mqtt.publish("robot/1/encoders/left", String(getEncoderLeftCount()).c_str());
    mqtt.publish("robot/1/encoders/right", String(getEncoderRightCount()).c_str());
    lastPublishTime = millis();
  }
}