#pragma once
#include "DataTypes.h"

void beginMqtt();
void mqttLoop();
void publish_sensor_values(const ProcessedData& processedData);
