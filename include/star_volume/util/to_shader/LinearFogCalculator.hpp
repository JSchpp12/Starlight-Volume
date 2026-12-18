#pragma once

#include "star_volume/struct/LinearFogInfo.hpp"
#include "star_volume/util/to_shader/FinalizedInfo.hpp"

namespace star::volume::to_shader
{
/// @brief Copies linear fog settings into the flat shader parameter block.
class LinearFogCalculator
{
  public:
    LinearFogCalculator(const LinearFogInfo *linearInfo, double cutoffPerceptionPercentage = 0.95);

    bool operator()(FinalizedInfo &finalized) const noexcept;

  private:
    const LinearFogInfo *m_linearInfo;
    double m_cutoffPerceptionPercentage;
};
} // namespace star::volume::to_shader
