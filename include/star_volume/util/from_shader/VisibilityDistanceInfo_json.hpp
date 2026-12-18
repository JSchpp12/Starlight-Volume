#pragma once

#include <nlohmann/json.hpp>

namespace star::volume::from_shader
{
struct VisibilityDistanceInfo;
void to_json(nlohmann::json &j, const VisibilityDistanceInfo &v);
void from_json(const nlohmann::json &j, VisibilityDistanceInfo &v);
} // namespace star::volume::from_shader
