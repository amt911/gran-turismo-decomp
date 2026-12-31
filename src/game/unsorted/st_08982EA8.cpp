// Structured rewrites of functions from 08982EA8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08982EA8 {

using namespace gt::game::structured;

namespace {

// The virtual function in `slot` of the object, called for its float result; v0 holds the target as the callee starts.
static float virtual_float_343(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 method = word(rt, word(rt, object) + slot);
    give(ctx, method);
    return call_float(rt, ctx, method, {object});
}

} // namespace

} // namespace st_08982EA8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08982EA8;

// Constructor of the object in a0: base class, vtables, the member at +0xF0, the one-node list at +0x1E4 and the default fields.
GT_FUNCTION(0x08982EA8u, mToolTipFace_construct, Void, (Game &game, Ptr<mToolTipFace> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    mWidget_construct_2(game, pointer_cast<mWidget>(self));
    self->method_table = pointer_cast<Object_08982BE8_vtable>(methods_of_mToolTipFace);
    const Ptr<Object_0897D5D0> member = self + 0xF0u;
    self->members.method_table = pointer_cast<Object_0897D5D0_0>(methods_08CCCCF4);
    Class_08CCE158_construct_2(game, member);
    const u32 empty_header = &g_empty_string_sentinel;
    const u32 empty_text = empty_header + 0xCu;
    const Ptr<Object_089613A8> head = self + 0x1E4u;
    self->text = empty_text;
    head->next = pointer_cast<Object_0897F6A4_first>(head);
    head->prev = head;
    local_4 = empty_text;
    const u32 node = allocate_memory(game, 0xCu, 4u);
    if (node + 8u != 0u) String_copy(game, node + 8u, &local_4);
    ListNode_hook(game, node, head);
    const u32 text = local_4;
    const u32 header = text - 0xCu;
    if (header != empty_header) {
        const s32 uses = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, header);
    }
    put(game, self + 0x1ECu, 1u);
    put(game, self + 0x1F0u, 0u);
    Holder_make_empty(game, self + 0x1F4u);
    Holder_make_empty(game, self + 0x1F8u);
    put_float(game, self + 0x200u, 1.0f);
    const Ptr<Object_08B29034> first_pair = address_of(self->first_pair);
    const Ptr<Object_08B29034> second_pair = address_of(self->second_pair);
    put8(game, self + 0x1FCu, 0u);
    for (u32 offset = 0x204u; offset <= 0x206u; ++offset) put8(game, self + offset, 0u);
    for (u32 offset = 0x208u; offset <= 0x21Cu; offset += 4u) put(game, self + offset, 0u);
    first_pair->z_position = 0.0f;
    first_pair->f4 = 0u;
    second_pair->z_position = 0.0f;
    second_pair->f4 = 0u;
    self->second_pair.f0 = 0u;
    self->duration = 10.0f;
    self->f23C = 0.0f;
    self->scroll_rate = 0.0f;
    member->is_multiline = 1u;
    put8(game, member + 0x38u, 0u);
    put8(game, member + 0x36u, 0u);
    put8(game, member + 0x37u, 0u);
}

// Stores the 64-bit result of 0x08B2E05C(a0) at a0+0xD8.
GT_FUNCTION(0x089833D0u, store_queried_64_bit_value, Void, (Game &game, Ptr<Object_089833D0> self)) {
    GT_FRAME(0x10u);
    const u64 value = func_08B2E05C(game);
    self->low_value = static_cast<u32>(value);
    self->high_value = static_cast<u32>(value >> 32);
}

// a2 lists five source objects: the first one's virtual +0x3C goes to a0+0xE0, the floats of the others' virtual +0x54 to the
// array of four at the pointer in a0+0xE4.
GT_FUNCTION(0x08983A18u, gather_source_values, Void, (Game &game, Ptr<Object_08983A18> self, u32, Ptr<Object_08983A18_2> sources)) {
    GT_FRAME(0x20u);
    const u32 first = sources->f0;
    if (first == 0u) gt_core_null_object_check(game);
    self->fE0 = call_virtual(game, first, 0x3Cu, {first}).v0;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 source = sources->sources[index];
        const Ptr<float> values = self->fE4;
        if (source == 0u) gt_core_null_object_check(game);
        put_float(game, values + index * 4u, virtual_float_343(game.rt, game.ctx, source, 0x54u));
    }
}

