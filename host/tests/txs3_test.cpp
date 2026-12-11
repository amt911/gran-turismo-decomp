// TXS3 texture sets (host/txs3.hpp), read from sets built here the way the game's files lay them out.
#include "txs3.hpp"

#include <cstdio>
#include <cstring>
#include <vector>

namespace {

int failures = 0;

void check(bool ok, const char *what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

void put32(std::vector<std::uint8_t> &f, std::size_t at, std::uint32_t v) { std::memcpy(f.data() + at, &v, 4); }
void put16(std::vector<std::uint8_t> &f, std::size_t at, std::uint16_t v) { std::memcpy(f.data() + at, &v, 2); }

// A set at `at` whose offsets count from `origin`: two infos (a CLUT4 64x32 using palette 1, a DXT1 32x16) over two
// images, two palettes. Infos at +0x40, images at +0x170, palettes at +0x1B0, pixels from +0x200.
void build_set(std::vector<std::uint8_t> &f, std::uint32_t at, std::uint32_t origin) {
    const std::uint32_t rel = at - origin;
    std::memcpy(f.data() + at, "3SXT", 4);
    put32(f, at + 0x08, rel);
    put16(f, at + 0x14, 2);  // infos
    put16(f, at + 0x16, 2);  // images
    put32(f, at + 0x18, rel + 0x40);
    put32(f, at + 0x1C, rel + 0x170);
    put16(f, at + 0x26, 2);  // palettes
    put32(f, at + 0x2C, rel + 0x1B0);
    const std::uint32_t infos[2][3] = {{0x104, 1, 0}, {0x108, 0xFFFF, 1}};  // TPF data, palette index, image index
    const std::uint32_t level0[2] = {0x05060040, 0x04050020};          // log2 h, log2 w, buffer width
    for (int i = 0; i < 2; ++i) {
        const std::uint32_t p = at + 0x40 + 0x98 * i;
        const std::uint32_t commands[11] = {0xC0000100, 0xC1000000, 0xC2010001, 0xC3000000 | infos[i][0],
                                            0xC4000002, 0xC500FF03, 0xC6000107, 0xC7000101,
                                            0xC8000000, 0xC9018100, 0xCA000000};
        for (int w = 0; w < 11; ++w) put32(f, p + 4 * (6 + w), commands[w]);
        put32(f, p + 4 * 19, level0[i]);
        put16(f, p + 0x8A, static_cast<std::uint16_t>(infos[i][1]));
        put16(f, p + 0x8E, static_cast<std::uint16_t>(infos[i][2]));
    }
    put32(f, at + 0x170, rel + 0x200);       // image 0: 64x32 CLUT4 = 0x400 bytes, a 50x30 picture
    put32(f, at + 0x174, 0x400);
    put16(f, at + 0x17C, 50);
    put16(f, at + 0x17E, 30);
    put32(f, at + 0x190, rel + 0x600);       // image 1: 32x16 DXT1 = 0x100 bytes
    put32(f, at + 0x194, 0x100);
    for (int i = 0; i < 2; ++i) {
        f[at + 0x1B0 + 12 * i + 1] = 3;  // 8888
        put16(f, at + 0x1B0 + 12 * i + 2, 16);
        put32(f, at + 0x1B0 + 12 * i + 4, rel + 0x700 + 0x40 * i);
    }
}

void reads_a_standalone_set() {
    std::vector<std::uint8_t> f(0x800);
    build_set(f, 0, 0);
    const auto t = gt::txs3::find_textures(f);
    check(t.size() == 2, "two textures");
    if (t.size() != 2) return;
    check(t[0].pixels == 0x200 && t[0].image_bytes == 0x400, "CLUT4 pixels");
    check(t[0].image_width == 50 && t[0].image_height == 30, "the picture's own size");
    check(t[0].tpf == 0x104 && t[0].cload == 0x02 && t[0].clut == 0xFF03 && t[0].tmode == 0x010001, "GE commands");
    check(t[0].dim == 0x0506 && t[0].buffer_width == 0x40, "level 0 size");
    check(t[0].has_palette && t[0].palette == 0x740 && t[0].palette_colors == 16, "palette 1");
    check(t[1].pixels == 0x600 && !t[1].has_palette && t[1].dim == 0x0405, "DXT1 has no palette");
}

void reads_a_set_inside_a_model() {
    std::vector<std::uint8_t> f(0x1000);
    build_set(f, 0x2DC, 0);  // offsets count from the model's start, as in car/hq files
    const auto t = gt::txs3::find_textures(f);
    check(t.size() == 2 && t[0].pixels == 0x2DC + 0x200 && t[0].set_offset == 0x2DC, "a set inside a model");
}

void skips_a_set_pointing_outside_the_file() {
    std::vector<std::uint8_t> f(0x800);
    build_set(f, 0, 0);
    put32(f, 0x194, 0x100000);  // image 1 far larger than the file
    check(gt::txs3::find_textures(f).empty(), "a set with an image outside the file is skipped");
}

void skips_an_info_with_no_such_palette() {
    std::vector<std::uint8_t> f(0x800);
    build_set(f, 0, 0);
    put16(f, 0x40 + 0x8A, 7);  // palette 7 of 2
    const auto t = gt::txs3::find_textures(f);
    check(t.size() == 1 && t[0].pixels == 0x600, "only the info with a valid palette is kept");
}

// A course pack: section 0 at 0x100 (0x300 bytes) lists a non-texture object at 0x180, a model at 0x200 whose last
// 0x40 bytes sit in section 2 (section 1, 0x20 bytes, belongs to someone else), and a set at 0x300 with no tail.
std::vector<std::uint8_t> course_pack() {
    std::vector<std::uint8_t> f(0x500);
    std::memcpy(f.data(), "PACL", 4);
    put32(f, 0x3C, 3);
    const std::uint32_t sections[3][2] = {{0x100, 0x300}, {0x400, 0x20}, {0x420, 0x40}};
    for (int i = 0; i < 3; ++i) {
        put32(f, 0x40 + 0x10 * i + 8, sections[i][0]);
        put32(f, 0x40 + 0x10 * i + 12, sections[i][1]);
    }
    put32(f, 0x104, 0x80);
    put32(f, 0x108, 0x100);
    put32(f, 0x10C, 0x200);
    std::memcpy(f.data() + 0x180, "Vls0", 4);
    std::memcpy(f.data() + 0x200, "3LDM", 4);
    put32(f, 0x204, 0x140);  // 0x100 here, 0x40 in a section
    std::memcpy(f.data() + 0x300, "3SXT", 4);
    put32(f, 0x304, 0x80);
    for (int i = 0; i < 0x40; ++i) f[0x420 + i] = static_cast<std::uint8_t>(0xA0 + i);
    return f;
}

void puts_a_course_models_tail_back() {
    const auto f = course_pack();
    check(gt::txs3::is_pack(f), "PACL is a pack");
    const auto objects = gt::txs3::pack_objects(f);
    check(objects.size() == 2, "the model and the set, not the other object");
    if (objects.size() != 2) return;
    check(objects[0].size() == 0x140 && objects[0][0] == '3' && objects[0][0x100] == 0xA0 && objects[0][0x13F] == 0xDF,
          "the model's tail comes from the section of its size, after it");
    check(objects[1].size() == 0x100 && objects[1][1] == 'S', "the set without a tail is its room in section 0");
    std::vector<std::uint8_t> not_pack(0x100);
    check(!gt::txs3::is_pack(not_pack) && gt::txs3::pack_objects(not_pack).empty(), "a plain file is no pack");
}

void leaves_out_a_model_whose_tail_is_missing() {
    auto f = course_pack();
    put32(f, 0x204, 0x150);  // a tail of 0x50: no section that size
    const auto objects = gt::txs3::pack_objects(f);
    check(objects.size() == 1 && objects[0].size() == 0x100 && objects[0][1] == 'S', "only the set is left");
}

}  // namespace

int main() {
    puts_a_course_models_tail_back();
    leaves_out_a_model_whose_tail_is_missing();
    reads_a_standalone_set();
    reads_a_set_inside_a_model();
    skips_a_set_pointing_outside_the_file();
    skips_an_info_with_no_such_palette();
    if (failures == 0) std::puts("txs3: all checks passed");
    return failures == 0 ? 0 : 1;
}
