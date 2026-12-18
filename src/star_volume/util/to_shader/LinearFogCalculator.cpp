#include "star_volume/util/to_shader/LinearFogCalculator.hpp"

namespace star::volume::to_shader
{
LinearFogCalculator::LinearFogCalculator(const LinearFogInfo *linearInfo) : m_linearInfo(linearInfo)
{
}

bool LinearFogCalculator::operator()(FinalizedInfo &finalized) const noexcept
{
    if (m_linearInfo == nullptr)
    {
        return false;
    }

    finalized.linearFog_nearDist = m_linearInfo->nearDist;
    finalized.linearFog_farDist = m_linearInfo->farDist;
    return true;
}
} // namespace star::volume::to_shader
