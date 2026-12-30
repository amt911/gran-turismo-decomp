// Functions that share the helpers of this file.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08C91.hpp"
#include "gt/globals/08C92.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

enum class Load { Word, Half, Byte, UnsignedByte };

// The getters: v1 = lookup(target, name); a null answer gives `fallback`, else the field at `offset` of the answer, loaded as `kind`; v0 = v1.
u32 lookup_getter(Game &game, u32 target, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 lookup, u32 name, Load kind, u32 offset, u32 fallback) {
    GT_FRAME(0x10u);
    const u32 found = call_address(game, lookup, {target, name, a2, a3, a4, a5, a6, a7}).v0;
    u32 value = fallback;
    if (found != 0u) {
        const u32 at = found + offset;
        switch (kind) {
        case Load::Word: value = word(game, at); break;
        case Load::Half: value = static_cast<u32>(s16_at(game, at)); break;
        case Load::Byte: value = static_cast<u32>(s8_at(game, at)); break;
        case Load::UnsignedByte: value = u8_at(game, at); break;
        }
    }
    return value;
}

} // namespace

// the signed half-word at 0x10 of what the lookup finds under this name, 0 when it finds nothing
GT_FUNCTION(0x08ADA748u, get_signed_half_by_name, Word, (Game &game, u32 target, u32, u32 extra_1, u32 extra_2, u32 extra_3, u32 extra_4, u32 extra_5, u32 extra_6)) {
    return lookup_getter(game, target, extra_1, extra_2, extra_3, extra_4, extra_5, extra_6, 0x08AD9E74u, text_08C90C68, Load::Half, 0x10u, 0u);
}

// func_08ADAF7C with other constants:
GT_FUNCTION(0x08ADAF4Cu, func_08ADAF4C, Word, (Game &game, u32 target, u32, u32 extra_1, u32 extra_2, u32 extra_3, u32 extra_4, u32 extra_5, u32 extra_6)) {
    return lookup_getter(game, target, extra_1, extra_2, extra_3, extra_4, extra_5, extra_6, 0x08AD9E74u, text_08C90D04, Load::Byte, 0x14u, 0u);
}

// the signed byte at 0x15 of what the lookup finds under this name, 0 when it finds nothing
GT_FUNCTION(0x08ADAF7Cu, func_08ADAF7C, Word, (Game &game, u32 target, u32, u32 extra_1, u32 extra_2, u32 extra_3, u32 extra_4, u32 extra_5, u32 extra_6)) {
    return lookup_getter(game, target, extra_1, extra_2, extra_3, extra_4, extra_5, extra_6, 0x08AD9E74u, text_08C90D10, Load::Byte, 0x15u, 0u);
}

// the signed byte at 0x17 of what the lookup finds under this name, 0 when it finds nothing
GT_FUNCTION(0x08ADB248u, func_08ADB248, Word, (Game &game, u32 target, u32, u32 extra_1, u32 extra_2, u32 extra_3, u32 extra_4, u32 extra_5, u32 extra_6)) {
    return lookup_getter(game, target, extra_1, extra_2, extra_3, extra_4, extra_5, extra_6, 0x08AD9E74u, text_08C90D3C, Load::Byte, 0x17u, 0u);
}

