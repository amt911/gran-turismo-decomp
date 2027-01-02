// GT_TEXTURE_DUMP=<dir>: write every texture the game draws to <dir> as a PNG named the way PPSSPP 1.20.4 names its
// own texture dumps (texture_name.hpp), plus a textures.ini for a PPSSPP pack (hash = xxh64, ignoreAddress = true).
// Off unless the variable is set; it only reads guest memory, so it changes nothing the game does or draws.
// Spec: docs/superpowers/specs/2026-12-11-texture-dump-design.md.
#pragma once

#include "gt/memory_access.hpp"
#include "gt/render/draw_state.hpp"

#include <array>
#include <cstddef>
#include <cstdint>

namespace gt::texture_dump {

bool enabled() noexcept;

// GE command 0xC4 (CLUT load) as the list executor runs it; `commands` holds each command's latest 24-bit data.
void on_clut_load(const gt::Memory &memory, const std::array<std::uint32_t, 256> &commands);

// GE command 0x04 (primitive) with texture mapping on (command 0x1E bit 0), before it is drawn: the vertex and index
// addresses it reads and its data (count, primitive type). Texels no draw shows are written transparent.
void on_textured_draw(const gt::Memory &memory, const std::array<std::uint32_t, 256> &commands, const gt::render::DrawState &drawing,
                      std::uint32_t vertex_address, std::uint32_t index_address, std::uint32_t primitive_data);

// A movie picture was written at [address, address + bytes) (sceMpegAvcDecode). Textures read from there are not
// dumped while pictures keep coming; the range is forgotten two seconds after the last one (PPSSPP: IsVideo, then
// DecimateVideos), so the memory can hold real textures again.
void note_video(std::uint32_t address, std::size_t bytes);

}  // namespace gt::texture_dump
