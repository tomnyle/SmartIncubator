#pragma once

#include <cstdint>

#include "garden/GardenTypes.h"

namespace smartincubator::garden {

class SensorManager {
 public:
  bool updateSoilMoisture(float valuePercent, std::uint64_t nowMs);
  bool updateAirTemperature(float valueCelsius, std::uint64_t nowMs);
  bool updateAirHumidity(float valuePercent, std::uint64_t nowMs);

  const SensorReading& soilMoisture() const;
  const SensorReading& airTemperature() const;
  const SensorReading& airHumidity() const;

 private:
  static bool isFinite(float value);

  SensorReading soilMoisture_;
  SensorReading airTemperature_;
  SensorReading airHumidity_;
};

}  // namespace smartincubator::garden
