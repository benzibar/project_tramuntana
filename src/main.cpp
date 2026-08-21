#include <Arduino.h>

#include "sensors.h"
#include "weather.h"
#include "network.h"
#include <WiFi.h>
#include "telemetry.h"
#include "http_client.h"

void printWeather(const WeatherReading& reading) {
    Serial.print("Temperature: ");
    Serial.print(reading.temperatureC, 2);
    Serial.println(" °C");

    Serial.print("Humidity: ");
    Serial.print(reading.humidityPct, 1);
    Serial.println(" %");

    Serial.print("Pressure: ");
    Serial.print(reading.pressureHpa, 1);
    Serial.println(" hPa");

    Serial.print("Dew Point: ");
    Serial.print(reading.dewPointC, 1);
    Serial.println(" °C");

    Serial.print("Abs Humidity: ");
    Serial.print(reading.absoluteHumidityGm3, 1);
    Serial.println(" g/m³");

    Serial.println("-----------------------------");
}

void setup() {
    Serial.begin(115200);
    delay(2000);

    Serial.println();
    Serial.println("Project Tramuntana");
    Serial.println("Environmental Sensor Test");
    Serial.println();

    if (!initialiseSensors()) {
        Serial.println("ERROR: BME280 not found.");

        while (true) {
            delay(1000);
        }
    }

    Serial.println("BME280 sensor initialized successfully.");
    Serial.println();

    if (connectToWiFi()) {
        printWiFiStatus();
    }

    Serial.println();
}

void loop() {
    WeatherReading reading = readWeather();

    printWeather(reading);

    String telemetryJson =
        createTelemetryJson(reading, WiFi.RSSI());

    Serial.println("JSON observation:");
    Serial.println(telemetryJson);

    sendObservation(telemetryJson);

    Serial.println();

    delay(5000);
}