// Unit tests for the PGF font reader (host/pgf.cpp). The font is synthetic, written bit by bit here
// — no firmware data. Plain executable, run by CTest.
#include "pgf.hpp"
#include "sample_font.hpp"

#include <cstdio>
#include <vector>

namespace {

int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

} // namespace

int main() {
    gt::pgf::Font font;
    check(font.load(sample_font()), "synthetic font loads");
    check(font.header().first_glyph == 'A' && font.header().max_glyph_width == 23, "header fields");
    check(font.header().max_ascender == 900 && font.header().max_descender == -200, "header metrics");
    check(font.header().glyph_count == 1, "glyph count");
    const auto a = font.glyph('A');
    check(a.has_value(), "'A' has a glyph");
    if (a) {
        check(a->width == 3 && a->height == 2 && a->left == 1 && a->top == -2, "bitmap box");
        check(a->dimension_width == 192 && a->dimension_height == 128, "dimension from the table");
        check(a->x_adjust_h == 64 && a->x_adjust_v == -32, "x adjust from the table");
        check(a->y_adjust_h == 640 && a->advance_h == 1088 && a->advance_v == 1280, "y adjust and advance");
        const std::vector<std::uint8_t> expected{15, 15, 0, 8, 1, 2};
        check(font.bitmap(*a) == expected, "RLE bitmap decodes row by row");
    }
    check(!font.glyph('B').has_value(), "a char mapped past the pointer table has no glyph");
    check(!font.glyph('Z').has_value(), "a char outside the map has no glyph");
    check(!font.glyph(' ').has_value(), "a char below the first glyph has no glyph");
    auto broken = sample_font();
    broken[4] = 'X';
    gt::pgf::Font bad;
    check(!bad.load(broken), "wrong magic is rejected");
    if (failures == 0) std::puts("pgf: all tests passed");
    return failures == 0 ? 0 : 1;
}
