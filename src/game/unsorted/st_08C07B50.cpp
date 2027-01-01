// Structured rewrites of functions from 08C07B50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls two virtuals of the pair at *holder through the self's slots (+0x14/+0x18 and +0x1C/+0x20), builds a
// shared holder from the second result, moves it into *output, then releases the first holder (possibly through
// 0x08B8542C). Arguments: self, output holder, holder.
GT_FUNCTION(0x08C07B50u, Class_08CCF658_get_bound_string, Void, (Game &game, Ptr<Object_08C07B50> self, u32 output, Ptr<Object_08C07B50_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 object = holder->f0;
    const u32 adjust = self->f14;
    const u32 member = self->f18;
    const Ptr<Object_08C07B50_target> target = object + static_cast<u32>(signed_of(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(game, target->method_table + adjust) : adjust;
    const u32 answer = call_pointer(game, function, {target, adjust, object}).v0;
    const u32 second_member = self->second_member;
    const u32 second_plain = self->second_plain;
    const Ptr<Object_08C07B50_second_target> second_target = answer + static_cast<u32>(signed_of(second_member) >> 1);
    const u32 second_function = (second_member & 1u) != 0u ? word(game, second_target->method_table + second_plain) : second_plain;
    const Ptr<u32> answer_2 = call_pointer(game, second_function, {second_target, second_member, answer}).v0;
    String_copy(game, pointer_cast<Object_08B88F44>(&local_4), answer_2);
    assign_string_value(game, address_of(local_8), &local_4);
    if (output != address_of(local_8)) gt_core_holder_reset(game, output, local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 block = local_4;
    if (block - 0xCu != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, block - 4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) String_free_block(game, block - 0xCu);
    }
}

// Looks up the first virtual through the slots at self+0x14/0x18 on *base, feeds the result to the second slot
// pair at +0x1C/0x20, copies word(selected+0x10) into a 0x10-byte holder at sp+0x10, moves it into *destination
// and destroys the temporary. Arguments: self, destination holder, base pointer.
GT_FUNCTION(0x08C08C6Cu, Class_08CCF7D8_get_bound_color, Word, (Game &game, Ptr<Object_08C08C6C> self, u32 destination, Ptr<Object_08C08C6C_2> object)) {
    const u32 base = object->f0;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08BEFE64_1, local_10, 0x10u);
    const u32 member = self->f18;
    const u32 adjust = self->adjust;
    const Ptr<Object_08C08C6C_target> target = base + static_cast<u32>(signed_of(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(game, target->method_table + adjust) : adjust;
    const u32 answer = call_pointer(game, function, {target, adjust, base, member}).v0;
    const u32 second_member = self->second_member;
    const u32 second_plain = self->second_plain;
    const Ptr<Object_08C08C6C_second_target> second_target = answer + static_cast<u32>(signed_of(second_member) >> 1);
    const u32 second_function = (second_member & 1u) != 0u ? word(game, second_target->method_table + second_plain) : second_plain;
    const Ptr<Object_08C08C6C_selected> selected = call_pointer(game, second_function, {second_target, answer}).v0;
    copy_vec4_over_default_2(game, address_of(local_10), selected);
    local_10.color = selected->color;
    make_color_object(game, address_of(local_0), &local_10);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Moves the 0x40-byte records between source+0x40 and the container's end (at +4) down by one record, then drops
// the end by 0x40 and destroys the freed record through its first virtual. Arguments: container, source buffer.
// Returns the source buffer.
GT_FUNCTION(0x08C0CA90u, erase_record_2, Word, (Game &game, Ptr<Object_08BE5A78> container, Ptr<Object_08C0CA90_1> source)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089F7908> end = pointer_cast<Object_089F7908>(container->end);
    const s32 count = signed_of(end - (source + 0x40u)) >> 6;
    if (source + 0x40u != end && count > 0) {
        Ptr<Object_08C0CA90_from> from = source + 0x40u;
        u32 to = source;
        for (s32 i = 0; i < count; ++i) {
            put(game, to + 8u, from->f8);
            put_float(game, to + 0xCu, from->fC);
            put_float(game, to + 0x10u, from->f10);
            put_float(game, to + 0x14u, from->f14);
            put_float(game, to + 0x18u, from->f18);
            put_float(game, to + 0x1Cu, from->f1C);
            put(game, to + 4u, from->f4);
            assign_element_vector_and_word(game, to + 0x20u, address_of(from->f20));
            assign_element_vector_and_word(game, to + 0x30u, address_of(from->f30));
            ++from;
            to += 0x40u;
        }
    }
    const Ptr<Object_089F7908> last = container->end - 0x40u;
    container->end = pointer_cast<Object_08BECEAC_2>(last);
    call_virtual(game, last, 0u, {last});
    return source;
}

// Calls 08AA2A30(argument, a1, pointer, a3) and 08A03ED8(sp, argument+4, pointer, a3), then performs the two
// virtual lookups through self's slot pairs (+0x14/0x18 and +0x1C/0x20), the second on the first's result with
// a1 = the first call's result and a2 = sp. Arguments: self, a1, pointer, a3, argument (t0).
GT_FUNCTION(0x08C10B60u, Class_08CD0020_pass_color_to_indexed_target, Word, (Game &game, Ptr<Object_08C10B60> self, u32 a1_in, Ptr<Object_08C10B60_2> pointer, u32 a3_in, Ptr<Object_08C10B60_4> argument_t0)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_0, 0u);
    const u32 made = get_held_integer(game, argument_t0);
    get_color_from_array(game, &local_0, address_of(argument_t0->color_array));
    const u32 base = pointer->f0;
    const u32 size1 = self->size1;
    const u32 inner1 = self->inner1;
    const Ptr<Object_08C10B60_at1> at1 = base + static_cast<u32>(signed_of(size1) >> 1);
    const u32 target1 = (size1 & 1u) != 0u ? word(game, at1->base + inner1) : inner1;
    const u32 first = call_address(game, target1, {at1, size1, inner1, target1}).v0;
    const u32 size2 = self->size2;
    const u32 inner2 = self->inner2;
    const Ptr<Object_08C10B60_at2> at2 = first + static_cast<u32>(signed_of(size2) >> 1);
    const u32 target2 = (size2 & 1u) != 0u ? word(game, at2->base + inner2) : inner2;
    return call_pointer(game, target2, {at2, made, address_of(local_0), target1}).v0;
}

// The list at a0 keeps its end pointer at +4. When that end is not a1 + 4, 0x08B79BAC(a1, a1 + 4, end - (a1 + 4))
// moves the rest; then the end pointer drops by 4. Returns a1.
GT_FUNCTION(0x08C12584u, erase_word_element, Void, (Game &game, Ptr<Object_08C12584> list, Ptr<Object_08C12584_1> first)) {
    GT_FRAME(0x10u);
    const Ptr<u8> next = address_of(first->f4);
    const u32 end = list->end;
    if (next != end) gt_libc_memmove(game, address_of(first->f0), next, end - next);
    list->end -= 4u;
}

// Same two virtual lookups and temporary-holder move as 08C08C6C, on the same slot layout of self.
// Arguments: self, destination holder, base pointer.
GT_FUNCTION(0x08C13080u, Class_08CD0158_call_color_getter_chain, Word, (Game &game, Ptr<Object_08C13080> self, u32 destination, Ptr<Object_08C13080_2> object)) {
    const u32 base = object->base;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08BEFE64_1, local_10, 0x10u);
    const u32 member = self->member;
    const u32 adjust = self->adjust;
    const Ptr<Object_08C13080_target> target = base + static_cast<u32>(signed_of(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(game, target->f0 + adjust) : adjust;
    const u32 answer = call_pointer(game, function, {target, adjust, base, member}).v0;
    const u32 second_member = self->second_member;
    const u32 second_plain = self->second_plain;
    const Ptr<Object_08C13080_second_target> second_target = answer + static_cast<u32>(signed_of(second_member) >> 1);
    const u32 second_function = (second_member & 1u) != 0u ? word(game, second_target->base + second_plain) : second_plain;
    const Ptr<Object_08C13080_selected> selected = call_pointer(game, second_function, {second_target, answer}).v0;
    copy_vec4_over_default_2(game, address_of(local_10), selected);
    local_10.color = selected->color;
    make_color_object(game, address_of(local_0), &local_10);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Constructor of the object at a0: vtable 0x08CD04B0, +0x14 cleared, two 0x08B28BE0 members at +0xD8 and +0xAC,
// 0x08A1A9A0 at +0x18, base 0x08A2A4B0, then tail-calls 0x08A5BC54(this, 0x1B0, 4).
GT_FUNCTION(0x08C15DB8u, mMenuGameObjectManager_destroy_and_free, Void, (Game &game, Ptr<mMenuGameObjectManager> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mMenuGameObjectManager;
        self->embedded_object_pointer = 0u;
        func_08B28BE0(game);
        func_08B28BE0(game);
        Class_08CD0698_destroy(game, address_of(self->embedded_object));
        func_08A2A4B0(game, pointer_cast<mGameObjectManager>(self));
    }
    free_memory(game, self);
}

} // namespace gt::game
