// GT_TEXTURE_DUMP (texture_dump.hpp): PNGs under PPSSPP 1.20.4's texture pack names.
#include "gt/memory_access.hpp"
#include "gt/render/commands.hpp"
#include "texture_dump.hpp"

#include "ge_renderer.hpp"
#include "texture_coverage.hpp"
#include "texture_name.hpp"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STBIW_WINDOWS_UTF8
#include "stb_image_write.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace gt::texture_dump {
namespace {

namespace fs = std::filesystem;

constexpr std::uint32_t data24(std::uint32_t value) noexcept { return value & 0x00FFFFFFu; }
using render::Command;
std::uint32_t of(const std::array<std::uint32_t, 256> &commands, Command which) { return commands[static_cast<std::size_t>(which)]; }  // its last value

// A guest address from an address command and the upper bits PPSSPP takes from its companion command
// (GPUState::getTextureAddress / getClutAddress).
constexpr std::uint32_t combined_address(std::uint32_t low, std::uint32_t upper) noexcept {
    return (data24(low) & 0xFFFFF0u) | ((data24(upper) << 8u) & 0x0F000000u);
}

bool in_vram(std::uint32_t address) noexcept {
    const std::uint32_t canonical = gt::Memory::canonical(address);
    return canonical >= 0x04000000u && canonical < 0x04800000u;
}

// TextureReplacer::WillSave: PPSSPP never dumps textures in kernel memory (its own PPGe dialogs).
bool in_kernel_memory(std::uint32_t address) noexcept {
    const std::uint32_t canonical = gt::Memory::canonical(address);
    return canonical > 0x05000000u && canonical < 0x08400000u;
}

const char kIni[] =
    "# Written by Turismo PC's texture dump (GT_TEXTURE_DUMP). Same names and options as a PPSSPP 1.20.4 dump:\n"
    "# put retouched PNGs (any integer multiple of the original size) with this file in PSP/TEXTURES/UCES01245/.\n"
    "# vram/ holds textures the game read from video memory; some are pictures it drew itself, not real textures.\n"
    "# Texels the game never draws (the rest of a power-of-two texture: whatever memory follows) are transparent.\n"
    "# Movie pictures are not written. Delete a PNG to have the next run write it again.\n"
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

struct Dumper {
    fs::path dir;
    texture_name::ClutState clut;
    std::unordered_set<std::string> seen;  // file stems already written (or tried) in this folder
    std::uint64_t written = 0, written_vram = 0, failed = 0, skipped_video = 0;
    struct Video { std::uint32_t begin, end; std::chrono::steady_clock::time_point last; };
    std::vector<Video> videos;
    std::mutex mutex;

    // Pictures that change many times a second at one address (a movie the game copies into its own buffers, which
    // PPSSPP dumps too): after kStreamChanges new contents within kStreamWindow, that address's pictures are not
    // written (the ones already written are deleted) until it has been still for kStreamWindow. Car or menu textures
    // change once per page, seconds apart.
    static constexpr std::size_t kStreamChanges = 8;
    static constexpr auto kStreamWindow = std::chrono::seconds(2);
    struct Slot {
        std::uint32_t last_hash = 0;
        std::deque<std::chrono::steady_clock::time_point> changes;
        std::vector<std::string> recent;  // stems written from this slot inside the window
        bool streaming = false;
    };
    std::unordered_map<std::uint64_t, Slot> slots;  // address << 32 | dim << 4 | format
    std::uint64_t streamed = 0;

