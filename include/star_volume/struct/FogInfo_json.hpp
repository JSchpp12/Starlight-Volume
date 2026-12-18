#pragma once

#include <nlohmann/json.hpp>

namespace star::volume
{
class FogInfo;

void to_json(nlohmann::json &j, const FogInfo &v);
void from_json(const nlohmann::json &j, FogInfo &v);
} // namespace star::volume
