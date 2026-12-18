#include "star_volume/struct/LinearFogInfo_json.hpp"
#include "star_volume/struct/LinearFogInfo.hpp"

namespace star::volume
{
void to_json(nlohmann::json &j, const LinearFogInfo &v)
{
    j = nlohmann::json{{"nearDist", v.nearDist}, {"farDist", v.farDist}};
}

void from_json(const nlohmann::json &j, LinearFogInfo &v)
{
    v.nearDist = j.at("nearDist").get<float>();
    v.farDist = j.at("farDist").get<float>();
}
} // namespace star::volume
