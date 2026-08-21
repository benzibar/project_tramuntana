#include <Arduino.h>
#include <math.h>
#include "weather.h"

float calculateDewPoint(float temperatureC, float humidityPct) {
    const float a = 17.62;
    const float b = 243.12;

    float gamma =
        log(humidityPct / 100.0) +
        (a * temperatureC) / (b + temperatureC);

    return (b * gamma) / (a - gamma);
}

float calculateAbsoluteHumidity(float temperatureC, float humidityPct) {
    float saturationVapourPressure =
        6.112 * exp((17.67 * temperatureC) /
                    (temperatureC + 243.5));

    float actualVapourPressure =
        (humidityPct / 100.0) * saturationVapourPressure;

    return (216.7 * actualVapourPressure) /
           (273.15 + temperatureC);
}