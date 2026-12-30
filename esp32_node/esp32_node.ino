#include <Arduino.h>
#include "config.h"
#include "DataTypes.h"
#include "SensorReader.h"
#include "DataProcessor.h"
#include "MqttComm.h"

bool sensorReady = false;
unsigned long lastSampleMs = 0;

void setup() {
  Serial.begin(115200);

  sensorReady = beginSensor(SDA_PIN, SCL_PIN);
  if (sensorReady) {
    Serial.println("Sensor initialized.");
  } else {
    Serial.println("Sensor initialization failed.");
  }

  beginDataProcessor();
  beginMqtt();
}

void loop() {
  mqttLoop();

  unsigned long now = millis();
  if (now - lastSampleMs < SAMPLE_INTERVAL_MS) {
    return;
  }
  lastSampleMs = now;

  if (!sensorReady) {
    Serial.println("Sensor unavailable.");
    return;
  }

  SensorData raw = readSensorData();
  if (!isValidReading(raw)) {
    Serial.println("Invalid sensor reading.");
    return;
  }

  ProcessedData processed = process(raw.Temperature, raw.Humidity, raw.Pressure, raw.GasR);
  publish_sensor_values(processed);
}
