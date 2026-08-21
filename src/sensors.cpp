#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_BME280.h>

#include "sensors.h"
#include "weather.h"

static Adafruit_BME280 bme;

bool initialiseSensors() {
    Wire.begin(D4, D5);

    return bme.begin(0x76, &Wire);
}

WeatherReading readWeather() {
    WeatherReading reading;

    reading.temperatureC = bme.readTemperature();
    reading.humidityPct = bme.readHumidity();
    reading.pressureHpa = bme.readPressure() / 100.0F;

    reading.dewPointC =
        calculateDewPoint(
            reading.temperatureC,
            reading.humidityPct
        );

    reading.absoluteHumidityGm3 =
        calculateAbsoluteHumidity(
            reading.temperatureC,
            reading.humidityPct
        );

    return reading;
}