// The files that the game has open: on its disc, which here is a folder, and in the folder of its saved games.
#include "platform/files.hpp"

#include "pad_script.hpp"
#include "platform/answers.hpp"
#include "psprecomp/common.hpp"
#include "saves_folder.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iostream>
#include <optional>
#include <span>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace gt {
namespace {

namespace fs = std::filesystem;
using host::s64;
using host::u64;

// PPSSPP v1.20.4, Core/HLE/ErrorCodes.h:26-63.
constexpr s32 kNotFound = static_cast<s32>(0x80010002u);
constexpr s32 kNotOpen = static_cast<s32>(0x80010009u);
constexpr s32 kBadArgument = static_cast<s32>(0x80010016u);
constexpr s32 kNotSupported = static_cast<s32>(0x8001B000u);
constexpr u64 kSector = 2048u;

struct OpenFile {
    std::fstream stream;
    fs::path path;
};

// Part of the disc by its place, with whatever files lie there: what a sector reader sees.
struct DiscPlace {
    u64 start{};
    u64 bytes{};
    u64 position{};
};

struct OpenDirectory {
    std::vector<fs::directory_entry> entries;
    std::size_t next{};
};

struct State {
    psprecomp::Runtime *runtime{};
    std::function<fs::path()> saves;
    std::function<void()> disc_ready;
    s32 next_number{3};  // 0, 1 and 2 are the standard files
    std::unordered_map<s32, OpenFile> files;
    std::unordered_map<s32, DiscPlace> places;
    std::unordered_map<s32, OpenDirectory> directories;
    std::map<std::string, host::DiscFile> disc;
    std::map<u32, const host::DiscFile *> by_sector;
    u32 next_sector{32u};
    std::unordered_map<u32, host::PlaceInFile> films;
};
State state;

psprecomp::GuestMemory &memory() { return state.runtime->memory(); }
std::string text_at(u32 address) { return memory().read_c_string(address); }

// GT_IO_LOG=1: every absolute seek and every read, in the order the game makes them (to compare with PPSSPP's sceIoLseek / sceIoRead log lines).
bool logged() {
    static const bool wanted = std::getenv("GT_IO_LOG") != nullptr;
    return wanted;
}

// ---- The records that the PSP fills in (PPSSPP v1.20.4, Core/HLE/sceIo.cpp)

struct Date {
    std::uint16_t year{}, month{}, day{}, hour{}, minute{}, second{};
    u32 microsecond{};
};

struct Status {
    u32 mode{};
    u32 attributes{};
    u64 bytes{};
    Date made, used, changed;
    u32 sector{};
    std::array<u32, 5> unused{};
};
static_assert(sizeof(Status) == 0x58u);

struct Entry {
    Status status;
    std::array<char, 256> name{};
    std::array<u32, 2> unused{};
};
static_assert(sizeof(Entry) == 0x160u);

constexpr u32 kDirectory = 0x1000u, kFile = 0x2000u, kEverybody = 0x01FFu;

template <class Record>
void store(u32 address, const Record &record) {
    memory().copy_in(address, {reinterpret_cast<const std::uint8_t *>(&record), sizeof record});
}

Date date_of(const fs::path &path) {
    std::error_code error;
    const auto written = std::chrono::clock_cast<std::chrono::system_clock>(fs::last_write_time(path, error));
    const std::time_t seconds = std::chrono::system_clock::to_time_t(written);
    std::tm parts{};
    localtime_r(&seconds, &parts);
    const auto small = [](int value) { return static_cast<std::uint16_t>(value); };
    return {small(parts.tm_year + 1900), small(parts.tm_mon + 1), small(parts.tm_mday), small(parts.tm_hour), small(parts.tm_min), small(parts.tm_sec), 0u};
}

// ---- The disc: a file gets its sectors when the game first sees it in a directory

std::string name_on_disc(const fs::path &path) {
    std::string name = path.filename().string();
    for (char &letter : name) letter = letter >= 'a' && letter <= 'z' ? static_cast<char>(letter - 'a' + 'A') : letter;
    return name;
}

const host::DiscFile *place_on_disc(const fs::path &path) {
    std::error_code error;
    if (!fs::is_regular_file(path, error) || error) return nullptr;
    fs::path whole = fs::weakly_canonical(path, error);
    if (error) whole = path.lexically_normal();
    const std::string key = whole.generic_string();
    if (const auto known = state.disc.find(key); known != state.disc.end()) return &known->second;
    const u64 bytes = fs::file_size(path, error);
    if (error) return nullptr;
    const u64 sectors = std::max<u64>(1u, (bytes + kSector - 1u) / kSector);
    if (state.next_sector + sectors > 0xFFFFFFFFull) return nullptr;
    const host::DiscFile &file = state.disc.emplace(key, host::DiscFile{path, state.next_sector, bytes}).first->second;
    state.by_sector.emplace(file.sector, &file);
    state.next_sector += static_cast<u32>(sectors);
    return &file;
}

// Reads from where `place` is: the bytes of the files that lie there, and zeros between them. Returns how many.
std::size_t read_place(DiscPlace &place, std::span<std::uint8_t> output) {
    if (place.position >= place.bytes || output.empty()) return 0u;
    const auto wanted = static_cast<std::size_t>(std::min<u64>(place.bytes - place.position, output.size()));
    std::fill_n(output.begin(), wanted, std::uint8_t{0u});
    std::size_t done = 0u;
    while (done < wanted) {
        const u64 at = place.start + place.position + done;
        if (at / kSector > 0xFFFFFFFFull) break;
        const auto next = state.by_sector.upper_bound(static_cast<u32>(at / kSector));
        const host::DiscFile *file = next != state.by_sector.begin() ? std::prev(next)->second : nullptr;
        if (file != nullptr && at < file->sector * kSector + file->bytes) {
            const u64 offset = at - file->sector * kSector;
            const auto piece = static_cast<std::size_t>(std::min<u64>(wanted - done, file->bytes - offset));
            std::ifstream input(file->path, std::ios::binary);
            if (!input) break;
            input.seekg(static_cast<std::streamoff>(offset));
            input.read(reinterpret_cast<char *>(output.data() + done), static_cast<std::streamsize>(piece));
            done += static_cast<std::size_t>(input.gcount());
            if (static_cast<std::size_t>(input.gcount()) != piece) break;
        } else {
            u64 end = place.start + place.bytes;
            if (next != state.by_sector.end()) end = std::min(end, next->first * kSector);
            done += static_cast<std::size_t>(std::min<u64>(wanted - done, std::max(end, at + 1u) - at));
        }
    }
    place.position += done;
    return done;
}

// "disc0:/sce_lbn0xSECTOR_size0xBYTES"
std::optional<DiscPlace> place_named(const std::string &path) {
    constexpr std::string_view kStart = "disc0:/sce_lbn0x", kSize = "_size0x";
    const auto middle = path.find(kSize);
    if (!path.starts_with(kStart) || middle == std::string::npos) return std::nullopt;
    const std::string sector = path.substr(kStart.size(), middle - kStart.size()), bytes = path.substr(middle + kSize.size());
    char *sector_end = nullptr, *bytes_end = nullptr;
    const u64 first = std::strtoull(sector.c_str(), &sector_end, 16), length = std::strtoull(bytes.c_str(), &bytes_end, 16);
    if (sector_end == sector.c_str() || *sector_end != '\0' || bytes_end == bytes.c_str() || first > 0xFFFFFFFFull) return std::nullopt;
    return DiscPlace{first * kSector, length, 0u};
}

s32 open_path(const fs::path &path, std::ios::openmode mode) {
    std::fstream stream(path, mode | std::ios::binary);
    if (!stream) return kNotFound;
    state.files.emplace(state.next_number, OpenFile{std::move(stream), path});
    return state.next_number++;
}

s64 go_to(DiscPlace &place, s64 offset, s32 whence) {
    const s64 end = static_cast<s64>(place.bytes);
    const s64 from = whence == 1 ? static_cast<s64>(place.position) : whence == 2 ? end : 0;
    place.position = static_cast<u64>(std::clamp<s64>(from + offset, 0, end));
    return static_cast<s64>(place.position);
}

}  // namespace

