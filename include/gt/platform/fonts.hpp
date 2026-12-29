// The console's fonts. Generated from config/platform.tsv (tools/platform_names.py).
#pragma once

#include "gt/game/typed.hpp"
#include "platform/answers.hpp"

namespace gt::platform {
using namespace game::structured;

namespace stub {
inline constexpr u32 font_flush = 0x08C7AC68u;
inline constexpr u32 font_find_optimum_font = 0x08C7AC70u;
inline constexpr u32 font_get_font_info = 0x08C7AC78u;
inline constexpr u32 font_close = 0x08C7AC80u;
inline constexpr u32 font_done_lib = 0x08C7AC88u;
inline constexpr u32 font_open_user_file = 0x08C7AC90u;
inline constexpr u32 font_new_lib = 0x08C7AC98u;
inline constexpr u32 font_open = 0x08C7ACA0u;
inline constexpr u32 font_get_char_glyph_image_clip = 0x08C7ACA8u;
inline constexpr u32 font_get_char_info = 0x08C7ACB0u;
inline constexpr u32 font_set_alt_character_code = 0x08C7ACB8u;
}  // namespace stub

// sceFontFlush
inline s32 font_flush(Game &game, u32 font) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::font_flush, &host::font_flush, font);
    return signed_of(call_address(game, stub::font_flush, {font}).v0);
}

// sceFontFindOptimumFont
inline s32 font_find_optimum_font(Game &game, u32 library, u32 style, u32 error) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::font_find_optimum_font, &host::font_find_optimum_font, library, style, error);
    return signed_of(call_address(game, stub::font_find_optimum_font, {library, style, error}).v0);
}

// sceFontGetFontInfo
inline s32 font_get_font_info(Game &game, u32 font, u32 info) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::font_get_font_info, &host::font_get_font_info, font, info);
    return signed_of(call_address(game, stub::font_get_font_info, {font, info}).v0);
}

// sceFontClose
inline s32 font_close(Game &game, u32 font) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::font_close, &host::font_close, font);
    return signed_of(call_address(game, stub::font_close, {font}).v0);
}

// sceFontDoneLib
inline s32 font_done_lib(Game &game, u32 library) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::font_done_lib, &host::font_done_lib, library);
    return signed_of(call_address(game, stub::font_done_lib, {library}).v0);
}

// sceFontOpenUserFile
inline u32 font_open_user_file(Game &game, u32 library, u32 path, u32 mode, u32 error) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::font_open_user_file, &host::font_open_user_file, library, path, mode, error);
    return call_address(game, stub::font_open_user_file, {library, path, mode, error}).v0;
}

// sceFontNewLib
inline u32 font_new_lib(Game &game, u32 parameters, u32 error) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::font_new_lib, &host::font_new_lib, parameters, error);
    return call_address(game, stub::font_new_lib, {parameters, error}).v0;
}

// sceFontOpen
inline u32 font_open(Game &game, u32 library, u32 index, u32 mode, u32 error) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::font_open, &host::font_open, library, index, mode, error);
    return call_address(game, stub::font_open, {library, index, mode, error}).v0;
}

// sceFontGetCharGlyphImage_Clip
inline s32 font_get_char_glyph_image_clip(Game &game, u32 font, u32 code, u32 image, s32 clip_x, s32 clip_y, s32 clip_width, s32 clip_height) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::font_get_char_glyph_image_clip, &host::font_get_char_glyph_image_clip, font, code,
        image, clip_x, clip_y, clip_width, clip_height);
    return signed_of(call_address(game, stub::font_get_char_glyph_image_clip, {font, code, image, static_cast<u32>(clip_x), static_cast<u32>(clip_y),
        static_cast<u32>(clip_width), static_cast<u32>(clip_height)}).v0);
}

// sceFontGetCharInfo
inline s32 font_get_char_info(Game &game, u32 font, u32 code, u32 info) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::font_get_char_info, &host::font_get_char_info, font, code, info);
    return signed_of(call_address(game, stub::font_get_char_info, {font, code, info}).v0);
}

// sceFontSetAltCharacterCode
inline s32 font_set_alt_character_code(Game &game, u32 library, u32 code) {
    if (system_calls_direct) [[likely]] return system_call(game, stub::font_set_alt_character_code, &host::font_set_alt_character_code, library, code);
    return signed_of(call_address(game, stub::font_set_alt_character_code, {library, code}).v0);
}

}  // namespace gt::platform
