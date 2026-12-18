#include "star_volume/util/from_shader/RayVisibilityMetrics_json.hpp"
#include "star_volume/util/from_shader/RayVisibilityMetrics.hpp"
#include "star_volume/util/from_shader/RayDistanceStats_json.hpp"

namespace star::volume::from_shader
{

void to_json(nlohmann::json &j, const RayVisibilityMetrics &v)
{
    nlohmann::json inc;
    to_json(inc, v.includingInvalidRays);
    nlohmann::json exc;
    to_json(exc, v.excludingInvalidRays);

    j = nlohmann::json{{"includingInvalidRays", inc}, {"excludingInvalidRays", exc}};
}

void from_json(const nlohmann::json &j, RayVisibilityMetrics &v)
{
    from_json(j["includingInvalidRays"], v.includingInvalidRays);
    from_json(j["excludingInvalidRays"], v.excludingInvalidRays);
}

} // namespace star::volume::from_shader