// Unit tests for the files that the game has open (host/platform/files.cpp), used as a person would: open, write, go to a place, read, close. On a folder
// of its own under the system's temporary one. Plain executable, run by CTest.
#include "pad_script.hpp"
#include "platform/answers.hpp"
#include "platform/by_number.hpp"
#include "platform/files.hpp"
#include "saves_folder.hpp"

#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>
#include <unistd.h>

namespace {

namespace fs = std::filesystem;
using gt::s32;
using gt::u32;

int failures = 0;
std::uint64_t noted_place = 0u;
psprecomp::Runtime *runtime = nullptr;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

constexpr u32 kText = 0x08900000u, kSecondText = 0x08900200u, kData = 0x08900400u, kRecord = 0x08901000u;
constexpr s32 kMissing = static_cast<s32>(0x80010002u), kNotOpen = static_cast<s32>(0x80010009u), kBadArgument = static_cast<s32>(0x80010016u);

u32 text(const std::string &words, u32 at = kText) {
    for (u32 i = 0u; i <= words.size(); ++i) runtime->memory().store8(at + i, static_cast<std::uint8_t>(words.c_str()[i]));
    return at;
}

std::string data(s32 bytes, u32 at = kData) {
    std::string found;
    for (s32 i = 0; i < bytes; ++i) found += static_cast<char>(runtime->memory().load8(at + static_cast<u32>(i)));
    return found;
}

}  // namespace

// The script of the buttons, which waits for the game to go to a place in a file.
void gt::pad_script_note_seek(std::uint64_t offset) { noted_place = offset; }
std::uint64_t gt::pad_script_vblanks() { return 0u; }

