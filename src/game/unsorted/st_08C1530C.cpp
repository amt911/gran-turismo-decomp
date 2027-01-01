// Structured rewrites of functions from 08C1530C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB1.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C1530C {

using namespace gt::game::structured;

namespace {

// Compares two values through the predicate at (*self)+0x2C: they are assigned into two temporary holders, the predicate's slot
// 0xCC fills a third holder at `holders`, and that holder's slot 0x30 gives the answer. `holders` is 12 bytes of stack.
static u32 ask_predicate_r518(Runtime &rt, AllegrexContext &ctx, u32 self, u32 holders, u32 left, u32 right) {
    const u32 result_holder = holders;
    const u32 left_holder = holders + 4u;
    const u32 right_holder = holders + 8u;
    const u32 end = holders + 0xCu;
    const u32 owner = word(rt, self);
    call(rt, ctx, 0x08A76AA0u, {result_holder});
    for (u32 holder = left_holder; holder != end; holder += 4u) call(rt, ctx, 0x08A76AA0u, {holder});
    if (left_holder != left) call(rt, ctx, 0x08A5BAD8u, {left_holder, word(rt, left)});
    if (right_holder != right) call(rt, ctx, 0x08A5BAD8u, {right_holder, word(rt, right)});
    u32 predicate = word(rt, owner + 0x2Cu);
    if (predicate == 0u) call(rt, ctx, 0x08A5BB7Cu, {text_08CB15A0});
    call_virtual(rt, ctx, predicate, 0xCCu, {predicate, result_holder, 2u, left_holder});
    predicate = word(rt, result_holder);
    if (predicate == 0u) call(rt, ctx, 0x08A5BB7Cu, {text_08CB15A0});
    const u32 answer = call_virtual(rt, ctx, predicate, 0x30u, {predicate});
    for (u32 holder = end; holder != left_holder;) {
        holder -= 4u;
        call(rt, ctx, 0x08A5B9ECu, {holder});
    }
    call(rt, ctx, 0x08A5B9ECu, {result_holder});
    return answer;
}

} // namespace

} // namespace st_08C1530C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C1530C;

// Calls the getter at self+0x14 on the member of *slot, then tail calls the setter at self+0x24 on the same member with the
// getter's result and 0x08B8C590(source). Offsets at self+0x18 / self+0x28: bit 0 = virtual, the rest is the this adjustment.
static u32 getter_then_setter_r518(Game &game, u32 accessor, u32 object_slot, u32 value_source) {
    const u32 self = accessor;
    const u32 slot = object_slot;
    const u32 source = value_source;
    u32 object;
    u32 setter;
    {
        GT_FRAME(0x10u);
        const s32 delta = s32_at(game, self + 0x18u);
        const u32 base = word(game, slot);
        const u32 getter = word(game, self + 0x14u);
        const u32 target_object = base + static_cast<u32>(delta >> 1);
        u32 target = getter;
        if ((delta & 1) != 0) target = word(game, word(game, target_object) + getter);
        const u32 got = call_pointer(game, target, {target_object, base, getter, static_cast<u32>(delta)}).v0;
        const s32 setter_delta = s32_at(game, self + 0x28u);
        object = got + static_cast<u32>(setter_delta >> 1);
        if ((setter_delta & 1) != 0) {
            const u32 offset = word(game, self + 0x24u);
            setter = word(game, word(game, object) + offset);
        } else {
            setter = word(game, self + 0x24u);
        }
        const u32 value = get_bool_value(game, source);
        frame.close();
        return call_address(game, setter, {object, value}).v0;
    }
}

// Property copy: reads through the getter of self for the object in *slot, then passes it and 0x08B8C590(source) to the setter.
GT_FUNCTION(0x08C1530Cu, Class_08CD0350_copy_property_via_accessors, Word, (Game &game, Ptr<Object_08C1530C> self, u32 slot, u32 source)) {
    return getter_then_setter_r518(game, self, slot, source);
}

// Property copy: reads through the getter of self for the object in *slot, then passes it and 0x08B8C590(source) to the setter.
GT_FUNCTION(0x08C1D8C4u, Class_08CD1F68_copy_property, Word, (Game &game, Ptr<Object_08C1530C> self, u32 slot, u32 source)) {
    return getter_then_setter_r518(game, self, slot, source);
}

// Asks the object behind handle (object_handle) through its slot 0x30; a non-zero answer is the result. Otherwise 0x08A61DD4(handle,
// self[2]) runs and a temporary holder is built, given to 0x08A61584(handle, &holder) and released.
GT_FUNCTION(0x08C21548u, Class_08CD3598_jump_if_false_push_false, Word, (Game &game, Ptr<Object_08A61998> value, Ptr<Object_08A61584> object_handle)) {
    u32 result = 0u;
    const Ptr<Object_08A61998> self = value;
    const Ptr<Object_08A61584> handle = object_handle;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A61584_1, local_0, 0u);
    const u32 object = Ptr<Object_08C21548_given>(func_08A6158C(game, handle))->f0;
    if (object == 0u) gt_core_null_object_check(game);
    if ((result = call_virtual(game, object, 0x30u, {object}).v0) != 0u) return result;
    set_cursor_to_index(game, handle, self->target_index.f0);
    adhoc_new_bool_object(game, address_of(local_0), 0u);
    func_08A61584(game, handle, &local_0);
    return gt_core_holder_destroy(game, &local_0.holder);
}

