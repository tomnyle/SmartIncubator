#pragma once

#include <cstdint>
#include <limits>
#include <string>

namespace smartincubator::garden {

enum class ControlMode {
  Auto,
  Manual,
};

inline std::string toString(ControlMode mode) {
  return mode == ControlMode::Auto ? "AUTO" : "MANUAL";
}

inline bool parseControlMode(const std::string& value, ControlMode& mode) {
  if (value == "AUTO") {
    mode = ControlMode::Auto;
    return true;
  }
  if (value == "MANUAL") {
    mode = ControlMode::Manual;
    return true;
  }
  return false;
}

struct SensorReading {
  bool valid = false;
  float value = std::numeric_limits<float>::quiet_NaN();
  std::uint64_t timestampMs = 0;
};

struct GardenState {
  ControlMode mode = ControlMode::Auto;
  std::string profile = "vegetative";
  bool pumpOn = false;
  bool fanOn = false;
  bool mistOn = false;
};

struct MqttMessage {
  std::string topic;
  std::string payload;
  bool retained = false;
};

namespace topics {
constexpr const char* kAvailability = "smartfarm/garden/status";
constexpr const char* kModeSet = "smartfarm/garden/mode/set";
constexpr const char* kModeState = "smartfarm/garden/mode/state";
constexpr const char* kProfileSet = "smartfarm/garden/profile/set";
constexpr const char* kProfileState = "smartfarm/garden/profile/state";
constexpr const char* kPumpSet = "smartfarm/garden/pump/set";
constexpr const char* kPumpState = "smartfarm/garden/pump/state";
constexpr const char* kFanSet = "smartfarm/garden/fan/set";
constexpr const char* kFanState = "smartfarm/garden/fan/state";
constexpr const char* kMistSet = "smartfarm/garden/mist/set";
constexpr const char* kMistState = "smartfarm/garden/mist/state";
constexpr const char* kSoilMoisture = "smartfarm/garden/soil_moisture";
constexpr const char* kAirTemp = "smartfarm/garden/air_temp";
constexpr const char* kAirHumidity = "smartfarm/garden/air_humidity";
}  // namespace topics

}  // namespace smartincubator::garden
