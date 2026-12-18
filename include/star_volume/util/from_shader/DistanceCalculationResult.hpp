#pragma once

#include "star_volume/util/from_shader/DistanceCalculatorException.hpp"
#include "star_volume/util/from_shader/VisibilityDistanceInfo.hpp"

#include <expected>

namespace star::volume::from_shader
{

using DistanceCalculationResult = std::expected<VisibilityDistanceInfo, DistanceCalculatorException>;
} // namespace star::volume::from_shader