// Calls 0x08AA2920(input), then the getter at self+0x14 on the member of *slot, and tail calls the setter at self+0x1C on the
// getter's result with the first value. Offsets at self+0x18 / self+0x20: bit 0 = virtual, the rest is the this adjustment.
GT_FUNCTION(0x08C25A3Cu, Class_08CD3D68_set_uint_through_getter, Word, (Game &game, Ptr<Object_08C25A3C> self, u32, Ptr<Object_08C25A3C_2> slot, u32, u32 input)) {
    u32 object;
    u32 setter;
    u32 value;
    {
        GT_FRAME(0x10u);
        value = get_held_uint(game, input);
        const s32 getter_delta = self->getter_delta;
        const u32 base = slot->base;
        const u32 getter = self->getter;
        const Ptr<Object_08C25A3C_target_object> target_object = base + static_cast<u32>(getter_delta >> 1);
        u32 target = getter;
        if ((getter_delta & 1) != 0) {
            const Ptr<Object_08C25A3C_entry> getter_entry = target_object->entry_base + getter;
            target = getter_entry->f0;
            low_word_before(game, getter_entry);
        }
        const u32 got = call_address(game, target, {target_object, static_cast<u32>(getter_delta), getter, target}).v0;
        const s32 setter_delta = self->setter_delta;
        object = got + static_cast<u32>(setter_delta >> 1);
        if ((setter_delta & 1) != 0) {
            const u32 table_offset = self->table_offset;
            const Ptr<Object_08C25A3C_entry_v2> setter_entry = Ptr<Object_08C25A3C_object>(object)->f0 + table_offset;
            setter = setter_entry->f0;
            low_word_before(game, setter_entry);
        } else {
            setter = self->table_offset;
            low_word_before(game, 0u);
        }
    }
    return call_address(game, setter, {object, value}).v0;
}

// Lower-bound search of key (search_key) in the tree of self (root at +8, end node self+4; node: +8 left, +0xC right, +0x10 value),
// ordered by the predicate. Returns the node found, or the end node when there is none or key orders before it.
GT_FUNCTION(0x08C29370u, find_predicate_map_node, Word, (Game &game, Ptr<Object_08C28648> value, u32 search_key)) {
    const Ptr<Object_08C28648> self = value;
    const u32 key = search_key;
    GT_FRAME(0x50u);
    const Ptr<Object_08C28648_1> end = address_of(self->header);
    Ptr<Object_08C28648_1> best = end;
    for (Ptr<Object_08C28648_1> node = self->header.f4; node != 0u;) {
        if (ask_predicate_r518(game.rt, game.ctx, self, frame.at(0u), node + 0x10u, key) != 0u) {
            node = node->next;
        } else {
            best = node;
            node = node->left;
        }
    }
    Ptr<Object_08C28648_1> found = end;
    if (best != end && ask_predicate_r518(game.rt, game.ctx, self, frame.at(0u), key, best + 0x10u) == 0u) found = best;
    return found;
}

// Calls the getter at self+0x14 on the member of *slot, then tail calls the setter at self+0x1C on its result with first, second and third.
// Offsets at self+0x18 / self+0x20: bit 0 = virtual, the rest is the this adjustment.
GT_FUNCTION(0x08C2CBC4u, Class_08CD44F0_call_setter_on_member, Word, (Game &game, Ptr<Object_08C2CBC4> self, u32 first, Ptr<Object_08C2CBC4_2> slot, u32 second, u32 third)) {
    u32 object;
    u32 setter;
    {
        GT_FRAME(0x20u);
        const s32 getter_delta = self->getter_delta;
        const u32 base = slot->base;
        const u32 getter = self->getter;
        const Ptr<Object_08C2CBC4_target_object> target_object = base + static_cast<u32>(getter_delta >> 1);
        u32 target = getter;
        if ((getter_delta & 1) != 0) target = word(game, target_object->f0 + getter);
        const u32 member = call_pointer(game, target, {target_object, getter, base, second, third}).v0;
        const s32 setter_delta = self->f20;
        object = member + static_cast<u32>(setter_delta >> 1);
        if ((setter_delta & 1) != 0) {
            const u32 offset = self->offset;
            const Ptr<Object_08C2CBC4_entry> entry = Ptr<Object_08C2CBC4_object>(object)->f0 + offset;
            setter = entry->setter;
            low_word_before(game, entry);
        } else {
            setter = self->offset;
            low_word_before(game, 0u);
        }
    }
    return call_address(game, setter, {object, first, second, third}).v0;
}

} // namespace gt::game
