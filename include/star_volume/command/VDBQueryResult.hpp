#pragma once

#include "star_volume/command/VDBTypes.hpp"

#include <cassert>
#include <cstddef>
#include <variant>

namespace star::volume::service
{
class VDBFileService;
} // namespace star::volume::service

namespace star::volume::command
{
/// @brief Reply of a VDB lookup: a read-only view over the service's matched registrations.
class VDBQueryResult
{
  public:
    VDBQueryResult() = default;
    VDBQueryResult(const VDBQueryResult &) = delete;
    VDBQueryResult &operator=(const VDBQueryResult &) = delete;
    VDBQueryResult(VDBQueryResult &&) = delete;
    VDBQueryResult &operator=(VDBQueryResult &&) = delete;
    ~VDBQueryResult() = default;

    /// @brief True when the lookup was resolved; the matching entry list may still be empty.
    [[nodiscard]] explicit operator bool() const noexcept;
    /// @brief True when the lookup failed or was never fulfilled.
    [[nodiscard]] bool operator!() const noexcept;

    /// @brief Failure reason for an unresolved lookup; only meaningful when operator! is true.
    /// @details Also returns a canned message while the result is still unfilled, so a forgotten reply cannot be
    /// mistaken for data.
    [[nodiscard]] const VDBServiceException &error() const noexcept;

    [[nodiscard]] bool empty() const noexcept;
    [[nodiscard]] std::size_t size() const noexcept;

    /// @brief First matched entry; lookups are ordered as described in VDBLookupResult's handlers.
    [[nodiscard]] const VDBRegistration &front() const noexcept;

    [[nodiscard]] const VDBRegistration &at(std::size_t index) const noexcept;

    /// @brief Visit every matched entry in lookup order.
    template <typename FVisit> void forEach(FVisit &&visit) const
    {
        assert(static_cast<bool>(*this) && "VDBQueryResult::forEach() on a failed lookup");
        const auto &matches = entries();
        for (std::size_t i = 0; i < matches.size(); i++)
            visit(matches[i]);
    }

  private:
    /// @brief The reply's three states: never fulfilled, resolved failure, or the matched entry view.
    using Outcome = std::variant<std::monostate, VDBRegistrationView, VDBServiceException>;

    friend class star::volume::service::VDBFileService;

    /// @brief The matched entry view; only call when operator bool is true.
    [[nodiscard]] const VDBRegistrationView &entries() const noexcept;

    /// @brief Fill the result in place. The service runs synchronously inside the command dispatch, so the result
    /// never moves and the held view stays exactly where the caller's command object lives.
    void set(VDBLookupResult result);

    /// @brief Monostate until the service answers the command.
    Outcome m_result;
};
} // namespace star::volume::command
