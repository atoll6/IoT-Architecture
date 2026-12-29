#include <bsec2.h>

const uint8_t IDS[] = {
  BSEC_OUTPUT_SENSOR_HEAT_COMPENSATED_TEMPERATURE,
  BSEC_OUTPUT_SENSOR_HEAT_COMPENSATED_HUMIDITY,
  BSEC_OUTPUT_CO2_EQUIVALENT,
  BSEC_OUTPUT_BREATH_VOC_EQUIVALENT,
  BSEC_OUTPUT_IAQ
};

struct ProcessedData {
  float compensatedTemp, compensatedHum, pressure, gasResistance, eCO2, bVoC, IAQ;
};

void *bsec; 

void setup() {
  bsec = malloc(bsec_get_instance_size_m());
  bsec_init_m(bsec);
  bsec_sensor_configuration_t req[5], required[BSEC_MAX_PHYSICAL_SENSOR];
  uint8_t nRequired = BSEC_MAX_PHYSICAL_SENSOR;
  for (int i = 0; i < 5; i++) req[i] = {BSEC_SAMPLE_RATE_LP, IDS[i]};
  bsec_update_subscription_m(bsec, req, 5, required, &nRequired);
}

ProcessedData process(float temp, float humidity, float pressure, float gasResistance) {
  ProcessedData output{};
  output.pressure = pressure;
  output.gasResistance = gasResistance;

  
  int64_t ts = millis() * 1000000LL;
  bsec_input_t in[4] = {
    {ts, temp,          1, BSEC_INPUT_TEMPERATURE},
    {ts, humidity,      1, BSEC_INPUT_HUMIDITY},
    {ts, pressure,      1, BSEC_INPUT_PRESSURE},
    {ts, gasResistance, 1, BSEC_INPUT_GASRESISTOR}
  };

  bsec_output_t results[BSEC_NUMBER_OUTPUTS];
  uint8_t n = BSEC_NUMBER_OUTPUTS;
  if (bsec_do_steps_m(bsec, in, 4, results, &n) != BSEC_OK) return output;

  for (int i = 0; i < n; i++) {
    if (results[i].sensor_id == BSEC_OUTPUT_SENSOR_HEAT_COMPENSATED_TEMPERATURE) output.compensatedTemp = results[i].signal;
    if (results[i].sensor_id == BSEC_OUTPUT_SENSOR_HEAT_COMPENSATED_HUMIDITY) output.compensatedHum = results[i].signal;
    if (results[i].sensor_id == BSEC_OUTPUT_CO2_EQUIVALENT) output.eCO2 = results[i].signal;
    if (results[i].sensor_id == BSEC_OUTPUT_BREATH_VOC_EQUIVALENT) output.bVoC = results[i].signal;
    if (results[i].sensor_id == BSEC_OUTPUT_IAQ) output.IAQ = results[i].signal;
  }

  return output;
}

void loop() {}