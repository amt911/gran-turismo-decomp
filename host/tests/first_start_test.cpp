// The first start with a player's image: checked, decrypted once and remembered. The image is one of a test's own and the decrypter a script.
#include "first_start.hpp"
#include "iso_disc.hpp"
#include "small_iso.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <unistd.h>
#include <utility>

namespace {

namespace fs = std::filesystem;
namespace first = gt::first_start;
int failures = 0;
void check(bool right, const std::string &what) {
    if (!right) ++failures, std::printf("FAILED: %s\n", what.c_str());
}
std::string inside(const fs::path &path) {
    std::ifstream file(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
}
std::string sha1(const std::string &text) {
    std::istringstream stream(text);
    return first::sha1_of(stream);
}

struct Trial {
    fs::path base = fs::temp_directory_path() / ("gt-first-start-" + std::to_string(::getpid()));
    fs::path iso = base / "game.iso", data = base / "a new/data", decrypter = base / "decrypter", ran = base / "ran";
    first::Hashes hashes;
    int hashed = 0;  // how often the image was read whole
    Trial() { fs::remove_all(base), fs::create_directories(base); }
    ~Trial() { fs::remove_all(base); }
    void script(const std::string &does) {  // called as: decrypter -o OUTPUT INPUT
        std::ofstream(decrypter) << "#!/bin/sh\necho run >> '" << ran.string() << "'\n" << does << "\n";
        fs::permissions(decrypter, fs::perms::owner_all);
    }
    std::string start() {  // the ELF, or the text of the error
        try {
            return first::ready(gt::IsoDisc(iso), data, decrypter, [&](std::uint64_t done, std::uint64_t all) { hashed += done == all; }, hashes).string();
        } catch (const std::runtime_error &error) {
            return std::string("error: ") + error.what();
        }
    }
    std::size_t runs() const { return inside(ran).size() / 4u; }
};

}  // namespace

int main() {
    // The examples of FIPS 180, and more than one read.
    check(sha1("abc") == "a9993e364706816aba3e25717850c26c9cd0d89d" && sha1("") == "da39a3ee5e6b4b0d3255bfef95601890afd80709", "sha1 of short texts");
    check(sha1(std::string(1'000'000, 'a')) == "34aa973cd4c4daa4f61eeb2bdbad27316534016f", "sha1 of a million letters");

    // The disk goes away in the middle: that is not "a different file".
    struct Broken : std::stringbuf {
        using std::stringbuf::stringbuf;
        std::streamsize xsgetn(char *to, std::streamsize wanted) override {
            if (const std::streamsize got = std::stringbuf::xsgetn(to, std::min<std::streamsize>(wanted, 10)); got > 0 && !std::exchange(read_, true)) return got;
            throw std::runtime_error("the disk");
        }
        bool read_ = false;
    } broken(std::string(50, 'a'));
    std::istream half(&broken);
    try {
        check(false, "half of a file has a sum: " + first::sha1_of(half));
    } catch (const std::runtime_error &error) {
        check(std::string(error.what()).find("read to its end") != std::string::npos, "the text of a disk that goes away");
    }

    Trial trial;
    const gt::test::SmallIso small{{{"PSP_GAME/SYSDIR/EBOOT.BIN", "secret"}, {"UMD_DATA.BIN", "a disc"}}, ""};
    small.write(trial.iso);
    const std::string whole = inside(trial.iso);
    trial.hashes = {sha1(whole), sha1("secret, open")};
    const std::string good = "printf '%s, open' \"$(cat \"$3\")\" > \"$2\"";

    trial.script("exit 3");
    check(trial.start().starts_with("error: ") && !fs::exists(trial.data / "EBOOT.elf"), "a decrypter that fails");
    trial.script("printf wrong > \"$2\"");
    check(trial.start().starts_with("error: ") && !fs::exists(trial.data / "EBOOT.elf"), "a decrypter that gives something else");
    trial.script(":");
    check(trial.start().starts_with("error: "), "a decrypter that gives nothing");
    fs::remove(trial.decrypter);
    check(trial.start().find(trial.decrypter.string()) != std::string::npos, "without a decrypter the text names it");

    trial.script(good);
    fs::remove(trial.ran), trial.hashed = 0;
    check(trial.start() == (trial.data / "EBOOT.elf").string() && inside(trial.data / "EBOOT.elf") == "secret, open", "the first start: " + trial.start());
    check(trial.runs() == 1u && trial.hashed == 1, "decrypted and read whole once in two starts");
    check(std::distance(fs::directory_iterator(trial.data), {}) == 2, "nothing else is left");
    check(first::last_disc(trial.data) == trial.iso, "the image is remembered");

    std::ofstream(trial.data / "EBOOT.elf") << "damaged";
    check(!trial.start().starts_with("error") && trial.runs() == 2u && inside(trial.data / "EBOOT.elf") == "secret, open", "a damaged copy is made again");
    const fs::path moved = trial.base / "moved.iso";
    fs::rename(trial.iso, moved);
    check(first::last_disc(trial.data).empty(), "an image that is not there any more is not remembered");
    trial.iso = moved, trial.hashed = 0;
    check(!trial.start().starts_with("error") && trial.hashed == 1 && trial.runs() == 2u && first::last_disc(trial.data) == moved, "a moved image is read again, and nothing decrypted");

    std::string other = whole;
    other[other.size() - 1u] = 'x';
    std::ofstream(moved, std::ios::binary) << other;
    fs::last_write_time(moved, fs::last_write_time(moved) + std::chrono::seconds(5));
    const std::string answer = trial.start();
    check(answer.starts_with("error: ") && answer.find("UCES-01245") != std::string::npos && answer.find(sha1(other)) != std::string::npos, "another dump: the text says which is right");
    check(first::last_disc(trial.data) == moved, "what was good before is not forgotten");

    ::setenv("XDG_DATA_HOME", "/somewhere", 1);
    check(first::data_folder() == "/somewhere/turismo-pc", "the folder that the system says");
    ::unsetenv("XDG_DATA_HOME"), ::setenv("HOME", "/home/player", 1);
    check(first::data_folder() == "/home/player/.local/share/turismo-pc", "the usual one");

    std::printf("first_start: %s\n", failures == 0 ? "ok" : "FAILED");
    return failures == 0 ? 0 : 1;
}
