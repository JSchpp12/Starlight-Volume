#include "star_volume/util/from_shader/ExponentialDistanceCalculator.hpp"

#include <cmath>

namespace star::volume::from_shader
{

DistanceCalculationResult ExponentialDistanceCalculator::calculate() const noexcept
{
    if (density <= 0.0f)
    {
        return std::unexpected(DistanceCalculatorException{DistanceCalculatorError::invalidExponentialDensity});
    }

    if (cutoffPerceptionPercentage <= 0.0f || cutoffPerceptionPercentage >= 1.0f)
    {
        return std::unexpected(DistanceCalculatorException{DistanceCalculatorError::invalidCutoffPerceptionPercentage});
    }

    auto calculateSimpleDistance = [](const double &density, const double &cutoff) -> double {
        return -std::log(1.0 - cutoff) / density;
    };

    return VisibilityDistanceInfo{.cutoffPerceptionPercentage = cutoffPerceptionPercentage,
                                  .rayMetrics = std::nullopt,
                                  .simpleDistance = calculateSimpleDistance(
                                      static_cast<double>(density), static_cast<double>(cutoffPerceptionPercentage))};
}

} // namespace star::volume::from_shader
