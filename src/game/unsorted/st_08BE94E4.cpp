// Structured rewrites of functions from 08BE94E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08BE.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08B88F44(self, 0) and returns self.
GT_FUNCTION(0x08BE96DCu, Class_08CCDBB8_construct_empty_string, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    String_copy(game, pointer_cast<Object_08B88F44>(self), 0u);
    return self;
}

// Fills the word at sp+4 through 0x08B88F44 and 0x08AA2D50, then, unless the object read back is 0x08D74FD0 + 0xC, calls
// 0x08B60804 with (object - 4, -1) and, when its result is <= 0, 0x08B8542C with (object - 0xC, sp). Returns the entry a0.
GT_FUNCTION(0x08BE9EECu, assign_string_value, Void, (Game &game, u32 entry, Ptr<u32> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local, 4u);
    String_copy(game, pointer_cast<Object_08B88F44>(&local), source);
    assign_new_string(game, entry, address_of(local));
    const u32 object = local;
    const u32 node = object - 0xCu;
    if (node != &g_empty_string_sentinel) {
        const u32 result = exchange_and_add(game, object - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(result) <= 0) String_free_block(game, node);
    }
}

// Prepares through 0x08AA2A30(t0) and 0x089761DC(sp, t0+4), makes two virtual calls from the self tables at +0x14/+0x18 and
// +0x1C/+0x20, the last with (target, prepared, sp) and returns its result.
GT_FUNCTION(0x08BECB24u, Class_08CCDE98_invoke_chained_methods, Word, (Game &game, Ptr<Object_08BECB24> self, u32, Ptr<Object_08BECB24_2> pointer, u32, Ptr<Object_08BECB24_4> argument_word)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_089761DC, local_0, 0u);
    const u32 prepared = get_held_integer(game, argument_word);
    get_float_pair(game, &local_0, address_of(argument_word->f4));
    const u32 member = self->member;
    const u32 object = pointer->f0;
    const u32 adjust = self->adjust_offset;
    const Ptr<Object_08BECB24_target> target = object + static_cast<u32>(static_cast<s32>(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(game, target->function_table_offset + adjust) : adjust;
    const u32 answer = call_address(game, function, {target, member, adjust, function}).v0;
    const u32 second_member = self->f20;
    const u32 second_offset = self->second_offset;
    const Ptr<Object_08BECB24_second_target> second_target = answer + static_cast<u32>(static_cast<s32>(second_member) >> 1);
    const u32 second_function = (second_member & 1u) != 0u ? word(game, second_target->function_table_offset + second_offset) : second_offset;
    return call_pointer(game, second_function, {second_target, prepared, address_of(local_0)}).v0;
}

} // namespace gt::game
