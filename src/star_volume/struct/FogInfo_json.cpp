#include "star_volume/struct/FogInfo_json.hpp"
#include "star_volume/struct/ExpFogInfo_json.hpp"
#include "star_volume/struct/FogInfo.hpp"
#include "star_volume/struct/LinearFogInfo_json.hpp"
#include "star_volume/struct/MarchedFogInfo_json.hpp"

namespace star::volume
{
void to_json(nlohmann::json &j, const FogInfo &v)
{
    nlohmann::json linearData;
    to_json(linearData, v.linearInfo);
    nlohmann::json expData;
    to_json(expData, v.expFogInfo);
    nlohmann::json marchedData;
    to_json(marchedData, v.marchedInfo);

    j = nlohmann::json{{"linearInfo", linearData},
                       {"expFogInfo", expData},
                       {"marchedInfo", marchedData}};
}

void from_json(const nlohmann::json &j, FogInfo &v)
{
    if (j.contains("linearInfo"))
        from_json(j["linearInfo"], v.linearInfo);
    if (j.contains("expFogInfo"))
        from_json(j["expFogInfo"], v.expFogInfo);
    if (j.contains("marchedInfo"))
        from_json(j["marchedInfo"], v.marchedInfo);
}
} // namespace star::volume
