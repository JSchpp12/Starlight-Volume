#pragma once

#include <nlohmann/json.hpp>

namespace star::volume
{
struct MarchedFogInfo;

void to_json(nlohmann::json &j, const MarchedFogInfo &v);
void from_json(const nlohmann::json &j, MarchedFogInfo &v);
} // namespace star::volume