// ---- For the rest of the host

void host::start_files(psprecomp::Runtime &runtime, std::function<fs::path()> saves, std::function<void()> disc_ready) {
    state = State{};
    state.runtime = &runtime;
    state.saves = std::move(saves);
    state.disc_ready = std::move(disc_ready);
}

bool host::is_open(s32 file) { return state.files.contains(file); }
bool host::is_disc_place(s32 file) { return state.places.contains(file); }
const std::map<std::string, host::DiscFile> &host::disc_files() { return state.disc; }

const host::PlaceInFile *host::film_read_into(u32 address) {
    const auto film = state.films.find(address);
    return film != state.films.end() ? &film->second : nullptr;
}

// ---- Files

s32 host::open(u32 path, s32 flags, s32) {
    const std::string name = text_at(path);
    if (const auto place = place_named(name)) {
        const auto file = state.by_sector.find(static_cast<u32>(place->start / kSector));
        if (file != state.by_sector.end()) {
            if (const s32 opened = open_path(file->second->path, std::ios::in); opened >= 0) return opened;
        }
        state.places.emplace(state.next_number, *place);
        return state.next_number++;
    }
    std::ios::openmode mode{};
    if ((flags & 1) != 0) mode |= std::ios::in;
    if ((flags & 2) != 0) mode |= std::ios::out;
    return open_path(state.runtime->translate_path(name), mode);
}

