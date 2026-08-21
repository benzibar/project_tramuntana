#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_BME280.h>
#include <math.h>

// Create an instance of the BME280 sensor
Adafruit_BME280 bme; // I2C

// Create a weather sensor object
struct WeatherReading {
  float temperatureC;
  float humidityPct;
  float pressureHpa;
  float dewPointC;
  float absoluteHumidityGm3;
}; 

// Calculate dew point
float calculateDewPoint(float temperatureC, float humidityPct) {
  
  // Magnus formula, suitable for normal weather-station temperatures.
  const float a = 17.62;
  const float b = 243.12;

  float gamma = log(humidityPct / 100.0) + (a * temperatureC) / (b + temperatureC);
  return (b * gamma) / (a - gamma);
}

// Calculate absolute humidity in grams per cubic meter
float calculateAbsoluteHumidity(float temperatureC, float humidityPct) {
  // Saturation vapor pressure (in hPa) using the Magnus formula
  float saturationVaporPressure = 6.112 * exp((17.67 * temperatureC) / (temperatureC + 243.5));
  // Actual vapor pressure (in hPa)
  float actualVaporPressure = (humidityPct / 100.0) * saturationVaporPressure;
  // Absolute humidity (in grams per cubic meter)
  return (216.7 * actualVaporPressure) / (temperatureC + 273.15);
}

// Create a WeatherReading struct from the BME280 sensor readings
WeatherReading readWeather() {
  WeatherReading reading;

  reading.temperatureC = bme.readTemperature();
  reading.humidityPct = bme.readHumidity();
  reading.pressureHpa = bme.readPressure() / 100.0F; // Convert Pa to hPa
  reading.dewPointC = calculateDewPoint(reading.temperatureC, reading.humidityPct);
  reading.absoluteHumidityGm3 = calculateAbsoluteHumidity(reading.temperatureC, reading.humidityPct);
  return reading;
}

// Print out the WeatherReading struct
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

// The setup function runs once when you press reset or power the board
void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println();
  Serial.println("Project Tramuntana");
  Serial.println("Environmental Sensor Test");
  Serial.println();

  // XIAO ESP32C3:
  // SDA = D4
  // SCL = D5
  // Wire.begin() will use the default pins for SDA and SCL, which are D4 and D5 on the XIAO ESP32C3.
  Wire.begin(D4, D5);

  if (!bme.begin(0x76, &Wire)) {
    Serial.println("ERROR: Could not find a valid BME280 sensor!");
    while (true) {
      delay(1000);
    }
  }

  Serial.println("BME280 sensor initialized successfully.");
  Serial.println();
}


// The loop function runs over and over again forever
void loop() {
  WeatherReading reading = readWeather();
  printWeather(reading);

  delay(5000);
}
