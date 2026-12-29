#include "SensorReader.h"
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_BME680.h>
#include <math.h>


static Adafruit_BME680 bme; //this is a global sensor object, data type- Adafruit_BME680 and variable/object name - bme

bool beginSensor(int sdaPin, int sclPin) {

    bool i2cReady = Wire.begin(sdaPin, sclPin);

    if (!i2cReady) {
        return false;
    }

    bool sensorDetected = bme.begin(0x76);

    if (!sensorDetected) {
        sensorDetected = bme.begin(0x77);
    }

    return sensorDetected;
}

bool isValidReading(const SensorData& reading) {
  if (!isfinite(reading.Temperature)) {
    return false;
  }

  if (!isfinite(reading.Humidity) ||
      reading.Humidity < 0 ||
      reading.Humidity > 100) {
    return false;
  }

  if (!isfinite(reading.Pressure) || reading.Pressure <= 0) {
    return false;
  }

  if (!isfinite(reading.GasR) || reading.GasR <= 0) {
    return false;
  }

  return true;
}

SensorData readSensorData() {
  SensorData info;

  bool readingSuccess = bme.performReading();

  if(!readingSuccess){
    return{NAN, NAN, NAN, NAN};
  }

  info.Temperature = bme.temperature;
  info.Humidity = bme.humidity;
  info.Pressure = static_cast<float>(bme.pressure);
  info.GasR = static_cast<float>(bme.gas_resistance);

  return info;
}


