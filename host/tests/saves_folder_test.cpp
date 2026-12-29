// Unit tests for the files that the game makes, renames and deletes on the memory stick (host/saves_folder.hpp), on a
// folder of its own under the system's temporary one. Plain executable, run by CTest.
#include "saves_folder.hpp"

#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>
#include <unistd.h>

namespace {

namespace fs = std::filesystem;
int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

void write(const fs::path &path, const char *text) { std::ofstream(path) << text; }

std::string read(const fs::path &path) {
    std::ifstream file(path);
    return {std::istreambuf_iterator<char>(file), {}};
}

} // namespace

int main() {
    using namespace gt::saves;
    const fs::path base = fs::temp_directory_path() / ("gt_saves_folder_test." + std::to_string(::getpid()));
    const fs::path root = base / "savedata";
    fs::create_directories(root / "UCES01245-GAMEDAT");
    write(base / "outside.txt", "outside");
    write(root / "UCES01245-GAMEDAT/DATA.BIN", "a save");

    // Where a path is.
    check(inside(root, "ms0:/PSP/SAVEDATA/UCES01245-GAMEDAT/DATA.BIN") == root / "UCES01245-GAMEDAT/DATA.BIN", "a file of a saved game");
    check(inside(root, "fatms0:/PSP/SAVEDATA/NEW") == root / "NEW", "the other name of the memory stick");
    check(inside(root, "ms0:/psp/savedata/NEW") == root / "NEW", "the memory stick does not tell capital letters apart");
    check(!inside(root, "ms0:/PSP/SAVEDATA") && !inside(root, "ms0:/PSP/SAVEDATA/"), "not the folder of the saved games itself");
    check(!inside(root, "ms0:/PSP/SAVEDATA/../../outside.txt"), "a path with .. is refused");
    check(!inside(root, "ms0:/PSP/GAME/UCES01245/DATA.EDAT"), "another folder of the memory stick");
    check(!inside(root, "ms0:/PSP/SAVEDATAX/A"), "a folder whose name starts the same");
    check(!inside(root, "disc0:/PSP/SAVEDATA/A") && !inside(root, "PSP/SAVEDATA/A") && !inside(root, ""), "another device, or none");

    // Making a folder.
    check(make_directory(root, "ms0:/PSP/SAVEDATA/NEW") == 0u && fs::is_directory(root / "NEW"), "a folder is made");
    check(make_directory(root, "ms0:/PSP/SAVEDATA/NEW") == kAlreadyExists, "a folder that is there already");
    check(make_directory(root, "ms0:/PSP/SAVEDATA/NONE/DEEP") == kNotFound && !fs::exists(root / "NONE"), "a folder inside one that is not there");
    check(make_directory(root, "ms0:/PSP/SAVEDATA/../../made") == kReadOnly && !fs::exists(base / "made"), "nothing is made outside");
    check(make_directory(root, "disc0:/PSP_GAME/NEW") == kReadOnly, "nothing is made on the disc");

    // Renaming.
    const auto data = root / "UCES01245-GAMEDAT/DATA.BIN";
    check(rename(root, "ms0:/PSP/SAVEDATA/UCES01245-GAMEDAT/DATA.BIN", "ms0:/PSP/SAVEDATA/UCES01245-GAMEDAT/OLD.BIN") == 0u &&
              !fs::exists(data) && read(root / "UCES01245-GAMEDAT/OLD.BIN") == "a save",
          "a file is renamed with what it has");
    check(rename(root, "ms0:/PSP/SAVEDATA/UCES01245-GAMEDAT/OLD.BIN", "DATA.BIN") == 0u && read(data) == "a save", "a new name without its folder");
    check(rename(root, "ms0:/PSP/SAVEDATA/UCES01245-GAMEDAT/DATA.BIN", "ms0:/PSP/SAVEDATA/NEW/DATA.BIN") == kAlreadyExists && read(data) == "a save" &&
              !fs::exists(root / "NEW/DATA.BIN"),
          "only the name counts: the file stays in its folder");
    write(root / "UCES01245-GAMEDAT/ICON0.PNG", "an icon");
    check(rename(root, "ms0:/PSP/SAVEDATA/UCES01245-GAMEDAT/DATA.BIN", "ICON0.PNG") == kAlreadyExists &&
              read(root / "UCES01245-GAMEDAT/ICON0.PNG") == "an icon" && read(data) == "a save",
          "a file is not written over");
    check(rename(root, "ms0:/PSP/SAVEDATA/UCES01245-GAMEDAT/NONE", "OTHER") == kNotFound, "a file that is not there");
    check(rename(root, "ms0:/PSP/SAVEDATA/../../outside.txt", "moved.txt") == kNotFound && read(base / "outside.txt") == "outside", "a file outside stays");
    check(rename(root, "ms0:/PSP/SAVEDATA/UCES01245-GAMEDAT/DATA.BIN", "..") == kReadOnly && read(data) == "a save", "a name that is not one");
    check(rename(root, "ms0:/PSP/SAVEDATA/UCES01245-GAMEDAT/DATA.BIN", "") == kReadOnly && read(data) == "a save", "no name");

    // Deleting.
    check(remove_file(root, "ms0:/PSP/SAVEDATA/UCES01245-GAMEDAT/ICON0.PNG") == 0u && !fs::exists(root / "UCES01245-GAMEDAT/ICON0.PNG"), "a file is deleted");
    check(remove_file(root, "ms0:/PSP/SAVEDATA/UCES01245-GAMEDAT/ICON0.PNG") == kNotFound, "a file that is not there any more");
    check(remove_file(root, "ms0:/PSP/SAVEDATA/NEW") == kIsDirectory && fs::exists(root / "NEW"), "a folder is not a file");
    check(remove_file(root, "ms0:/PSP/SAVEDATA/../../outside.txt") == kNotFound && fs::exists(base / "outside.txt"), "a file outside is not deleted");
    check(remove_directory(root, "ms0:/PSP/SAVEDATA/UCES01245-GAMEDAT") == kNotEmpty && read(data) == "a save", "a folder with files is not deleted");
    check(remove_directory(root, "ms0:/PSP/SAVEDATA/UCES01245-GAMEDAT/DATA.BIN") == kNotADirectory && read(data) == "a save", "a file is not a folder");
    check(remove_directory(root, "ms0:/PSP/SAVEDATA/NEW") == 0u && !fs::exists(root / "NEW"), "an empty folder is deleted");
    check(remove_directory(root, "ms0:/PSP/SAVEDATA/NEW") == kNotFound, "a folder that is not there any more");
    check(remove_directory(root, "ms0:/PSP/SAVEDATA") == kNotFound && fs::exists(root), "the folder of the saved games stays");

    // A link inside the folder that leads outside is not followed.
    fs::create_directory_symlink(base, root / "LINK");
    check(remove_file(root, "ms0:/PSP/SAVEDATA/LINK/outside.txt") == kNotFound && fs::exists(base / "outside.txt"), "a link that leads outside is not followed");

    // As the game calls them.
    {
        psprecomp::Runtime rt;
        install(rt, [&] { return root; });
        const auto call = [&](std::uint32_t number, const std::string &first, const std::string &second = "") {
            auto ctx = rt.cpu();
            ctx.set_gpr(4, 0x08900000u);
            ctx.set_gpr(5, second.empty() ? 0777u : 0x08900100u);  // the permissions of a new folder, or the second path
            for (std::uint32_t i = 0u; i <= first.size(); ++i) rt.memory().store8(0x08900000u + i, static_cast<std::uint8_t>(first.c_str()[i]));
            for (std::uint32_t i = 0u; i <= second.size(); ++i) rt.memory().store8(0x08900100u + i, static_cast<std::uint8_t>(second.c_str()[i]));
            rt.invoke_import("IoFileMgrForUser", number, ctx);
            check(!rt.stopped(), "the host answers");
            return ctx.gpr[2];
        };
        constexpr std::uint32_t kMkdir = 0x06A70004u, kRename = 0x779103A0u, kRemove = 0xF27A9C51u, kRmdir = 0x1117C65Fu;
        check(call(kMkdir, "ms0:/PSP/SAVEDATA/CALLED") == 0u && fs::is_directory(root / "CALLED"), "sceIoMkdir");
        write(root / "CALLED/A", "a");
        check(call(kRename, "ms0:/PSP/SAVEDATA/CALLED/A", "ms0:/PSP/SAVEDATA/CALLED/B") == 0u && read(root / "CALLED/B") == "a", "sceIoRename");
        check(call(kRmdir, "ms0:/PSP/SAVEDATA/CALLED") == kNotEmpty, "sceIoRmdir of a folder with a file");
        check(call(kRemove, "ms0:/PSP/SAVEDATA/CALLED/B") == 0u && !fs::exists(root / "CALLED/B"), "sceIoRemove");
        check(call(kRmdir, "ms0:/PSP/SAVEDATA/CALLED") == 0u && !fs::exists(root / "CALLED"), "sceIoRmdir");
    }

    fs::remove_all(base);
    if (failures == 0) std::puts("saves_folder: ok");
    return failures == 0 ? 0 : 1;
}
