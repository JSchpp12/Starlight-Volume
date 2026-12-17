#include "star_volume/io/VDBLibraryReader.hpp"

#include <starlight/core/logging/LoggingFactory.hpp>

#include <algorithm>
#include <exception>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>

namespace star::volume::io
{
namespace
{
namespace fs = std::filesystem;

bool IsVolumeDataFile(const fs::path &path)
{
    const fs::path extension = path.extension();
    return extension == ".zst" || extension == ".vdb" || extension == ".nvdb";
}

bool HasVolumeDataFile(const fs::path &directory)
{
    std::error_code error;
    for (fs::directory_iterator it(directory, error), end; it != end; it.increment(error))
    {
        if (error)
        {
            throw std::runtime_error("Failed to enumerate '" + directory.string() + "': " + error.message());
        }

        std::error_code typeError;
        if (!it->is_regular_file(typeError) || typeError)
            continue;

        if (IsVolumeDataFile(it->path()))
            return true;
    }

    if (error)
    {
        throw std::runtime_error("Failed to enumerate '" + directory.string() + "': " + error.message());
    }

    return false;
}
} // namespace

std::vector<VDBLibraryScanEntry> VDBLibraryReader::scan(const std::filesystem::path &directory) const
{
    std::error_code error;
    std::vector<VDBLibraryScanEntry> entries;

    for (fs::directory_iterator it(directory, error), end; it != end; it.increment(error))
    {
        if (error)
        {
            throw std::runtime_error("Failed to enumerate '" + directory.string() + "': " + error.message());
        }

        std::error_code typeError;
        if (!it->is_directory(typeError) || typeError)
            continue;

        if (!HasVolumeDataFile(it->path()))
            continue;

        entries.push_back(
            VDBLibraryScanEntry{.displayName = it->path().filename().string(), .volumeRootPath = it->path()});
        star::core::logging::debug("VDB library entry: '", it->path().string(), "'");
    }

    if (error)
    {
        throw std::runtime_error("Failed to enumerate '" + directory.string() + "': " + error.message());
    }

    std::sort(entries.begin(), entries.end(), [](const VDBLibraryScanEntry &lhs, const VDBLibraryScanEntry &rhs) {
        if (lhs.displayName != rhs.displayName)
            return lhs.displayName < rhs.displayName;
        return lhs.volumeRootPath.filename().string() < rhs.volumeRootPath.filename().string();
    });

    return entries;
}

int VDBLibraryReader::operator()(const std::filesystem::path &directory)
{
    VDBLibraryScanResult result = [&]() -> VDBLibraryScanResult {
        try
        {
            auto entries = scan(directory);
            star::core::logging::info("VDB library scan found ", entries.size(), " entr(ies) in ", directory.string());
            return VDBLibraryScanResult{std::move(entries)};
        }
        catch (const std::exception &e)
        {
            star::core::logging::warning("VDB library scan failed for '", directory.string(), "': ", e.what());
            return std::unexpected("VDB library scan failed: " + std::string{e.what()});
        }
        catch (...)
        {
            star::core::logging::warning("VDB library scan failed for '", directory.string(), "': unknown error");
            return std::unexpected(std::string{"VDB library scan failed: unknown error"});
        }
    }();

    m_result.set_value(std::move(result));
    return 0;
}
} // namespace star::volume::io
