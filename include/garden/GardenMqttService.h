#pragma once

#include <string>
#include <vector>

#include "garden/GardenTypes.h"

namespace smartincubator::garden {

class GardenMqttService {
 public:
  explicit GardenMqttService(std::string deviceId);

  MqttMessage lastWill() const;
  std::vector<std::string> commandSubscriptions() const;

  std::vector<MqttMessage> publishOnlineState(const GardenState& state, const std::vector<std::string>& profiles) const;
  std::vector<MqttMessage> publishState(const GardenState& state) const;
  std::vector<MqttMessage> publishSensorState(const SensorReading& soilMoisture, const SensorReading& airTemp, const SensorReading& airHumidity) const;

  std::vector<MqttMessage> publishDiscovery(const std::vector<std::string>& profiles) const;

 private:
  std::string makeDeviceJson() const;
  std::string deviceId_;
};

}  // namespace smartincubator::garden
