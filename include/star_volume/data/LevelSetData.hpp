#pragma once

#include "star_volume/data/VolumeDataBase.hpp"

namespace star::volume
{
class LevelSetData : public VolumeDataBase
{
  public:
    LevelSetData(std::string pathToFile, openvdb::GridClass gridClass)
        : VolumeDataBase(std::move(pathToFile), std::move(gridClass))
    {
    }

    virtual ~LevelSetData() = default;

  private:
    virtual void convertVolumeFormat(openvdb::SharedPtr<openvdb::FloatGrid> &grid) const override;
};
} // namespace star::volume
