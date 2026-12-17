#include "star_volume/io/VDBLibraryEntryReader.hpp"

#include <starlight/core/logging/LoggingFactory.hpp>

#include <algorithm>
#include <exception>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

namespace star::volume::io
{
namespace
{
namespace fs = std::filesystem;

bool IsUncompressedVolumeFile(const fs::path &path)
{
    const fs::path extension = path.extension();
    return extension == ".vdb" || extension == ".nvdb";
}

bool IsCompressedVolumeFile(const fs::path &path)
{
    return path.extension() == ".zst";
}
} // namespace

VDBLibrary VDBLibraryEntryReader::load(const std::filesystem::path &volumeRoot) const
{
    std::error_code error;
    if (!fs::is_directory(volumeRoot, error) || error)
        throw std::runtime_error("VDB volume path is not a directory: " + volumeRoot.string());

    std::vector<fs::path> uncompressed;
    std::vector<fs::path> compressed;

    for (fs::directory_iterator it(volumeRoot, error), end; it != end; it.increment(error))
    {
        if (error)
        {
            throw std::runtime_error("Failed to enumerate '" + volumeRoot.string() + "': " + error.message());
        }

        std::error_code typeError;
        if (!it->is_regular_file(typeError) || typeError)
            continue;

        if (IsUncompressedVolumeFile(it->path()))
            uncompressed.push_back(it->path());
        else if (IsCompressedVolumeFile(it->path()))
            compressed.push_back(it->path());
    }

    if (error)
    {
        throw std::runtime_error("Failed to enumerate '" + volumeRoot.string() + "': " + error.message());
    }

    std::vector<fs::path> &candidates = !uncompressed.empty() ? uncompressed : compressed;
    if (candidates.empty())
        throw std::runtime_error("No volume data file (.zst, .vdb, or .nvdb) found in " + volumeRoot.string());

    std::sort(candidates.begin(), candidates.end(), [](const fs::path &lhs, const fs::path &rhs) {
        return lhs.filename().string() < rhs.filename().string();
    });

    if (candidates.size() > 1)
    {
        star::core::logging::warning("Multiple volume data files in '", volumeRoot.string(), "'; selecting '",
                                     candidates.front().filename().string(), "'");
    }

    return VDBLibrary{.volumeRootPath = volumeRoot, .sourceFilePath = candidates.front()};
}

int VDBLibraryEntryReader::operator()(const std::filesystem::path &volumeRoot)
{
    try
    {
        VDBLibrary library = load(volumeRoot);
        star::core::logging::debug("Resolved VDB library '", library.volumeRootPath.string(), "' with source file '",
                                   library.sourceFilePath.filename().string(), "'");
        m_result.set_value(std::move(library));
    }
    catch (const std::exception &e)
    {
        star::core::logging::warning("Failed to resolve VDB library entry '", volumeRoot.string(), "': ", e.what());
        m_result.set_exception(std::current_exception());
    }
    catch (...)
    {
        star::core::logging::warning("Failed to resolve VDB library entry '", volumeRoot.string(), "': unknown error");
        m_result.set_exception(std::current_exception());
    }

    return 0;
}
} // namespace star::volume::io
