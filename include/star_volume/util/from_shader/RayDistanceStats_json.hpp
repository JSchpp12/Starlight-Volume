#pragma once

#include <nlohmann/json.hpp>

namespace star::volume::from_shader
{
struct RayDistanceStats;
void to_json(nlohmann::json &j, const RayDistanceStats &v);
void from_json(const nlohmann::json &j, RayDistanceStats &v);
} // namespace star::volume::from_shader
