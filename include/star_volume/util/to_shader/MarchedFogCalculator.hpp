#pragma once

#include "star_volume/struct/MarchedFogInfo.hpp"
#include "star_volume/util/to_shader/FinalizedInfo.hpp"

namespace star::volume::to_shader
{
/// @brief Copies marched fog settings into the flat shader parameter block.
class MarchedFogCalculator
{
  public:
    explicit MarchedFogCalculator(const MarchedFogInfo *marchedFogInfo);

    bool operator()(FinalizedInfo &finalized) const noexcept;

  private:
    const MarchedFogInfo *m_marchedFogInfo;
};
} // namespace star::volume::to_shader
