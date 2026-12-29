// A list that copies a texture into the chip's memory, and the sizes and levels in the block of a texture. Generated from config/render.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B5.hpp"
#include "gt/render/state.hpp"

namespace gt::render {

// writes Base Jump CopyFromPlace CopyToPlace CopySize CopyStart Return Texture0 TextureWidth0 Palette PaletteTop TextureSize0 TextureOffsetU TextureOffsetV TextureScaleU TextureScaleV TextureMapping+2 TextureMapping+3 TextureMapping+4 TextureMapping+5 TextureMapping+6 TextureMapping+7 TextureMapping+11
inline void make_palette_copies(Game &game, u32 target, u32 second, u32 bytes, u32 count) {
    game::PspLists_make_palette_copies(game, target, second, bytes, count);
}

// writes CopyFrom CopyFromWidth CopyTo CopyToWidth Base Call TextureSync
inline void copy_palettes(Game &game, u32 from, u32 to) { game::PspLists_copy_palettes(game, from, to); }

}  // namespace gt::render
