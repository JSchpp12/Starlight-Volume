#include "star_volume/util/to_shader/MarchedFogCalculator.hpp"

namespace star::volume::to_shader
{
MarchedFogCalculator::MarchedFogCalculator(const MarchedFogInfo *marchedFogInfo) : m_marchedFogInfo(marchedFogInfo)
{
}

bool MarchedFogCalculator::operator()(FinalizedInfo &finalized) const noexcept
{
    if (m_marchedFogInfo == nullptr)
    {
        return false;
    }

    finalized.marchedFog_defaultDensity = m_marchedFogInfo->defaultDensity;
    finalized.marchedFog_sigmaAbsorption = m_marchedFogInfo->getSigmaAbsorption();
    finalized.marchedFog_sigmaScattering = m_marchedFogInfo->getSigmaScattering();
    finalized.marchedFog_lightPropertyDirG = m_marchedFogInfo->getLightPropertyDirG();
    finalized.marchedFog_stepSizeDist = m_marchedFogInfo->stepSizeDist;
    finalized.marchedFog_stepSizeDist_light = m_marchedFogInfo->stepSizeDist_light;
    finalized.marchedFog_densityMultiplier = m_marchedFogInfo->getDensityMultiplier();
    finalized.marchedFog_colorTransparencyCutoff = m_marchedFogInfo->getColorTransparencyCutoff();
    finalized.marchedFog_distanceTransparencyCutoff = m_marchedFogInfo->getDistanceTransparencyCutoff();
    finalized.marchedFog_lightExtinctionScale = m_marchedFogInfo->getLightExtinctionScale();
    finalized.marchedFog_shadowBias = m_marchedFogInfo->getShadowBias();
    return true;
}
} // namespace star::volume::to_shader