    // True when this draw's picture belongs to a stream (do not write it into the pack).
    bool streaming(std::uint32_t address, std::uint32_t dim, std::uint32_t format, std::uint32_t hash) {
        const auto now = std::chrono::steady_clock::now();
        Slot &slot = slots[(std::uint64_t{address} << 32u) | (dim << 4u) | format];
        while (!slot.changes.empty() && now - slot.changes.front() > kStreamWindow) slot.changes.pop_front();
        if (slot.changes.empty()) {
            slot.streaming = false;
            slot.recent.clear();
        }
        if (hash == slot.last_hash) return slot.streaming;
        slot.last_hash = hash;
        slot.changes.push_back(now);
        if (!slot.streaming && slot.changes.size() >= kStreamChanges) {
            slot.streaming = true;
            std::error_code error;
            for (const std::string &stem : slot.recent) {
                if (fs::remove(dir / (stem + ".png"), error) && written > 0) --written;
                forget(stem);
                ++streamed;
            }
            std::fprintf(stderr, "[texture dump] %08x changes %zu times in %llds: a movie, its pictures are not written\n",
                         address, slot.changes.size(), static_cast<long long>(kStreamWindow.count()));
            slot.recent.clear();
        }
        return slot.streaming;
    }

    bool is_video(std::uint32_t address) {
        const auto now = std::chrono::steady_clock::now();
        std::erase_if(videos, [&](const Video &v) { return now - v.last > std::chrono::seconds(2); });
        const std::uint32_t canonical = gt::Memory::canonical(address);
        for (const Video &v : videos)
            if (canonical >= v.begin && canonical < v.end) return true;
        return false;
    }

    explicit Dumper(const char *folder) : dir(folder) {
        std::error_code error;
        fs::create_directories(dir / "vram", error);
        if (!fs::exists(dir / "textures.ini")) std::ofstream(dir / "textures.ini") << kIni;
        // A second run into the same folder only adds what is new: the PNGs there, and the names
        // tools/texture_pack_dedupe.py turned into aliases ([hashes] in textures.ini: `<name> = <file>`).
        for (const fs::path sub : {dir, dir / "vram"})
            for (const auto &entry : fs::directory_iterator(sub, error))
                if (entry.path().extension() == ".png") seen.insert(entry.path().stem().string());
        std::ifstream ini(dir / "textures.ini");
        bool in_hashes = false;
        for (std::string line; std::getline(ini, line);) {
            if (!line.empty() && line.front() == '[') in_hashes = line.rfind("[hashes]", 0) == 0;
            else if (const auto equals = line.find('='); in_hashes && equals != std::string::npos) {
                std::string name = line.substr(0, equals);
                while (!name.empty() && name.back() == ' ') name.pop_back();
                if (!name.empty()) seen.insert(name);
            }
        }
        std::fprintf(stderr, "[texture dump] into %s (%zu already there)\n", dir.string().c_str(), seen.size());
    }

    // Pictures written while part of them was still transparent: kept decoded, and written again when a later draw
    // shows more of them (an atlas drawn piece by piece). Up to kKeptBytes, the oldest forgotten first.
    struct Kept {
        fs::path file;
        std::uint32_t width, height;
        std::vector<std::byte> rgba;
        texture_coverage::Mask mask;
    };
    static constexpr std::size_t kKeptBytes = std::size_t{256} << 20u;
    std::unordered_map<std::string, Kept> kept;
    std::deque<std::string> kept_order;
    std::size_t kept_bytes = 0;

    void forget(const std::string &stem) {
        const auto found = kept.find(stem);
        if (found == kept.end()) return;
        kept_bytes -= found->second.rgba.size();
        kept.erase(found);
    }

    // Marks what this draw shows (`whole`: everything; otherwise `rects`, texels). True when something new shows.
    static bool mark(texture_coverage::Mask &mask, const std::vector<std::array<float, 4>> &rects, bool whole) {
        if (whole) return mask.mark_all();
        bool grew = false;
        for (const auto &rect : rects) grew = mask.mark(rect) || grew;
        return grew;
    }

    bool save(const fs::path &file, std::uint32_t width, std::uint32_t height, const std::vector<std::byte> &rgba,
              const texture_coverage::Mask &mask) {
        std::vector<std::byte> shown = rgba;
        mask.apply(shown);
        return stbi_write_png(file.string().c_str(), static_cast<int>(width), static_cast<int>(height), 4,
                              shown.data(), static_cast<int>(width * 4u)) != 0;
    }

