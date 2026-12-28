// The console's dialog that loads and saves a game. The game gives it a record with all that it needs, asks it to go on in every frame, and closes it.
// Nothing is drawn: it does its work in the second frame. Codes and layouts: PPSSPP v1.20.4, Core/Dialog/SavedataParam.{h,cpp} and
// Core/HLE/ErrorCodes.h.
#include "platform/saved_games.hpp"

#include "kirk_slot_keys.hpp"
#include "platform/answers.hpp"
#include "platform/console.hpp"
#include "psp_savedata_crypto.hpp"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <iterator>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace gt {
namespace {

namespace fs = std::filesystem;
using host::memory;
using host::store;
using host::u64;
using Bytes = std::vector<std::uint8_t>;

// ---- What the game gives (SceUtilitySavedataParam)

struct FileInMemory {
    u32 data{};
    u32 room{};
    u32 bytes{};
    u32 unused{};
};

struct Request {
    u32 bytes{};  // of this record: it grew with the console's software
    std::array<u32, 6> common{};
    u32 result{};
    std::array<u32, 4> common_rest{};
    u32 mode{};
    u32 made_here{};
    u32 overwrite{};
    std::array<char, 16> game{};
    std::array<char, 20> save{};
    u32 save_list{};
    std::array<char, 16> file{};
    FileInMemory data;                          // `unused` is the first word of the description
    std::array<std::uint8_t, 0x500> description{};  // title, title of the save, detail, parental level
    FileInMemory icon, moving_icon, picture, sound;
    u32 new_save{};
    u32 focus{};
    u32 stop{};
    u32 free_space{};
    u32 save_size{};
    u32 needed_space{};
    std::array<std::uint8_t, 16> key{};
    u32 secure_version{};
    u32 several{};
    u32 found_saves{};
    u32 found_files{};
    u32 found_sizes{};
};
static_assert(sizeof(Request) == 0x600u && offsetof(Request, result) == 0x1Cu && offsetof(Request, game) == 0x3Cu && offsetof(Request, file) == 0x64u);
static_assert(offsetof(Request, icon) == 0x584u && offsetof(Request, free_space) == 0x5D0u && offsetof(Request, key) == 0x5DCu && offsetof(Request, found_saves) == 0x5F4u);
constexpr u32 kDescription = offsetof(Request, description) - 4u, kDescriptionBytes = 0x504u;
constexpr u32 kOldestRequest = 0x5C0u;

// Whether the save was made by this console: the game refuses one that was not ("Save data created on another system").
constexpr u32 kMadeHere = 1021u;

enum Mode : u32 {
    kAutoLoad = 0, kAutoSave = 1, kLoad = 2, kSave = 3, kListLoad = 4, kListSave = 5, kSizes = 8, kAutoDelete = 9, kDelete = 10, kList = 11, kFiles = 12,
    kMakeSecure = 13, kMake = 14, kReadSecure = 15, kRead = 16, kWriteSecure = 17, kWrite = 18, kEraseSecure = 19, kErase = 20, kDeleteFile = 21, kSize = 22,
};

// The same trouble has a number of its own in each family of modes.
struct Troubles {
    u32 no_file, cannot_read, broken, wrong_request;
};
constexpr Troubles kLoading{0x80110307u, 0x80110305u, 0x80110306u, 0x80110308u};
constexpr Troubles kSaving{0x80110385u, 0x80110385u, 0x80110385u, 0x80110388u};
constexpr Troubles kOneFile{0x80110329u, 0x80110329u, 0x80110326u, 0x80110328u};
constexpr u32 kNoSaveToDelete = 0x80110347u, kCannotDelete = 0x80110345u, kUnknownMode = 0x80110300u, kWrongSizesRequest = 0x801103C8u;

constexpr const char *kDescriptionFile = "SFOPARAM.BIN";  // here; a PSP keeps the description in PARAM.SFO

// ---- Names and files

// Text that fills its place has no 0 at the end. What could leave the folder is taken out.
template <std::size_t N>
std::string name(const std::array<char, N> &text, std::size_t most = N) {
    std::string clean(text.data(), strnlen(text.data(), most));
    std::erase_if(clean, [](unsigned char letter) { return letter == '/' || letter == '\\' || letter == ':' || letter < 0x20u; });
    return clean;
}

std::string game_of(const Request &request) { return name(request.game, 13u); }

// None for a name that is not one folder: the whole folder of the saves, or the one above.
std::optional<fs::path> folder_of(const Request &request) {
    const std::string save = game_of(request) + name(request.save);
    if (save.empty() || save == "." || save == "..") return std::nullopt;
    return host::saved_games_folder() / save;
}

std::optional<Bytes> read_file(const fs::path &path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) return std::nullopt;
    Bytes bytes{std::istreambuf_iterator<char>(file), {}};
    return file.bad() ? std::nullopt : std::optional(std::move(bytes));
}

