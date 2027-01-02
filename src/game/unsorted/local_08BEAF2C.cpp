// Functions that share the helpers of this file.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 call_member_then_tail(Game &game, u32 self, u32 object_pointer) {
    u32 target = 0u;
    u32 result = 0u;
    u32 second_this = 0u;
    u32 low_before = 0u;
    u32 high_before = 0u;
    {
        GT_FRAME(0x10u);
        const u32 adjust = word(game, self + 0x18u);
        const u32 function = word(game, self + 0x14u);
        const u32 object = word(game, object_pointer);
        const u32 adjusted = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
        const u32 odd = adjust & 1u;
        u32 callee = function;
        u32 first_low = 0u;
        if (odd != 0u) {
            first_low = word(game, adjusted) + function;
            callee = word(game, first_low);
        }
        low_word_before(game, first_low);
        high_word_before(game, odd);
        result = call_address(game, callee, {adjusted, adjust, object, function}).v0;
        const u32 second_adjust = word(game, self + 0x20u);
        const u32 shifted = static_cast<u32>(static_cast<s32>(second_adjust) >> 1);
        second_this = result + shifted;
        if ((second_adjust & 1u) != 0u) {
            const u32 second_function = word(game, self + 0x1Cu);
            low_before = word(game, second_this) + second_function;
            high_before = second_function;
            target = word(game, low_before);
        } else {
            low_before = 0u;
            high_before = shifted;
            target = word(game, self + 0x1Cu);
        }
    }
    low_word_before(game, low_before);
    high_word_before(game, high_before);
    return call_address(game, target, {second_this, result}).v0;
}

} // namespace

// Calls the member selected by `self`'s +0x14/+0x18 pair on the object at `object_pointer`, then tail-calls the second
// member selected by +0x1C/+0x20.
GT_FUNCTION(0x08BEAF2Cu, Class_08CCDD20_call_member_pair_chain, Word, (Game &game, Ptr<Object_08BEAF2C> self, u32, u32 object_pointer)) {
    return call_member_then_tail(game, self, object_pointer);
}

// Calls the member selected by `self`'s +0x14/+0x18 pair on the object at `object_pointer`, then tail-calls the second
// member selected by +0x1C/+0x20.
GT_FUNCTION(0x08C0F7E8u, Class_08CCFE68_call_two_members, Word, (Game &game, Ptr<Object_08BEAF2C> self, u32, u32 object_pointer)) {
    return call_member_then_tail(game, self, object_pointer);
}

// Calls the member selected by `self`'s +0x14/+0x18 pair on the object at `object_pointer`, then tail-calls the second
// member selected by +0x1C/+0x20.
GT_FUNCTION(0x08C2DCF8u, Class_08CD4848_call_member_then_tail, Word, (Game &game, Ptr<Object_08BEAF2C> self, u32, u32 object_pointer)) {
    return call_member_then_tail(game, self, object_pointer);
}

// Copies `length` bytes from `source` into the buffer owned by `self` when needed, then returns `self` or tail-calls the
// buffer replace helper with the old length.
GT_FUNCTION(0x08C74DD8u, assign_characters, Word, (Game &game, Ptr<u32> self, Ptr<u8> source, u32 length)) {
    GT_FRAME(0x10u);
    Ptr<Object_0880D054_2> buffer = *self;
    const u32 old_length = word(game, buffer - 0xCu);
    if (length > 0x3FFFFFFCu) {
        throw_length_error(game, text_08CB58A0);
        return 0u;  // never reached
    }
    if (!(source < buffer || buffer + old_length < source || static_cast<s32>(word(game, buffer - 0x4u)) > 0)) {
        const u32 offset = source - buffer;
        if (offset >= length || offset != 0u) {
            if (length == 1u) {
                buffer->buffer[0u] = *source;
            } else if (offset < length) {
                gt_libc_memmove(game, address_of(buffer->buffer[0u]), source, length);
            } else {
                gt_libc_memcpy(game, buffer, source, length);
            }
            buffer = *self;
        }
        put(game, buffer - 0x4u, 0u);
        put(game, buffer - 0xCu, length);
        buffer->buffer[length] = g_text_terminator;
        return self;
    }
    frame.close();
    return replace_string_range_3(game, pointer_cast<Object_08C74D38>(self), 0u, old_length, source, length);
}

} // namespace gt::game