// the word at 0x14 of what the lookup finds under this name, or 0 when it finds nothing
GT_FUNCTION(0x08ADBB1Cu, func_08ADBB1C, Word, (Game &game, u32 first, u32, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    return lookup_getter(game, first, third, fourth, fifth, sixth, seventh, eighth, 0x08ADB278u, text_08C90DF4, Load::Word, 0x14u, 0u);
}

// the word at 0x1A4 of what the lookup finds under this name, or 0 when it finds nothing
GT_FUNCTION(0x08ADBD28u, func_08ADBD28, Word, (Game &game, u32 first, u32, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    return lookup_getter(game, first, third, fourth, fifth, sixth, seventh, eighth, 0x08ADB278u, text_08C90E4C, Load::Word, 0x1A4u, 0u);
}

// the word at 0x198 of what the lookup finds under this name, or 0 when it finds nothing
GT_FUNCTION(0x08ADC2E8u, func_08ADC2E8, Word, (Game &game, u32 first, u32, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    return lookup_getter(game, first, third, fourth, fifth, sixth, seventh, eighth, 0x08ADB278u, text_08C90EAC, Load::Word, 0x198u, 0u);
}

// the signed byte at 0x10 of what the lookup finds under this name, or 0 when it finds nothing
GT_FUNCTION(0x08ADC318u, func_08ADC318, Word, (Game &game, u32 first, u32, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    return lookup_getter(game, first, third, fourth, fifth, sixth, seventh, eighth, 0x08ADB278u, text_08C90EB8, Load::Byte, 0x10u, 0u);
}

// the word at 0x30 of what the lookup finds under this name, or 0 when it finds nothing
GT_FUNCTION(0x08ADC9D0u, func_08ADC9D0, Word, (Game &game, u32 first, u32, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    return lookup_getter(game, first, third, fourth, fifth, sixth, seventh, eighth, 0x08ADB278u, text_08C90F34, Load::Word, 0x30u, 0u);
}

// the word at 0x94 of what the lookup finds under this name, or 0 when it finds nothing
GT_FUNCTION(0x08AE0B7Cu, func_08AE0B7C, Word, (Game &game, u32 first, u32, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    return lookup_getter(game, first, third, fourth, fifth, sixth, seventh, eighth, 0x08ADDCD4u, text_08C91214, Load::Word, 0x94u, 0u);
}

// the word at 0xD0 of what the lookup finds under this name, or 0 when it finds nothing
GT_FUNCTION(0x08AE0CA8u, func_08AE0CA8, Word, (Game &game, u32 first, u32, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    return lookup_getter(game, first, third, fourth, fifth, sixth, seventh, eighth, 0x08ADDCD4u, text_08C9123C, Load::Word, 0xD0u, 0u);
}

// the unsigned byte at 0xE4 of what the lookup finds under this name, or -1 when it finds nothing
GT_FUNCTION(0x08AE0D98u, get_unsigned_byte_by_name, Word, (Game &game, u32 first, u32, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    return lookup_getter(game, first, third, fourth, fifth, sixth, seventh, eighth, 0x08ADDCD4u, text_08C91268, Load::UnsignedByte, 0xE4u, 0xFFFFFFFFu);
}

GT_FUNCTION(0x08AE0DC8u, get_unsigned_byte_by_name_2, Word, (Game &game, u32 object, u32, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    return lookup_getter(game, object, third, fourth, fifth, sixth, seventh, eighth, 0x08ADDCD4u, text_08C91280, Load::UnsignedByte, 0xE5u, 0xFFFFFFFFu);
}

GT_FUNCTION(0x08AE0E50u, func_08AE0E50, Word, (Game &game, u32 object, u32, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    return lookup_getter(game, object, third, fourth, fifth, sixth, seventh, eighth, 0x08ADDCD4u, text_08C912B0, Load::Byte, 0xE6u, 0xFFFFFFFFu);
}

GT_FUNCTION(0x08AE0E80u, func_08AE0E80, Word, (Game &game, u32 object, u32, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    return lookup_getter(game, object, third, fourth, fifth, sixth, seventh, eighth, 0x08ADDCD4u, text_08C912CC, Load::Byte, 0xE7u, 0xFFFFFFFFu);
}

GT_FUNCTION(0x08AE1CF0u, get_half_by_name, Word, (Game &game, u32 object, u32, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    return lookup_getter(game, object, third, fourth, fifth, sixth, seventh, eighth, 0x08ADDCD4u, text_08C913BC, Load::Half, 0xEAu, 0xFFFFFFFFu);
}

GT_FUNCTION(0x08AF09B0u, func_08AF09B0, Word, (Game &game, u32 object, u32, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    return lookup_getter(game, object, third, fourth, fifth, sixth, seventh, eighth, 0x08AEFD90u, text_08C926B8, Load::Word, 0x24u, 0xFFFFFFFFu);
}

} // namespace gt::game
