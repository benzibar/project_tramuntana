#pragma once

#include <Arduino.h>
#include "weather.h"

String createTelemetryJson(
    const WeatherReading& reading,
    int wifiRssi
);