#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "garden/ClimateManager.h"
#include "garden/GardenMqttService.h"
#include "garden/GardenProfile.h"
#include "garden/IrrigationManager.h"
#include "garden/SensorManager.h"

namespace smartincubator::garden {

class GardenSystem {
 public:
  explicit GardenSystem(std::string deviceId);

  std::vector<std::string> subscriptions() const;
  MqttMessage lastWill() const;

  std::vector<MqttMessage> onMqttConnected() const;
  std::vector<MqttMessage> onMqttCommand(const std::string& topic, const std::string& payload, std::uint64_t nowMs);

  void setMode(ControlMode mode);
  void setProfile(const std::string& profileId);

  bool updateSoilMoisture(float valuePercent, std::uint64_t nowMs);
  bool updateAirTemperature(float valueCelsius, std::uint64_t nowMs);
  bool updateAirHumidity(float valuePercent, std::uint64_t nowMs);

  std::vector<MqttMessage> tick(std::uint64_t nowMs);

  const GardenState& state() const;

 private:
  std::vector<MqttMessage> emitState() const;

  GardenProfileRegistry profiles_;
  SensorManager sensors_;
  IrrigationManager irrigation_;
  ClimateManager climate_;
  GardenMqttService mqtt_;
  GardenState state_;
};

}  // namespace smartincubator::garden
