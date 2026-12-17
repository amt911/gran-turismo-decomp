// The file name PPSSPP 1.20.4 gives a texture in its texture packs, with `hash = xxh64` and `ignoreAddress = true`
// (docs/superpowers/specs/2026-12-11-texture-dump-design.md, "How PPSSPP 1.20.4 names a dump"; read from PPSSPP's
// GPU/Common/TextureReplacer.cpp, TextureCacheCommon.cpp/.h, GPU/Vulkan/TextureCacheVulkan.cpp and GPU/GPUState.h at
// tag v1.20.4). The texture dump (texture_dump.cpp) writes its PNGs under these names, so a retouched PNG dropped into
// PSP/TEXTURES/UCES01245/ replaces that texture in PPSSPP, and a later Turismo PC loader can read the same names.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

namespace gt::texture_name {

// PPSSPP's clutBufRaw_ and the two sizes it hashes the palette with (TextureCacheCommon::LoadClut).
struct ClutState {
    std::array<std::uint8_t, 2048> raw{};
    std::uint32_t total_bytes = 0;  // the last load's size (clutTotalBytes_)
    std::uint32_t max_bytes = 0;    // the largest load so far (clutMaxBytes_)
};

// Bytes a CLUT load command (0xC4) copies: (data & 0x3F) blocks of 32 bytes, or 0x40 blocks when data & 0x7F is
// 0x40 (GPUState::getClutLoadBlocks).
std::uint32_t clut_load_bytes(std::uint32_t c4_data) noexcept;

// A CLUT load of `load_bytes` from `source`, of which only the first `valid_bytes` are readable guest memory (the
// rest reads as zero, like Memory::ClampValidSizeAt + memset). A load of 0 bytes changes nothing.
void load_clut(ClutState &state, const std::uint8_t *source, std::uint32_t valid_bytes,
               std::uint32_t load_bytes) noexcept;

// cluthash for an indexed texture: XXH32(raw, min(total + start bytes, max), 0xC0108888) ^ (0xC5000000 | c5_data)
// (UpdateCurrentClut with the replacer on; gstate.clutformat is the whole command word).
std::uint32_t clut_hash(const ClutState &state, std::uint32_t c5_data) noexcept;

// Format as SetTexture reads it: formats 11-15 are treated as 5650.
std::uint32_t texture_format(std::uint32_t c3_data) noexcept;

// Bytes the texture hash reads from the texture address: the contiguous span when bufw <= w, else the last row's end.
std::size_t texture_hash_span(std::uint32_t a8_data, std::uint32_t dim, std::uint32_t format,
                              std::uint32_t max_seen_v = 0) noexcept;

// The 32-bit texture hash (TextureReplacer::ComputeHash, xxh64, no hash range, no reduceHash). `pixels` points at the
// texture address and `available` says how many bytes are readable there; when fewer than the contiguous span are,
// PPSSPP gives 0. `dim` = command 0xB8 data & 0xF0F, `a8_data` = command 0xA8 data. `max_seen_v`: PPSSPP hashes a
// texture 512 texels tall only down to the tallest V it was drawn with (TexCacheEntry::maxSeenV, 0 = unknown).
std::uint32_t texture_hash(const std::uint8_t *pixels, std::size_t available, std::uint32_t a8_data, std::uint32_t dim,
                           std::uint32_t format, std::uint32_t max_seen_v = 0) noexcept;

// TextureCacheCommon::UpdateMaxSeenV for one draw of a texture at least 512 texels tall: in through mode (2D) the
// first draw sets max(272, tallest V); other draws make it 512. PPSSPP's tallest V comes from the draw's vertices,
// which the dump does not decode: it assumes 272, the screen's height, which the 2D pictures GT draws stay within
// (tools/texture_dump_check.sh measures it). 0 for shorter textures.
std::uint32_t max_seen_v(std::uint32_t dim, bool through_mode) noexcept;

// "00000000" + %08x of (dim ^ cluthash) for indexed formats (dim alone otherwise) + %08x of the texture hash.
std::string file_stem(std::uint32_t dim, std::uint32_t format, std::uint32_t cluthash, std::uint32_t texture_hash);

}  // namespace gt::texture_name
