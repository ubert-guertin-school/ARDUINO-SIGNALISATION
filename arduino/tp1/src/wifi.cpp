#include "wifi.hpp"

void startWifi(WiFiClient& wifi_client) {
    Serial.print("WIFI: ");

    while (WiFi.begin(WIFI_SSID, WIFI_PASS) != WL_CONNECTED) {
        Serial.print(".");
        delay(1000);
    }

    Serial.print("Connected\n");
}