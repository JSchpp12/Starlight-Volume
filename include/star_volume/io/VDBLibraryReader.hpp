#pragma once

#include <expected>
#include <filesystem>
#include <future>
#include <string>
#include <vector>

namespace star::volume::io
{
/// @brief One VDB volume folder discovered by the root scan; its source file is resolved lazily.
struct VDBLibraryScanEntry
{
    std::string displayName;
    std::filesystem::path volumeRootPath;
};

/// @brief Result of the root scan: the discovered volume folders or a human-readable failure reason.
using VDBLibraryScanResult = std::expected<std::vector<VDBLibraryScanEntry>, std::string>;

/// @brief Scans a resolved directory for immediate child volume folders.
class VDBLibraryReader
{
  public:
    /// @brief Scans `directory` (already resolved by the payload) and stores the result.
    /// @return 0 always; failures travel through the future.
    int operator()(const std::filesystem::path &directory);

    /// @brief Future resolving once the scan task runs. Call before moving the reader.
    [[nodiscard]] std::future<VDBLibraryScanResult> getFuture()
    {
        return m_result.get_future();
    }

  private:
    /// @brief Enumerates the directory. Throws on filesystem errors; operator() publishes the failure.
    [[nodiscard]] std::vector<VDBLibraryScanEntry> scan(const std::filesystem::path &directory) const;

    std::promise<VDBLibraryScanResult> m_result;
};
} // namespace star::volume::io
