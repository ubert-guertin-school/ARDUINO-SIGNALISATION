#include <ArduinoMqttClient.h>

#define MQTT_TOPIC_TRAIN_DEBUT "train/debut"
#define MQTT_TOPIC_TRAIN_FIN "train/fin"

#define MQTT_TOPIC_WALKER_ON "walker/on"
#define MQTT_TOPIC_WALKER_OFF "walker/off"

#define MQTT_BROKER "pi28"
#define MQTT_PORT 1883

void press_walker_button(MqttClient& mqtt_client);
void startMqtt(MqttClient& mqtt_client);
