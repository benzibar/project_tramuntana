#include <Arduino.h>
#include <ArduinoJson.h>
#include "config.h"
#include "telemetry.h"

String createTelemetryJson(
    const WeatherReading& reading,
    int wifiRssi
) {
    JsonDocument doc;

    doc["station_id"] = STATION_ID;
    doc["temperatureC"] = round(reading.temperatureC * 100.0) / 100.0;
    doc["humidityPct"] = round(reading.humidityPct * 10.0) / 10.0;
    doc["pressureHpa"] = round(reading.pressureHpa * 10.0) / 10.0;
    doc["dewPointC"] = round(reading.dewPointC * 10.0) / 10.0;
    doc["absoluteHumidityGm3"] = round(reading.absoluteHumidityGm3 * 10.0) / 10.0;
    doc["wifiRssi"] = wifiRssi;

    String json;
    serializeJson(doc, json);

    return json;
}