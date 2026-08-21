#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>

#include "http_client.h"

static const char* SERVER_URL =
    "http://192.168.68.67:5000/api/observations";

bool sendObservation(const String& json) {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("Cannot send observation: Wi-Fi disconnected.");
        return false;
    }

    HTTPClient http;

    http.begin(SERVER_URL);
    http.addHeader("Content-Type", "application/json");

    int responseCode = http.POST(json);

    if (responseCode > 0) {
        Serial.print("HTTP response: ");
        Serial.println(responseCode);

        String responseBody = http.getString();
        Serial.println(responseBody);

        http.end();

        return responseCode >= 200 && responseCode < 300;
    }

    Serial.print("HTTP request failed: ");
    Serial.println(http.errorToString(responseCode));

    http.end();
    return false;
}