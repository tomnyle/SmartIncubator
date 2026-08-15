#include "garden/SensorManager.h"

#include <cmath>
#include <limits>

namespace smartincubator::garden {

bool SensorManager::updateSoilMoisture(float valuePercent, std::uint64_t nowMs) {
  const bool valid = isFinite(valuePercent) && valuePercent >= 0.0F && valuePercent <= 100.0F;
  soilMoisture_.valid = valid;
  soilMoisture_.value = valid ? valuePercent : std::numeric_limits<float>::quiet_NaN();
  soilMoisture_.timestampMs = nowMs;
  return valid;
}

bool SensorManager::updateAirTemperature(float valueCelsius, std::uint64_t nowMs) {
  const bool valid = isFinite(valueCelsius) && valueCelsius >= -40.0F && valueCelsius <= 100.0F;
  airTemperature_.valid = valid;
  airTemperature_.value = valid ? valueCelsius : std::numeric_limits<float>::quiet_NaN();
  airTemperature_.timestampMs = nowMs;
  return valid;
}

bool SensorManager::updateAirHumidity(float valuePercent, std::uint64_t nowMs) {
  const bool valid = isFinite(valuePercent) && valuePercent >= 0.0F && valuePercent <= 100.0F;
  airHumidity_.valid = valid;
  airHumidity_.value = valid ? valuePercent : std::numeric_limits<float>::quiet_NaN();
  airHumidity_.timestampMs = nowMs;
  return valid;
}

const SensorReading& SensorManager::soilMoisture() const {
  return soilMoisture_;
}

const SensorReading& SensorManager::airTemperature() const {
  return airTemperature_;
}

const SensorReading& SensorManager::airHumidity() const {
  return airHumidity_;
}

bool SensorManager::isFinite(float value) {
  return std::isfinite(value);
}

}  // namespace smartincubator::garden
