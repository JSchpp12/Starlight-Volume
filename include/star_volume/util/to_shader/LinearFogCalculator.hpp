#pragma once

#include "star_volume/struct/LinearFogInfo.hpp"
#include "star_volume/util/to_shader/FinalizedInfo.hpp"

namespace star::volume::to_shader
{
/// @brief Copies linear fog settings into the flat shader parameter block.
class LinearFogCalculator
{
  public:
    explicit LinearFogCalculator(const LinearFogInfo *linearInfo);

    bool operator()(FinalizedInfo &finalized) const noexcept;

  private:
    const LinearFogInfo *m_linearInfo;
};
} // namespace star::volume::to_shader
