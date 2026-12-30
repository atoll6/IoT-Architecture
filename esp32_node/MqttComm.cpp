#include "MqttComm.h"
#include "config.h"

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

static ProcessedData processedData;

static WiFiClient sensorNode; // Create wifi client object to use wifi
static PubSubClient client(sensorNode); //create mqtt client

static StaticJsonDocument<200> data; //create json object of size 200 bytes

static void connect_wifi(){ //Function to establish wifi connection
  Serial.println("Connecting WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while(WiFi.status() != WL_CONNECTED){ // keep trying to connect to wifi
    Serial.print(".");
    delay(100);
  }
  Serial.println("Connected to WiFi.");
}

static void reconnect_mqtt(){ //Function to set up the mqtt communication
  client.setServer(MQTT_SERVER, MQTT_PORT);
  Serial.println("Connecting MQTT...");
  
  while(!client.connected()){ //keep trying until connected to mqtt

    if(client.connect(ESP_NODE_ID, MQTT_USER, MQTT_PASSWORD)){ 
      Serial.println("MQTT connected.");
    } 
    else { //Print status code for reason for failed connection
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again");
      delay(500);
    }
  }
}

void bsec_values(){ // initialize key:value pairs of sensor data into the json object
  data["id"] = ESP_NODE_ID; 
  data["compensatedTemp"] = processedData.compensatedTemp;
  data["compensatedHum"] = processedData.compensatedHum;
  data["pressure"] = processedData.pressure;
  data["gasResistance"] = processedData.gasResistance;
  data["eCO2"] = processedData.eCO2;
  data["bVoC"] = processedData.bVoC;
  data["IAQ"] = processedData.IAQ;
}

void data_to_send(char* output, size_t size){
  bsec_values();
  serializeJson(data, output, size); // Flattens the json data object into text able to send over mqtt
}

void publish_sensor_values(const ProcessedData& incomingData){
  processedData = incomingData;
  if(!client.connected()) reconnect_mqtt(); //if no mqtt connection exists, try reconnecting

  // Format data into string and publish it
  char buffer[200];
  data_to_send(buffer, sizeof(buffer));
  client.publish(MQTT_TOPIC, buffer, false);
  delay(500);

  Serial.print("Data published: ");
  Serial.println(buffer);
}

void beginMqtt(){
  connect_wifi();
  reconnect_mqtt();
}

void mqttLoop(){
  client.loop();
}
