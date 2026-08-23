#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>

#include "http_client.h"
#include "config.h"

bool sendObservation(const String& json) {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("Cannot send observation: Wi-Fi disconnected.");
        return false;
    }

    String serverUrl =
        String("http://") +
        SERVER_HOST +
        ":" +
        SERVER_PORT +
        OBSERVATION_PATH;

    Serial.print("Sending observation to: ");
    Serial.println(serverUrl);

    HTTPClient http;

    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");

    int responseCode = http.POST(json);

    if (responseCode > 0) {
        Serial.print("HTTP response: ");
        Serial.println(responseCode);

        String responseBody = http.getString();

        if (responseBody.length() > 0) {
            Serial.println(responseBody);
        }

        http.end();

        return responseCode >= 200 && responseCode < 300;
    }

    Serial.print("HTTP request failed: ");
    Serial.println(http.errorToString(responseCode));

    http.end();
    return false;
}