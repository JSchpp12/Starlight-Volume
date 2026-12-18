#pragma once

#include "star_volume/util/from_shader/RayVisibilityMetrics.hpp"

#include <optional>

namespace star::volume::from_shader
{
struct VisibilityDistanceInfo
{
    float cutoffPerceptionPercentage{0.0f};
    std::optional<RayVisibilityMetrics> rayMetrics{std::nullopt};
    std::optional<double> simpleDistance{std::nullopt};
};
} // namespace star::volume::from_shader