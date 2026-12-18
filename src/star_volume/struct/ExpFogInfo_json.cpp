#include "star_volume/struct/ExpFogInfo_json.hpp"
#include "star_volume/struct/ExpFogInfo.hpp"

#include <starlight/core/Exceptions.hpp>

namespace star::volume
{
void to_json(nlohmann::json &j, const ExpFogInfo &v)
{
    j = nlohmann::json{{"visibilityDistance", v.visibilityDistance}};
}

void from_json(const nlohmann::json &j, ExpFogInfo &v)
{
    if (!j.contains("visibilityDistance"))
    {
        STAR_THROW("Missing required 'visibilityDistance' for the ExpFogInfo parsing");
    }

    v.visibilityDistance = j["visibilityDistance"];
}
} // namespace star::volume
