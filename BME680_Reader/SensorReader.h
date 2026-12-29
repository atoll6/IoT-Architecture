#pragma once

struct SensorData{
  float Temperature;
  float Humidity;
  float Pressure;
  float GasR;
};

static_assert(sizeof(SensorData) == 16,
              "SensorData must be exactly 16 bytes");


SensorData readSensorData();
bool isValidReading(const SensorData& reading);
bool beginSensor(int sdaPin, int sclPin);