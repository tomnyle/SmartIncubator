#include "garden/GardenMqttService.h"

#include <sstream>

namespace smartincubator::garden {
namespace {

std::string onOff(bool value) {
  return value ? "ON" : "OFF";
}

std::string joinQuoted(const std::vector<std::string>& values) {
  std::ostringstream ss;
  for (std::size_t i = 0; i < values.size(); ++i) {
    if (i > 0) {
      ss << ',';
    }
    ss << '"' << values[i] << '"';
  }
  return ss.str();
}

}  // namespace

GardenMqttService::GardenMqttService(std::string deviceId) : deviceId_(std::move(deviceId)) {}

MqttMessage GardenMqttService::lastWill() const {
  return {topics::kAvailability, "offline", true};
}

std::vector<std::string> GardenMqttService::commandSubscriptions() const {
  return {topics::kModeSet, topics::kProfileSet, topics::kPumpSet, topics::kFanSet, topics::kMistSet};
}

std::vector<MqttMessage> GardenMqttService::publishOnlineState(
    const GardenState& state,
    const std::vector<std::string>& profiles) const {
  std::vector<MqttMessage> messages;
  messages.push_back({topics::kAvailability, "online", true});

  const auto stateMessages = publishState(state);
  messages.insert(messages.end(), stateMessages.begin(), stateMessages.end());

  const auto discoveryMessages = publishDiscovery(profiles);
  messages.insert(messages.end(), discoveryMessages.begin(), discoveryMessages.end());
  return messages;
}

std::vector<MqttMessage> GardenMqttService::publishState(const GardenState& state) const {
  return {
      {topics::kModeState, toString(state.mode), true},
      {topics::kProfileState, state.profile, true},
      {topics::kPumpState, onOff(state.pumpOn), true},
      {topics::kFanState, onOff(state.fanOn), true},
      {topics::kMistState, onOff(state.mistOn), true},
  };
}

std::vector<MqttMessage> GardenMqttService::publishSensorState(
    const SensorReading& soilMoisture,
    const SensorReading& airTemp,
    const SensorReading& airHumidity) const {
  std::vector<MqttMessage> messages;
  if (soilMoisture.valid) {
    messages.push_back({topics::kSoilMoisture, std::to_string(soilMoisture.value), false});
  }
  if (airTemp.valid) {
    messages.push_back({topics::kAirTemp, std::to_string(airTemp.value), false});
  }
  if (airHumidity.valid) {
    messages.push_back({topics::kAirHumidity, std::to_string(airHumidity.value), false});
  }
  return messages;
}

std::vector<MqttMessage> GardenMqttService::publishDiscovery(const std::vector<std::string>& profiles) const {
  const std::string deviceJson = makeDeviceJson();
  std::vector<MqttMessage> messages;

  auto availability = std::string{"\"availability\":[{\"topic\":\""} + topics::kAvailability +
                      "\",\"payload_available\":\"online\",\"payload_not_available\":\"offline\"}]";

  messages.push_back({"homeassistant/select/" + deviceId_ + "/garden_mode/config",
                      "{" + availability +
                          ",\"name\":\"Garden Mode\",\"unique_id\":\"" + deviceId_ +
                          "_garden_mode\",\"command_topic\":\"" + topics::kModeSet +
                          "\",\"state_topic\":\"" + topics::kModeState +
                          "\",\"options\":[\"AUTO\",\"MANUAL\"],\"device\":" + deviceJson + "}",
                      true});

  messages.push_back({"homeassistant/select/" + deviceId_ + "/garden_profile/config",
                      "{" + availability +
                          ",\"name\":\"Garden Profile\",\"unique_id\":\"" + deviceId_ +
                          "_garden_profile\",\"command_topic\":\"" + topics::kProfileSet +
                          "\",\"state_topic\":\"" + topics::kProfileState +
                          "\",\"options\":[" + joinQuoted(profiles) + "],\"device\":" + deviceJson + "}",
                      true});

  const struct SwitchConfig {
    const char* key;
    const char* name;
    const char* command;
    const char* state;
  } switches[] = {
      {"pump", "Garden Pump", topics::kPumpSet, topics::kPumpState},
      {"fan", "Garden Fan", topics::kFanSet, topics::kFanState},
      {"mist", "Garden Mist", topics::kMistSet, topics::kMistState},
  };

  for (const auto& sw : switches) {
    messages.push_back({"homeassistant/switch/" + deviceId_ + "/" + sw.key + "/config",
                        "{" + availability +
                            ",\"name\":\"" + sw.name + "\",\"unique_id\":\"" + deviceId_ + "_" + sw.key +
                            "\",\"command_topic\":\"" + sw.command + "\",\"state_topic\":\"" + sw.state +
                            "\",\"payload_on\":\"ON\",\"payload_off\":\"OFF\",\"device\":" + deviceJson + "}",
                        true});
  }

  const struct SensorConfig {
    const char* key;
    const char* name;
    const char* state;
    const char* unit;
    const char* clazz;
  } sensors[] = {
      {"soil_moisture", "Garden Soil Moisture", topics::kSoilMoisture, "%", "humidity"},
      {"air_temp", "Garden Air Temperature", topics::kAirTemp, "°C", "temperature"},
      {"air_humidity", "Garden Air Humidity", topics::kAirHumidity, "%", "humidity"},
  };

  for (const auto& sensor : sensors) {
    messages.push_back({"homeassistant/sensor/" + deviceId_ + "/" + sensor.key + "/config",
                        "{" + availability +
                            ",\"name\":\"" + sensor.name + "\",\"unique_id\":\"" + deviceId_ + "_" + sensor.key +
                            "\",\"state_topic\":\"" + sensor.state +
                            "\",\"unit_of_measurement\":\"" + sensor.unit +
                            "\",\"device_class\":\"" + sensor.clazz + "\",\"device\":" + deviceJson + "}",
                        true});
  }

  return messages;
}

std::string GardenMqttService::makeDeviceJson() const {
  return "{\"identifiers\":[\"" + deviceId_ + "\"],\"name\":\"Smart Garden\",\"manufacturer\":\"SmartFarm\",\"model\":\"Garden Controller\"}";
}

}  // namespace smartincubator::garden
