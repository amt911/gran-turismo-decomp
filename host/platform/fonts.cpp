// The console's fonts. Their numbers, styles and answers are what PPSSPP v1.20.4 reports for this game, and the records those of its
// Core/HLE/sceFont.h. The files (PGF, pgf.hpp) are not in the repository.
#include "platform/fonts.hpp"

#include "pgf.hpp"
#include "platform/answers.hpp"
#include "platform/console.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>

namespace gt {
namespace {

using host::load;
using host::memory;
using host::store;

constexpr s32 kWrongParameter = static_cast<s32>(0x80460003u);
constexpr u32 kDoesNotOpen = 0x80460005u;

// ---- The fonts

enum Family : std::uint16_t { kSansSerif = 1, kSerif };
enum Style : std::uint16_t { kRegular = 1, kItalic = 2, kBold = 5, kBoldItalic = 6, kDemiBold = 103 };
enum Language : std::uint16_t { kJapanese = 1, kLatin, kKorean };

struct FontFile {
    const char *file;
    Family family;
    Style style;
    Language language;
    s32 size;  // of its letters, in 64ths of a point
    const char *name;

    float points() const { return static_cast<float>(size) / 64.0f; }
};

constexpr s32 kLarge = 0x288, kSmall = 0x1C0;

// In the order of their numbers.
constexpr std::array<FontFile, 18> kFonts{{
    {"jpn0.pgf", kSansSerif, kDemiBold, kJapanese, kLarge, "FTT-NewRodin Pro DB"},
    {"ltn0.pgf", kSansSerif, kRegular, kLatin, kLarge, "FTT-NewRodin Pro Latin"},
    {"ltn1.pgf", kSerif, kRegular, kLatin, kLarge, "FTT-Matisse Pro Latin"},
    {"ltn2.pgf", kSansSerif, kItalic, kLatin, kLarge, "FTT-NewRodin Pro Latin"},
    {"ltn3.pgf", kSerif, kItalic, kLatin, kLarge, "FTT-Matisse Pro Latin"},
    {"ltn4.pgf", kSansSerif, kBold, kLatin, kLarge, "FTT-NewRodin Pro Latin"},
    {"ltn5.pgf", kSerif, kBold, kLatin, kLarge, "FTT-Matisse Pro Latin"},
    {"ltn6.pgf", kSansSerif, kBoldItalic, kLatin, kLarge, "FTT-NewRodin Pro Latin"},
    {"ltn7.pgf", kSerif, kBoldItalic, kLatin, kLarge, "FTT-Matisse Pro Latin"},
    {"ltn8.pgf", kSansSerif, kRegular, kLatin, kSmall, "FTT-NewRodin Pro Latin"},
    {"ltn9.pgf", kSerif, kRegular, kLatin, kSmall, "FTT-Matisse Pro Latin"},
    {"ltn10.pgf", kSansSerif, kItalic, kLatin, kSmall, "FTT-NewRodin Pro Latin"},
    {"ltn11.pgf", kSerif, kItalic, kLatin, kSmall, "FTT-Matisse Pro Latin"},
    {"ltn12.pgf", kSansSerif, kBold, kLatin, kSmall, "FTT-NewRodin Pro Latin"},
    {"ltn13.pgf", kSerif, kBold, kLatin, kSmall, "FTT-Matisse Pro Latin"},
    {"ltn14.pgf", kSansSerif, kBoldItalic, kLatin, kSmall, "FTT-NewRodin Pro Latin"},
    {"ltn15.pgf", kSerif, kBoldItalic, kLatin, kSmall, "FTT-Matisse Pro Latin"},
    {"kr0.pgf", kSansSerif, kRegular, kKorean, kLarge, "AsiaNHH(512Johab)"},
}};

struct OpenFont {
    u32 number{};
    u32 library{};
};

struct State {
    std::map<u32, std::optional<pgf::Font>> fonts;  // the ones that the game has asked for; without one when its file cannot be read
    std::map<u32, OpenFont> open;                   // by what the game holds
    std::map<u32, u32> instead;                     // of each library: the letter for the ones that a font does not have
    u32 next{0x0BF00000u};                          // the game never looks at what is there
};
State state;

u32 new_handle() { return std::exchange(state.next, state.next + 0x100u); }

std::filesystem::path folder() {
    if (const char *chosen = std::getenv("GT_FONT_DIR")) return chosen;
    if (std::error_code error; std::filesystem::is_directory(GT_DEFAULT_FONT_DIR, error)) return GT_DEFAULT_FONT_DIR;
    return "/usr/share/ppsspp/assets/flash0/font";
}

const pgf::Font *font_number(u32 number) {
    if (number >= kFonts.size()) return nullptr;
    const auto [font, first_time] = state.fonts.try_emplace(number);
    if (first_time) {
        const auto path = folder() / kFonts[number].file;
        std::ifstream file(path, std::ios::binary);
        std::vector<std::uint8_t> bytes((std::istreambuf_iterator<char>(file)), {});
        if (bytes.empty() || !font->second.emplace().load(std::move(bytes))) {
            font->second.reset();
            std::cerr << "[font] cannot load " << path << " (set GT_FONT_DIR to a flash0/font directory)\n";
        }
    }
    return font->second ? &*font->second : nullptr;
}

const OpenFont *open_font(u32 handle) {
    const auto font = state.open.find(handle);
    return font != state.open.end() ? &font->second : nullptr;
}

std::optional<pgf::Glyph> letter(const OpenFont &open, u32 code) {
    const pgf::Font &font = *font_number(open.number);
    if (const auto its_own = font.glyph(code)) return its_own;
    const auto instead = state.instead.find(open.library);
    return font.glyph(instead != state.instead.end() ? instead->second : u32{'_'});
}

// ---- The records in the game's memory

struct StyleRecord {
    float width{}, height{};  // in points
    float dots_across{}, dots_down{};
    float weight{};
    std::uint16_t family{}, style{}, sub_style{}, language{}, region{}, country{};
    std::array<char, 64> name{}, file{};
    u32 attributes{}, expires{};
};
static_assert(sizeof(StyleRecord) == 168u);

struct FontRecord {
    std::array<s32, 10> metrics{};  // in 64ths
    std::array<float, 10> points{};
    std::uint16_t letter_width{}, letter_height{};  // of the largest
    u32 letters{};
    u32 shadows{};
    StyleRecord style;
    u32 bits_per_pixel{};
};
static_assert(sizeof(FontRecord) == 264u);

struct LetterRecord {
    s32 width{}, height{}, left{}, top{};
    s32 dimension_width{}, dimension_height{}, ascender{}, descender{};
    s32 bearing_h_x{}, bearing_h_y{}, bearing_v_x{}, bearing_v_y{}, advance_h{}, advance_v{};
    std::uint16_t shadow_flags{}, shadow{};
};
static_assert(sizeof(LetterRecord) == 60u);

struct Image {
    u32 format{};  // 0, 1: 4 bits; 2: 8 bits; 3: 24 bits; 4: 32 bits
    s32 x{}, y{};  // where the letter goes, in 64ths of a pixel
    std::uint16_t width{}, height{}, row_bytes{}, unused{};
    u32 pixels{};
};
static_assert(sizeof(Image) == 24u);

template <std::size_t Size>
std::string_view text(const std::array<char, Size> &letters) {
    return {letters.begin(), std::find(letters.begin(), letters.end(), '\0')};
}

StyleRecord style_of(const FontFile &font) {
    StyleRecord style{.width = font.points(), .height = font.points(), .dots_across = 128.0f, .dots_down = 128.0f, .family = font.family, .style = font.style,
                      .language = font.language, .region = 1u, .country = 1u};
    std::ranges::copy(std::string_view(font.name), style.name.begin());
    std::ranges::copy(std::string_view(font.file), style.file.begin());
    return style;
}

// A dot of a letter: `light` goes from 0 to 15.
void put_dot(const Image &image, u32 x, u32 y, std::uint8_t light) {
    const u32 row = image.pixels + y * image.row_bytes;
    switch (image.format) {
    case 0u:
    case 1u: {  // two in a byte: the first one below, or above
        const u32 at = row + x / 2u;
        const std::uint8_t before = memory().load8(at);
        const bool above = x % 2u != image.format;
        memory().store8(at, static_cast<std::uint8_t>(above ? light << 4u | (before & 0x0Fu) : (before & 0xF0u) | light));
        break;
    }
    case 2u: memory().store8(row + x, static_cast<std::uint8_t>(light * 0x11u)); break;
    case 3u:
        for (u32 i = 0u; i < 3u; ++i) memory().store8(row + x * 3u + i, static_cast<std::uint8_t>(light * 0x11u));
        break;
    case 4u: memory().store32(row + x * 4u, light * 0x11111111u); break;
    default: break;
    }
}

void say_error(u32 where, u32 error) {
    if (memory().contains(where, 4u)) memory().store32(where, error);
}

// GT_FONT_LOG=1: the first letters that the game asks for.
void note_letter(const OpenFont &open, u32 code, const Image &image, bool there) {
    static const bool wanted = std::getenv("GT_FONT_LOG") != nullptr;
    static int noted = 0;
    if (!wanted || noted++ >= 40) return;
    std::cerr << "[font] glyph " << code << " font " << open.number << " format " << image.format << " pos " << (image.x >> 6) << "," << (image.y >> 6) << " buffer " << image.width << "x"
              << image.height << " bpl " << image.row_bytes << " @" << std::hex << image.pixels << std::dec << (there ? "" : " NO GLYPH") << "\n";
}

}  // namespace

void host::start_fonts() { state = {}; }

// ---- The library

u32 host::font_new_lib(u32, u32 error) {
    say_error(error, 0u);
    return new_handle();
}

s32 host::font_done_lib(u32) { return 0; }

s32 host::font_set_alt_character_code(u32 library, u32 code) {
    state.instead[library] = code;
    return 0;
}

// The number of the font whose size is the closest among those that are as asked. What is 0 or empty is not asked for.
s32 host::font_find_optimum_font(u32, u32 style, u32 error) {
    if (!memory().contains(style, sizeof(StyleRecord))) return kWrongParameter;
    const auto wanted = load<StyleRecord>(style);
    const auto is_as_asked = [&](const FontFile &font) {
        return (wanted.family == 0u || wanted.family == font.family) && (wanted.style == 0u || wanted.style == font.style) && (wanted.language == 0u || wanted.language == font.language) &&
               (text(wanted.name).empty() || text(wanted.name) == font.name) && (text(wanted.file).empty() || text(wanted.file) == font.file);
    };
    const auto distance = [&](const FontFile &font) { return wanted.width > 0.0f ? std::fabs(wanted.width - font.points()) : 0.0f; };
    const FontFile *best = nullptr;
    for (const FontFile &font : kFonts)
        if (is_as_asked(font) && (!best || distance(font) < distance(*best))) best = &font;
    say_error(error, 0u);
    return best ? static_cast<s32>(best - kFonts.data()) : 0;
}

// ---- A font

u32 host::font_open(u32 library, u32 index, u32, u32 error) {
    const bool there = font_number(index) != nullptr;
    say_error(error, there ? 0u : kDoesNotOpen);
    if (!there) return 0u;
    const u32 font = new_handle();
    state.open[font] = {index, library};
    return font;
}

// A font of the game's own. This host reads only the console's, so it says that the file does not open, and the game takes the closest of those (0x08A511E0).
u32 host::font_open_user_file(u32, u32, u32, u32 error) {
    say_error(error, kDoesNotOpen);
    return 0u;
}

s32 host::font_close(u32 font) {
    state.open.erase(font);
    return 0;
}

s32 host::font_flush(u32) { return 0; }

s32 host::font_get_font_info(u32 font, u32 info) {
    const OpenFont *open = open_font(font);
    if (!open || !memory().contains(info, sizeof(FontRecord))) return kWrongParameter;
    const pgf::Header &header = font_number(open->number)->header();
    FontRecord record{.metrics = {header.max_size[0], header.max_size[1], header.max_ascender, header.max_descender, header.max_left_x, header.max_base_y, header.min_center_x, header.max_top_y,
                                  header.max_advance[0], header.max_advance[1]},
                      .letter_width = header.max_glyph_width, .letter_height = header.max_glyph_height, .letters = static_cast<u32>(header.glyph_count), .style = style_of(kFonts[open->number]),
                      .bits_per_pixel = header.bpp};
    std::ranges::transform(record.metrics, record.points.begin(), [](s32 metric) { return static_cast<float>(metric) / 64.0f; });
    store(info, record);
    return 0;
}

// ---- A letter

s32 host::font_get_char_info(u32 font, u32 code, u32 info) {
    const OpenFont *open = open_font(font);
    if (!open || !memory().contains(info, sizeof(LetterRecord))) return kWrongParameter;
    LetterRecord record;
    if (const auto glyph = letter(*open, code))
        record = {glyph->width, glyph->height, glyph->left, glyph->top, glyph->dimension_width, glyph->dimension_height, glyph->y_adjust_h, glyph->y_adjust_h - glyph->dimension_height,
                  glyph->x_adjust_h, glyph->y_adjust_h, glyph->x_adjust_v, glyph->y_adjust_v, glyph->advance_h, glyph->advance_v, static_cast<std::uint16_t>(glyph->shadow_flags),
                  static_cast<std::uint16_t>(glyph->shadow_id)};
    store(info, record);
    return 0;
}

// Draws a letter in the game's image, but for what is outside a rectangle.
s32 host::font_get_char_glyph_image_clip(u32 font, u32 code, u32 image, s32 clip_x, s32 clip_y, s32 clip_width, s32 clip_height) {
    const OpenFont *open = open_font(font);
    if (!open || !memory().contains(image, sizeof(Image))) return kWrongParameter;
    const auto into = load<Image>(image);
    const auto glyph = letter(*open, code);
    note_letter(*open, code, into, glyph.has_value());
    if (!glyph || !memory().contains(into.pixels, static_cast<u32>(into.row_bytes) * into.height)) return 0;
    const auto dots = font_number(open->number)->bitmap(*glyph);
    const s32 from_x = std::max(clip_x, 0), to_x = std::min<s32>(clip_x + clip_width, into.width), from_y = std::max(clip_y, 0), to_y = std::min<s32>(clip_y + clip_height, into.height);
    std::size_t next = 0u;
    for (s32 y = into.y >> 6, end = y + glyph->height; y < end; ++y)
        for (s32 x = into.x >> 6, row_end = x + glyph->width; x < row_end; ++x) {
            const std::uint8_t light = dots[next++];
            if (x >= from_x && x < to_x && y >= from_y && y < to_y) put_dot(into, static_cast<u32>(x), static_cast<u32>(y), light);
        }
    return 0;
}

}  // namespace gt
