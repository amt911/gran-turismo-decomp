// Which texels of a dumped texture the game draws (host/texture_coverage.hpp): the rest is left transparent.
#include "texture_coverage.hpp"

#include <cstddef>
#include <cstdio>
#include <vector>

namespace {

int failures = 0;

void check(bool ok, const char *what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

using gt::texture_coverage::Mask;

// An 8x8 RGBA texture whose every byte is 0x7F.
std::vector<std::byte> grey() { return std::vector<std::byte>(8u * 8u * 4u, std::byte{0x7F}); }

bool kept(const std::vector<std::byte> &rgba, unsigned x, unsigned y) {
    return rgba[(y * 8u + x) * 4u + 3u] == std::byte{0x7F};
}

bool cleared(const std::vector<std::byte> &rgba, unsigned x, unsigned y) {
    for (unsigned c = 0; c < 4u; ++c)
        if (rgba[(y * 8u + x) * 4u + c] != std::byte{0}) return false;
    return true;
}

void nothing_drawn_clears_everything() {
    const Mask mask(8u, 8u);
    auto rgba = grey();
    mask.apply(rgba);
    check(cleared(rgba, 0, 0) && cleared(rgba, 7, 7), "an unmarked texture is all transparent");
    check(!mask.full(), "an unmarked texture is not full");
}

void a_sprite_keeps_its_texels_plus_one_around() {
    Mask mask(8u, 8u);
    check(mask.mark({0.0f, 0.0f, 4.0f, 2.0f}), "a first sprite marks new texels");
    check(!mask.mark({0.0f, 0.0f, 4.0f, 2.0f}), "the same sprite again marks nothing new");
    auto rgba = grey();
    mask.apply(rgba);
    check(kept(rgba, 0, 0) && kept(rgba, 3, 1), "the sprite's texels are kept");
    check(kept(rgba, 4, 2), "one texel right and below is kept (bilinear filtering reads it)");
    check(cleared(rgba, 5, 0) && cleared(rgba, 0, 3) && cleared(rgba, 7, 7), "texels further away are cleared");
}

void fractional_corners_round_outwards() {
    Mask mask(8u, 8u);
    mask.mark({2.5f, 3.25f, 3.5f, 4.0f});
    auto rgba = grey();
    mask.apply(rgba);
    check(kept(rgba, 1, 2) && kept(rgba, 4, 4), "corners round outwards, one texel of margin");
    check(cleared(rgba, 0, 2) && cleared(rgba, 5, 4) && cleared(rgba, 1, 1) && cleared(rgba, 1, 5),
          "nothing beyond the margin");
}

void a_rectangle_outside_the_texture_marks_it_whole() {
    Mask wrap(8u, 8u);
    check(wrap.mark({0.0f, 0.0f, 16.0f, 8.0f}), "a repeating sprite marks texels");
    check(wrap.full(), "u beyond the width (repeat) marks the whole texture");
    Mask negative(8u, 8u);
    negative.mark({-4.0f, 0.0f, 2.0f, 2.0f});
    check(negative.full(), "a negative u marks the whole texture");
    auto rgba = grey();
    wrap.apply(rgba);
    check(kept(rgba, 7, 7), "a full mask keeps everything");
    Mask edge(8u, 8u);
    edge.mark({0.0f, 0.0f, 8.0f, 8.0f});
    check(edge.full(), "a sprite over the whole texture fills it");
    Mask nan(8u, 8u);
    nan.mark({0.0f / 0.0f, 0.0f, 1.0f, 1.0f});
    check(nan.full(), "a NaN coordinate marks the whole texture");
}

void mark_all_is_full() {
    Mask mask(8u, 8u);
    check(mask.mark_all(), "mark_all marks new texels");
    check(!mask.mark_all(), "mark_all twice marks nothing new");
    check(mask.full(), "mark_all fills the mask");
}

}  // namespace

int main() {
    nothing_drawn_clears_everything();
    a_sprite_keeps_its_texels_plus_one_around();
    fractional_corners_round_outwards();
    a_rectangle_outside_the_texture_marks_it_whole();
    mark_all_is_full();
    if (failures == 0) std::puts("texture_coverage: all checks passed");
    return failures == 0 ? 0 : 1;
}
