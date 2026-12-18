#pragma once

namespace star::volume
{
struct ExpFogInfo
{
    float density = 0.0f;

    ExpFogInfo() = default;

    ExpFogInfo(float density) : density(density)
    {
    }

    bool operator==(const ExpFogInfo &other) const
    {
        return this->density == other.density;
    }

    bool operator!=(const ExpFogInfo &other) const
    {
        return this->density != other.density;
    }
};
} // namespace star::volume
