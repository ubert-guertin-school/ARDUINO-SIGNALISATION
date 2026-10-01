#include <Arduino.h>
#include <string.h>
#include <Servo.h>

#include "mqtt.hpp"
#include "wifi.hpp"

#define PIN_LED 2
#define PIN_BUTTON 3
#define PIN_SERVO 4

void onMqttMessage(int messageSize);
void initSystem();

WiFiClient wifi_client;
MqttClient mqtt_client(wifi_client);

Servo servo1;

bool flash_light = false;
bool light_status = false;
bool walker_button_press = false;

// Globals
void setup() {
  Serial.begin(9600);
  delay(2000);

  servo1.attach(PIN_SERVO);
  servo1.write(0);

  initSystem();

  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BUTTON, INPUT);

  mqtt_client.onMessage(onMqttMessage);
  mqtt_client.subscribe(MQTT_TOPIC_TRAIN_DEBUT);
  mqtt_client.subscribe(MQTT_TOPIC_TRAIN_FIN);
  mqtt_client.subscribe(MQTT_TOPIC_WALKER_OFF);
  mqtt_client.subscribe(MQTT_TOPIC_WALKER_ON);
}

void loop() {
  mqtt_client.poll();

  if (digitalRead(PIN_BUTTON) == HIGH && !walker_button_press) {
    press_walker_button(mqtt_client);
    walker_button_press = true;
  }

  if (flash_light) {
    delay(500);

    if (light_status)
      digitalWrite(PIN_LED, HIGH);
    else
      digitalWrite(PIN_LED, LOW);

    light_status = !light_status;
  } else {
      digitalWrite(PIN_LED, LOW);
  }
}

void onMqttMessage(int messageSize) {
    String topic = mqtt_client.messageTopic();
    String msg = mqtt_client.readString();

    if (topic == MQTT_TOPIC_TRAIN_DEBUT) {
      Serial.println("Ouverture de la gate...");
      flash_light = true;
      servo1.write(90);
    } else if (topic == MQTT_TOPIC_TRAIN_FIN) {
      Serial.println("Fermeture de la gate...");
      flash_light = false;
      servo1.write(0);
    } else if (topic == MQTT_TOPIC_WALKER_OFF) {
      walker_button_press = false;
      Serial.println("NodeRed a désactivé le bouton");
    }
}

void initSystem() {
    Serial.println("[SYSTEM] Init...");
    startWifi(wifi_client);
    startMqtt(mqtt_client);
    Serial.println("[SYSTEM] Started !");
}
