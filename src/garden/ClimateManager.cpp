#include "garden/ClimateManager.h"

#include <cmath>

namespace smartincubator::garden {

std::optional<ClimateEvent> ClimateManager::evaluateAuto(
    const SensorReading& airTemperature,
    const SensorReading& airHumidity,
    bool fanOn,
    bool mistOn) const {
  // Basic AUTO hook: if air readings are invalid, keep current outputs unchanged.
  if (!airTemperature.valid || !airHumidity.valid || !std::isfinite(airTemperature.value) || !std::isfinite(airHumidity.value)) {
    return std::nullopt;
  }

  // Conservative defaults for v1 hooks.
  const bool nextFanOn = airTemperature.value > 30.0F;
  const bool nextMistOn = airHumidity.value < 45.0F;
  if (nextFanOn == fanOn && nextMistOn == mistOn) {
    return std::nullopt;
  }
  return ClimateEvent{nextFanOn, nextMistOn};
}

std::optional<ClimateEvent> ClimateManager::applyManualFanCommand(bool desiredFanOn, bool fanOn, bool mistOn) const {
  if (desiredFanOn == fanOn) {
    return std::nullopt;
  }
  return ClimateEvent{desiredFanOn, mistOn};
}

std::optional<ClimateEvent> ClimateManager::applyManualMistCommand(bool desiredMistOn, bool fanOn, bool mistOn) const {
  if (desiredMistOn == mistOn) {
    return std::nullopt;
  }
  return ClimateEvent{fanOn, desiredMistOn};
}

}  // namespace smartincubator::garden
