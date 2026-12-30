#pragma once
#include "secrets.h"

// 0 = Real BME680 sensor over I2C
// 1 = Fake sensor readings (run ESP32 + BSEC2 + MQTT without a physical BME680)
#ifndef USE_MOCK_SENSOR
#define USE_MOCK_SENSOR 0
#endif

// ESP32-S3 default I2C pins (change to 21 / 22 if flashing an ESP32-WROOM-32E)
#ifndef SDA_PIN
#define SDA_PIN 8
#endif

#ifndef SCL_PIN
#define SCL_PIN 9
#endif

// BSEC2 Low-Power mode (BSEC_SAMPLE_RATE_LP) expects 1 sample every 3000 ms
#define SAMPLE_INTERVAL_MS 3000UL

#define MQTT_TOPIC       "bsec/data"
