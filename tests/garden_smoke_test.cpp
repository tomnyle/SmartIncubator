#include <cassert>
#include <cstdint>
#include <string>

#include "garden/GardenSystem.h"

using smartincubator::garden::ControlMode;
using smartincubator::garden::GardenSystem;

int main() {
  GardenSystem system("device123");

  const auto online = system.onMqttConnected();
  bool hasAvailability = false;
  bool hasDiscovery = false;
  for (const auto& message : online) {
    if (message.topic == "smartfarm/garden/status" && message.payload == "online" && message.retained) {
      hasAvailability = true;
    }
    if (message.topic.find("homeassistant/") == 0) {
      hasDiscovery = true;
    }
  }
  assert(hasAvailability);
  assert(hasDiscovery);

  std::uint64_t t = 1000;
  system.setMode(ControlMode::Auto);
  assert(system.updateSoilMoisture(20.0F, t));
  auto msg = system.tick(t);
  bool pumpOn = false;
  for (const auto& m : msg) {
    if (m.topic == "smartfarm/garden/pump/state" && m.payload == "ON") {
      pumpOn = true;
    }
  }
  assert(pumpOn);

  t += 10000;  // lockout not elapsed
  assert(system.updateSoilMoisture(60.0F, t));
  msg = system.tick(t);
  bool lockoutStillOn = system.state().pumpOn;
  assert(lockoutStillOn);

  t += 25000;  // lockout elapsed
  msg = system.tick(t);
  bool pumpOff = false;
  for (const auto& m : msg) {
    if (m.topic == "smartfarm/garden/pump/state" && m.payload == "OFF") {
      pumpOff = true;
    }
  }
  assert(pumpOff);

  t += 1000;
  system.onMqttCommand("smartfarm/garden/mode/set", "MANUAL", t);
  system.onMqttCommand("smartfarm/garden/pump/set", "ON", t);
  assert(system.state().pumpOn);

  t += 1000;
  assert(system.updateSoilMoisture(80.0F, t));
  msg = system.tick(t);
  (void)msg;
  assert(system.state().pumpOn);

  t += 1000;
  assert(!system.updateSoilMoisture(-1.0F, t));
  msg = system.tick(t);
  for (const auto& m : msg) {
    assert(m.topic != "smartfarm/garden/soil_moisture");
  }

  t += 1000;
  system.onMqttCommand("smartfarm/garden/mode/set", "AUTO", t);
  system.onMqttCommand("smartfarm/garden/profile/set", "flowering", t);
  assert(system.updateSoilMoisture(20.0F, t));
  msg = system.tick(t);
  assert(system.state().pumpOn);

  t += 121000;  // safety timeout exceeded
  msg = system.tick(t);
  assert(!system.state().pumpOn);

  return 0;
}
