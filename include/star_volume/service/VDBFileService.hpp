#pragma once

#include "star_volume/command/GetVDBRegistration.hpp"
#include "star_volume/io/VDBLibraryReader.hpp"
#include "star_volume/service/PendingVDBLibrary.hpp"

#include <star_common/Handle.hpp>
#include <starlight/policy/command/ListenFor.hpp>
#include <starlight/service/LibraryStore.hpp>

#include <cstddef>
#include <filesystem>
#include <future>
#include <optional>
#include <string>

namespace star::core
{
class CommandBus;
class WorkerPool;
} // namespace star::core

namespace star::job
{
class TaskManager;
}

namespace star::service
{
struct InitParameters;
}

namespace star::volume::service
{
template <typename T>
using ListenForGetVDBRegistration =
    star::policy::command::ListenFor<T, command::GetVDBRegistration, command::get_vdb_registration::GetTypeName,
                                     &T::onGetVDBRegistration>;

/// @brief Owns the VDB volume library scan and every entry's source-file resolution.
class VDBFileService
{
  public:
    /// @brief Scans the default `volumes` library directory.
    VDBFileService();
    VDBFileService(const VDBFileService &) = delete;
    VDBFileService &operator=(const VDBFileService &) = delete;
    VDBFileService(VDBFileService &&other);
    VDBFileService &operator=(VDBFileService &&other);
    ~VDBFileService() = default;

    void setInitParameters(star::service::InitParameters &params);

    void negotiateWorkers(star::core::WorkerPool &, star::job::TaskManager &)
    {
    }

    void init();

    void shutdown();

    void onGetVDBRegistration(command::GetVDBRegistration &cmd);

  private:
    using VDBStore = star::service::LibraryStore<command::VDBRegistration, PendingVDBLibrary>;

    void ensureLibraryBuilt();

    /// @brief Accessor handed to VDBRegistrationView; reads a resolved registration by index.
    static const command::VDBRegistration &RegistrationAt(const void *owner, std::size_t index) noexcept;
    [[nodiscard]] command::VDBRegistrationView registrationView(std::size_t begin, std::size_t count) const noexcept;

    command::VDBLookupResult lookupAll();
    command::VDBLookupResult lookupByHandle(const star::Handle &handle);
    command::VDBLookupResult lookupByDisplayName(const std::string &displayName);
    command::VDBLookupResult lookupByVolumePath(const std::filesystem::path &volumePath);

    void addEntry(const io::VDBLibraryScanEntry &entry);
    std::optional<std::size_t> findRegistrationIndexByPath(const std::filesystem::path &volumePath) const;
    void initListeners(star::core::CommandBus &bus);
    void cleanupListeners(star::core::CommandBus &bus);

    std::future<io::VDBLibraryScanResult> m_libraryFuture;
    /// @brief Stable entry storage. Each entry starts pending and swaps to its registration on resolve; entries are
    /// only ever added during the initial scan, in sorted order.
    VDBStore m_store;
    std::optional<std::string> m_scanError;
    bool m_libraryBuilt{false};
    star::core::CommandBus *m_cmd{nullptr};
    ListenForGetVDBRegistration<VDBFileService> m_onGetRegistration;
};
} // namespace star::volume::service
