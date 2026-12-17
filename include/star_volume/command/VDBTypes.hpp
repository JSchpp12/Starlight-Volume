#pragma once

#include <star_common/Handle.hpp>

#include <cstddef>
#include <expected>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>

namespace star::volume::command
{
/// @brief Error raised by the VDB file service commands for scan/read failures.
class VDBServiceException : public std::runtime_error
{
  public:
    explicit VDBServiceException(std::string message) : std::runtime_error(std::move(message))
    {
    }
};

/// @brief One library entry surfaced to callers/GUI.
/// @details A throwaway record: consume it under the owning VDBQueryResult and copy out anything kept.
struct VDBRegistration
{
    star::Handle handle{};
    std::string displayName;
    std::filesystem::path volumeRootPath;
    std::filesystem::path sourceFilePath;
    /// @brief Why this entry could not be resolved, if any; separate from lookup failure so one bad entry cannot
    /// fail the whole query.
    std::string error;

    [[nodiscard]] const std::string &getDisplayName() const noexcept
    {
        return displayName;
    }

    [[nodiscard]] const std::filesystem::path &getVolumeRootPath() const noexcept
    {
        return volumeRootPath;
    }

    [[nodiscard]] const std::filesystem::path &getSourceFilePath() const noexcept
    {
        return sourceFilePath;
    }
};

/// @brief Lookup key selecting the whole volume library.
struct AllVDBs
{
    [[nodiscard]] std::string Describe() const
    {
        return "the VDB library";
    }
};

/// @brief Lookup key selecting the entry with a specific handle.
struct ByHandle
{
    star::Handle handle{};

    [[nodiscard]] std::string Describe() const
    {
        return "handle " + std::to_string(handle.id);
    }
};

/// @brief Lookup key selecting the entries whose display name matches exactly.
struct ByDisplayName
{
    std::string name;

    [[nodiscard]] std::string Describe() const
    {
        return "display name '" + name + "'";
    }
};

/// @brief Lookup key selecting the entry whose volume root path matches (exact path first, then folder name).
struct ByVolumePath
{
    std::filesystem::path path;

    [[nodiscard]] std::string Describe() const
    {
        return "volume path '" + path.string() + "'";
    }
};

/// @brief A typed lookup key; exactly one alternative is active.
using VDBKey = std::variant<AllVDBs, ByHandle, ByDisplayName, ByVolumePath>;

/// @brief Ordered view over a contiguous range of matched library entries.
class VDBRegistrationView
{
  public:
    using Accessor = const VDBRegistration &(*)(const void *owner, std::size_t index) noexcept;

    VDBRegistrationView() = default;
    VDBRegistrationView(const void *owner, Accessor accessor, std::size_t begin, std::size_t count) noexcept
        : m_owner(owner), m_accessor(accessor), m_begin(begin), m_count(count)
    {
    }

    [[nodiscard]] bool empty() const noexcept
    {
        return m_count == 0;
    }

    [[nodiscard]] std::size_t size() const noexcept
    {
        return m_count;
    }

    [[nodiscard]] const VDBRegistration &operator[](std::size_t index) const noexcept
    {
        return m_accessor(m_owner, m_begin + index);
    }

  private:
    const void *m_owner{nullptr};
    Accessor m_accessor{nullptr};
    std::size_t m_begin{0};
    std::size_t m_count{0};
};

/// @brief Fill payload of a VDB lookup: the matched range plus the failure, if any.
using VDBLookupResult = std::expected<VDBRegistrationView, VDBServiceException>;
} // namespace star::volume::command
