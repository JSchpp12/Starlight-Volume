#pragma once

#include "star_volume/util/from_shader/RayDistanceStats.hpp"

namespace star::volume::from_shader
{
struct RayVisibilityMetrics
{
    RayDistanceStats includingInvalidRays;
    RayDistanceStats excludingInvalidRays;
};
} // namespace star::volume::from_shader