// Copies the settings of the source record in a0 (floats, flag bytes, a mode) into the global target at 0x08CF68E8.
GT_FUNCTION(0x08983E84u, apply_text_draw_settings, Void, (Game &game, Ptr<Object_0897D5D0> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A4CDD8> target = g_game_global;
    select_entry_with_scale(game, target, source->style);
    const float field_C0 = source->scale_y;
    const float field_BC = source->scale_x;
    u32 flags = target->flags;
    target->y_scale = field_C0;
    target->x_scale = field_BC;
    target->f5C = source->shadow_value;
    target->f60 = source->outline_value;
    target->line_height = source->nextline_offset;
    target->extra_width = source->type_spacing;
    flags = with_bit_field(flags, u8_at(game, source + 0x34u), 10u, 1u);
    target->flags = flags;
    flags = with_bit_field(flags, u8_at(game, source + 0x35u), 11u, 1u);
    target->flags = flags;
    flags = with_bit_field(flags, u8_at(game, source + 0x39u), 14u, 1u);
    target->flags = flags;
    flags = with_bit_field(flags, u8_at(game, source + 0x36u), 9u, 1u);
    target->flags = flags;
    if (u8_at(game, source + 0x38u) != 0u) {
        put8(game, target + 0x58u, get_table_entry_or_default(game, target, word(game, source + 0x3Cu)));
        flags = target->flags | 0x100u;
        target->flags = flags;
    } else {
        set_position_2(game, target, source->fB4, source->fB8);
        flags = target->flags;
    }
    flags = with_bit_field(flags, source->fA9, 16u, 1u);
    target->flags = flags;
}

// Clears a0+0x19C, hands a1 to 0x089CC2C4 on the object at a0+0x1E0 and sets the byte a0+0x1B4; returns 1.
GT_FUNCTION(0x0898952Cu, set_text_2, Void, (Game &game, Ptr<Object_08969B48> self, Ptr<u32> value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0898952C_member> member = self + 0xF0u;
    member->fAC = 0u;
    const Ptr<Object_089CBF70> owner = self->name_string;
    if (owner == 0u) gt_core_null_object_check(game);
    set_string_locked_2(game, owner, value);
    member->is_text_set = 1u;
}

// When a2 > 0: passes the result of virtual +0x3C of the object at *a3 to 0x089894E4 on the object 0x089896CC finds.
GT_FUNCTION(0x0898991Cu, MTextFace_reserveCapacity, Void, (Game &game, u32, u32 receiver, s32 count, Ptr<Object_0898991C_3> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (count <= 0) return;
    mTextFace_holder_from(game, address_of(local_0), receiver);
    const Ptr<Object_089894E4> holder = local_0;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, 0x3Cu, {object}).v0;
    reserve_text_capacity(game, holder, value);
    gt_core_holder_destroy(game, &local_0);
}

// Like 0x0898952C, but a1 is first turned into a temporary string (0x08B85EB8), which is released afterwards; returns 1.
GT_FUNCTION(0x0898A0CCu, set_text_from_chars, Word, (Game &game, Ptr<Object_08969B48> self, u32 source)) {
    GT_FRAME(0x30u);
    const Ptr<Object_0898952C_member> member = self + 0xF0u;
    GT_LOCAL(u32, temporary, 4u);
    member->fAC = 0u;
    const Ptr<Object_089CBF70> owner = self->name_string;
    if (owner == 0u) gt_core_null_object_check(game);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&temporary), source, frame.at(1u));
    set_string_locked_2(game, owner, &temporary);
    const u32 text = temporary;
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const s32 uses = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, header);
    }
    member->is_text_set = 1u;
    return 1u;
}

// Looks the string a1 up through the object at a0+0x1E0 and continues in 0x0898A0CC with the value found, or in 0x0898952C
// with a1 itself when there is none; an empty string does nothing and returns 0.
GT_FUNCTION(0x0898A220u, set_looked_up_text, Void, (Game &game, Ptr<Object_08969B48> self, Ptr<u32> name)) {
    u32 found = 0u;
    {
        GT_FRAME(0x20u);
        const Ptr<Object_089CBF70> owner = self->name_string;
        if (owner == 0u) gt_core_null_object_check(game);
        func_089CBFDC(game, owner, name);
        if (word(game, *name - 0xCu) == 0u) {
            return;
        }
        const Ptr<Object_08968668> table = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
        const Ptr<Object_089CBF70> current_owner = self->name_string;
        if (current_owner == 0u) gt_core_null_object_check(game);
        const Ptr<u32> key = func_089CBF68(game, current_owner);
        found = func_08968668(game, table, key, name);
    }
    if (found != 0u) {
        set_text_from_chars(game, self, found);
    } else {
        set_text_2(game, self, name);
    }
}

// Script accessor of the float at +0x1B0: with a2 > 0 sets it (and +0x134) from the object at *a3, else returns it boxed in a0.
GT_FUNCTION(0x0898C538u, mTextFace_scale_y, Word, (Game &game, u32 result, u32 receiver, s32 count, Ptr<Object_0898C538_3> source)) {
    GT_FRAME(0x20u);
    if (count <= 0) {
        GT_LOCAL(u32, finder, 4u);
        mTextFace_holder_from(game, address_of(finder), receiver);
        const Ptr<Object_0898C538_holder> holder = finder;
        if (holder == 0u) gt_core_null_object_check(game);
        const float value = holder->f1B0;
        GT_LOCAL(u32, boxed, 8u);
        adhoc_new_float_object(game, address_of(boxed), value);
        const u32 object = boxed;
        if (result != address_of(boxed)) gt_core_holder_reset(game, result, object);
        gt_core_holder_destroy(game, &boxed);
        return gt_core_holder_destroy(game, &finder);
    }
    GT_LOCAL(u32, finder, 0u);
    mTextFace_holder_from(game, address_of(finder), receiver);
    const Ptr<Object_0898C538_holder_v2> holder = finder;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const float value = virtual_float_343(game.rt, game.ctx, object, 0x54u);
    const Ptr<Object_0898C538_member> member = address_of(holder->fF0);
    member->fC4 = 1u;
    member->fC0 = value;
    member->f44 = value;
    return gt_core_holder_destroy(game, &finder);
}

