#include "garden/GardenSystem.h"

namespace smartincubator::garden {

GardenSystem::GardenSystem(std::string deviceId)
    : mqtt_(std::move(deviceId)) {
  if (!profiles_.findById(state_.profile).has_value() && !profiles_.all().empty()) {
    state_.profile = profiles_.all().front().id;
  }
}

std::vector<std::string> GardenSystem::subscriptions() const {
  return mqtt_.commandSubscriptions();
}

MqttMessage GardenSystem::lastWill() const {
  return mqtt_.lastWill();
}

std::vector<MqttMessage> GardenSystem::onMqttConnected() const {
  return mqtt_.publishOnlineState(state_, profiles_.ids());
}

std::vector<MqttMessage> GardenSystem::onMqttCommand(
    const std::string& topic,
    const std::string& payload,
    std::uint64_t nowMs) {
  bool changed = false;

  if (topic == topics::kModeSet) {
    ControlMode mode = state_.mode;
    if (parseControlMode(payload, mode) && mode != state_.mode) {
      state_.mode = mode;
      changed = true;
    }
  } else if (topic == topics::kProfileSet) {
    if (profiles_.findById(payload).has_value() && payload != state_.profile) {
      state_.profile = payload;
      if (const auto profile = profiles_.findById(payload)) {
        irrigation_.setConfig({profile->minMoisturePercent, profile->maxMoisturePercent,
                               irrigation_.config().lockoutMs, irrigation_.config().maxRuntimeMs});
      }
      changed = true;
    }
  } else if (topic == topics::kPumpSet) {
    if (state_.mode == ControlMode::Manual) {
      const bool desired = payload == "ON";
      if (payload == "ON" || payload == "OFF") {
        if (const auto event = irrigation_.applyManualCommand(desired, nowMs, state_.pumpOn)) {
          state_.pumpOn = event->pumpOn;
          changed = true;
        }
      }
    }
  } else if (topic == topics::kFanSet) {
    if (payload == "ON" || payload == "OFF") {
      if (const auto event = climate_.applyManualFanCommand(payload == "ON", state_.fanOn, state_.mistOn)) {
        state_.fanOn = event->fanOn;
        state_.mistOn = event->mistOn;
        changed = true;
      }
    }
  } else if (topic == topics::kMistSet) {
    if (payload == "ON" || payload == "OFF") {
      if (const auto event = climate_.applyManualMistCommand(payload == "ON", state_.fanOn, state_.mistOn)) {
        state_.fanOn = event->fanOn;
        state_.mistOn = event->mistOn;
        changed = true;
      }
    }
  }

  if (!changed) {
    return {};
  }
  return emitState();
}

void GardenSystem::setMode(ControlMode mode) {
  state_.mode = mode;
}

void GardenSystem::setProfile(const std::string& profileId) {
  if (const auto profile = profiles_.findById(profileId)) {
    state_.profile = profileId;
    irrigation_.setConfig({profile->minMoisturePercent, profile->maxMoisturePercent,
                           irrigation_.config().lockoutMs, irrigation_.config().maxRuntimeMs});
  }
}

bool GardenSystem::updateSoilMoisture(float valuePercent, std::uint64_t nowMs) {
  return sensors_.updateSoilMoisture(valuePercent, nowMs);
}

bool GardenSystem::updateAirTemperature(float valueCelsius, std::uint64_t nowMs) {
  return sensors_.updateAirTemperature(valueCelsius, nowMs);
}

bool GardenSystem::updateAirHumidity(float valuePercent, std::uint64_t nowMs) {
  return sensors_.updateAirHumidity(valuePercent, nowMs);
}

std::vector<MqttMessage> GardenSystem::tick(std::uint64_t nowMs) {
  bool changed = false;

  if (state_.mode == ControlMode::Auto) {
    if (const auto event = irrigation_.evaluateAuto(nowMs, sensors_.soilMoisture(), state_.pumpOn)) {
      if (state_.pumpOn != event->pumpOn) {
        state_.pumpOn = event->pumpOn;
        changed = true;
      }
    }

    if (const auto event = climate_.evaluateAuto(sensors_.airTemperature(), sensors_.airHumidity(), state_.fanOn, state_.mistOn)) {
      if (state_.fanOn != event->fanOn || state_.mistOn != event->mistOn) {
        state_.fanOn = event->fanOn;
        state_.mistOn = event->mistOn;
        changed = true;
      }
    }
  }

  auto messages = mqtt_.publishSensorState(sensors_.soilMoisture(), sensors_.airTemperature(), sensors_.airHumidity());
  if (changed) {
    const auto stateMessages = emitState();
    messages.insert(messages.end(), stateMessages.begin(), stateMessages.end());
  }
  return messages;
}

const GardenState& GardenSystem::state() const {
  return state_;
}

std::vector<MqttMessage> GardenSystem::emitState() const {
  return mqtt_.publishState(state_);
}

}  // namespace smartincubator::garden
