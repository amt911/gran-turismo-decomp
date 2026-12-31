// Functions that share the helpers of this file.
#include "gt/globals/08C97.hpp"
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Appends `count` copies of the byte `fill` to the string held at `self`, growing it through `grow` when needed.
u32 append_fill(Game &game, u32 self, u32 count, u32 fill, u32 length_error, void (*grow)(Game &, u32, u32), u32 terminator) {
    if (count == 0u) return self;
    u32 rep = word(game, self);
    u32 length = word(game, rep - 0xCu);
    u32 capacity = 0u;
    if (0x3FFFFFFCu - length < count) {
        // The length error: the string's length stays in a1, and is read back from there.
        const GuestResult error = call_address(game, 0x08B5ADDCu, {length_error, length});
        capacity = error.v0;
        length = error.a1;
    } else {
        capacity = word(game, rep - 8u);
    }
    const u32 new_length = count + length;
    if (capacity < new_length || s32_at(game, rep - 4u) > 0) {
        grow(game, self, new_length);
        rep = word(game, self);
    }
    const u32 end = rep + word(game, rep - 0xCu);
    if (count == 1u) {
        put8(game, end, fill);
    } else {
        gt_libc_memset(game, end, fill, count);
    }
    rep = word(game, self);
    put(game, rep - 4u, 0u);
    put(game, rep - 0xCu, new_length);
    put8(game, rep + new_length, u8_at(game, terminator));
    return self;
}

} // namespace

// Appends `count` copies of the byte `fill` to the string `self` and returns `self`.
GT_FUNCTION(0x08B86598u, append_repeated_char, Word, (Game &game, u32 self, u32 count, u32 fill)) {
    GT_FRAME(0x20u);
    const u32 byte = static_cast<u32>(static_cast<s8>(fill));
    return append_fill(game, self, count, byte, text_08C97C00, with_words<reserve_byte_string_capacity>, &g_narrow_string_terminator);
}

// Appends `count` copies of the byte `fill` to the string `self`.
GT_FUNCTION(0x08B99D6Cu, append_repeated_char_2, Void, (Game &game, Ptr<u32> self, u32 count, u32 fill)) {
    GT_FRAME(0x20u);
    const u32 byte = static_cast<u32>(static_cast<s8>(fill));
    append_fill(game, self, count, byte, text_08C9FFB4, with_words<reserve_string_capacity>, &g_counted_string_terminator);
}

} // namespace gt::game
