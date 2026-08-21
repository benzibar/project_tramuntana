#include <Arduino.h>
#include <WiFi.h>

#include "network.h"
#include "secrets.h"

bool connectToWiFi() {
    Serial.print("Connecting to Wi-Fi: ");
    Serial.println(WIFI_SSID);

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    const unsigned long timeoutMs = 15000;
    unsigned long startTime = millis();

    while (WiFi.status() != WL_CONNECTED) {
        if (millis() - startTime >= timeoutMs) {
            Serial.println();
            Serial.println("Wi-Fi connection timed out.");
            return false;
        }

        Serial.print(".");
        delay(500);
    }

    Serial.println();
    Serial.println("Wi-Fi connected.");

    return true;
}

void printWiFiStatus() {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("Wi-Fi: disconnected");
        return;
    }

    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());

    Serial.print("Signal: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
}