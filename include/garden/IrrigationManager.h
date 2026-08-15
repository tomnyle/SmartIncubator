#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include "garden/GardenTypes.h"

namespace smartincubator::garden {

struct IrrigationConfig {
  float minMoisturePercent = 35.0F;
  float maxMoisturePercent = 45.0F;
  std::uint64_t lockoutMs = 30000;
  std::uint64_t maxRuntimeMs = 120000;
};

struct IrrigationEvent {
  bool pumpOn = false;
  std::string reason;
};

class IrrigationManager {
 public:
  explicit IrrigationManager(IrrigationConfig config = {});

  void setConfig(const IrrigationConfig& config);
  const IrrigationConfig& config() const;

  std::optional<IrrigationEvent> evaluateAuto(std::uint64_t nowMs, const SensorReading& soilMoisture, bool pumpCurrentlyOn);
  std::optional<IrrigationEvent> applyManualCommand(bool desiredPumpOn, std::uint64_t nowMs, bool pumpCurrentlyOn);

 private:
  bool lockoutElapsed(std::uint64_t nowMs) const;

  IrrigationConfig config_;
  bool hasTransition_ = false;
  std::uint64_t lastTransitionAtMs_ = 0;
  std::uint64_t autoPumpOnSinceMs_ = 0;
};

}  // namespace smartincubator::garden