bool write_file(const fs::path &path, u32 data, u32 bytes) {
    if (bytes == 0u) return true;
    if (data == 0u || !memory().contains(data, bytes)) return false;
    Bytes content(bytes);
    memory().copy_out(data, content);
    fs::create_directories(path.parent_path());
    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    file.write(reinterpret_cast<const char *>(content.data()), static_cast<std::streamsize>(content.size()));
    return file.good();
}

// A save that comes from a PSP is encrypted, with the key that the game gives and a hash in PARAM.SFO. The game only sees the plain bytes. GT uses mode 5
// (docs/superpowers/specs/2026-10-23-savedata-routes-design.md); the others are refused.
bool decrypt(const Request &request, const fs::path &path, Bytes &bytes) {
    const auto description = read_file(path.parent_path() / "PARAM.SFO");
    if (!description) return true;  // written by this host
    const auto secret = savedata_sfo_crypto(*description, path.filename().string());
    if (!secret || !secret->encrypted) return true;
    if (std::ranges::all_of(request.key, [](std::uint8_t part) { return part == 0u; }) || (request.secure_version != 0u && request.secure_version != 3u)) {
        std::cerr << "[savedata] " << path.string() << ": encrypted save in a mode other than 5 (secure version " << request.secure_version << "): refused\n";
        return false;
    }
    static const KirkSlotKeys keys{kKirkSlot16, kKirkSlot18, kKirkSlot100};
    if (!secret->hash || savedata_hash(bytes, request.key, keys) != *secret->hash) {
        std::cerr << "[savedata] " << path.string() << ": hash does not match PARAM.SFO: broken data\n";
        return false;
    }
    auto plain = savedata_decrypt(bytes, request.key, keys);
    if (plain) bytes = std::move(*plain);
    return plain.has_value();
}

// ---- What the dialog does. `at` is where the request is, for what goes back into it

u32 load(const Request &request, u32 at, const fs::path &path, const Troubles &trouble, bool with_description) {
    if (!fs::is_regular_file(path)) return trouble.no_file;
    auto bytes = read_file(path);
    if (!bytes) return trouble.cannot_read;
    if (!decrypt(request, path, *bytes)) return trouble.broken;
    if (bytes->size() > request.data.room || (!bytes->empty() && (request.data.data == 0u || !memory().contains(request.data.data, bytes->size())))) return trouble.wrong_request;
    if (!bytes->empty()) memory().copy_in(request.data.data, *bytes);
    store(at + static_cast<u32>(offsetof(Request, data) + offsetof(FileInMemory, bytes)), static_cast<u32>(bytes->size()));
    store(at + static_cast<u32>(offsetof(Request, made_here)), kMadeHere);
    if (with_description) {
        const auto description = read_file(path.parent_path() / kDescriptionFile);
        if (description && description->size() >= kDescriptionBytes) memory().copy_in(at + kDescription, std::span(*description).first(kDescriptionBytes));
    }
    return 0u;
}

u32 save(const Request &request, u32 at, const fs::path &path, const Troubles &trouble, bool with_description) {
    const FileInMemory &data = request.data;
    if (data.bytes > data.room || (data.bytes != 0u && (data.data == 0u || !memory().contains(data.data, data.bytes)))) return trouble.wrong_request;
    if (!write_file(path, data.data, data.bytes)) return trouble.no_file;
    // The save is plain now: the PARAM.SFO of a PSP, with the hash of the old file, would make it a broken one.
    std::error_code none_there;
    fs::remove(path.parent_path() / "PARAM.SFO", none_there);
    if (!with_description) return 0u;
    if (!write_file(path.parent_path() / kDescriptionFile, at + kDescription, kDescriptionBytes)) return trouble.no_file;
    const std::pair<const FileInMemory &, const char *> pictures[] = {{request.icon, "ICON0.PNG"}, {request.moving_icon, "ICON1.PMF"}, {request.picture, "PIC1.PNG"}, {request.sound, "SND0.AT3"}};
    for (const auto &[file, called] : pictures) {
        if (file.data == 0u || file.bytes == 0u) continue;
        if (file.bytes > file.room || !write_file(path.parent_path() / called, file.data, file.bytes)) return trouble.no_file;
    }
    return 0u;
}

