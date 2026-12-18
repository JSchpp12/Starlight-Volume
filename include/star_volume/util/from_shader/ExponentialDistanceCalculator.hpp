#pragma once

#include "star_volume/util/from_shader/DistanceCalculationResult.hpp"

namespace star::volume::from_shader
{

/// @brief Computes the visibility distance of the exponential fog model as the distance from the camera at which @ref
/// cutoffPerceptionPercentage of the scene contrast has been lost to fog.
struct ExponentialDistanceCalculator
{
    ExponentialDistanceCalculator(const float density, const float cutoffPerceptionPercentage = 0.95f)
        : density(density), cutoffPerceptionPercentage(cutoffPerceptionPercentage)
    {
    }

    /// @brief Density of the exponential fog -- as applied via: fogAmount = 1.0 - exp(-density * distance)
    float density{0.0f};
    /// @brief Portion of scene contrast that must be lost to fog for a pixel to be considered "not visible"
    float cutoffPerceptionPercentage{0.95f};

    DistanceCalculationResult calculate() const noexcept;
};
} // namespace star::volume::from_shader
