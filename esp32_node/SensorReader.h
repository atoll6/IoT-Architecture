#pragma once
#include "DataTypes.h"

SensorData readSensorData();
bool isValidReading(const SensorData& reading);
bool beginSensor(int sdaPin, int sclPin);
