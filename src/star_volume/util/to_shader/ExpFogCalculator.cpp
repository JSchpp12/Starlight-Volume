#include "star_volume/util/to_shader/ExpFogCalculator.hpp"

#include <cmath>

namespace star::volume::to_shader
{
ExpFogCalculator::ExpFogCalculator(const ExpFogInfo *expFogInfo, const double cutoffPerceptionPercentage)
    : m_expFogInfo(expFogInfo), m_cutoffPerceptionPercentage(std::move(cutoffPerceptionPercentage))
{
}

bool ExpFogCalculator::operator()(FinalizedInfo &finalized) const noexcept
{
    if (m_expFogInfo == nullptr || m_expFogInfo->visibilityDistance <= 0.0f)
    {
        return false;
    }

    finalized.expFog_density = static_cast<float>(-std::log(1.0 - m_cutoffPerceptionPercentage) /
                                                  static_cast<double>(m_expFogInfo->visibilityDistance));
    return true;
}
} // namespace star::volume::to_shader
