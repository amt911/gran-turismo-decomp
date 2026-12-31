// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Writes the signed or unsigned 16-bit `value` through the object's virtual slot 0x108, in the byte order its flag at +0x1C picks.
static u32 write_halfword(Game &game, u32 object, s32 value) {
    const u32 flag = word(game, object + 0x1Cu);
    GT_FRAME(0x20u);
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 byte = flag == 0u ? i : 1u - i;
        put8(game, frame.at(i), static_cast<u32>(value >> (byte * 8u)));
    }
    return call_virtual(game, object, 0x108u, {object, frame.at(0u), 2u, flag}).v0;
}

} // namespace

// Writes the signed 16-bit `value` through the object's virtual slot 0x108, in the byte order its flag at +0x1C picks.
GT_FUNCTION(0x08C37B00u, write_int16, Word, (Game &game, Ptr<Object_08AB5510> object, u32 value)) {
    return write_halfword(game, object, static_cast<s16>(value));
}

// Writes the unsigned 16-bit `value` through the object's virtual slot 0x108, in the byte order its flag at +0x1C picks.
GT_FUNCTION(0x08C37C64u, write_ushort_in_byte_order, Word, (Game &game, Ptr<Object_08AB5510> object, u32 value)) {
    return write_halfword(game, object, static_cast<s32>(value & 0xFFFFu));
}

} // namespace gt::game
