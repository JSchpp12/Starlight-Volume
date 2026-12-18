#include "star_volume/struct/ExpFogInfo_json.hpp"
#include "star_volume/struct/ExpFogInfo.hpp"

namespace star::volume
{
void to_json(nlohmann::json &j, const ExpFogInfo &v)
{
    j = nlohmann::json{{"density", v.density}};
}

void from_json(const nlohmann::json &j, ExpFogInfo &v)
{
    v.density = j.at("density").get<float>();
}
} // namespace star::volume
