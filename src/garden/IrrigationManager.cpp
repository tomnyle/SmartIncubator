#include "garden/IrrigationManager.h"

#include <cmath>

namespace smartincubator::garden {

IrrigationManager::IrrigationManager(IrrigationConfig config) : config_(config) {}

void IrrigationManager::setConfig(const IrrigationConfig& config) {
  config_ = config;
}

const IrrigationConfig& IrrigationManager::config() const {
  return config_;
}

std::optional<IrrigationEvent> IrrigationManager::evaluateAuto(
    std::uint64_t nowMs,
    const SensorReading& soilMoisture,
    bool pumpCurrentlyOn) {
  if (pumpCurrentlyOn && autoPumpOnSinceMs_ > 0 && nowMs - autoPumpOnSinceMs_ >= config_.maxRuntimeMs) {
    hasTransition_ = true;
    lastTransitionAtMs_ = nowMs;
    autoPumpOnSinceMs_ = 0;
    return IrrigationEvent{false, "AUTO_SAFETY_TIMEOUT"};
  }

  if (!soilMoisture.valid || !std::isfinite(soilMoisture.value)) {
    if (!pumpCurrentlyOn) {
      autoPumpOnSinceMs_ = 0;
    }
    return std::nullopt;
  }

  const bool shouldTurnOn = soilMoisture.value < config_.minMoisturePercent;
  const bool shouldTurnOff = soilMoisture.value >= config_.maxMoisturePercent;

  if (shouldTurnOn == shouldTurnOff) {
    if (!pumpCurrentlyOn) {
      autoPumpOnSinceMs_ = 0;
    }
    return std::nullopt;
  }

  const bool desired = shouldTurnOn;
  if (desired == pumpCurrentlyOn) {
    if (pumpCurrentlyOn && autoPumpOnSinceMs_ == 0) {
      autoPumpOnSinceMs_ = nowMs;
    }
    return std::nullopt;
  }

  if (!lockoutElapsed(nowMs)) {
    return std::nullopt;
  }

  hasTransition_ = true;
  lastTransitionAtMs_ = nowMs;
  if (desired) {
    autoPumpOnSinceMs_ = nowMs;
    return IrrigationEvent{true, "AUTO_BELOW_MIN"};
  }

  autoPumpOnSinceMs_ = 0;
  return IrrigationEvent{false, "AUTO_AT_OR_ABOVE_MAX"};
}

std::optional<IrrigationEvent> IrrigationManager::applyManualCommand(
    bool desiredPumpOn,
    std::uint64_t nowMs,
    bool pumpCurrentlyOn) {
  if (desiredPumpOn == pumpCurrentlyOn) {
    return std::nullopt;
  }

  hasTransition_ = true;
  lastTransitionAtMs_ = nowMs;
  autoPumpOnSinceMs_ = 0;
  return IrrigationEvent{desiredPumpOn, "MANUAL_COMMAND"};
}

bool IrrigationManager::lockoutElapsed(std::uint64_t nowMs) const {
  return !hasTransition_ || nowMs - lastTransitionAtMs_ >= config_.lockoutMs;
}

}  // namespace smartincubator::garden
