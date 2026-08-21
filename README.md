# Project Tramuntana

# 

# A shoestring-budget, solar-powered, networked weather station built

# around an ESP32, with a local server for data storage, APIs and a future

# web/app dashboard.

# 

# Project goals

# 

# Tramuntana is intended to become a permanent outdoor weather station

# mounted at my house. The main station will:

# 

# Measure temperature

# 

# Measure relative humidity

# 

# Measure atmospheric pressure

# 

# Calculate dew point

# 

# Calculate absolute humidity

# 

# Operate from solar/battery power

# 

# Send observations over Wi-Fi

# 

# Store long-term observations locally

# 

# Provide a web/app dashboard for current and historical conditions

# 

# Remain inexpensive and use existing hardware where practical

# 

# Future expansion may include a remote wind station and other sensors

# communicating with the main system over LoRa.

# 

# Architecture

# 

# OUTDOOR STATION

# 

# BME280

# &#x20;  |

# &#x20;  | I2C

# &#x20;  v

# XIAO ESP32C3

# &#x20;  |

# &#x20;  | Wi-Fi / HTTP / JSON

# &#x20;  v

# 

# SERVER

# 

# Windows development server

# &#x20;       |

# &#x20;       | later deployed to

# &#x20;       v

# Raspberry Pi 3B+

# &#x20;  |

# &#x20;  +-- Flask API

# &#x20;  +-- SQLite database

# &#x20;  +-- future dashboard

# 

# The project is being developed Windows-first. The Raspberry Pi 3B+ is

# the planned permanent server once the server software is sufficiently

# mature.

# 

# Hardware

# 

# Current

# 

# Seeed Studio XIAO ESP32C3

# 

# Wi-Fi

# 

# External antenna

# 

# Arduino framework

# 

# Pimoroni BME280 breakout

# 

# Temperature

# 

# Relative humidity

# 

# Atmospheric pressure

# 

# Raspberry Pi 3B+

# 

# Planned permanent Tramuntana server

# 

# Bambu P1S

# 

# Planned PETG outdoor enclosure and sensor/radiation-shield

# components

# 

# Planned

# 

# Solar panel

# 

# Battery

# 

# Solar charging/power-management hardware

# 

# Battery-voltage monitoring

# 

# Permanent perfboard electronics assembly

# 

# Ventilated/radiation-shielded BME280 installation

# 

# Additional environmental sensors where useful

# 

# Remote LoRa wind sensor on the garage roof

# 

# The XIAO and BME280 currently form a development prototype. The

# permanent station will use a soldered perfboard assembly before any

# possible later custom PCB design.

# 

# Firmware

# 

# The station firmware uses PlatformIO with the Arduino framework.

# 

# Current module structure:

# 

# include/

# |-- http\_client.h

# |-- network.h

# |-- sensors.h

# |-- secrets.h        # local only; ignored by Git

# |-- telemetry.h

# `-- weather.h

# 

# src/

# |-- http\_client.cpp

# |-- main.cpp

# |-- network.cpp

# |-- sensors.cpp

# |-- telemetry.cpp

# `-- weather.cpp

# 

# Module responsibilities

# 

# sensors

# Initialises the BME280 over I2C and obtains the raw environmental

# measurements.

# 

# weather

# Defines WeatherReading and calculates derived meteorological values

# such as dew point and absolute humidity.

# 

# network

# Connects the ESP32 to Wi-Fi and reports connection information including

# RSSI.

# 

# telemetry

# Converts a WeatherReading into a structured JSON observation.

# 

# http\_client

# Sends JSON observations to the Tramuntana server using HTTP POST.

# 

# Weather observations

# 

# A typical observation currently looks like:

# 

# {

# &#x20; "station\_id": "tramuntana-main-01",

# &#x20; "temperatureC": 24.52,

# &#x20; "humidityPct": 36.4,

# &#x20; "pressureHpa": 1017.1,

# &#x20; "dewPointC": 8.6,

# &#x20; "absoluteHumidityGm3": 8.2,

# &#x20; "wifiRssi": -51

# }

# 