    // Returns true when the picture went into the pack's own folder (not vram/).
    bool write(const gt::Memory &memory, const gt::render::DrawState &drawing,
               const std::string &stem, bool vram, const std::vector<std::array<float, 4>> &rects, bool whole) {
        std::vector<std::byte> rgba;
        std::uint32_t width = 0, height = 0;
        if (!lcs::ge_decode_texture_level0_rgba(memory, drawing, rgba, width, height) || rgba.empty()) {
            ++failed;
            return false;
        }
        texture_coverage::Mask mask(width, height);
        mark(mask, rects, whole);
        const fs::path file = (vram ? dir / "vram" : dir) / (stem + ".png");
        if (!save(file, width, height, rgba, mask)) {
            ++failed;
            return false;
        }
        if (!mask.full()) {
            kept_bytes += rgba.size();
            kept_order.push_back(stem);
            kept.emplace(stem, Kept{file, width, height, std::move(rgba), std::move(mask)});
            while (kept_bytes > kKeptBytes && !kept_order.empty()) {
                forget(kept_order.front());
                kept_order.pop_front();
            }
        }
        ++(vram ? written_vram : written);
        if ((written + written_vram) % 100u == 0u)
            std::fprintf(stderr, "[texture dump] %llu written (%llu from video memory), %llu movie pictures left out, "
                                 "%llu failed\n",
                         static_cast<unsigned long long>(written + written_vram),
                         static_cast<unsigned long long>(written_vram), static_cast<unsigned long long>(streamed),
                         static_cast<unsigned long long>(failed));
        return !vram;
    }

    // A picture already written was drawn again: write it again if this draw shows texels it had left transparent.
    void grow(const std::string &stem, const std::vector<std::array<float, 4>> &rects, bool whole) {
        const auto found = kept.find(stem);
        if (found == kept.end()) return;
        Kept &picture = found->second;
        if (!mark(picture.mask, rects, whole)) return;
        if (!save(picture.file, picture.width, picture.height, picture.rgba, picture.mask)) ++failed;
        if (picture.mask.full()) forget(stem);
    }
};

Dumper *dumper() {
    static Dumper *instance = [] () -> Dumper * {
        const char *folder = std::getenv("GT_TEXTURE_DUMP");
        return folder != nullptr && *folder != '\0' ? new Dumper(folder) : nullptr;
    }();
    return instance;
}

}  // namespace

bool enabled() noexcept {
    static const bool on = [] {
        const char *folder = std::getenv("GT_TEXTURE_DUMP");
        return folder != nullptr && *folder != '\0';
    }();
    return on;
}

void on_clut_load(const gt::Memory &memory, const std::array<std::uint32_t, 256> &commands) {
    Dumper *d = dumper();
    if (d == nullptr) return;
    std::lock_guard lock(d->mutex);
    const std::uint32_t bytes = texture_name::clut_load_bytes(data24(of(commands, Command::PaletteLoad)));
    const std::uint32_t address = combined_address(of(commands, Command::Palette), of(commands, Command::PaletteTop));
    const std::uint8_t *source = memory.raw_pointer(address, bytes);
    texture_name::load_clut(d->clut, source, source != nullptr ? bytes : 0u, bytes);
}