s32 host::close(s32 file) { return state.places.erase(file) + state.files.erase(file) != 0u ? 0 : kNotOpen; }

s32 host::read(s32 file, u32 data, s32 bytes) {
    const auto size = static_cast<u32>(bytes);
    const auto place = state.places.find(file);
    const auto open = state.files.find(file);
    if ((place == state.places.end() && open == state.files.end()) || !memory().contains(data, size)) return kNotOpen;
    std::uint8_t *const target = memory().raw_pointer(data, size);
    if (target == nullptr) return kNotOpen;
    if (place != state.places.end()) return static_cast<s32>(read_place(place->second, {target, size}));

    std::fstream &stream = open->second.stream;
    stream.clear();
    const auto from = static_cast<s64>(stream.tellg());
    stream.read(reinterpret_cast<char *>(target), static_cast<std::streamsize>(size));
    const auto count = static_cast<s32>(stream.gcount());
    if (logged()) std::cerr << "[io] read " << file << " " << size << " -> " << count << "\n";
    if (count >= 4 && std::memcmp(target, "PSMF", 4u) == 0 && from >= 0) {
        state.films[data] = PlaceInFile{open->second.path, static_cast<u64>(from)};
        static const bool films_logged = std::getenv("GT_MPEG_LOG") != nullptr;
        if (films_logged) std::cerr << "[mpeg] PSMF header read into " << psprecomp::hex32(data) << " (fd " << file << ", offset " << from << ")\n";
    }
    return count;
}

s32 host::write(s32 file, u32 data, s32 bytes) {
    const auto size = static_cast<u32>(bytes);
    const auto open = state.files.find(file);
    if (open == state.files.end() || !memory().contains(data, size)) return kNotOpen;
    const std::uint8_t *const source = memory().raw_pointer(data, size);
    if (source == nullptr) return kNotOpen;
    std::fstream &stream = open->second.stream;
    stream.clear();
    stream.write(reinterpret_cast<const char *>(source), static_cast<std::streamsize>(size));
    return stream ? bytes : 0;
}

s64 host::lseek(s32 file, s64 offset, s32 whence) {
    if (whence == 0) {
        // WAIT:seek=<offset>. Noted inside a harness case too: sceIoLseek is recordable, so the original's call is the live one (the decompiled run
        // replays it without calling here); with --decomp diff the race route's Race Options seek happens inside a case and was lost, and the route
        // waited forever.
        gt::pad_script_note_seek(static_cast<u64>(offset));
        if (logged()) std::cerr << "[io] seek " << file << " " << std::hex << offset << std::dec << " vblank " << gt::pad_script_vblanks() << "\n";
    }
    if (whence < 0 || whence > 2) return kNotOpen;
    if (const auto place = state.places.find(file); place != state.places.end()) return go_to(place->second, offset, whence);
    const auto open = state.files.find(file);
    if (open == state.files.end()) return kNotOpen;
    std::fstream &stream = open->second.stream;
    stream.clear();
    stream.seekg(static_cast<std::streamoff>(offset), whence == 0 ? std::ios::beg : whence == 1 ? std::ios::cur : std::ios::end);
    return stream ? static_cast<s64>(stream.tellg()) : kBadArgument;
}

