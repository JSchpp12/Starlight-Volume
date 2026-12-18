#include "star_volume/util/from_shader/LinearDistanceCalculator.hpp"

namespace star::volume::from_shader
{

DistanceCalculationResult LinearDistanceCalculator::calculate() const noexcept
{
    if (farDist < nearDist)
    {
        return std::unexpected(DistanceCalculatorException{DistanceCalculatorError::invalidLinearFogRange});
    }

    if (cutoffPerceptionPercentage <= 0.0f || cutoffPerceptionPercentage >= 1.0f)
    {
        return std::unexpected(DistanceCalculatorException{DistanceCalculatorError::invalidCutoffPerceptionPercentage});
    }

    auto calculateSimpleDistance = [](const double &near, const double &far, const double &cutoff) -> double {
        return near + cutoff * (far - near);
    };

    return VisibilityDistanceInfo{
        .cutoffPerceptionPercentage = cutoffPerceptionPercentage,
        .rayMetrics = std::nullopt,
        .simpleDistance = calculateSimpleDistance(static_cast<double>(nearDist), static_cast<double>(farDist),
                                                  static_cast<double>(cutoffPerceptionPercentage))};
}

} // namespace star::volume::from_shader
