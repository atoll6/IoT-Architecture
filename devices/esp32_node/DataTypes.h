#pragma once

struct SensorData{
  float Temperature, Humidity, Pressure, GasR;
};

static_assert(sizeof(SensorData) == 16,
              "SensorData must be exactly 16 bytes");

struct ProcessedData {
  float compensatedTemp, compensatedHum, pressure, gasResistance, eCO2, bVoC, IAQ;
};

static_assert(sizeof(ProcessedData) == 28,
              "ProcessedData must be exactly 28 bytes");
