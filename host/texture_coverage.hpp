// Which texels of a texture the game draws, for the texture dump (host/texture_dump.cpp, spec
// docs/superpowers/specs/2026-12-11-texture-dump-design.md). A texture is a power of two wide and tall, and a menu
// icon often fills only part of it: the rest is whatever memory follows, never drawn. The dump leaves those texels
// transparent so the PNG shows only what is worth retouching; the name (from the texture's bytes) does not change.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace gt::texture_coverage {

class Mask {
public:
    Mask(std::uint32_t width, std::uint32_t height);

    // Marks the texels a 2D draw samples for the rectangle {u0, v0, u1, v1} (texels, u0 <= u1, v0 <= v1), with one
    // texel of margin on each side (bilinear filtering reads it). A rectangle reaching outside the texture (a repeating
    // texture) or with a NaN marks it whole. True when a texel was not marked before.
    bool mark(const std::array<float, 4> &rect);
    // Marks every texel (a 3D draw: its coordinates are not followed). True when a texel was not marked before.
    bool mark_all();
    bool full() const { return marked_ == covered_.size(); }

    // Clears to transparent black every texel not marked; `rgba8` is width x height RGBA8, row-major.
    void apply(std::span<std::byte> rgba8) const;

private:
    std::uint32_t width_, height_;
    std::vector<std::uint8_t> covered_;
    std::size_t marked_ = 0;
};

}  // namespace gt::texture_coverage