u32 delete_save(const fs::path &folder) {
    if (!fs::exists(folder)) return kNoSaveToDelete;
    return fs::remove_all(folder) != 0u ? 0u : kCannotDelete;
}

u32 delete_file(const fs::path &path) { return fs::is_regular_file(path) && fs::remove(path) ? 0u : kOneFile.no_file; }

struct FoundSave {
    u32 mode{0x11FFu};  // a folder that everybody can use
    std::array<u32, 12> unused{};
    std::array<char, 20> name{};
};
static_assert(sizeof(FoundSave) == 72u);

u32 list_saves(const Request &request) {
    const u32 list = request.found_saves;
    if (list == 0u || !memory().contains(list, 12u)) return kOneFile.wrong_request;
    const auto most = static_cast<s32>(memory().load32(list));
    const u32 entries = memory().load32(list + 8u);
    if (most < 0 || (most > 0 && (entries == 0u || !memory().contains(entries, static_cast<std::size_t>(most) * sizeof(FoundSave))))) return kOneFile.wrong_request;
    const std::string game = game_of(request);
    std::vector<std::string> names;
    std::error_code no_folder;
    for (const auto &entry : fs::directory_iterator(host::saved_games_folder(), no_folder)) {
        const std::string folder = entry.path().filename().string();
        if (entry.is_directory() && folder.starts_with(game)) names.push_back(folder.substr(game.size()));
    }
    std::ranges::sort(names);
    if (names.size() > static_cast<std::size_t>(most)) names.resize(static_cast<std::size_t>(most));
    for (std::size_t i = 0u; i < names.size(); ++i) {
        FoundSave found;
        names[i].copy(found.name.data(), found.name.size() - 1u);
        store(entries + static_cast<u32>(i * sizeof found), found);
    }
    store(list + 4u, static_cast<u32>(names.size()));
    return 0u;
}

// ---- How much room there is

constexpr u64 kCluster = 32u * 1024u;  // what a memory stick gives at a time

u32 fits(u64 value) { return static_cast<u32>(std::min<u64>(value, 0xFFFFFFFFu)); }

std::array<char, 8> in_kilobytes(u64 kilobytes) {
    std::array<char, 8> text{};
    (std::to_string(std::min<u64>(kilobytes, 99999u)) + "KB").copy(text.data(), text.size() - 1u);
    return text;
}

struct UsedSpace {
    u32 clusters{};
    u32 kilobytes{};
    std::array<char, 8> as_text{};
    u32 kilobytes_of_clusters{};
    std::array<char, 8> clusters_as_text{};
};

UsedSpace used_by(const fs::path &folder) {
    u64 bytes = 0u;
    std::error_code error;
    for (fs::recursive_directory_iterator at(folder, error), end; !error && at != end; at.increment(error))
        if (at->is_regular_file(error)) bytes += at->file_size(error);
    const u64 clusters = (bytes + kCluster - 1u) / kCluster, kilobytes = (bytes + 1023u) / 1024u, whole = clusters * (kCluster / 1024u);
    return {fits(clusters), fits(kilobytes), in_kilobytes(kilobytes), fits(whole), in_kilobytes(whole)};
}

struct FreeSpace {
    u32 cluster{kCluster};
    u32 clusters{};
    u32 kilobytes{};
    std::array<char, 8> as_text{};
};

struct SaveSize {
    std::array<char, 16> game{};
    std::array<char, 20> save{};
    UsedSpace used;
};
static_assert(sizeof(UsedSpace) == 28u && sizeof(FreeSpace) == 20u && sizeof(SaveSize) == 64u);

