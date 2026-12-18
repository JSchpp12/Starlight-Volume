#pragma once

namespace star::volume
{
struct ExpFogInfo
{
    float visibilityDistance = 0.0f;

    bool operator==(const ExpFogInfo &other) const
    {
        return this->visibilityDistance == other.visibilityDistance;
    }

    bool operator!=(const ExpFogInfo &other) const
    {
        return this->visibilityDistance != other.visibilityDistance;
    }
};
} // namespace star::volume
