// Unit tests for the console's dialogs (host/platform/{saved_games,dialogs,network}.cpp), above all the one that loads and saves a game: on a folder of
// its own under the system's temporary one. Plain executable, run by CTest.
#include "platform/answers.hpp"
#include "platform/dialogs.hpp"
#include "platform/saved_games.hpp"
#include "platform_stand_in.hpp"
#include "test_runtime.hpp"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <unistd.h>

namespace {

namespace fs = std::filesystem;
namespace host = gt::host;
using gt::s32;
using gt::u32;

int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

// The record of a request, and what it points to.
constexpr u32 kRequest = 0x08900000u, kData = 0x08901000u, kIcon = 0x08902000u, kList = 0x08903000u, kEntries = 0x08903100u, kFree = 0x08904000u, kSaved = 0x08904100u, kNeeded = 0x08904200u;
constexpr u32 kAutoLoad = 0, kAutoSave = 1, kSizes = 8, kAutoDelete = 9, kListSaves = 11, kFiles = 12, kMake = 14, kRead = 16, kDeleteFile = 21;
constexpr s32 kWrongMoment = static_cast<s32>(0x80110001u), kWrongParameters = static_cast<s32>(0x80110004u);

void text(u32 at, std::string words, u32 room) {
    words.resize(room);
    for (u32 i = 0u; i < room; ++i) host::memory().store8(at + i, static_cast<std::uint8_t>(words[i]));
}

void request(const char *save = "-GARAGE", const char *file = "GAME.DAT", u32 bytes = 0x600u) {
    auto &memory = host::memory();
    memory.zero(kRequest, 0x700u);
    memory.store32(kRequest, bytes);
    text(kRequest + 0x3Cu, "TEST00001", 13u);
    text(kRequest + 0x4Cu, save, 20u);
    text(kRequest + 0x64u, file, 13u);
    memory.store32(kRequest + 0x74u, kData);
    memory.store32(kRequest + 0x78u, 0x100u);
}

// From its start to its end, as the game does. Returns what the dialog says of its work.
u32 run(u32 mode) {
    host::memory().store32(kRequest + 0x30u, mode);
    host::memory().store32(kRequest + 0x1Cu, 0xAAAAAAAAu);
    check(host::utility_savedata_init_start(kRequest) == 0 && host::utility_savedata_get_status() == 1 && host::utility_savedata_get_status() == 2, "it starts, then runs");
    check(host::utility_savedata_update(1) == 0 && host::utility_savedata_get_status() == 3 && host::utility_savedata_shutdown_start() == 0, "one update does the work, and the game closes it");
    check(host::utility_savedata_get_status() == 4 && host::utility_savedata_get_status() == 0, "it closes, then there is none");
    return host::memory().load32(kRequest + 0x1Cu);
}

std::string content(const fs::path &path) {
    std::ifstream file(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(file), {}};
}

void steps() {
    request();
    host::memory().store32(kRequest + 0x30u, kFiles);
    check(host::utility_savedata_get_status() == 0 && host::utility_savedata_update(1) == kWrongMoment && host::utility_savedata_shutdown_start() == kWrongMoment, "no dialog yet");
    check(host::utility_savedata_init_start(0u) == kWrongParameters && host::utility_savedata_init_start(0x09FFFF00u) == kWrongParameters, "no record, or one that does not fit");
    host::memory().store32(kRequest, 0x5BCu);
    check(host::utility_savedata_init_start(kRequest) == kWrongParameters, "a record that is too short");
    request();
    host::memory().store32(kRequest + 0x30u, kFiles);
    check(host::utility_savedata_init_start(kRequest) == 0 && host::utility_savedata_init_start(kRequest) == kWrongMoment, "one at a time");
    check(host::utility_savedata_update(1) == 0 && host::utility_savedata_get_status() == 2 && host::utility_savedata_shutdown_start() == kWrongMoment, "an update also gets it going");
    check(host::utility_savedata_update(1) == 0 && host::utility_savedata_update(1) == 0 && host::utility_savedata_get_status() == 3, "one update too many does nothing");
    host::utility_savedata_shutdown_start();
    check(host::utility_savedata_update(1) == kWrongMoment, "no update while it closes");
    host::start_saved_games();
    check(host::utility_savedata_get_status() == 0, "a new start has none");
}

void save_and_load(const fs::path &root) {
    auto &memory = host::memory();
    const fs::path folder = root / "TEST00001-GARAGE";
    request();
    check(run(kAutoLoad) == 0x80110307u && run(kRead) == 0x80110329u, "nothing to load yet");
    text(kData, "the cars", 8u);
    memory.store32(kRequest + 0x7Cu, 8u);
    text(kRequest + 0x80u, "A title", 0x80u);
    memory.store8(kRequest + 0x583u, 7u);
    text(kIcon, "a picture", 9u);
    memory.store32(kRequest + 0x584u, kIcon), memory.store32(kRequest + 0x588u, 0x20u), memory.store32(kRequest + 0x58Cu, 9u);
    check(run(kAutoSave) == 0u && content(folder / "GAME.DAT") == "the cars" && content(folder / "ICON0.PNG") == "a picture", "saved, with its picture");
    check(content(folder / "SFOPARAM.BIN").size() == 0x504u && !fs::exists(folder / "SND0.AT3"), "and its description, without what the game did not give");
    request();
    check(run(kAutoLoad) == 0u && memory.load32(kRequest + 0x7Cu) == 8u && memory.load32(kRequest + 0x34u) == 1021u, "loaded: how much, and that this console made it");
    check(memory.read_c_string(kRequest + 0x80u) == "A title" && memory.load8(kRequest + 0x583u) == 7u && memory.load32(kRequest + 0x584u) == 0u, "the description comes back, and nothing after it");
    memory.store32(kRequest + 0x78u, 7u);
    check(run(kAutoLoad) == 0x80110308u && run(kRead) == 0x80110328u, "no room for it");
    memory.store32(kRequest + 0x7Cu, 8u);
    check(run(kAutoSave) == 0x80110388u && run(kMake) == 0x80110328u, "more than the game has");
    memory.store32(kRequest + 0x78u, 0x100u), memory.store32(kRequest + 0x584u, kIcon), memory.store32(kRequest + 0x588u, 4u), memory.store32(kRequest + 0x58Cu, 9u);
    check(run(kAutoSave) == 0x80110385u, "a picture larger than its place");

    std::ofstream(folder / "PARAM.SFO") << "of a PSP";
    request("-GARAGE", "");
    text(kData, "more", 4u);
    memory.store32(kRequest + 0x7Cu, 4u);
    check(run(kMake) == 0u && content(folder / "DATA.BIN") == "more" && !fs::exists(folder / "PARAM.SFO"), "a file without a name, and the old hash is gone");
    memory.zero(kData, 8u);
    check(run(kRead) == 0u && memory.read_c_string(kData) == "more", "one file");
    check(run(kDeleteFile) == 0u && !fs::exists(folder / "DATA.BIN") && run(kDeleteFile) == 0x80110329u, "deleted once");
    memory.store32(kRequest + 0x30u, 99u);
    check(run(99u) == 0x80110300u && run(kFiles) == 0u, "a mode that does not exist, and one with nothing to do");
}

void lists_and_sizes(const fs::path &root) {
    auto &memory = host::memory();
    fs::create_directories(root / "TEST00001-B_LONG_NAME_OF_A_SAVE");
    fs::create_directories(root / "OTHER0001-C");
    fs::create_directories(root / "TEST00001-Z");  // the last one made: some systems give it first
    fs::create_directories(root / "TEST00001-A");
    request();
    memory.store32(kRequest + 0x5F4u, kList);
    memory.store32(kList, 5u), memory.store32(kList + 8u, kEntries);
    memory.zero(kEntries, 0x200u);
    check(run(kListSaves) == 0u && memory.load32(kList + 4u) == 4u, "the four of this game");
    check(memory.load32(kEntries) == 0x11FFu && memory.read_c_string(kEntries + 52u) == "-A" && memory.read_c_string(kEntries + 72u + 52u) == "-B_LONG_NAME_OF_A_S" &&
              memory.read_c_string(kEntries + 144u + 52u) == "-GARAGE" && memory.read_c_string(kEntries + 216u + 52u) == "-Z",
          "in order, and a long name is cut");
    memory.store32(kList, 1u);
    check(run(kListSaves) == 0u && memory.load32(kList + 4u) == 1u, "only as many as there is room for");
    memory.store32(kList + 8u, 0x10u);
    check(run(kListSaves) == 0x80110328u, "no memory for the names");

    std::ofstream(root / "TEST00001-GARAGE/BIG") << std::string(40000u, 'x');
    memory.store32(kRequest + 0x5D0u, kFree), memory.store32(kRequest + 0x5D4u, kSaved), memory.store32(kRequest + 0x5D8u, kNeeded);
    check(run(kSizes) == 0u && memory.load32(kFree) == 0x8000u && memory.load32(kFree + 4u) != 0u, "the free space, in pieces of 32 KB");
    const u32 used = 40000u + 8u + 0x504u + 9u;
    check(memory.load32(kNeeded) == 2u && memory.load32(kNeeded + 4u) == (used + 1023u) / 1024u && memory.read_c_string(kNeeded + 8u) == "41KB" && memory.load32(kNeeded + 16u) == 64u &&
              memory.read_c_string(kNeeded + 20u) == "64KB",
          "what the save takes");
    check(memory.read_c_string(kSaved) == "TEST00001" && memory.read_c_string(kSaved + 16u) == "-GARAGE" && memory.load32(kSaved + 36u) == 2u, "and whose it is");
    memory.store32(kRequest + 0x5D8u, 0x10u);
    check(run(kSizes) == 0x801103C8u, "no memory for the sizes");
}

void nothing_outside(const fs::path &root) {
    std::ofstream(root.parent_path() / "GAME.DAT") << "not a save";
    const auto refused = [](const char *game, const char *save, const char *file) {
        request(save, file);
        text(kRequest + 0x3Cu, game, 13u);
        host::memory().store32(kRequest + 0x7Cu, 1u);
        bool all = true;
        for (const u32 mode : {kAutoLoad, kAutoSave, kAutoDelete, kMake, kRead, kDeleteFile, kSizes}) all = run(mode) != 0u && all;
        return all;
    };
    check(refused("", "", "GAME.DAT") && refused("..", "", "GAME.DAT") && refused(".", ".", "GAME.DAT") && refused("/", ":", "GAME.DAT"), "a save without a name is not all of them, nor the folder above");
    check(refused("TEST00001", "-GARAGE", "..") && fs::exists(root / "TEST00001-GARAGE/GAME.DAT") && fs::exists(root / "OTHER0001-C"), "and all of them are still there");
    check(content(root.parent_path() / "GAME.DAT") == "not a save", "as is what is outside");
    request("../../x", "GAME.DAT");
    check(run(kAutoDelete) == 0x80110347u, "a path in a name is only a strange name");
    request();
    check(run(kAutoDelete) == 0u && !fs::exists(root / "TEST00001-GARAGE") && run(kAutoDelete) == 0x80110347u && fs::exists(root / "OTHER0001-C"), "one save is deleted, once");
}

void the_rest() {
    auto &memory = host::memory();
    check(host::utility_get_system_param_int(8u, kData) == 0 && memory.load32(kData) == 1u && host::utility_get_system_param_int(2u, kData) == 0 && memory.load32(kData) == 0u, "English, any channel");
    check(host::utility_get_system_param_int(1u, kData) == static_cast<s32>(0x80110103u) && host::utility_get_system_param_int(10u, kData) == static_cast<s32>(0x80110103u) &&
              host::utility_get_system_param_int(8u, 0x10u) == static_cast<s32>(0x80110103u),
          "a setting that is not a number, one that does not exist, no memory");
    memory.store32(kData + 0x7Cu, 0xFFFFFFFFu);
    check(host::utility_get_system_param_string(1u, kData, 128) == 0 && memory.read_c_string(kData) == "PLAYER" && memory.load32(kData + 0x7Cu) == 0u, "the name of the player");
    check(host::utility_get_system_param_string(8u, kData, 128) == static_cast<s32>(0x80110103u) && host::utility_unload_module(1u) == 0, "a setting that is not a text");
    check(host::net_init(0x10000u, 0x20u, 0x1000u, 0x20u, 0x1000u) == 0 && host::wlan_get_switch_state() == 0u && host::wlan_get_ether_addr(kData) == 0 && memory.load32(kData) == 2u && memory.load16(kData + 4u) == 0x100u,
          "no wireless");
    // The message and the network: their steps are in utility_dialog_test.cpp.
    memory.zero(kData, 0x300u);
    memory.store32(kData, 580u), memory.store32(kData + 0x34u, 1u), memory.store32(kData + 0x23Cu, 0x10u);
    check(host::utility_msg_dialog_init_start(kData) == 0 && host::utility_msg_dialog_get_status() == 1 && host::utility_msg_dialog_abort() == 0 && host::utility_msg_dialog_update(1) == 0 &&
              host::utility_msg_dialog_get_status() == 3 && memory.load32(kData + 0x240u) == 3u && host::utility_msg_dialog_shutdown_start() == 0 && host::utility_msg_dialog_get_status() == 4,
          "a message");
    host::start_dialogs();
    memory.zero(kData, 0x60u);
    memory.store32(kData, 0x44u);
    check(host::utility_netconf_init_start(kData) == 0 && host::utility_netconf_get_status() == 1 && host::utility_netconf_update(1) == 0 && host::utility_netconf_get_status() == 3 &&
              memory.load32(kData + 0x1Cu) == 2u && host::utility_netconf_shutdown_start() == 0,
          "a network");
}

}  // namespace

int main() {
    const fs::path base = fs::temp_directory_path() / ("gt_platform_dialogs_test." + std::to_string(::getpid())), root = base / "saves";
    ::setenv("GT_SAVEDATA_DIR", root.c_str(), 1);
    fs::create_directories(base);
    gt::TestRuntime runtime;
    host::start_console(runtime);
    host::start_saved_games();
    host::start_dialogs();
    check(host::saved_games_folder() == root, "the folder that the person chose");
    steps();
    save_and_load(root);
    lists_and_sizes(root);
    nothing_outside(root);
    the_rest();
    fs::remove_all(base);
    if (failures == 0) std::puts("platform_dialogs: ok");
    return failures == 0 ? 0 : 1;
}
