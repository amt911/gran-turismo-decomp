// PPSSPP 1.20.4's texture pack names (texture_name.hpp). Each step cites the PPSSPP function it follows.
#include "texture_name.hpp"

#define XXH_INLINE_ALL
#include "xxhash.h"

#include <algorithm>
#include <cstdio>
#include <cstring>

namespace gt::texture_name {
namespace {

constexpr std::uint32_t kTextureSeed = 0xBACD7814u;  // TextureReplacer::ComputeHash
constexpr std::uint32_t kClutSeed = 0xC0108888u;     // TextureCacheVulkan::UpdateCurrentClut

// textureBitsPerPixel (GPU/Common/TextureDecoder.cpp): 5650 5551 4444 8888 CLUT4 CLUT8 CLUT16 CLUT32 DXT1 DXT3 DXT5.
constexpr std::array<std::uint32_t, 16> kBitsPerPixel = {16, 16, 16, 32, 4, 8, 16, 32, 4, 8, 8, 0, 0, 0, 0, 0};

// textureAlignMask16: a buffer width is a multiple of 16 bytes (DXT: any width up to 0x7FF).
constexpr std::uint32_t align_mask16(std::uint32_t format) noexcept {
    switch (format) {
    case 0: case 1: case 2: case 6: return 0x7FFu & ~7u;
    case 3: case 7: return 0x7FFu & ~3u;
    case 4: return 0x7FFu & ~31u;
    case 5: return 0x7FFu & ~15u;
    case 8: case 9: case 10: return 0x7FFu;
    default: return 0u;
    }
}

// GetTextureBufw for level 0 (the kernel-memory case only matters for PPGe, which PPSSPP never dumps).
std::uint32_t buffer_width(std::uint32_t a8_data, std::uint32_t format) noexcept {
    std::uint32_t bufw = a8_data & align_mask16(format);
    if (bufw == 0u && format <= 10u) bufw = (8u * 16u) / kBitsPerPixel[format];
    return bufw;
}

// `x * reduceHashSize` with reduceHashSize = 1.0f: PPSSPP goes through a float, so do the same.
std::uint32_t through_float(std::uint32_t x) noexcept {
    return static_cast<std::uint32_t>(static_cast<float>(x) * 1.0f);
}

struct HashShape {
    bool contiguous;
    std::uint32_t size_in_ram;     // contiguous: the bytes hashed
    std::uint32_t bytes_per_line;  // rows: the bytes hashed per row
    std::uint32_t stride;          // rows: the distance between rows
    std::uint32_t rows;
};

HashShape hash_shape(std::uint32_t a8_data, std::uint32_t dim, std::uint32_t format, std::uint32_t max_seen_v) noexcept {
    const std::uint32_t bpp = kBitsPerPixel[format];
    const std::uint32_t w = 1u << (dim & 0xFu);
    std::uint32_t h = 1u << ((dim >> 8u) & 0xFu);
    if (h == 512u && max_seen_v < 512u && max_seen_v != 0u) h = max_seen_v;  // ComputeHash's maxSeenV fallback
    const std::uint32_t bufw = buffer_width(a8_data, format);
    HashShape shape{};
    shape.rows = h;
    if (bufw <= w) {
        const std::uint32_t total_pixels = bufw * h + (w - bufw);
        shape.contiguous = true;
        shape.size_in_ram = through_float((bpp * total_pixels) / 8u);
    } else {
        shape.contiguous = false;
        shape.bytes_per_line = through_float((bpp * w) / 8u);
        shape.stride = (bpp * bufw) / 8u;
    }
    return shape;
}

}  // namespace

std::uint32_t clut_load_bytes(std::uint32_t c4_data) noexcept {
    const std::uint32_t blocks = (c4_data & 0x7Fu) == 0x40u ? 0x40u : (c4_data & 0x3Fu);
    return blocks * 32u;
}

void load_clut(ClutState &state, const std::uint8_t *source, std::uint32_t valid_bytes,
               std::uint32_t load_bytes) noexcept {
    if (load_bytes == 0u) return;  // "Don't accidentally overwrite clutTotalBytes_ with a zero."
    load_bytes = std::min<std::uint32_t>(load_bytes, static_cast<std::uint32_t>(state.raw.size()));
    const std::uint32_t copied = source == nullptr ? 0u : std::min(valid_bytes, load_bytes);
    if (copied != 0u) std::memcpy(state.raw.data(), source, copied);
    if (copied < load_bytes) std::memset(state.raw.data() + copied, 0, load_bytes - copied);
    state.total_bytes = load_bytes;
    state.max_bytes = std::max(state.max_bytes, load_bytes);
}

std::uint32_t clut_hash(const ClutState &state, std::uint32_t c5_data) noexcept {
    const std::uint32_t start_entries = ((c5_data >> 16u) & 0x1Fu) << 4u;  // getClutIndexStartPos
    const std::uint32_t entry_bytes = (c5_data & 3u) == 3u ? 4u : 2u;      // GE_CMODE_32BIT_ABGR8888
    const std::uint32_t extended = std::min(state.total_bytes + start_entries * entry_bytes, state.max_bytes);
    const std::uint32_t hash = XXH32(state.raw.data(), extended, kClutSeed);
    return hash ^ (0xC5000000u | (c5_data & 0x00FFFFFFu));
}

std::uint32_t texture_format(std::uint32_t c3_data) noexcept {
    const std::uint32_t format = c3_data & 0xFu;
    return format >= 11u ? 0u : format;
}

std::size_t texture_hash_span(std::uint32_t a8_data, std::uint32_t dim, std::uint32_t format,
                              std::uint32_t max_seen_v) noexcept {
    const HashShape shape = hash_shape(a8_data, dim, format, max_seen_v);
    if (shape.contiguous) return shape.size_in_ram;
    return static_cast<std::size_t>(shape.rows - 1u) * shape.stride + shape.bytes_per_line;
}

std::uint32_t texture_hash(const std::uint8_t *pixels, std::size_t available, std::uint32_t a8_data, std::uint32_t dim,
                           std::uint32_t format, std::uint32_t max_seen_v) noexcept {
    const HashShape shape = hash_shape(a8_data, dim, format, max_seen_v);
    if (pixels == nullptr || available < texture_hash_span(a8_data, dim, format, max_seen_v)) return 0u;
    if (shape.contiguous) return static_cast<std::uint32_t>(XXH64(pixels, shape.size_in_ram, kTextureSeed));
    std::uint32_t result = 0u;
    for (std::uint32_t y = 0; y < shape.rows; ++y) {
        const auto row = static_cast<std::uint32_t>(XXH64(pixels, shape.bytes_per_line, kTextureSeed));
        result = (result * 11u) ^ row;
        pixels += shape.stride;
    }
    return result;
}

std::uint32_t max_seen_v(std::uint32_t dim, bool through_mode) noexcept {
    if ((dim & 0xF0Fu) < 0x900u) return 0u;  // UpdateMaxSeenV: only for entry->dim >= 0x900
    return through_mode ? 272u : 512u;
}

std::string file_stem(std::uint32_t dim, std::uint32_t format, std::uint32_t cluthash, std::uint32_t texture_hash) {
    // TexCacheEntry::CacheKey: (address << 32) | dim, XOR cluthash for CLUT formats; ignoreAddress keeps the low word.
    std::uint32_t key = dim & 0xF0Fu;
    if ((format & 4u) != 0u) key ^= cluthash;
    char name[32];
    std::snprintf(name, sizeof(name), "%016llx%08x", static_cast<unsigned long long>(key), texture_hash);
    return name;
}

}  // namespace gt::texture_name
