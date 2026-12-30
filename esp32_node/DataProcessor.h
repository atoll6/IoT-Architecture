#pragma once
#include "DataTypes.h"

void beginDataProcessor();
ProcessedData process(float temp, float humidity, float pressure, float gasResistance);
