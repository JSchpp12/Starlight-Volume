#pragma once

#include <nlohmann/json.hpp>

namespace star::volume::from_shader
{
struct RayVisibilityMetrics;
void to_json(nlohmann::json &j, const RayVisibilityMetrics &v);
void from_json(const nlohmann::json &j, RayVisibilityMetrics &v);
} // namespace star::volume::from_shader