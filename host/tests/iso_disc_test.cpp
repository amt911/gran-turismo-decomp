// gt::IsoDisc over small discs made here (small_iso.hpp): what is on them, and what is refused.
#include "iso_disc.hpp"
#include "small_iso.hpp"

#include <cstdio>
#include <functional>
#include <unistd.h>

namespace {

namespace fs = std::filesystem;
int failures = 0;
void check(bool right, const std::string &what) {
    if (!right) ++failures, std::printf("FAILED: %s\n", what.c_str());
}

struct Folder {
    fs::path path = fs::temp_directory_path() / ("gt-iso-" + std::to_string(::getpid()));
    Folder() { fs::create_directories(path); }
    ~Folder() { fs::remove_all(path); }
};

std::string text_of(const fs::path &iso, const gt::IsoDisc::Entry &entry) {
    std::ifstream file(iso, std::ios::binary);
    file.seekg(static_cast<std::streamoff>(entry.start));
    std::string text(entry.bytes, '\0');
    file.read(text.data(), static_cast<std::streamsize>(text.size()));
    return text;
}

void refused(const fs::path &iso, const std::string &what) {
    try {
        const gt::IsoDisc disc(iso);
        check(false, what + " was not refused");
    } catch (const std::runtime_error &error) {
        check(std::string(error.what()).find(iso.string()) != std::string::npos, what + ": the text names the file");
    }
}

}  // namespace

int main() {
    const Folder folder;
    const fs::path iso = folder.path / "small.iso";
    gt::test::SmallIso small{{{"UMD_DATA.BIN", "a disc"}, {"PSP_GAME/USRDIR/GT.VOL", std::string(5000, 'v') + "end"}, {"PSP_GAME/USRDIR/EMPTY.BIN", ""}, {"PSP_GAME/PARAM.SFO", "sfo"}}, ""};
    for (int i = 0; i < 90; ++i) small.files["MANY/FILE" + std::to_string(100 + i) + ".BIN"] = "number " + std::to_string(i);  // a table of two sectors
    for (const char *after : {"", ";1"}) {
        small.after_name = after;
        small.write(iso);
        const gt::IsoDisc disc(iso);
        for (const auto &[name, inside] : small.files) {
            const auto *entry = disc.find(name);
            check(entry != nullptr && !entry->directory && text_of(iso, *entry) == inside, name + after);
        }
        const auto *other = disc.find("/psp_game/./UsrDir//gt.vol");
        check(other != nullptr && other == disc.find("PSP_GAME/USRDIR/GT.VOL") && other->name == "GT.VOL", "other letters");
        check(other != nullptr && other->written == 1252907198, "the date, in UTC: " + std::to_string(other == nullptr ? 0 : other->written));
        check(disc.find("") != nullptr && disc.find("")->directory && disc.find("PSP_GAME")->directory, "directories");
        check(disc.find("PSP_GAME/NOTHING") == nullptr && disc.find("PARAM.SFO") == nullptr && disc.find("UMD_DATA.BIN/x") == nullptr, "what is not there");
        check(disc.find("PSP_GAME/../UMD_DATA.BIN") == nullptr, "no way up");
        check(disc.list("MANY").size() == 90u && disc.list("MANY")[89]->name == "FILE189.BIN", "a table of two sectors");
        const auto root = disc.list("/");
        check(root.size() == 3u && root[0]->name == "MANY" && root[1]->name == "PSP_GAME" && root[2]->name == "UMD_DATA.BIN", "the root, by name");
        check(disc.list("NOTHING").empty() && disc.list("UMD_DATA.BIN").empty(), "no list of a file");
    }

    small.after_name.clear();
    const auto whole = small.bytes();
    const auto broken = [&](const std::string &what, const std::function<void(std::vector<std::uint8_t> &)> &damage) {
        auto disc = whole;
        damage(disc);
        gt::test::SmallIso::write(iso, disc);
        refused(iso, what);
    };
    constexpr std::size_t kSector = 2048u, kHead = 16u * kSector, kRoot = 18u * kSector;
    fs::remove(iso);
    refused(iso, "a file that is not there");
    broken("an empty file", [](auto &disc) { disc.clear(); });
    broken("something else", [](auto &disc) { disc[kHead + 1u] = 'X'; });
    broken("sectors of another size", [](auto &disc) { gt::test::SmallIso::number16(disc.data() + kHead + 128u, 512u); });
    broken("a disc cut short", [](auto &disc) { disc.resize(disc.size() - kSector); });
    broken("a table outside", [](auto &disc) { gt::test::SmallIso::number(disc.data() + kHead + 158u, 0x00FFFFFFu); });
    broken("a table with a huge length", [](auto &disc) { gt::test::SmallIso::number(disc.data() + kHead + 166u, 0xFFFFF800u); });
    const auto third = [&](const auto &disc) { return kRoot + disc[kRoot] + disc[kRoot + disc[kRoot]]; };  // the first own entry of the root: MANY
    broken("a directory inside itself", [&](auto &disc) { gt::test::SmallIso::number(disc.data() + third(disc) + 2u, 18u); });
    broken("a record too short", [&](auto &disc) { disc[third(disc)] = 12u; });
    broken("a name longer than its record", [&](auto &disc) { disc[third(disc) + 32u] = 200u; });

    std::printf("iso_disc: %s\n", failures == 0 ? "ok" : "FAILED");
    return failures == 0 ? 0 : 1;
}
