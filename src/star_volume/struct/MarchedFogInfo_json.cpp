#include "star_volume/struct/MarchedFogInfo_json.hpp"
#include "star_volume/struct/MarchedFogInfo.hpp"

namespace star::volume
{
void to_json(nlohmann::json &j, const MarchedFogInfo &v)
{
    j = nlohmann::json{{"defaultDensity", v.defaultDensity},
                       {"sigmaAbsorption", v.getSigmaAbsorption()},
                       {"sigmaScattering", v.getSigmaScattering()},
                       {"lightPropertyDirG", v.getLightPropertyDirG()},
                       {"stepSizeDist", v.stepSizeDist},
                       {"stepSizeDist_light", v.stepSizeDist_light},
                       {"densityMultiplier", v.getDensityMultiplier()},
                       {"colorTransparencyCutoff", v.getColorTransparencyCutoff()},
                       {"distanceTransparencyCutoff", v.getDistanceTransparencyCutoff()},
                       {"lightExtinctionScale", v.getLightExtinctionScale()},
                       {"shadowBias", v.getShadowBias()}};
}

void from_json(const nlohmann::json &j, MarchedFogInfo &v)
{
    // Public fields
    v.defaultDensity = j.at("defaultDensity").get<float>();
    v.stepSizeDist = j.at("stepSizeDist").get<float>();
    v.stepSizeDist_light = j.at("stepSizeDist_light").get<float>();

    // Private fields via setters
    const float sigmaAbs = j.at("sigmaAbsorption").get<float>();
    const float sigmaSca = j.at("sigmaScattering").get<float>();
    const float g = j.at("lightPropertyDirG").get<float>();
    const float densityMulti = j.at("densityMultiplier").get<float>();
    const float colorTransparencyCutoff = j.at("colorTransparencyCutoff").get<float>();
    const float distanceTransparencyCutoff = j.at("distanceTransparencyCutoff").get<float>();
    const float lightExtinctionScale = j.at("lightExtinctionScale").get<float>();
    const float shadowBias = j.value("shadowBias", 0.01f);

    v.setSigmaAbsorption(sigmaAbs);
    v.setSigmaScattering(sigmaSca);
    v.setLightPropertyDirG(g);
    v.setDensityMultiplier(densityMulti);
    v.setColorTransparencyCutoff(colorTransparencyCutoff);
    v.setDistanceTransparencyCutoff(distanceTransparencyCutoff);
    v.setLightExtinctionScale(lightExtinctionScale);
    v.setShadowBias(shadowBias);
}
} // namespace star::volume