u32 sizes(const Request &request, const fs::path &folder) {
    std::error_code error;
    fs::create_directories(host::saved_games_folder(), error);
    const auto space = fs::space(host::saved_games_folder(), error);
    const u64 free = error ? 512u * 1024u * 1024u : space.available;
    const UsedSpace used = used_by(folder);
    if (request.free_space != 0u) {
        if (!memory().contains(request.free_space, sizeof(FreeSpace))) return kWrongSizesRequest;
        store(request.free_space, FreeSpace{static_cast<u32>(kCluster), fits(free / kCluster), fits(free / 1024u), in_kilobytes(free / 1024u)});
    }
    if (request.save_size != 0u) {
        if (!memory().contains(request.save_size, sizeof(SaveSize))) return kWrongSizesRequest;
        SaveSize size{request.game, request.save, used};
        std::fill(size.game.begin() + 13, size.game.end(), '\0');
        store(request.save_size, size);
    }
    if (request.needed_space != 0u) {
        if (!memory().contains(request.needed_space, sizeof(UsedSpace))) return kWrongSizesRequest;
        store(request.needed_space, used);
    }
    return 0u;
}

// ---- The dialog

u32 carry_out(u32 at) {
    Request request;
    const u32 bytes = std::min<u32>(memory().load32(at), sizeof request);
    memory().copy_out(at, {reinterpret_cast<std::uint8_t *>(&request), bytes});
    if (request.mode == kList) return list_saves(request);
    if (request.mode == kFiles || request.mode == kSize) return 0u;
    const auto folder = folder_of(request);
    const std::string file = name(request.file, 13u);
    const fs::path path = folder.value_or("") / (file.empty() ? "DATA.BIN" : file);
    const bool outside = !folder || file == "." || file == "..";
    switch (request.mode) {
        case kAutoLoad:
        case kLoad:
        case kListLoad:  // the game has already chosen which one
            return outside ? kLoading.no_file : load(request, at, path, kLoading, true);
        case kAutoSave:
        case kSave:
        case kListSave: return outside ? kSaving.wrong_request : save(request, at, path, kSaving, true);
        case kAutoDelete:
        case kDelete: return outside ? kNoSaveToDelete : delete_save(*folder);
        case kMakeSecure:
        case kMake:
        case kWriteSecure:
        case kWrite: return outside ? kOneFile.wrong_request : save(request, at, path, kOneFile, false);
        case kReadSecure:
        case kRead: return outside ? kOneFile.no_file : load(request, at, path, kOneFile, false);
        case kEraseSecure:
        case kErase:
        case kDeleteFile: return outside ? kOneFile.no_file : delete_file(path);
        case kSizes: return outside ? kWrongSizesRequest : sizes(request, *folder);
        default: return kUnknownMode;
    }
}

constexpr s32 kWrongMoment = static_cast<s32>(0x80110001u), kWrongParameters = static_cast<s32>(0x80110004u);

enum class Status : u32 { None, Starting, Running, Done, Closing };  // as the game sees them
struct {
    Status status{};
    u32 request{};
} dialog;

}  // namespace

const fs::path &host::saved_games_folder() {
    static const fs::path folder = [] {
        if (const char *chosen = std::getenv("GT_SAVEDATA_DIR")) return fs::path(chosen);
        const fs::path fresh = "recomp/savedata";
        std::error_code none_there;
        fs::remove_all(fresh, none_there);
        return fresh;
    }();
    return folder;
}

void host::start_saved_games() { dialog = {}; }

s32 host::utility_savedata_init_start(u32 parameters) {
    if (dialog.status != Status::None) return kWrongMoment;
    if (parameters == 0u || !memory().contains(parameters, 4u)) return kWrongParameters;
    const u32 bytes = memory().load32(parameters);
    if (bytes < kOldestRequest || !memory().contains(parameters, std::min<u32>(bytes, sizeof(Request)))) return kWrongParameters;
    dialog = {Status::Starting, parameters};
    store(parameters + static_cast<u32>(offsetof(Request, result)), 0u);
    return 0;
}

s32 host::utility_savedata_update(s32) {
    if (dialog.status == Status::None || dialog.status == Status::Closing) return kWrongMoment;
    if (dialog.status == Status::Starting) {
        dialog.status = Status::Running;
    } else if (dialog.status == Status::Running) {
        store(dialog.request + static_cast<u32>(offsetof(Request, result)), carry_out(dialog.request));
        dialog.status = Status::Done;
    }
    return 0;
}

s32 host::utility_savedata_get_status() {
    const Status said = dialog.status;
    if (said == Status::Starting) dialog.status = Status::Running;
    if (said == Status::Closing) dialog = {};
    return static_cast<s32>(said);
}

s32 host::utility_savedata_shutdown_start() {
    if (dialog.status != Status::Done) return kWrongMoment;
    dialog.status = Status::Closing;
    return 0;
}

}  // namespace gt
