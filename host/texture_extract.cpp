#include "texture_extract.hpp"

#include "ge_renderer.hpp"
#include "game_window.hpp"
#include "gt/memory_access.hpp"
#include "texture_name.hpp"
#include "txs3.hpp"

#include "stb_image_write.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <unordered_set>
#include <vector>

namespace gt::texture_extract {
namespace {

namespace fs = std::filesystem;
namespace tn = gt::texture_name;

// Where a file sits in guest memory while its textures are decoded (user RAM; the decoder reads through GuestMemory).
constexpr std::uint32_t kFileAddress = 0x08800000u;
constexpr std::uint32_t kMaxFileBytes = 0x01000000u;  // 16 MiB: the largest file in GT.VOL is well under that
constexpr std::uint32_t kSlack = 0x10000u;            // zeroed after the file: palette reads past its end see zeros

const char kIni[] =
    "# Written by Turismo PC's texture extraction (gt_native --texture-extract) and texture dump (GT_TEXTURE_DUMP).\n"
    "# Same names and options as a PPSSPP 1.20.4 dump: copy this folder to PSP/TEXTURES/UCES01245/ and replace a PNG\n"
    "# by a retouched one of the same name (any integer multiple of the original size). Each [hashes] line names the\n"
    "# file a texture is read from; folders follow GT.VOL (car/hq/<car>, crs/<course>, ...).\n"
    "[options]\n"
    "version = 1\n"
    "hash = xxh64\n"
    "ignoreAddress = true\n"
    "\n"
    "[hashes]\n"
    "\n"
    "[hashranges]\n"
    "\n"
    "[filtering]\n"
    "\n"
    "[reducehashranges]\n";

struct Pack {
    fs::path dir;
    std::unordered_set<std::string> known;          // names with a PNG in the root or a [hashes] line
    std::vector<std::pair<std::string, std::string>> added;  // new [hashes] lines: name, path
};

void read_pack(Pack &pack) {
    std::error_code error;
    fs::create_directories(pack.dir, error);
    if (!fs::exists(pack.dir / "textures.ini")) std::ofstream(pack.dir / "textures.ini") << kIni;
    for (const auto &entry : fs::directory_iterator(pack.dir, error))
        if (entry.path().extension() == ".png") pack.known.insert(entry.path().stem().string());
    std::ifstream ini(pack.dir / "textures.ini");
    bool in_hashes = false;
    for (std::string line; std::getline(ini, line);) {
        if (!line.empty() && line.front() == '[') in_hashes = line.rfind("[hashes]", 0) == 0;
        else if (const auto equals = line.find('='); in_hashes && equals != std::string::npos) {
            std::string name = line.substr(0, equals);
            while (!name.empty() && name.back() == ' ') name.pop_back();
            if (!name.empty()) pack.known.insert(name);
        }
    }
}

// Inserts the new lines at the end of the [hashes] section (before the next section), like
// tools/texture_pack_dedupe.py does.
bool write_aliases(const Pack &pack) {
    if (pack.added.empty()) return true;
    std::ifstream in(pack.dir / "textures.ini");
    std::vector<std::string> lines;
    for (std::string line; std::getline(in, line);) lines.push_back(line);
    in.close();
    auto start = std::find_if(lines.begin(), lines.end(), [](const std::string &l) { return l.rfind("[hashes]", 0) == 0; });
    if (start == lines.end()) {
        lines.emplace_back("");
        lines.emplace_back("[hashes]");
        start = std::prev(lines.end());
    }
    auto end = std::find_if(std::next(start), lines.end(), [](const std::string &l) { return !l.empty() && l.front() == '['; });
    while (end != std::next(start) && std::prev(end)->empty()) --end;  // keep the blank line before the next section
    std::vector<std::string> block;
    for (const auto &[name, path] : pack.added) block.push_back(name + " = " + path);
    lines.insert(end, block.begin(), block.end());
    const fs::path part = pack.dir / "textures.ini.part";
    {
        std::ofstream out(part);
        for (const auto &line : lines) out << line << '\n';
        if (!out) return false;
    }
    std::error_code error;
    fs::rename(part, pack.dir / "textures.ini", error);
    return !error;
}

enum class Sabotage { none, pixels, palette };

Sabotage sabotage_from_env() {
    // tools/texture_extract_check.py --sabotage: wrong names must make the comparison with the in-game dump fail.
    const char *value = std::getenv("GT_TEXTURE_EXTRACT_SABOTAGE");
    if (value == nullptr) return Sabotage::none;
    return std::strcmp(value, "palette") == 0 ? Sabotage::palette : Sabotage::pixels;
}

// The names PPSSPP gives this texture: one, or two for a texture 512 texels tall (PPSSPP hashes it down to V 272
// when a 2D draw shows it first, down to 512 otherwise: host/texture_name.hpp max_seen_v). Empty when its hashed
// area runs past the end of the file.
std::vector<std::string> names_of(std::span<const std::uint8_t> file, const txs3::Texture &t, Sabotage sabotage) {
    const std::uint32_t format = tn::texture_format(t.tpf);
    std::uint32_t cluthash = 0;
    if ((format & 4u) != 0u && format < 8u) {
        tn::ClutState clut;
        tn::load_clut(clut, file.data() + t.palette, static_cast<std::uint32_t>(file.size() - t.palette),
                      tn::clut_load_bytes(t.cload));
        cluthash = tn::clut_hash(clut, t.clut ^ (sabotage == Sabotage::palette ? 1u : 0u));
    }
    std::vector<std::string> names;
    const std::uint32_t available = static_cast<std::uint32_t>(file.size() - t.pixels);
    for (const std::uint32_t max_seen_v : {tn::max_seen_v(t.dim, false), tn::max_seen_v(t.dim, true)}) {
        if (tn::texture_hash_span(t.buffer_width, t.dim, format, max_seen_v) > available) continue;
        std::uint32_t hash = tn::texture_hash(file.data() + t.pixels, available, t.buffer_width, t.dim, format, max_seen_v);
        if (sabotage == Sabotage::pixels) hash ^= 1u;
        std::string name = tn::file_stem(t.dim, format, cluthash, hash);
        if (std::find(names.begin(), names.end(), name) == names.end()) names.push_back(std::move(name));
    }
    return names;
}

// Level 0 decoded to RGBA8 the way the renderer samples it (palette, swizzle, DXT): the file sits at kFileAddress.
bool decode(const gt::Memory &memory, const txs3::Texture &t, std::vector<std::byte> &rgba,
            std::uint32_t &width, std::uint32_t &height) {
    std::array<std::uint32_t, 256> commands{};
    const std::uint32_t pixels = kFileAddress + t.pixels, palette = kFileAddress + t.palette;
    commands[0xA0u] = 0xA0000000u | (pixels & 0x00FFFFFFu);
    commands[0xA8u] = 0xA8000000u | ((pixels >> 8u) & 0x000F0000u) | (t.buffer_width & 0xFFFFu);
    commands[0xB8u] = 0xB8000000u | t.dim;
    commands[0xB0u] = 0xB0000000u | (palette & 0x00FFFFFFu);
    commands[0xB1u] = 0xB1000000u | ((palette >> 8u) & 0x000F0000u);
    commands[0xC2u] = 0xC2000000u | t.tmode;
    commands[0xC3u] = 0xC3000000u | t.tpf;
    commands[0xC4u] = 0xC4000000u | t.cload;
    commands[0xC5u] = 0xC5000000u | t.clut;
    return lcs::ge_decode_texture_level0_rgba(memory, commands, rgba, width, height);
}

std::vector<std::uint8_t> read_file(const fs::path &path) {
    std::ifstream in(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

}  // namespace

int run(int argc, char **argv) {
    if (argc != 3) {
        std::fprintf(stderr, "usage: gt_native --texture-extract <GT.VOL files, from tools/gtvol.py> <pack folder>\n");
        return 2;
    }
    const fs::path source = argv[1];
    if (!fs::is_directory(source)) {
        std::fprintf(stderr, "[texture extract] %s is not a folder\n", source.string().c_str());
        return 2;
    }
    Pack pack{argv[2], {}, {}};
    read_pack(pack);
    const std::size_t before = pack.known.size();
    const Sabotage sabotage = sabotage_from_env();

    std::vector<fs::path> files;
    for (const auto &entry : fs::recursive_directory_iterator(source))
        if (entry.is_regular_file()) files.push_back(entry.path());
    std::sort(files.begin(), files.end());

#ifdef GT_OWN_RUNTIME
    const GameWindow window;
    gt::Memory memory(window.base(), static_cast<std::uint32_t>(window.ram().size()));
#else
    gt::Memory memory;
#endif
    const std::vector<std::uint8_t> zeros(kSlack);
    std::map<std::string, std::size_t> counts;
    for (const fs::path &path : files) {
        const std::vector<std::uint8_t> file = read_file(path);
        // A course pack keeps its models' pixels apart: each model gets them back first (host/txs3.hpp).
        std::vector<std::vector<std::uint8_t>> objects;
        if (txs3::is_pack(file)) objects = txs3::pack_objects(file);
        const std::string folder = fs::relative(path, source).generic_string();
        const auto extract_from = [&](std::span<const std::uint8_t> data) -> bool {
            if (data.size() > kMaxFileBytes) {
                ++counts["files too large to decode"];
                return true;
            }
            const auto textures = txs3::find_textures(data);
            if (textures.empty()) return true;
            memory.copy_in(kFileAddress, data);
            memory.copy_in(kFileAddress + static_cast<std::uint32_t>(data.size()), zeros);
            for (const txs3::Texture &t : textures) {
                ++counts["textures"];
                const std::vector<std::string> names = names_of(data, t, sabotage);
                if (names.empty()) {
                    ++counts["not nameable here (hashed area past the end of the file)"];
                    continue;
                }
                std::vector<std::string> fresh;
                for (const auto &name : names)
                    if (!pack.known.contains(name)) fresh.push_back(name);
                if (fresh.empty()) continue;
                std::vector<std::byte> rgba;
                std::uint32_t width = 0, height = 0;
                if (!decode(memory, t, rgba, width, height) || width == 0u || height == 0u) {
                    ++counts["could not be decoded"];
                    continue;
                }
                // Texels past the picture's own size are whatever the file holds next (another picture, a palette):
                // left transparent, as the in-game dump leaves texels no draw reaches. The name keeps them.
                const std::uint32_t keep_w = t.image_width == 0u ? width : std::min(width, t.image_width);
                const std::uint32_t keep_h = t.image_height == 0u ? height : std::min(height, t.image_height);
                for (std::uint32_t y = 0; y < height; ++y)
                    for (std::uint32_t x = (y < keep_h ? keep_w : 0u); x < width; ++x)
                        std::memset(rgba.data() + (static_cast<std::size_t>(y) * width + x) * 4u, 0, 4u);
                const std::string file_name = folder + "/" + fresh.front() + ".png";
                std::error_code error;
                fs::create_directories((pack.dir / file_name).parent_path(), error);
                if (stbi_write_png((pack.dir / file_name).string().c_str(), static_cast<int>(width),
                                   static_cast<int>(height), 4, rgba.data(), static_cast<int>(width * 4u)) == 0) {
                    std::fprintf(stderr, "[texture extract] cannot write %s\n", (pack.dir / file_name).string().c_str());
                    return false;
                }
                ++counts["pictures written"];
                for (const auto &name : fresh) {
                    pack.known.insert(name);
                    pack.added.emplace_back(name, file_name);
                }
            }
            return true;
        };
        if (txs3::is_pack(file)) {
            ++counts["course packs"];
            for (const auto &object : objects)
                if (!extract_from(object)) return 2;
        } else if (!extract_from(file)) {
            return 2;
        }
    }
    if (!write_aliases(pack)) {
        std::fprintf(stderr, "[texture extract] cannot update %s\n", (pack.dir / "textures.ini").string().c_str());
        return 2;
    }
    for (const auto &[what, count] : counts) std::fprintf(stderr, "[texture extract] %s: %zu\n", what.c_str(), count);
    std::fprintf(stderr, "[texture extract] %zu new names in %s (%zu were there)\n", pack.known.size() - before,
                 pack.dir.string().c_str(), before);
    return 0;
}

}  // namespace gt::texture_extract
