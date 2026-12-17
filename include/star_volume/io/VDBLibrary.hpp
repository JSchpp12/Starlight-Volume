#pragma once

#include <filesystem>

namespace star::volume::io
{
/// @brief Resolved VDB library entry: the volume folder and the selected source volume file inside it.
struct VDBLibrary
{
    /// @brief Resolved absolute path of the volume folder.
    std::filesystem::path volumeRootPath;
    /// @brief Resolved absolute path of the volume data file inside the folder.
    std::filesystem::path sourceFilePath;
};
} // namespace star::volume::io