# The BME280 has been successfully detected on I2C address 0x76.

# 

# Server

# 

# The development server currently runs on Windows using Python and Flask.

# 

# Current structure:

# 

# server/

# |-- app.py

# |-- database.py

# `-- tramuntana.db    # runtime data; ignored by Git

# 

# The server:

# 

# Listens for POST /api/observations

# 

# Accepts JSON telemetry from the ESP32

# 

# Stores observations in SQLite

# 

# Returns an HTTP success response to the station

# 

# The SQLite database stores:

# 

# Observation ID

# 

# Server receipt timestamp

# 

# Station ID

# 

# Temperature

# 

# Relative humidity

# 

# Atmospheric pressure

# 

# Dew point

# 

# Absolute humidity

# 

# Wi-Fi RSSI

# 

# The live SQLite database is deliberately excluded from Git.

# 

# Current status

# 

# The following milestones have been completed:

# 

# PlatformIO project created

# 

# XIAO ESP32C3 programmed successfully

# 

# USB serial communication confirmed

# 

# I2C bus tested

# 

# BME280 detected at 0x76

# 

# Temperature measurement

# 

# Relative-humidity measurement

# 

# Atmospheric-pressure measurement

# 

# Dew-point calculation

# 

# Absolute-humidity calculation

# 

# Firmware refactored into modules

# 

# Wi-Fi connectivity

# 

# External XIAO Wi-Fi antenna installed and tested

# 

# JSON telemetry generation

# 

# HTTP transmission from ESP32 to Windows

# 

# Flask observation receiver

# 

# SQLite observation storage

# 

# The complete working data path is currently:

# 

# BME280

# &#x20; |

# &#x20; v

# XIAO ESP32C3

# &#x20; |

# &#x20; v

# WeatherReading

# &#x20; |

# &#x20; v

# JSON

# &#x20; |

# &#x20; | Wi-Fi / HTTP POST

# &#x20; v

# Flask

# &#x20; |

# &#x20; v

# SQLite

# 

# Next milestones

# 

# Near-term development is expected to include:

# 

# API endpoint for retrieving the latest observation

# 

# Historical observation API

# 

# Initial web dashboard

# 

# Graphs for temperature, humidity and pressure

# 

# Improved server/station configuration

# 

# Replace development-server IP hard-coding with hostname-based

# discovery/configuration

# 

# Deploy the server to the Raspberry Pi 3B+

# 

# Add station/server resilience and error handling

# 

# Determine outdoor sampling/transmission interval

# 

# ESP32 deep-sleep operation

# 

# Battery monitoring

# 

# Solar-power system design

# 

# Outdoor enclosure design

# 

# Radiation shield and sensor-placement testing

# 

# Permanent perfboard build

# 

# Remote LoRa wind-sensor development

# 

# Wi-Fi credentials

# 

# Wi-Fi credentials are stored locally in:

# 

# include/secrets.h

# 

# Example:

# 

# \#pragma once

# 

# \#define WIFI\_SSID "YOUR\_WIFI\_NAME"

# \#define WIFI\_PASSWORD "YOUR\_WIFI\_PASSWORD"

# 

# include/secrets.h must not be committed to Git.

# 

# The repository .gitignore should include:

# 

# include/secrets.h

# server/tramuntana.db

# 

# Development environment

# 

# Firmware:

# 

# Visual Studio Code

# 

# PlatformIO

# 

# Arduino framework

# 

# Espressif ESP32 platform

# 

# Server:

# 

# Python

# 

# Flask

# 

# SQLite

# 

# Philosophy

# 

# Tramuntana is being developed incrementally. Each layer is tested before

# the next is added:

# 

# sensor

# &#x20; -> measurement

# &#x20; -> derived weather data

# &#x20; -> structured telemetry

# &#x20; -> network transport

# &#x20; -> server

# &#x20; -> database

# &#x20; -> API

# &#x20; -> dashboard

# &#x20; -> low-power operation

# &#x20; -> permanent outdoor hardware

# 

# This keeps the project understandable, testable and inexpensive while

# building toward a genuinely useful standalone weather station.

