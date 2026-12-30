#pragma once

// 0 = Real BME680 sensor over I2C
// 1 = Fake sensor readings (run ESP32 + BSEC2 + MQTT without a physical BME680)
#define USE_MOCK_SENSOR 0

// ESP32-S3 default I2C pins (change to 21 / 22 if flashing an ESP32-WROOM-32E)
#define SDA_PIN 8
#define SCL_PIN 9

// Security mode:
//   MQTT_SEC_PSK      (1) = TLS 1.2 with Pre-Shared Key (current setup)
//   MQTT_SEC_TLS_CERT (2) = Certificate-based TLS (future upgrade)
#define MQTT_SEC_PSK      1
#define MQTT_SEC_TLS_CERT 2
#define MQTT_SECURITY_MODE MQTT_SEC_PSK

// BSEC2 Low-Power mode (BSEC_SAMPLE_RATE_LP) expects 1 sample every 3000 ms
#define SAMPLE_INTERVAL_MS 3000UL

#define MQTT_TOPIC       "bsec/data"
#define MQTT_BUFFER_SIZE 512

#include "secrets.h"
