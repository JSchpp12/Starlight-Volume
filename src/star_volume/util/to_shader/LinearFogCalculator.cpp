#include "star_volume/util/to_shader/LinearFogCalculator.hpp"

#include <cassert>

namespace star::volume::to_shader
{
LinearFogCalculator::LinearFogCalculator(const LinearFogInfo *linearInfo, double cutoffPerceptionPercentage)
    : m_linearInfo(linearInfo), m_cutoffPerceptionPercentage(std::move(cutoffPerceptionPercentage))
{
}

bool LinearFogCalculator::operator()(FinalizedInfo &finalized) const noexcept
{
    if (m_linearInfo == nullptr)
    {
        return false;
    }

    auto calculateFarDistForPercentage = [&](const double &near, const double &far, const double &cutoff) -> float {
        assert(m_cutoffPerceptionPercentage >= 0.0 && m_cutoffPerceptionPercentage <= 1.0);

        const double fullySaturatedDistance = near + (far - near) / cutoff;
        return static_cast<float>(fullySaturatedDistance);
    };

    finalized.linearFog_nearDist = m_linearInfo->nearDist;
    finalized.linearFog_farDist = calculateFarDistForPercentage(static_cast<double>(m_linearInfo->nearDist),
                                                                static_cast<double>(m_linearInfo->farDist),
                                                                static_cast<double>(m_cutoffPerceptionPercentage));
    return true;
}
} // namespace star::volume::to_shader
