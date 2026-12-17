#pragma once

#include "star_volume/io/VDBLibrary.hpp"

#include <filesystem>
#include <future>

namespace star::volume::io
{
/// @brief Resolves one volume folder into a VDBLibrary record by discovering its volume data file.
class VDBLibraryEntryReader
{
  public:
    /// @brief Resolves `volumeRoot` and stores the record.
    /// @return 0 always.
    int operator()(const std::filesystem::path &volumeRoot);

    /// @brief Future resolving once the read task runs. Call before moving the reader.
    [[nodiscard]] std::future<VDBLibrary> getFuture()
    {
        return m_result.get_future();
    }

  private:
    [[nodiscard]] VDBLibrary load(const std::filesystem::path &volumeRoot) const;

    std::promise<VDBLibrary> m_result;
};
} // namespace star::volume::io
