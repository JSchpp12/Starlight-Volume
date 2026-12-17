#pragma once

#include "star_volume/command/VDBTypes.hpp"
#include "star_volume/io/VDBLibrary.hpp"

#include <star_common/Handle.hpp>

#include <exception>
#include <filesystem>
#include <future>
#include <string>
#include <utility>

namespace star::volume::service
{
/// @brief Pending VDB library entry: owns the entry metadata and the in-flight source-file read.
class PendingVDBLibrary
{
  public:
    PendingVDBLibrary(std::string displayName, std::filesystem::path volumeRootPath, std::future<io::VDBLibrary> future)
        : m_displayName(std::move(displayName)), m_volumeRootPath(std::move(volumeRootPath)),
          m_future(std::move(future))
    {
    }
    PendingVDBLibrary(const PendingVDBLibrary &) = delete;
    PendingVDBLibrary &operator=(const PendingVDBLibrary &) = delete;
    PendingVDBLibrary(PendingVDBLibrary &&) noexcept = default;
    PendingVDBLibrary &operator=(PendingVDBLibrary &&) noexcept = default;
    ~PendingVDBLibrary() = default;

    star::Handle handle{};

    [[nodiscard]] const std::string &getDisplayName() const noexcept
    {
        return m_displayName;
    }

    [[nodiscard]] const std::filesystem::path &getVolumeRootPath() const noexcept
    {
        return m_volumeRootPath;
    }

    [[nodiscard]] command::VDBRegistration real()
    {
        command::VDBRegistration registration{};
        registration.handle = handle;
        registration.displayName = std::move(m_displayName);
        registration.volumeRootPath = std::move(m_volumeRootPath);

        try
        {
            io::VDBLibrary library = m_future.get();
            registration.volumeRootPath = std::move(library.volumeRootPath);
            registration.sourceFilePath = std::move(library.sourceFilePath);
        }
        catch (const std::exception &e)
        {
            registration.error = e.what();
        }
        catch (...)
        {
            registration.error = "Unknown VDB library entry read failure";
        }

        return registration;
    }

  private:
    std::string m_displayName;
    std::filesystem::path m_volumeRootPath;
    std::future<io::VDBLibrary> m_future;
};
} // namespace star::volume::service
