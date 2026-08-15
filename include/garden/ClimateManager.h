#pragma once

#include <optional>

#include "garden/GardenTypes.h"

namespace smartincubator::garden {

struct ClimateEvent {
  bool fanOn = false;
  bool mistOn = false;
};

class ClimateManager {
 public:
  std::optional<ClimateEvent> evaluateAuto(const SensorReading& airTemperature, const SensorReading& airHumidity, bool fanOn, bool mistOn) const;

  std::optional<ClimateEvent> applyManualFanCommand(bool desiredFanOn, bool fanOn, bool mistOn) const;
  std::optional<ClimateEvent> applyManualMistCommand(bool desiredMistOn, bool fanOn, bool mistOn) const;
};

}  // namespace smartincubator::garden
