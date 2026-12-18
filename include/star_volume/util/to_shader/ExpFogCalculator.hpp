#pragma once

#include "star_volume/struct/ExpFogInfo.hpp"
#include "star_volume/util/to_shader/FinalizedInfo.hpp"

namespace star::volume::to_shader
{
/// @brief Converts exponential fog settings into the flat shader parameter block.
class ExpFogCalculator
{
  public:
    ExpFogCalculator(const ExpFogInfo *expFogInfo, double cutoffPerceptionPercentage = 0.95);

    bool operator()(FinalizedInfo &finalized) const noexcept;

  private:
    const ExpFogInfo *m_expFogInfo;
    double m_cutoffPerceptionPercentage;
};
} // namespace star::volume::to_shader
