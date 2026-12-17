#pragma once

#include "star_volume/command/VDBQueryResult.hpp"
#include "star_volume/command/VDBTypes.hpp"

#include <star_common/IServiceCommand.hpp>

#include <string_view>
#include <utility>

namespace star::volume::command
{
namespace get_vdb_registration
{
inline constexpr const char *GetTypeName()
{
    return "vdbGR";
}
} // namespace get_vdb_registration

/// @brief Resolve the volume library entries matching @p key.
/// @details A default-constructed command selects the whole library. The reply is a non-copyable, non-moveable
/// VDBQueryResult that lives in this command: the service fills it in place during the synchronous dispatch and
/// keeps the matched view private, so callers read entries through the result and cannot hold onto the view.
struct GetVDBRegistration : public star::common::IServiceCommand
{
    static constexpr std::string_view GetUniqueTypeName()
    {
        return get_vdb_registration::GetTypeName();
    }

    GetVDBRegistration() = default;
    explicit GetVDBRegistration(VDBKey key) : key(std::move(key))
    {
    }
    GetVDBRegistration(VDBKey key, uint16_t type) : star::common::IServiceCommand(type), key(std::move(key))
    {
    }

    VDBKey key;

    /// @brief The reply, valid exactly as long as this command object lives.
    [[nodiscard]] const VDBQueryResult &getReply() const noexcept
    {
        return m_queryResult;
    }

  private:
    friend class star::volume::service::VDBFileService;

    VDBQueryResult m_queryResult;
};
} // namespace star::volume::command
