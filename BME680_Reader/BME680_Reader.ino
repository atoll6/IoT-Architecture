#include "SensorReader.h"

const int SDA_PIN = 21;
const int SCL_PIN = 22;

bool sensorReady = false;

void setup() {
    Serial.begin(115200);

    sensorReady = beginSensor(SDA_PIN, SCL_PIN);

    if (sensorReady) {
        Serial.println("BME680 sensor detected");
    } else {
        Serial.println("Sensor initialization failed");
    }
}

void loop() {
  if (sensorReady == false){
    Serial.println("Sensor unavailable.");
    delay(2000);
    return;
  }
  SensorData reading = readSensorData();

  if (!isValidReading(reading)) {
    Serial.println("Invalid sensor reading.");
    delay(2000);
    return;
  }
  
  Serial.print("Temperature: ");
  Serial.println(reading.Temperature);
  Serial.print("Humidity: ");
  Serial.println(reading.Humidity);
  Serial.print("Pressure: ");
  Serial.println(reading.Pressure);
  Serial.print("Gas Resistance: ");
  Serial.println(reading.GasR);
  
  delay(2000);
}