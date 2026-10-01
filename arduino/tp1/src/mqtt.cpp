#include "mqtt.hpp"

void startMqtt(MqttClient& mqtt_client) {
    Serial.print("MQTT: ");

    while (mqtt_client.connect(MQTT_BROKER, MQTT_PORT) == false) {
        Serial.print(".");
        delay(1000);
    }

    Serial.print("Connected\n");
}

void press_walker_button(MqttClient& mqtt_client) {
    mqtt_client.beginMessage(MQTT_TOPIC_WALKER_ON);
    mqtt_client.endMessage();
}