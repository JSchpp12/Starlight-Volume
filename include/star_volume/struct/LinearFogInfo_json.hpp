#pragma once

#include <nlohmann/json.hpp>

namespace star::volume
{
struct LinearFogInfo;

void to_json(nlohmann::json &j, const LinearFogInfo &v);
void from_json(const nlohmann::json &j, LinearFogInfo &v);
} // namespace star::volume
