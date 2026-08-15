#include "garden/GardenProfile.h"

#include <algorithm>

namespace smartincubator::garden {

GardenProfileRegistry::GardenProfileRegistry()
    : profiles_({
          {"seedling", "Seedling", 38.0F, 50.0F},
          {"vegetative", "Vegetative", 35.0F, 45.0F},
          {"flowering", "Flowering", 30.0F, 40.0F},
      }) {}

const std::vector<PlantProfile>& GardenProfileRegistry::all() const {
  return profiles_;
}

std::vector<std::string> GardenProfileRegistry::ids() const {
  std::vector<std::string> values;
  values.reserve(profiles_.size());
  for (const auto& profile : profiles_) {
    values.push_back(profile.id);
  }
  return values;
}

std::optional<PlantProfile> GardenProfileRegistry::findById(const std::string& id) const {
  const auto it = std::find_if(profiles_.begin(), profiles_.end(), [&id](const PlantProfile& profile) {
    return profile.id == id;
  });
  if (it == profiles_.end()) {
    return std::nullopt;
  }
  return *it;
}

}  // namespace smartincubator::garden
