#pragma once

#include "star_volume/struct/ExpFogInfo.hpp"
#include "star_volume/struct/LinearFogInfo.hpp"
#include "star_volume/struct/MarchedFogInfo.hpp"

namespace star::volume
{
class FogInfo
{
  public:
    LinearFogInfo linearInfo;
    ExpFogInfo expFogInfo;
    MarchedFogInfo marchedInfo;

    FogInfo() = default;

    FogInfo(const FogInfo &other)
        : linearInfo(other.linearInfo), expFogInfo(other.expFogInfo), marchedInfo(other.marchedInfo)
    {
    }

    FogInfo &operator=(const FogInfo &other)
    {
        this->linearInfo = other.linearInfo;
        this->expFogInfo = other.expFogInfo;
        this->marchedInfo = other.marchedInfo;
        return *this;
    }

    bool operator==(const FogInfo &other) const
    {
        return this->linearInfo == other.linearInfo && this->expFogInfo == other.expFogInfo &&
               this->marchedInfo == other.marchedInfo;
    }

    bool operator!=(const FogInfo &other) const
    {
        return this->linearInfo != other.linearInfo || this->expFogInfo != other.expFogInfo ||
               this->marchedInfo != other.marchedInfo;
    }
};
} // namespace star::volume
