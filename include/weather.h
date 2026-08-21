#pragma once

struct WeatherReading {
    float temperatureC;
    float humidityPct;
    float pressureHpa;
    float dewPointC;
    float absoluteHumidityGm3;
};

float calculateDewPoint(float temperatureC, float humidityPct);
float calculateAbsoluteHumidity(float temperatureC, float humidityPct);