#include "star_volume/service/VDBFileService.hpp"

#include "star_volume/io/VDBLibraryEntryReader.hpp"

#include <star_common/HandleTypeRegistry.hpp>
#include <starlight/command/FileIO/ReadFromFile.hpp>
#include <starlight/core/CommandBus.hpp>
#include <starlight/job/tasks/IOTask.hpp>
#include <starlight/service/InitParameters.hpp>

#include <cassert>
#include <cstddef>
#include <type_traits>
#include <utility>

static std::uint16_t VDBFileHandleType()
{
    static const std::uint16_t type = star::common::HandleTypeRegistry::instance().registerType("stVDBFile");
    return type;
}

namespace star::volume::service
{
VDBFileService::VDBFileService() : m_store(VDBFileHandleType()), m_onGetRegistration(*this)
{
}

VDBFileService::VDBFileService(VDBFileService &&other)
    : m_libraryFuture(std::move(other.m_libraryFuture)), m_store(std::move(other.m_store)),
      m_scanError(std::move(other.m_scanError)), m_libraryBuilt(other.m_libraryBuilt), m_cmd(other.m_cmd),
      m_onGetRegistration(*this)
{
    other.m_cmd = nullptr;

    if (m_cmd != nullptr)
    {
        other.cleanupListeners(*m_cmd);
        initListeners(*m_cmd);
    }
}

VDBFileService &VDBFileService::operator=(VDBFileService &&other)
{
    if (this == &other)
        return *this;

    if (m_cmd != nullptr)
        cleanupListeners(*m_cmd);

    m_libraryFuture = std::move(other.m_libraryFuture);
    m_store = std::move(other.m_store);
    m_scanError = std::move(other.m_scanError);
    m_libraryBuilt = other.m_libraryBuilt;
    m_cmd = other.m_cmd;

    other.m_cmd = nullptr;

    if (m_cmd != nullptr)
    {
        other.cleanupListeners(*m_cmd);
        initListeners(*m_cmd);
    }

    return *this;
}

void VDBFileService::setInitParameters(star::service::InitParameters &params)
{
    m_cmd = &params.commandBus;
}

void VDBFileService::init()
{
    assert(m_cmd != nullptr && "VDBFileService requires a command bus");

    initListeners(*m_cmd);

    // The library lives in the media tree's `volumes` directory; the IO payload resolves it (as-is ->
    // media-relative -> exe-relative).
    const std::filesystem::path volumesParent{"volumes"};

    io::VDBLibraryReader reader;
    m_libraryFuture = reader.getFuture();

    auto payload = star::job::tasks::io::ReadPayload<io::VDBLibraryReader>{
        .filePath = volumesParent, .readFunction = std::move(reader), .kind = star::io::PathKind::directory};
    auto task = star::job::tasks::io::CreateReadTask(std::move(payload));
    star::command::file_io::ReadFromFile command{std::move(task)};
    m_cmd->submit(command);
}

void VDBFileService::shutdown()
{
    if (m_cmd != nullptr)
        cleanupListeners(*m_cmd);
}

void VDBFileService::initListeners(star::core::CommandBus &bus)
{
    m_onGetRegistration.init(bus);
}

void VDBFileService::cleanupListeners(star::core::CommandBus &bus)
{
    m_onGetRegistration.cleanup(bus);
}

void VDBFileService::ensureLibraryBuilt()
{
    if (m_libraryBuilt)
        return;

    m_libraryBuilt = true;

    if (m_cmd == nullptr)
    {
        m_scanError = "VDBFileService is not initialized";
        return;
    }

    std::optional<io::VDBLibraryScanResult> library;
    try
    {
        library = m_libraryFuture.get();
    }
    catch (const std::exception &e)
    {
        m_scanError = e.what();
    }
    catch (...)
    {
        m_scanError = "unknown VDB library scan failure";
    }

    if (!library.has_value())
        return;

    if (!*library)
    {
        m_scanError = library->error();
        return;
    }

    // The scan reader already sorted the entries on the IO worker; handles are their positions in that order.
    auto entries = std::move(library->value());
    m_store.reserve(entries.size());
    for (const auto &entry : entries)
        addEntry(entry);
}

void VDBFileService::addEntry(const io::VDBLibraryScanEntry &entry)
{
    io::VDBLibraryEntryReader reader;
    auto future = reader.getFuture();

    auto payload = star::job::tasks::io::ReadPayload<io::VDBLibraryEntryReader>{
        .filePath = entry.volumeRootPath, .readFunction = std::move(reader), .kind = star::io::PathKind::directory};
    auto task = star::job::tasks::io::CreateReadTask(std::move(payload));
    star::command::file_io::ReadFromFile command{std::move(task)};
    m_cmd->submit(command);

    m_store.add(PendingVDBLibrary{entry.displayName, entry.volumeRootPath, std::move(future)});
}

const command::VDBRegistration &VDBFileService::RegistrationAt(const void *owner, std::size_t index) noexcept
{
    return static_cast<const VDBFileService *>(owner)->m_store.resolvedAt(index);
}

command::VDBRegistrationView VDBFileService::registrationView(std::size_t begin, std::size_t count) const noexcept
{
    return command::VDBRegistrationView{this, &VDBFileService::RegistrationAt, begin, count};
}

std::optional<std::size_t> VDBFileService::findRegistrationIndexByPath(const std::filesystem::path &volumePath) const
{
    const auto pathAt = [this](std::size_t index) -> const std::filesystem::path & {
        return std::visit([](const auto &entry) -> const std::filesystem::path & { return entry.getVolumeRootPath(); },
                          m_store.cellAt(index));
    };

    const std::size_t count = m_store.size();
    for (std::size_t i = 0; i < count; ++i)
    {
        if (pathAt(i) == volumePath)
            return i;
    }

    const std::string filename = volumePath.filename().string();
    for (std::size_t i = 0; i < count; ++i)
    {
        if (pathAt(i).filename().string() == filename)
            return i;
    }

    return std::nullopt;
}

command::VDBLookupResult VDBFileService::lookupAll()
{
    const std::size_t count = m_store.size();
    for (std::size_t i = 0; i < count; ++i)
        m_store.resolveAt(i);

    return registrationView(0, count);
}

command::VDBLookupResult VDBFileService::lookupByHandle(const star::Handle &handle)
{
    const auto index = m_store.indexOf(handle);
    if (!index.has_value())
        return std::unexpected(command::VDBServiceException{"Unknown volume handle"});

    m_store.resolveAt(*index);

    return registrationView(*index, 1);
}

command::VDBLookupResult VDBFileService::lookupByDisplayName(const std::string &displayName)
{
    const auto matches = m_store.equalRange(displayName);
    if (matches.empty())
        return std::unexpected(command::VDBServiceException{"Unknown volume display name: " + displayName});

    for (std::size_t i = 0; i < matches.count; ++i)
        m_store.resolveAt(matches.begin + i);

    return registrationView(matches.begin, matches.count);
}

command::VDBLookupResult VDBFileService::lookupByVolumePath(const std::filesystem::path &volumePath)
{
    const auto registrationIndex = findRegistrationIndexByPath(volumePath);
    if (!registrationIndex.has_value())
        return std::unexpected(command::VDBServiceException{"Unknown volume path: " + volumePath.string()});

    m_store.resolveAt(*registrationIndex);

    return registrationView(*registrationIndex, 1);
}

void VDBFileService::onGetVDBRegistration(command::GetVDBRegistration &cmd)
{
    // The reply is filled in place: VDBQueryResult is non-copyable and non-moveable, and the command object
    // outlives the synchronous dispatch below.
    auto &reply = cmd.m_queryResult;
    try
    {
        ensureLibraryBuilt();

        if (m_scanError.has_value())
        {
            reply.set(std::unexpected(command::VDBServiceException{*m_scanError}));
            return;
        }

        reply.set(std::visit(
            [this](const auto &key) -> command::VDBLookupResult {
                using Key = std::decay_t<decltype(key)>;
                if constexpr (std::is_same_v<Key, command::AllVDBs>)
                    return lookupAll();
                else if constexpr (std::is_same_v<Key, command::ByHandle>)
                    return lookupByHandle(key.handle);
                else if constexpr (std::is_same_v<Key, command::ByDisplayName>)
                    return lookupByDisplayName(key.name);
                else
                    return lookupByVolumePath(key.path);
            },
            cmd.key));
    }
    catch (const std::exception &e)
    {
        reply.set(std::unexpected(command::VDBServiceException{e.what()}));
    }
    catch (...)
    {
        reply.set(std::unexpected(command::VDBServiceException{"Unknown VDB library error"}));
    }
}
} // namespace star::volume::service
