#include <WiFi.h> 
#include <PubSubClient.h>
#include <ArduinoJson.h>

#define PORT 1883
#define SSID  "SSID"
#define PASSWORD  "PASSWORD%"

#define MQTT_SERVER "BROKER_IP"
#define MQTT_USER "USER_ID"
#define MQTT_PASSWORD "MQTT_USER_PASSWORD"

struct ProcessedData {
  float compensatedTemp, compensatedHum, pressure, gasResistance, eCO2, bVoC, IAQ;
};

ProcessedData processedData;

WiFiClient sensorNode; // Create wifi client object to use wifi

PubSubClient client(sensorNode); //create mqtt client

StaticJsonDocument<200> data; //create json object of size 200 bytes

const char* topic = "bsec/data"; // Name of topic to publish to
const char* esp_id = "Node 1"; // !!!!!!!! CHANGE FOR EACH NODE !!!!!!!!!!!!

void connect_wifi(){ //Function to establish wifi connection
  Serial.println("Connecting WiFi...");
  WiFi.begin(SSID, PASSWORD);

  while(WiFi.status() != WL_CONNECTED){ // keep trying to connect to wifi
    Serial.print(".");
    delay(100);
  }
  Serial.println("Connected to WiFi.");
}

void reconnect_mqtt(){ //Function to set up the mqtt communication
  client.setServer(MQTT_SERVER, PORT);
  Serial.println("Connecting MQTT...");
  
  while(!client.connected()){ //keep trying until connected to mqtt

    if(client.connect(esp_id, MQTT_USER, MQTT_PASSWORD)){ 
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
  data["id"] = esp_id; 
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

void publish_sensor_values(){
  if(!client.connected()) reconnect_mqtt(); //if no mqtt connection exists, try reconnecting

  // Format data into string and publish it
  char buffer[200];
  data_to_send(buffer, sizeof(buffer));
  client.publish(topic, buffer, false);
  delay(500);

  Serial.print("Data published: ");
  Serial.println(buffer);
}

void setup(){
  Serial.begin(115200);
  connect_wifi();
  reconnect_mqtt();
}

void loop(){
  publish_sensor_values();
  client.loop();
}