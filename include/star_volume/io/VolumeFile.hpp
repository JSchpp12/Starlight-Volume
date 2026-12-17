#pragma once

#include <filesystem>
#include <string>

namespace star::volume
{
class VolumeFile
{
  public:
    VolumeFile() = default;
    VolumeFile(std::filesystem::path compressedSrcFile, std::filesystem::path dataFilePath);

    void prepDataFile() const;

    bool doesDataFileExist() const;

    const std::filesystem::path &getDataFilePath() const
    {
        return m_dataFilePath;
    }
    const std::filesystem::path &getCompressedSrcFilePath() const
    {
        return m_compressedSrcFile;
    }

  private:
    std::filesystem::path m_compressedSrcFile;
    std::filesystem::path m_dataFilePath;

    void decompressDataFile() const;
};

/// @brief Resolve a library entry's selected source file to the data file used by volume loading.
/// @details Raw `.vdb`/`.nvdb` sources are returned as-is. `.zst` sources are decompressed once into
/// `<tmpWorkingDir>/<volumeDisplayName>/<sourceStem>.nvdb`.
[[nodiscard]] std::filesystem::path PrepareVolumeDataFile(const std::filesystem::path &sourceFile,
                                                          const std::string &volumeDisplayName,
                                                          const std::filesystem::path &tmpWorkingDir);
} // namespace star::volume
