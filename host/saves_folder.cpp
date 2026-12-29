#include "saves_folder.hpp"

#include <algorithm>
#include <cctype>
#include <string>
#include <system_error>

namespace gt::saves {
namespace {

namespace fs = std::filesystem;

// The rest of `path` after one of the ways to write the folder of the saved games.
std::optional<std::string_view> after_folder(std::string_view path) {
    for (const std::string_view folder : {"ms0:/PSP/SAVEDATA/", "fatms0:/PSP/SAVEDATA/"}) {
        const std::string_view start = path.substr(0u, folder.size());
        const auto same = [](unsigned char a, unsigned char b) { return std::toupper(a) == std::toupper(b); };
        if (std::ranges::equal(start, folder, same)) return path.substr(folder.size());
    }
    return std::nullopt;
}

// A symbolic link in the way could lead out of the folder: the place where `path` really is has to be under `root` too.
bool really_under(const fs::path &root, const fs::path &path) {
    std::error_code error;
    const fs::path real_root = fs::weakly_canonical(root, error);
    if (error) return false;
    const fs::path real = fs::weakly_canonical(path, error);
    if (error) return false;
    return std::mismatch(real_root.begin(), real_root.end(), real.begin(), real.end()).first == real_root.end() && real != real_root;
}

} // namespace

std::optional<fs::path> inside(const fs::path &root, std::string_view path) {
    const auto rest = after_folder(path);
    if (!rest) return std::nullopt;
    fs::path found = root;
    for (const fs::path &part : fs::path(*rest)) {
        if (part == "..") return std::nullopt;
        if (!part.empty() && part != ".") found /= part;
    }
    if (found == root || !really_under(root, found)) return std::nullopt;
    return found;
}

std::uint32_t make_directory(const fs::path &root, std::string_view path) {
    const auto place = inside(root, path);
    if (!place) return kReadOnly;
    std::error_code error;
    if (fs::exists(*place, error)) return kAlreadyExists;
    return fs::create_directory(*place, error) && !error ? 0u : kNotFound;
}

std::uint32_t remove_file(const fs::path &root, std::string_view path) {
    const auto place = inside(root, path);
    std::error_code error;
    if (!place || !fs::exists(*place, error)) return kNotFound;
    if (fs::is_directory(*place, error)) return kIsDirectory;
    return fs::remove(*place, error) && !error ? 0u : kReadOnly;
}

std::uint32_t remove_directory(const fs::path &root, std::string_view path) {
    const auto place = inside(root, path);
    std::error_code error;
    if (!place || !fs::exists(*place, error)) return kNotFound;
    if (!fs::is_directory(*place, error)) return kNotADirectory;
    if (!fs::is_empty(*place, error)) return kNotEmpty;
    return fs::remove(*place, error) && !error ? 0u : kReadOnly;
}

std::uint32_t rename(const fs::path &root, std::string_view from, std::string_view to) {
    const auto place = inside(root, from);
    std::error_code error;
    if (!place || !fs::exists(*place, error)) return kNotFound;
    const fs::path name = fs::path(to).filename();
    if (name.empty() || name == "." || name == "..") return kReadOnly;
    const fs::path target = place->parent_path() / name;
    if (fs::exists(fs::symlink_status(target, error))) return kAlreadyExists;
    fs::rename(*place, target, error);
    return error ? kReadOnly : 0u;
}

void install(psprecomp::Runtime &runtime, std::function<fs::path()> root) {
    const auto text = [](psprecomp::Runtime &rt, std::uint32_t at) { return at != 0u ? rt.memory().read_c_string(at) : std::string{}; };
    // sceIoMkdir(path, permissions)
    runtime.register_hle("IoFileMgrForUser", 0x06A70004u, [=](psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
        ctx.set_gpr(2, make_directory(root(), text(rt, ctx.gpr[4])));
    });
    // sceIoRemove(path)
    runtime.register_hle("IoFileMgrForUser", 0xF27A9C51u, [=](psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
        ctx.set_gpr(2, remove_file(root(), text(rt, ctx.gpr[4])));
    });
    // sceIoRmdir(path)
    runtime.register_hle("IoFileMgrForUser", 0x1117C65Fu, [=](psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
        ctx.set_gpr(2, remove_directory(root(), text(rt, ctx.gpr[4])));
    });
    // sceIoRename(from, to)
    runtime.register_hle("IoFileMgrForUser", 0x779103A0u, [=](psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
        ctx.set_gpr(2, rename(root(), text(rt, ctx.gpr[4]), text(rt, ctx.gpr[5])));
    });
}

} // namespace gt::saves
