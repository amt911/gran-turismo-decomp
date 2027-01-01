// The game's files from a folder and from a disc image with the same files: every answer has to be the same. Plain executable, run by CTest.
#include "iso_disc.hpp"
#include "platform/answers.hpp"
#include "platform/files.hpp"
#include "platform_stand_in.hpp"
#include "small_iso.hpp"
#include "test_runtime.hpp"

#include <cstdio>
#include <memory>
#include <unistd.h>

namespace {

namespace fs = std::filesystem;
namespace host = gt::host;
using gt::s32;
using gt::u32;

constexpr u32 kText = 0x08900000u, kData = 0x08900400u, kRecord = 0x08910000u;
psprecomp::Runtime *runtime = nullptr;
int failures = 0;

void check(bool right, const char *what) {
    if (!right) ++failures, std::printf("FAILED: %s\n", what);
}
u32 text(const std::string &words) {
    for (u32 i = 0u; i <= words.size(); ++i) runtime->memory().store8(kText + i, static_cast<std::uint8_t>(words.c_str()[i]));
    return kText;
}
std::string bytes(u32 at, u32 count) {
    std::string found;
    for (u32 i = 0u; i < count; ++i) found += static_cast<char>(runtime->memory().load8(at + i));
    return found;
}

struct Answers {
    std::vector<std::pair<std::string, std::string>> all;
    void say(const std::string &what, long long number, const std::string &data = "") { all.emplace_back(what, std::to_string(number) + " " + data); }
    void read(const std::string &what, s32 file, s32 size) {
        runtime->memory().zero(kData, 0x3000u);
        const s32 count = host::read(file, kData, size);
        say(what, count, bytes(kData, 0x3000u));
    }
};

// What the game does with its disc.
Answers play() {
    Answers answers;
    host::start_files([] {});
    for (const char *name : {"disc0:/USRDIR/NONE.BIN", "disc0:/NONE/BETA.BIN", "disc0:/USRDIR/BETA.BIN/x", "umd0:/USRDIR/BETA.BIN"}) {
        const s32 opened = host::open(text(name), 1, 0);
        answers.say(std::string("open ") + name, opened);
        host::close(opened);
    }
    const s32 file = host::open(text("disc0:/usrdir/beta.bin"), 1, 0);
    answers.read("the start", file, 4);
    answers.say("two further on", host::lseek(file, 2, 1));
    answers.read("past the end", file, 100);
    answers.read("at the end", file, 4);
    for (const auto &[to, from] : std::initializer_list<std::pair<gt::host::s64, s32>>{{-3, 2}, {5'000'000'000, 0}, {-1, 0}, {-11, 2}, {4, 2}, {-4, 1}, {0, 3}, {1, 0}}) {
        answers.say("go to " + std::to_string(to) + " from " + std::to_string(from), host::lseek(file, to, from));
        answers.read("and read", file, 3);
    }
    const s32 second = host::open(text("disc0:/USRDIR/ALPHA.DAT"), 1, 0);
    answers.read("two files at once", second, 0x3000);
    answers.read("the first one", file, 2);
    const s32 empty = host::open(text("disc0:/USRDIR/EMPTY.BIN"), 1, 0);
    answers.read("an empty file", empty, 10);
    for (const char *directory : {"disc0:/USRDIR", "disc0:/", "disc0:/NONE", "disc0:/USRDIR/BETA.BIN"}) {
        const s32 opened = host::dopen(text(directory));
        answers.say(std::string("the directory ") + directory, opened);
        for (s32 more = 1; opened >= 0 && more == 1;) {
            runtime->memory().zero(kRecord, 0x160u);
            more = host::dread(opened, kRecord);
            answers.say("one name", more, bytes(kRecord, 0x160u));
        }
    }
    for (const char *place : {"disc0:/sce_lbn0x22_size0xa", "disc0:/sce_lbn0x21_size0x1000", "disc0:/sce_lbn0x20_size0x5000", "disc0:/sce_lbn0x9999_size0x10"}) {
        const s32 opened = host::open(text(place), 1, 0);
        answers.say(place, host::is_disc_place(opened) ? 1 : 0);
        answers.read("its bytes", opened, 0x2900);
    }
    for (const char *name : {"disc0:/USRDIR/ALPHA.DAT", "disc0:/USRDIR/INNER", "disc0:/USRDIR/NONE", "disc0:/"}) {
        runtime->memory().zero(kRecord, 0x58u);
        answers.say(std::string("what is ") + name, host::getstat(text(name), kRecord), bytes(kRecord, 0x10u));  // without the dates: the folder's files are new
    }
    return answers;
}

}  // namespace

int main() {
    const fs::path base = fs::temp_directory_path() / ("gt_platform_disc_test." + std::to_string(::getpid()));
    gt::test::SmallIso disc{{{"USRDIR/BETA.BIN", "0123456789"}, {"USRDIR/ALPHA.DAT", std::string(2048u, 'a') + "end of alpha"}, {"USRDIR/EMPTY.BIN", ""}, {"USRDIR/INNER/ONE.BIN", "one"},
                              {"UMD_DATA.BIN", "a disc"}}, ""};
    for (const auto &[name, inside] : disc.files) {
        fs::create_directories((base / "folder" / name).parent_path());
        std::ofstream(base / "folder" / name, std::ios::binary) << inside;
    }
    disc.write(base / "small.iso");

    gt::TestRuntime rt;
    runtime = &rt;
    rt.set_game_root(base / "folder");
    host::start_console(rt);
    const Answers folder = play();
    rt.set_game_root(base / "nothing");  // from here on the folder is no help
    host::play_from(std::make_shared<gt::IsoDisc>(base / "small.iso"));
    const Answers iso = play();
    check(folder.all.size() == iso.all.size() && folder.all.size() > 50u, ("as many answers: " + std::to_string(folder.all.size()) + " and " + std::to_string(iso.all.size())).c_str());
    for (std::size_t i = 0u; i < std::min(folder.all.size(), iso.all.size()); ++i)
        if (folder.all[i] != iso.all[i]) {
            ++failures;
            std::printf("FAILED: %s: %s from the folder, %s from the image\n", folder.all[i].first.c_str(), folder.all[i].second.substr(0, 40).c_str(), iso.all[i].second.substr(0, 40).c_str());
        }

    // What only an image says.
    check(host::getstat(text("disc0:/USRDIR/ALPHA.DAT"), kRecord) == 0 && rt.memory().load16(kRecord + 0x10u) == 2009u && rt.memory().load16(kRecord + 0x12u) == 9u, "the date is the disc's");
    check(host::open(text("disc0:/USRDIR/BETA.BIN"), 3, 0) == static_cast<s32>(0x8001001Eu), "nobody writes on the disc");
    check(host::open(text("disc0:/USRDIR"), 1, 0) == static_cast<s32>(0x80010002u), "a directory is not a file");
    check(host::open(text("ms0:/USRDIR/BETA.BIN"), 1, 0) == static_cast<s32>(0x80010002u), "the memory stick is not the disc");
    host::play_from(nullptr);
    fs::remove_all(base);
    std::printf("platform_disc: %s\n", failures == 0 ? "ok" : "FAILED");
    return failures == 0 ? 0 : 1;
}
