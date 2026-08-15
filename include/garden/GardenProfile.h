#pragma once

#include <optional>
#include <string>
#include <vector>

namespace smartincubator::garden {

struct PlantProfile {
  std::string id;
  std::string displayName;
  float minMoisturePercent = 35.0F;
  float maxMoisturePercent = 45.0F;
};

class GardenProfileRegistry {
 public:
  GardenProfileRegistry();

  const std::vector<PlantProfile>& all() const;
  std::vector<std::string> ids() const;
  std::optional<PlantProfile> findById(const std::string& id) const;

 private:
  std::vector<PlantProfile> profiles_;
};

}  // namespace smartincubator::garden