int main() {
    namespace host = gt::host;
    const fs::path base = fs::temp_directory_path() / ("gt_platform_files_test." + std::to_string(::getpid()));
    fs::create_directories(base / "disc/USRDIR/inner");
    fs::create_directories(base / "saves");
    std::ofstream(base / "disc/USRDIR/beta.bin") << "0123456789";
    std::ofstream(base / "disc/USRDIR/Alpha.dat") << std::string(2048u, 'a') + "end of alpha";
    std::ofstream(base / "disc/USRDIR/film.vol") << "....PSMF0015";

    psprecomp::Runtime rt;
    runtime = &rt;
    rt.set_game_root(base / "disc");
    int asked_for_the_disc = 0;
    host::start_files(rt, [&] { return base / "saves"; }, [&] { ++asked_for_the_disc; });
    auto &memory = rt.memory();

    // Open, go to a place, read, close.
    check(host::open(text("disc0:/USRDIR/NONE.BIN"), 1, 0) == kMissing, "a file that is not there");
    const s32 file = host::open(text("disc0:/USRDIR/BETA.BIN"), 1, 0);
    check(file == 3 && host::is_open(file) && !host::is_disc_place(file), "the first file is number 3, whatever its capital letters");
    check(host::read(file, kData, 4) == 4 && data(4) == "0123", "four bytes");
    check(host::lseek(file, 2, 1) == 6 && host::read(file, kData, 100) == 4 && data(4) == "6789", "two further on, and only what is left");
    check(host::read(file, kData, 4) == 0, "nothing after the end");
    check(host::lseek(file, -3, 2) == 7 && host::read(file, kData, 1) == 1 && data(1) == "7", "three before the end");
    check(host::lseek(file, 5, 0) == 5 && noted_place == 5u, "the script hears where the game goes");
    check(host::lseek(file, 5'000'000'000, 0) == 5'000'000'000 && host::read(file, kData, 4) == 0, "a place beyond 4 GB is a place, with nothing in it");
    check(host::lseek(file, -1, 0) == kBadArgument, "there is no place before the start");
    check(host::lseek(file, 0, 0) == 0 && host::read(file, kData, 2) == 2 && data(2) == "01", "and the file still works");
    check(host::lseek(file, 0, 3) == kNotOpen && host::lseek(99, 0, 0) == kNotOpen, "a place counted from nowhere, a file that is not open");
    check(host::read(file, 0x00000010u, 4) == kNotOpen && host::read(99, kData, 4) == kNotOpen, "a read into no memory, or from no file");
    check(host::close(file) == 0 && !host::is_open(file) && host::close(file) == kNotOpen, "closed once");

    // Write.
    text("new", kData);
    const s32 written = host::open(text("disc0:/USRDIR/beta.bin"), 3, 0);
    check(host::lseek(written, 4, 0) == 4 && host::write(written, kData, 3) == 3, "three bytes in the middle");
    check(host::lseek(written, 0, 0) == 0 && host::read(written, kData, 10) == 10 && data(10) == "0123new789", "and they are there");
    check(host::write(written, 0x00000010u, 3) == kNotOpen && host::write(99, kData, 3) == kNotOpen, "a write from no memory, or to no file");
    host::close(written);

    // A directory, in the order of the disc, with capital letters.
    check(host::dopen(text("disc0:/NONE")) == kMissing && host::dopen(text("disc0:/USRDIR/BETA.BIN")) == kMissing, "a directory that is not one");
    const s32 directory = host::dopen(text("disc0:/USRDIR"));
    check(host::dread(directory, kRecord) == 1 && memory.read_c_string(kRecord + 0x58u) == "ALPHA.DAT", "the first name");
    check(memory.load32(kRecord) == 0x2000u && memory.load32(kRecord + 8u) == 2060u && memory.load32(kRecord + 0x40u) == 32u, "a file, its size and its place on the disc");
    check(host::dread(directory, kRecord) == 1 && memory.read_c_string(kRecord + 0x58u) == "BETA.BIN" && memory.load32(kRecord + 0x40u) == 34u, "the next one comes after its two sectors");
    check(host::dread(directory, kRecord) == 1 && host::dread(directory, kRecord) == 1 && memory.load32(kRecord) == 0x1000u && memory.load32(kRecord + 8u) == 0u, "a directory has no size");
    check(host::dread(directory, kRecord) == 0, "no more names");
    check(host::dread(directory, 0x10u) == kNotOpen && host::dread(99, kRecord) == kNotOpen, "no memory for the name, no directory");
    check(host::dclose(directory) == 0 && host::dclose(directory) == kNotOpen, "closed once");
    check(host::disc_files().size() == 3u && host::disc_files().begin()->second.bytes == 2060u, "the host knows the files it saw");

    // By their place on the disc.
    const s32 by_place = host::open(text("disc0:/sce_lbn0x22_size0xa"), 1, 0);
    check(host::is_open(by_place) && host::read(by_place, kData, 100) == 10 && data(10) == "0123new789", "the place where a file starts is that file");
    const s32 across = host::open(text("disc0:/sce_lbn0x21_size0x1000"), 1, 0);
    check(host::is_disc_place(across) && !host::is_open(across), "any other place is read from the disc");
    check(host::read(across, kData, 2058) == 2058 && data(12) == "end of alpha" && data(1, kData + 12u) == std::string(1u, '\0') && data(10, kData + 2048u) == "0123new789",
          "the end of a file, the empty rest of its sector and the start of the next");
    check(host::lseek(across, 0, 1) == 2058 && host::lseek(across, 0, 2) == 0x1000 && host::read(across, kData, 4) == 0, "how far it is, and its end");
    check(host::lseek(across, -5, 0) == 0 && host::lseek(across, 0x9999, 0) == 0x1000, "it stays inside");
    check(host::read(across, 0x10u, 4) == kNotOpen, "no memory for the disc either");
    check(host::close(across) == 0 && host::close(across) == kNotOpen && host::close(by_place) == 0, "closed once");

    // What a file is.
    check(host::getstat(text("disc0:/USRDIR/NONE"), kRecord) == kMissing && host::getstat(text("disc0:/USRDIR"), 0u) == kBadArgument, "a file that is not there, no memory for the answer");
    check(host::getstat(text("disc0:/USRDIR/ALPHA.DAT"), kRecord) == 0 && memory.load32(kRecord) == 0x21FFu && memory.load32(kRecord + 4u) == 0x20u && memory.load32(kRecord + 8u) == 2060u,
          "a file: kind and size");
    check(memory.load16(kRecord + 0x10u) >= 2024u && memory.load16(kRecord + 0x20u) == memory.load16(kRecord + 0x10u) && memory.load16(kRecord + 0x32u) - 1u < 12u, "and its three dates");
    check(host::getstat(text("disc0:/USRDIR/INNER"), kRecord) == 0 && memory.load32(kRecord) == 0x11FFu && memory.load32(kRecord + 4u) == 0x10u && memory.load32(kRecord + 8u) == 0u, "a directory");

    // Where a film came from.
    const s32 archive = host::open(text("disc0:/USRDIR/FILM.VOL"), 1, 0);
    check(host::lseek(archive, 4, 0) == 4 && host::read(archive, kData, 8) == 8, "the start of a film inside an archive");
    const host::PlaceInFile *film = host::film_read_into(kData);
    check(film != nullptr && film->offset == 4u && film->path.filename() == "film.vol", "the host knows which one");
    check(host::film_read_into(kData + 4u) == nullptr, "and nothing about other places");

    // The folder of the saved games.
    check(host::mkdir(text("ms0:/PSP/SAVEDATA/NEW"), 0777) == 0 && fs::is_directory(base / "saves/NEW"), "a folder is made");
    std::ofstream(base / "saves/NEW/A") << "a";
    check(host::rename(text("ms0:/PSP/SAVEDATA/NEW/A"), text("ms0:/PSP/SAVEDATA/NEW/B", kSecondText)) == 0 && fs::exists(base / "saves/NEW/B"), "a file gets another name");
    check(host::rmdir(text("ms0:/PSP/SAVEDATA/NEW")) == static_cast<s32>(gt::saves::kNotEmpty), "a folder with a file stays");
    check(host::remove(text("ms0:/PSP/SAVEDATA/NEW/B")) == 0 && host::rmdir(text("ms0:/PSP/SAVEDATA/NEW")) == 0 && !fs::exists(base / "saves/NEW"), "they are deleted");

    // The disc, the devices, the standard files.
    memory.store32(kRecord + 4u, 0u);
    check(host::umd_get_disc_info(kRecord) == 0 && memory.load32(kRecord + 4u) == 0x10u && host::umd_check_medium() == 1 && host::umd_get_drive_stat() == 0x32u, "the disc is in and is a game");
    check(host::umd_activate(1, text("disc0:")) == 0 && asked_for_the_disc == 1, "the game asks for the disc");
    check(host::devctl(text("ms0:"), 0x02425818u, kData, 4, 0u, 0) == kBadArgument, "no device takes commands");
    check(host::ioctl(archive, 0x04100001u, kData, 16, 0u, 0) == static_cast<s32>(0x8001B000u), "nor does a file");
    check(host::standard_input() == 0 && host::standard_output() == 1 && host::standard_error() == 2, "the standard files");

    // By library and number, from the registers.
    host::register_by_number(rt);
    auto registers = rt.cpu();
    registers.set_gpr(4, static_cast<u32>(archive));
    registers.set_gpr(5, 0x12345678u);  // nobody reads it: the place takes the next pair
    registers.set_gpr(6, 0x2A05F200u), registers.set_gpr(7, 1u);  // 5,000,000,000
    registers.set_gpr(8, 0u);
    rt.invoke_import("IoFileMgrForUser", 0x27EB27B8u, registers);
    check(registers.gpr[2] == 0x2A05F200u && registers.gpr[3] == 1u && noted_place == 5'000'000'000u, "sceIoLseek takes its 64 bits from two registers and gives them back in two");
    registers.set_gpr(4, 99u);
    rt.invoke_import("IoFileMgrForUser", 0x27EB27B8u, registers);
    check(registers.gpr[2] == 0x80010009u && registers.gpr[3] == 0xFFFFFFFFu, "its error fills both");

    host::start_files(rt, [&] { return base / "saves"; }, [] {});
    check(!host::is_open(archive) && host::disc_files().empty() && host::film_read_into(kData) == nullptr, "a new start has nothing open");
    fs::remove_all(base);
    if (failures == 0) std::puts("platform_files: ok");
    return failures == 0 ? 0 : 1;
}