s32 host::getstat(u32 path, u32 status) {
    const fs::path file = state.runtime->translate_path(text_at(path));
    if (status == 0u || !memory().contains(status, sizeof(Status))) return kBadArgument;
    std::error_code error;
    const bool directory = fs::is_directory(file, error);
    if (!directory && !fs::is_regular_file(file, error)) return kNotFound;
    Status found{(directory ? kDirectory : kFile) | kEverybody, directory ? 0x10u : 0x20u, directory ? 0u : fs::file_size(file, error), {}, {}, {}, 0u, {}};
    found.made = found.used = found.changed = date_of(file);
    store(status, found);
    return 0;
}

s32 host::ioctl(s32, u32, u32, s32, u32, s32) { return kNotSupported; }
// The game asks the memory stick for its free space and to say when it is taken out, and the USB for its state (0x08B34060, 0x08B3433C, 0x08B2D824).
s32 host::devctl(u32, u32, u32, s32, u32, s32) { return kBadArgument; }

s32 host::standard_input() { return 0; }
s32 host::standard_output() { return 1; }
s32 host::standard_error() { return 2; }
s32 host::print(u32) { return 0; }

// ---- Directories

s32 host::dopen(u32 path) {
    try {
        OpenDirectory opened;
        for (const auto &entry : fs::directory_iterator(state.runtime->translate_path(text_at(path)))) opened.entries.push_back(entry);
        std::ranges::sort(opened.entries, {}, [](const fs::directory_entry &entry) { return name_on_disc(entry.path()); });
        state.directories.emplace(state.next_number, std::move(opened));
        return state.next_number++;
    } catch (const std::exception &) {
        return kNotFound;
    }
}

s32 host::dread(s32 directory, u32 entry) {
    const auto open = state.directories.find(directory);
    if (open == state.directories.end() || !memory().contains(entry, sizeof(Entry))) return kNotOpen;
    if (open->second.next >= open->second.entries.size()) return 0;
    const fs::directory_entry &next = open->second.entries[open->second.next++];
    Entry found;
    found.status.mode = next.is_directory() ? kDirectory : kFile;
    if (const DiscFile *file = place_on_disc(next.path())) {
        found.status.bytes = file->bytes;
        found.status.sector = file->sector;
    }
    name_on_disc(next.path()).copy(found.name.data(), found.name.size());
    store(entry, found);
    return 1;
}

s32 host::dclose(s32 directory) { return state.directories.erase(directory) != 0u ? 0 : kNotOpen; }

// ---- The folder of the saved games, the only place where something is made or deleted

s32 host::mkdir(u32 path, s32) { return static_cast<s32>(saves::make_directory(state.saves(), text_at(path))); }
s32 host::rmdir(u32 path) { return static_cast<s32>(saves::remove_directory(state.saves(), text_at(path))); }
s32 host::remove(u32 path) { return static_cast<s32>(saves::remove_file(state.saves(), text_at(path))); }
s32 host::rename(u32 old_path, u32 new_path) { return static_cast<s32>(saves::rename(state.saves(), text_at(old_path), text_at(new_path))); }

// ---- The disc is always in

s32 host::umd_get_disc_info(u32 info) {
    constexpr u32 kGame = 0x10u;
    if (memory().contains(info, 8u)) memory().store32(info + 4u, kGame);
    return 0;
}

s32 host::umd_check_medium() { return 1; }
u32 host::umd_get_drive_stat() { return 0x32u; }  // in, started and readable
s32 host::umd_wait_drive_stat(u32) { return 0; }
s32 host::umd_cancel_wait_drive_stat() { return 0; }
s32 host::umd_replace_prohibit() { return 0; }
s32 host::umd_register_callback(u32) { return 0; }
s32 host::umd_unregister_callback(s32) { return 0; }

s32 host::umd_activate(s32, u32) {
    state.disc_ready();
    return 0;
}

}  // namespace gt
