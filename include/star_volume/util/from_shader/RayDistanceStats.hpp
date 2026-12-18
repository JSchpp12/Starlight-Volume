#pragma once

namespace star::volume::from_shader
{

struct RayDistanceStats
{
    double average{0.0};
    double minimum{0.0};
    double median{0.0};
    int rayCount{0};
};
} // namespace star::volume::from_shader
