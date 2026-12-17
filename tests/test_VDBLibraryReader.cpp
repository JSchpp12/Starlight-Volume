#include <gtest/gtest.h>

#include <star_volume/command/GetVDBRegistration.hpp>
#include <star_volume/io/VDBLibraryEntryReader.hpp>
#include <star_volume/io/VDBLibraryReader.hpp>
#include <star_volume/service/PendingVDBLibrary.hpp>

#include <starlight/job/tasks/IOTask.hpp>

#include <chrono>
#include <cstdint>
#include <exception>
#include <filesystem>
#include <fstream>
#include <future>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace
{
namespace fs = std::filesystem;

struct TempDirectory
{
    TempDirectory()
    {
        const auto stamp = static_cast<std::uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count());
        m_path = fs::temp_directory_path() / ("star_vdb_library_test_" + std::to_string(stamp) + "_" +
                                              std::to_string(reinterpret_cast<std::uintptr_t>(this)));
        fs::create_directories(m_path);
    }

    ~TempDirectory()
    {
        std::error_code ec;
        fs::remove_all(m_path, ec);
    }

    fs::path m_path;
};

void WriteFile(const fs::path &path, std::string_view content = {})
{
    std::ofstream stream(path, std::ios::binary);
    stream << content;
}

star::volume::io::VDBLibraryScanResult ScanDirectory(const fs::path &directory)
{
    star::volume::io::VDBLibraryReader reader;
    auto future = reader.getFuture();

    auto payload = star::job::tasks::io::ReadPayload<star::volume::io::VDBLibraryReader>{
        .filePath = directory, .readFunction = std::move(reader), .kind = star::io::PathKind::directory};
    payload();

    return future.get();
}

std::future<star::volume::io::VDBLibrary> ReadEntry(const fs::path &volumeRoot)
{
    star::volume::io::VDBLibraryEntryReader reader;
    auto future = reader.getFuture();

    auto payload = star::job::tasks::io::ReadPayload<star::volume::io::VDBLibraryEntryReader>{
        .filePath = volumeRoot, .readFunction = std::move(reader), .kind = star::io::PathKind::directory};
    payload();

    return future;
}
} // namespace

TEST(VDBLibraryReader, FindsVolumeFoldersOnlyAndSorts)
{
    TempDirectory temp;

    fs::create_directories(temp.m_path / "b");
    WriteFile(temp.m_path / "b" / "data.zst");
    fs::create_directories(temp.m_path / "a");
    WriteFile(temp.m_path / "a" / "volume.vdb");
    fs::create_directories(temp.m_path / "no_data");
    WriteFile(temp.m_path / "no_data" / "readme.txt");
    fs::create_directories(temp.m_path / "only_media");
    WriteFile(temp.m_path / "only_media" / "x.zst.media");
    WriteFile(temp.m_path / "root.vdb");

    const auto result = ScanDirectory(temp.m_path);
    ASSERT_TRUE(result.has_value()) << (result ? std::string{} : result.error());

    const auto &entries = *result;
    ASSERT_EQ(entries.size(), 2u);
    EXPECT_EQ(entries[0].displayName, "a");
    EXPECT_EQ(entries[1].displayName, "b");
    for (const auto &entry : entries)
    {
        EXPECT_TRUE(entry.volumeRootPath.is_absolute());
        EXPECT_EQ(entry.volumeRootPath.filename().string(), entry.displayName);
    }
}

TEST(VDBLibraryReader, MissingDirectoryReportsError)
{
    const auto result = ScanDirectory(fs::path{"__star_missing_vdb_dir__"});
    EXPECT_FALSE(result.has_value());
}

TEST(VDBLibraryReader, EmptyDirectoryReturnsNoEntries)
{
    TempDirectory temp;

    const auto result = ScanDirectory(temp.m_path);
    ASSERT_TRUE(result.has_value()) << (result ? std::string{} : result.error());
    EXPECT_TRUE(result->empty());
}

TEST(VDBLibraryEntryReader, PrefersUncompressedVolumeFiles)
{
    TempDirectory temp;
    WriteFile(temp.m_path / "b.zst");
    WriteFile(temp.m_path / "a.vdb");

    const auto library = ReadEntry(temp.m_path).get();
    EXPECT_EQ(library.sourceFilePath.filename(), "a.vdb");
    EXPECT_EQ(library.volumeRootPath.filename(), temp.m_path.filename());
}

TEST(VDBLibraryEntryReader, PicksFirstCompressedFileDeterministically)
{
    TempDirectory temp;
    WriteFile(temp.m_path / "b.zst");
    WriteFile(temp.m_path / "a.zst");

    const auto library = ReadEntry(temp.m_path).get();
    EXPECT_EQ(library.sourceFilePath.filename(), "a.zst");
}

TEST(VDBLibraryEntryReader, RejectsFolderWithoutVolumeData)
{
    TempDirectory temp;
    WriteFile(temp.m_path / "readme.txt");
    WriteFile(temp.m_path / "x.zst.media");

    auto future = ReadEntry(temp.m_path);
    EXPECT_THROW(future.get(), std::runtime_error);
}

TEST(PendingVDBLibrary, ResolvesSourceFilePath)
{
    std::promise<star::volume::io::VDBLibrary> promise;
    auto future = promise.get_future();
    promise.set_value(star::volume::io::VDBLibrary{.volumeRootPath = fs::path{"C:/volumes/demo"},
                                                   .sourceFilePath = fs::path{"C:/volumes/demo/data.zst"}});

    star::volume::service::PendingVDBLibrary pending{"demo", fs::path{"C:/volumes/demo"}, std::move(future)};
    const auto registration = pending.real();

    EXPECT_TRUE(registration.error.empty());
    EXPECT_EQ(registration.getDisplayName(), "demo");
    EXPECT_EQ(registration.getSourceFilePath().filename(), "data.zst");
}

TEST(PendingVDBLibrary, FoldsReadFailureIntoRegistrationError)
{
    std::promise<star::volume::io::VDBLibrary> promise;
    auto future = promise.get_future();
    promise.set_exception(std::make_exception_ptr(std::runtime_error("read failed")));

    star::volume::service::PendingVDBLibrary pending{"demo", fs::path{"C:/volumes/demo"}, std::move(future)};
    const auto registration = pending.real();

    EXPECT_FALSE(registration.error.empty());
    EXPECT_EQ(registration.getDisplayName(), "demo");
    EXPECT_EQ(registration.getVolumeRootPath().filename(), "demo");
}

TEST(VDBQueryResult, DefaultIsUnfulfilled)
{
    star::volume::command::GetVDBRegistration command;
    const auto &reply = command.getReply();
    EXPECT_FALSE(static_cast<bool>(reply));
    EXPECT_EQ(std::string{reply.error().what()}, "VDB lookup was never fulfilled");
}