void on_textured_draw(const gt::Memory &memory, const std::array<std::uint32_t, 256> &commands, const gt::render::DrawState &drawing,
                      std::uint32_t vertex_address, std::uint32_t index_address, std::uint32_t primitive_data) {
    Dumper *d = dumper();
    if (d == nullptr) return;
    const std::uint32_t address = combined_address(of(commands, Command::Texture0), of(commands, Command::TextureWidth0));
    if (in_kernel_memory(address)) return;
    const std::uint32_t format = texture_name::texture_format(data24(of(commands, Command::TextureFormat)));
    const std::uint32_t dim = data24(of(commands, Command::TextureSize0)) & 0xF0Fu;
    const std::uint32_t a8 = data24(of(commands, Command::TextureWidth0));
    const bool through = (data24(of(commands, Command::VertexFormat)) & (1u << 23u)) != 0u;  // VTYPE: through mode (2D)
    const std::uint32_t seen_v = texture_name::max_seen_v(dim, through);
    const std::size_t span = texture_name::texture_hash_span(a8, dim, format, seen_v);
    const std::uint8_t *pixels = memory.raw_pointer(address, span);
    std::uint32_t hash = texture_name::texture_hash(pixels, pixels != nullptr ? span : 0u, a8, dim, format, seen_v);
    // tools/texture_dump_check.sh --sabotage: a wrong name must make the comparison with PPSSPP fail.
    static const bool sabotage = std::getenv("GT_TEXTURE_DUMP_SABOTAGE") != nullptr;
    if (sabotage) hash ^= 1u;
    std::lock_guard lock(d->mutex);
    if (d->is_video(address)) {
        ++d->skipped_video;
        return;
    }
    const std::uint32_t cluthash = (format & 4u) != 0u ? texture_name::clut_hash(d->clut, data24(of(commands, Command::PaletteFormat))) : 0u;
    const std::string stem = texture_name::file_stem(dim, format, cluthash, hash);
    // GT_TEXTURE_DUMP_LIKE_PPSSPP=1 writes what PPSSPP would: movie pictures, and every texel of a texture
    // (tools/texture_dump_check.sh compares whole pictures with PPSSPP's dump).
    static const bool like_ppsspp = std::getenv("GT_TEXTURE_DUMP_LIKE_PPSSPP") != nullptr;
    if (!like_ppsspp && d->streaming(address, dim, format, hash)) {
        if (d->seen.insert(stem).second) ++d->streamed;
        return;
    }
    const bool fresh = !d->seen.contains(stem);
    if (!fresh && !d->kept.contains(stem)) return;
    // What the draw shows: the texel rectangles its coordinates reach; generated coordinates (projection or
    // environment mapping) show it all.
    std::vector<std::array<float, 4>> rects;
    const bool whole =
        like_ppsspp || !lcs::ge_texel_rects(memory, drawing, vertex_address, index_address, primitive_data, rects);
    if (!fresh) {
        d->grow(stem, rects, whole);
        return;
    }
    d->seen.insert(stem);
    if (d->write(memory, drawing, stem, in_vram(address), rects, whole))
        d->slots[(std::uint64_t{address} << 32u) | (dim << 4u) | format].recent.push_back(stem);
    // GT_TEXTURE_DUMP_RAW=1: the hashed bytes (and as many again after them) and the registers, to compare with PPSSPP.
    static const bool raw = std::getenv("GT_TEXTURE_DUMP_RAW") != nullptr;
    if (raw) {
        std::error_code error;
        fs::create_directories(d->dir / "raw", error);
        // A window of 64 KiB on each side of the texture, so another start or size can be tried offline.
        const std::uint32_t before = 65536u;
        const std::uint8_t *bytes = memory.raw_pointer(address - before, span + 2u * before);
        if (bytes != nullptr)
            std::ofstream(d->dir / "raw" / (stem + ".bin"), std::ios::binary)
                .write(reinterpret_cast<const char *>(bytes), static_cast<std::streamsize>(span + 2u * before));
        std::ofstream(d->dir / "raw" / (stem + ".txt"))
            << std::hex << "address " << address << " a8 " << a8 << " dim " << dim << " format " << format
            << " c2 " << data24(of(commands, Command::TextureMode)) << " c5 " << data24(of(commands, Command::PaletteFormat)) << " a0 " << data24(of(commands, Command::Texture0))
            << std::dec << " span " << span << " clut_total " << d->clut.total_bytes << " clut_max " << d->clut.max_bytes << "\n";
    }
}

void note_video(std::uint32_t address, std::size_t bytes) {
    Dumper *d = dumper();
    if (d == nullptr) return;
    std::lock_guard lock(d->mutex);
    const std::uint32_t begin = gt::Memory::canonical(address);
    const auto end = static_cast<std::uint32_t>(begin + bytes);
    const auto now = std::chrono::steady_clock::now();
    for (auto &v : d->videos)
        if (v.begin == begin && v.end == end) {
            v.last = now;
            return;
        }
    d->videos.push_back({begin, end, now});
    std::fprintf(stderr, "[texture dump] movie pictures at %08x-%08x: not dumped\n", begin, end);
}

}  // namespace gt::texture_dump