// Redraws the global object at 0x08CF68E8 with entry a1 of a0+0x228, then sets the byte a0+0x428+a1 to one more than the
// line count computed from the object's floats; returns how much the byte changed.
GT_FUNCTION(0x0898DB58u, update_entry_line_count, Word, (Game &game, Ptr<mTextBoxFace> self, u32 index)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0898DB58_global> global = pointer_cast<Object_0898DB58_global>(&g_game_global);
    const Ptr<Object_08A4CDD8> object = global->f0;
    const Ptr<s8> count_address = address_of(self->line_counts[index]);
    const u32 flags = object->flags;
    const float start = object->y_position;
    object->flags = with_bit_field(flags, 0u, 16u, 1u);
    const u32 entry = word(game, self + index * 4u + 0x228u);
    func_08A4DB50(game, global->f0, entry);
    start_new_line(game, global->f0);
    const Ptr<Object_08A4CDD8> current = global->f0;
    const s32 before = *count_address;
    const float line_height = psp_mul(current->line_height + 14.0f, current->y_scale);
    const float height = current->y_position - start;
    const float lines = (height + psp_mul(line_height, -0.5f)) / line_height;
    const u32 next = static_cast<u32>(gt::trunc_word(lines)) + 1u;
    *count_address = next;
    return next - static_cast<u32>(before);
}

// Script accessor of the float at +0x1A0 as a flag: with a2 > 0 sets it to 1.0 when virtual +0x3C of *a3 answers 0 (else 0.0),
// else returns in a0 a boxed integer saying whether it is <= 0.
GT_FUNCTION(0x0898EF54u, mTextBoxFace_clut, Word, (Game &game, u32 result, u32 receiver, s32 count, Ptr<Object_0898EF54_3> source)) {
    GT_FRAME(0x20u);
    if (count <= 0) {
        GT_LOCAL(u32, finder, 4u);
        mTextBoxFace_holder_from(game, address_of(finder), receiver);
        const Ptr<Object_0898EF54_holder> holder = finder;
        if (holder == 0u) gt_core_null_object_check(game);
        const u32 is_off = holder->f1A0 <= 0.0f ? 1u : 0u;
        GT_LOCAL(u32, boxed, 8u);
        adhoc_new_integer_object(game, address_of(boxed), is_off);
        const u32 object = boxed;
        if (result != address_of(boxed)) gt_core_holder_reset(game, result, object);
        gt_core_holder_destroy(game, &boxed);
        return gt_core_holder_destroy(game, &finder);
    }
    GT_LOCAL(u32, finder, 0u);
    mTextBoxFace_holder_from(game, address_of(finder), receiver);
    const Ptr<Object_0898EF54_holder_v2> holder = finder;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = call_virtual(game, object, 0x3Cu, {object}).v0;
    holder->f1A0 = answer == 0u ? 1.0f : 0.0f;
    return gt_core_holder_destroy(game, &finder);
}

// Script accessor of the float at +0x1F0: a2 == 0 returns it boxed in a0, a2 == 1 sets it from the object at *a3.
GT_FUNCTION(0x0898F360u, mTextBoxFace_current_scale_y, Word, (Game &game, u32 result, u32 receiver, u32 count, Ptr<Object_0898F360_3> source)) {
    GT_FRAME(0x20u);
    if (count == 0u) {
        GT_LOCAL(u32, finder, 4u);
        mTextBoxFace_holder_from(game, address_of(finder), receiver);
        const Ptr<Object_0898F360_holder> holder = finder;
        if (holder == 0u) gt_core_null_object_check(game);
        const float value = holder->f1F0;
        GT_LOCAL(u32, boxed, 8u);
        adhoc_new_float_object(game, address_of(boxed), value);
        const u32 object = boxed;
        if (result != address_of(boxed)) gt_core_holder_reset(game, result, object);
        gt_core_holder_destroy(game, &boxed);
        return gt_core_holder_destroy(game, &finder);
    }
    if (count != 1u) return 1u;
    GT_LOCAL(u32, finder, 0u);
    mTextBoxFace_holder_from(game, address_of(finder), receiver);
    const Ptr<Object_0898F360_holder_v2> holder = finder;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    holder->f1F0 = virtual_float_343(game.rt, game.ctx, object, 0x54u);
    return gt_core_holder_destroy(game, &finder);
}

} // namespace gt::game
