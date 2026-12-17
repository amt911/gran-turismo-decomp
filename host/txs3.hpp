// TXS3 texture sets as GT PSP stores them in GT.VOL (standalone `.img` files and inside models, `MDL3`, car files and
// course packs). Layout from Nenkai's PDTools (MIT, PDTools.Files/Textures/PSP/PGLUGETextureInfo.cs, GETextureBuffer.cs,
// GEClutBufferInfo.cs) and the gt-modding-hub TXS3 page, checked against the user's volume: the names computed from
// these fields match the textures the running game hands the GE (tools/texture_extract_check.py).
//
// A set holds texture infos (0x98 bytes each: the GE commands the game sends for the texture, the level sizes, a
// palette index and an image index), images (0x20 bytes: offset of the pixels, size, format, levels, width, height)
// and palettes (0x0C bytes: colour format, colour count, offset). Offsets count from the set's origin: its header holds
// its own offset from that origin at 0x08 (0 for a standalone file, the set's offset inside a model).
#pragma once

#include <cstdint>
#include <span>
#include <vector>

namespace gt::txs3 {

struct Texture {
    std::uint32_t set_offset = 0;    // where the set's "3SXT" starts in the file
    std::uint32_t pixels = 0;        // level 0's pixels, from the start of the file
    std::uint32_t image_bytes = 0;   // the image's stored size (all levels)
    std::uint32_t image_width = 0;   // the picture's own size: a power-of-two texture may hold a smaller one
    std::uint32_t image_height = 0;
    std::uint32_t tmode = 0;         // GE command data: 0xC2 texture mode (swizzle, levels)
    std::uint32_t tpf = 0;           // 0xC3 texture format
    std::uint32_t cload = 0;         // 0xC4 palette load
    std::uint32_t clut = 0;          // 0xC5 palette mode
    std::uint32_t dim = 0;           // 0xB8 data & 0xF0F: (log2 height << 8) | log2 width
    std::uint32_t buffer_width = 0;  // 0xA8 data, level 0
    bool has_palette = false;
    std::uint32_t palette = 0;       // the palette's colours, from the start of the file
    std::uint32_t palette_colors = 0;
};

// A course pack ("PACL", crs/cNNNx): a table of sections (count at 0x3C, 0x10 bytes each from 0x40: offset at +8,
// size at +12); section 0 starts with the offsets of its objects (models, texture sets, ...) relative to its start. A
// model or set whose size (+4) is larger than its room in section 0 keeps the rest, its pixels and palettes among
// them, in a section of its own: the next unused one of exactly that size, in order (checked on all 79 packs: 448
// tails, every one found). The game keeps that part apart, in video memory. Returns each model and set of the pack
// with its tail put back after it, ready for find_textures; empty when `file` is not a pack.
bool is_pack(std::span<const std::uint8_t> file);
std::vector<std::vector<std::uint8_t>> pack_objects(std::span<const std::uint8_t> file);

// Every texture of every set in `file` (sets found at 4-byte alignment). A set whose header, infos, images or palettes
// point outside the file is skipped whole; a texture info whose image or palette index is out of range is skipped.
std::vector<Texture> find_textures(std::span<const std::uint8_t> file);

}  // namespace gt::txs3
