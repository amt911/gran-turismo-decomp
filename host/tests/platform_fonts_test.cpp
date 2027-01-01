// Unit tests for the console's fonts (host/platform/fonts.cpp), with fonts made here (sample_font.hpp). Plain executable, run by CTest.
#include "platform/answers.hpp"
#include "platform/fonts.hpp"
#include "platform_stand_in.hpp"
#include "sample_font.hpp"
#include "test_runtime.hpp"

#include <array>
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <unistd.h>

namespace {

namespace host = gt::host;
using gt::s32;
using gt::u32;

int failures = 0;

void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

constexpr s32 kWrongParameter = static_cast<s32>(0x80460003u);
constexpr u32 kDoesNotOpen = 0x80460005u;
constexpr u32 kSaid = 0x08900000u, kStyle = 0x08900100u, kInfo = 0x08900200u, kImage = 0x08900400u, kPixels = 0x08910000u, kNowhere = 0x10u;

u32 word(u32 address) { return host::memory().load32(address); }
s32 number(u32 address) { return static_cast<s32>(word(address)); }
float real(u32 address) { return std::bit_cast<float>(word(address)); }

struct Wanted {
    float points{};
    std::uint16_t family{}, style{}, language{};
    std::string name{}, file{};
};

s32 find(const Wanted &wanted) {
    auto &memory = host::memory();
    memory.zero(kStyle, 168u);
    memory.store32(kStyle, std::bit_cast<u32>(wanted.points));
    memory.store16(kStyle + 20u, wanted.family), memory.store16(kStyle + 22u, wanted.style), memory.store16(kStyle + 26u, wanted.language);
    for (u32 i = 0u; i < wanted.name.size(); ++i) memory.store8(kStyle + 32u + i, static_cast<std::uint8_t>(wanted.name[i]));
    for (u32 i = 0u; i < wanted.file.size(); ++i) memory.store8(kStyle + 96u + i, static_cast<std::uint8_t>(wanted.file[i]));
    return host::font_find_optimum_font(1u, kStyle, kSaid);
}

void choice() {
    host::memory().store32(kSaid, 5u);
    check(find({}) == 0 && word(kSaid) == 0u, "anything: the first one");
    check(find({.language = 2u}) == 1 && find({.points = 7.0f, .language = 2u}) == 9 && find({.points = 10.0f, .family = 2u}) == 2 && find({.points = 7.5f, .family = 2u, .style = 6u}) == 16, "the closest size of those that are as asked");
    check(find({.points = 1.0f, .language = 3u}) == 17 && find({.style = 103u}) == 0 && find({.name = "FTT-Matisse Pro Latin"}) == 2 && find({.file = "ltn12.pgf"}) == 13, "by language, style, name and file");
    check(find({.name = "NOBODY"}) == 0 && word(kSaid) == 0u && find({.points = -1.0f, .language = 2u}) == 1, "none is as asked, no size");
    check(host::font_find_optimum_font(1u, kNowhere, kSaid) == kWrongParameter, "what is asked is nowhere");
}

void fonts(u32 library) {
    host::memory().store32(kSaid, 5u);
    const u32 font = host::font_open(library, 1u, 0u, kSaid);
    check(font != 0u && font != library && word(kSaid) == 0u, "a font that is there");
    check(host::font_open(library, 2u, 0u, kSaid) == 0u && word(kSaid) == kDoesNotOpen && host::font_open(library, 18u, 0u, kSaid) == 0u && host::font_open(library, 3u, 0u, kSaid) == 0u, "no file, no number, a file that is not a font");
    host::memory().store32(kSaid, 0u);
    check(host::font_open_user_file(library, kStyle, 0u, kSaid) == 0u && word(kSaid) == kDoesNotOpen, "nor one of the game's own");

    check(host::font_get_font_info(font, kInfo) == 0 && number(kInfo) == 1400 && number(kInfo + 8u) == 900 && number(kInfo + 12u) == -200 && number(kInfo + 32u) == 1500, "its sizes in 64ths");
    check(real(kInfo + 40u) == 1400.0f / 64.0f && real(kInfo + 52u) == -200.0f / 64.0f && host::memory().load16(kInfo + 80u) == 23u && host::memory().load16(kInfo + 82u) == 20u && word(kInfo + 84u) == 1u && word(kInfo + 88u) == 0u,
          "in points, its largest letter and how many it has");
    check(real(kInfo + 92u) == 10.125f && real(kInfo + 96u) == 10.125f && real(kInfo + 100u) == 128.0f && word(kInfo + 112u) == 0x00010001u && host::memory().load16(kInfo + 118u) == 2u && word(kInfo + 120u) == 0x00010001u, "its style");
    check(host::memory().read_c_string(kInfo + 124u) == "FTT-NewRodin Pro Latin" && host::memory().read_c_string(kInfo + 188u) == "ltn0.pgf" && word(kInfo + 260u) == 4u, "its name, its file and its bits");
    check(host::font_get_font_info(library, kInfo) == kWrongParameter && host::font_get_font_info(font, kNowhere) == kWrongParameter, "wrong ones");

    constexpr std::array<s32, 14> kLetter{3, 2, 1, -2, 192, 128, 640, 512, 64, 640, -32, 0, 1088, 1280};
    const auto is_the_letter = [&] {
        bool right = word(kInfo + 56u) == 0u;
        for (u32 i = 0u; i < kLetter.size(); ++i) right = number(kInfo + i * 4u) == kLetter[i] && right;
        return right;
    };
    check(host::font_get_char_info(font, 'A', kInfo) == 0 && is_the_letter(), "a letter");
    check(host::font_get_char_info(font, 'Z', kInfo) == 0 && word(kInfo) == 0u && word(kInfo + 48u) == 0u, "one that it does not have");
    check(host::font_set_alt_character_code(library, 'A') == 0 && host::font_get_char_info(font, 'Z', kInfo) == 0 && is_the_letter(), "another is given instead");
    check(host::font_get_char_info(library, 'A', kInfo) == kWrongParameter && host::font_get_char_info(font, 'A', kNowhere) == kWrongParameter, "wrong ones");

    check(host::font_flush(font) == 0 && host::font_close(font) == 0 && host::font_get_char_info(font, 'A', kInfo) == kWrongParameter && host::font_close(font) == 0, "closed");
}

struct Clip {
    s32 x{}, y{}, width{480}, height{272};
};

// The letter is {15, 15, 0} over {8, 1, 2}. The image has 8 rows of 32 bytes.
void draw(u32 font, u32 format, s32 x, s32 y, Clip clip = {}, u32 code = 'A', std::uint8_t before = 0x33u) {
    auto &memory = host::memory();
    for (u32 i = 0u; i < 256u; ++i) memory.store8(kPixels + i, before);
    memory.store32(kImage, format), memory.store32(kImage + 4u, static_cast<u32>(x * 64 + 32)), memory.store32(kImage + 8u, static_cast<u32>(y * 64 + 32));
    memory.store16(kImage + 12u, 8u), memory.store16(kImage + 14u, 8u), memory.store16(kImage + 16u, 32u);
    check(host::font_get_char_glyph_image_clip(font, code, kImage, clip.x, clip.y, clip.width, clip.height) == 0, "a letter is drawn");
}

std::string row(u32 number, u32 bytes) {
    std::string text;
    for (u32 i = 0u; i < bytes; ++i) {
        char hex[3];
        std::snprintf(hex, sizeof hex, "%02X", host::memory().load8(kPixels + number * 32u + i));
        text += hex;
    }
    return text;
}

void letters(u32 library) {
    host::memory().store32(kImage + 20u, kPixels);
    const u32 font = host::font_open(library, 1u, 0u, kSaid);
    draw(font, 0u, 1, 2);
    check(row(1, 4) == "33333333" && row(2, 4) == "F30F3333" && row(3, 4) == "83213333" && row(4, 4) == "33333333", "four bits, the first dot below");
    draw(font, 1u, 1, 2);
    check(row(2, 4) == "3FF03333" && row(3, 4) == "38123333", "four bits, the first dot above");
    draw(font, 2u, 1, 2);
    check(row(2, 5) == "33FFFF0033" && row(3, 5) == "3388112233", "eight bits");
    draw(font, 3u, 1, 2);
    check(row(2, 13) == "333333FFFFFFFFFFFF00000033" && row(3, 13) == "33333388888811111122222233", "twenty-four");
    draw(font, 4u, 1, 2);
    check(row(2, 17) == "33333333FFFFFFFFFFFFFFFF0000000033" && row(3, 17) == "3333333388888888111111112222222233", "thirty-two");
    draw(font, 5u, 1, 2);
    check(row(2, 4) == "33333333", "nothing in a format that is not one");

    draw(font, 2u, 1, 2, {2, 2, 1, 1});
    check(row(2, 5) == "3333FF3333" && row(3, 5) == "3333333333", "only what is inside the rectangle");
    draw(font, 2u, 1, 2, {0, 3, 3, 9});
    check(row(2, 5) == "3333333333" && row(3, 5) == "3388113333", "of any side");
    draw(font, 2u, -1, -1);
    check(row(0, 3) == "112233" && row(1, 3) == "333333", "and of the image");
    draw(font, 2u, -1, -1, {-5, -5, 480, 272});
    check(row(0, 3) == "112233" && word(kPixels - 4u) == 0u && word(kPixels - 32u) == 0u, "whatever the rectangle says");
    draw(font, 2u, 6, 7);
    check(row(7, 9) == "333333333333FFFF33" && word(kPixels + 256u) == 0u, "of its other sides too");
    draw(font, 2u, 1, 2, {}, 'Z');
    check(row(2, 5) == "3333333333", "a letter that it does not have");
    host::memory().store32(kImage + 20u, kNowhere);
    check(host::font_get_char_glyph_image_clip(font, 'A', kImage, 0, 0, 480, 272) == 0 && host::font_get_char_glyph_image_clip(library, 'A', kImage, 0, 0, 480, 272) == kWrongParameter &&
              host::font_get_char_glyph_image_clip(font, 'A', kNowhere, 0, 0, 480, 272) == kWrongParameter,
          "an image that is nowhere, wrong ones");
}

}  // namespace

int main() {
    const auto folder = std::filesystem::temp_directory_path() / ("gt_platform_fonts_test." + std::to_string(::getpid()));
    std::filesystem::create_directories(folder);
    const auto font = sample_font();
    std::ofstream(folder / "ltn0.pgf", std::ios::binary).write(reinterpret_cast<const char *>(font.data()), static_cast<std::streamsize>(font.size()));
    std::ofstream(folder / "ltn2.pgf") << std::string(400u, 'x');
    ::setenv("GT_FONT_DIR", folder.c_str(), 1);
    gt::TestRuntime runtime;
    host::start_console(runtime);
    host::start_fonts();
    host::memory().store32(kSaid, 5u);
    const u32 library = host::font_new_lib(kStyle, kSaid);
    check(library != 0u && word(kSaid) == 0u && host::font_new_lib(kStyle, kNowhere) != library, "a library");
    choice();
    fonts(library);
    host::start_fonts();
    letters(host::font_new_lib(kStyle, kSaid));
    check(host::font_done_lib(library) == 0, "it is given back");
    std::filesystem::remove_all(folder);
    if (failures == 0) std::puts("platform_fonts: ok");
    return failures == 0 ? 0 : 1;
}
