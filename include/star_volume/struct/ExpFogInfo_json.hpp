#pragma once

#include <nlohmann/json.hpp>

namespace star::volume
{
struct ExpFogInfo;

void to_json(nlohmann::json &j, const ExpFogInfo &v);
void from_json(const nlohmann::json &j, ExpFogInfo &v);
} // namespace star::volume
