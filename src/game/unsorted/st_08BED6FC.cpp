// Structured rewrites of functions from 08BED6FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BED6FC {

using namespace gt::game::structured;

namespace {

// A pointer to member function applied to an object: `delta` >> 1 adjusts the object, and its low bit says that `offset` is a
// slot in the adjusted object's vtable instead of the function itself.
struct MemberCall_663 {
    u32 object;
    u32 function;
};
static MemberCall_663 member_call_663(Runtime &rt, u32 object, u32 offset, u32 delta) {
    const u32 adjusted = object + static_cast<u32>(signed_of(delta) >> 1);
    return {adjusted, (delta & 1u) != 0u ? word(rt, word(rt, adjusted) + offset) : offset};
}
// Drops the reference of the string whose character pointer is in `holder` (the shared empty string is left alone).
static void release_string_663(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 scratch) {
    constexpr u32 empty_string = &g_empty_string_sentinel;
    const u32 text = word(rt, holder);
    const u32 header = text - 0xCu;
    if (header == empty_string) {
        give(ctx, empty_string);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08BED6FC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BED6FC;

// Inserts `element` at `position` in a vector {begin, end, capacity} of 0x30-byte elements: appends in place when there is room
// and the position is the end, else 0x08BED390 does it. Returns the address of the inserted element.
GT_FUNCTION(0x08BED6FCu, insert_vector_element, Word, (Game &game, Ptr<Object_08BE5A78> vector, Ptr<Object_08BED390_1> position, Ptr<Object_08BE5A78_1> element)) {
    GT_FRAME(0x10u);
    // The position as a byte offset (index * 0x30), kept because the storage may move.
    const u32 offset = (position - vector->begin) & ~0xFu;
    const Ptr<Object_0897434C> end = pointer_cast<Object_0897434C>(vector->end);
    const Ptr<Object_0897434C> capacity = vector->capacity;
    if (end == capacity || position != end) {
        insert_30byte_element_at_position(game, vector, position, pointer_cast<Object_08BED390_2>(element));
    } else if (end == 0u) {
        vector->end = 0x30u;
    } else {
        const u32 field_04 = element->f4;
        const u32 field_0C = bits(element->fC);
        const u32 field_10 = bits(element->f10);
        const u32 field_08 = element->f8;
        const u32 field_14 = bits(element->f14);
        const u32 field_18 = bits(element->f18);
        const u32 field_1C = bits(element->f1C);
        end->elements[0u].f4 = field_04;
        end->elements[0u].f8 = field_08;
        bits(end->elements[0u].fC) = field_0C;
        bits(end->elements[0u].f10) = field_10;
        bits(end->elements[0u].f14) = field_14;
        bits(end->elements[0u].f18) = field_18;
        bits(end->elements[0u].f1C) = field_1C;
        end->elements[0u].f0 = methods_08CCDE00;  // vtable
        for (u32 field = 0x20u; field < 0x30u; field += 4u) put(game, end + field, word(game, element + field));
        vector->end = vector->end + 0x30u;
    }
    return vector->begin + offset;
}

// Makes a 0x18-byte object (vtable 0x08CCE118, +0x14 = the fifth argument), wraps it in a counted pointer and hands that to
// 0x08A7C5C8 for `owner`.
GT_FUNCTION(0x08BEEB08u, register_function_member, Void, (Game &game, Ptr<Object_08808D54> owner, u32 text, u32, u32, u32 value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    GT_LOCAL(Object_08A69B3C, record, 8u);
    Symbol_from_text(game, &record, text);
    const Ptr<Object_08BEEA94> object = allocate_memory(game, 0x18u, 4u);
    Class_08CD4730_construct(game, address_of(object->method_table), address_of(record));
    object->method_table = methods_08CCE118;
    object->callback = value;
    Symbol_release(game, &record.symbol);
    local_0 = object;
    func_08A5D414(game, &local_4.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, owner, &local_4);
    gt_core_holder_destroy(game, &local_4.value_holder);
}

// Stores in *out what 0x08BEEC3C answers for the other three arguments, and returns it.
GT_FUNCTION(0x08BEECE8u, store_string_from_range, Word, (Game &game, Ptr<Object_08BEECE8> out, Ptr<u8> begin, u32 end, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0880D054_2> result = make_string_from_range(game, begin, end);
    out->string = result;
    return result;
}

// basic_string::replace(position, erase, count, fill): checks the new length, lets 0x08B8634C make room and writes `count`
// copies of the character. Returns the string.
GT_FUNCTION(0x08BEFC38u, replace_with_fill, Void, (Game &game, Ptr<Object_089868A8_1> string, u32 position, u32 erase, u32 count, u32 character)) {
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(character)));
    GT_FRAME(0x20u);
    const u32 length = word(game, string->string_data - 0xCu);
    if (0x3FFFFFFCu - (length - erase) < count) throw_length_error(game, text_08CA3938);  // length error
    mutate_string_gap(game, pointer_cast<Object_08B8634C>(string), position, erase, count);
    if (count != 0u) {
        const Ptr<u8> destination = string->string_data + position;
        if (count == 1u) {
            *destination = fill;
        } else {
            gt_libc_memset(game, destination, fill, count);
        }
    }
}

// Runs two member functions of `self` (+0x14/+0x18, then +0x1C/+0x20) starting at the object *source, builds a string from the
// second answer and its word at +0x10, and assigns it to `destination`.
GT_FUNCTION(0x08BF0784u, Class_08CCE1C8_get_bound_color, Word, (Game &game, Ptr<Object_08BF0784> self, u32 destination, Ptr<Object_08BF0784_2> source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 delta = self->delta;
    const u32 base = source->f0;
    const u32 offset = self->offset;
    const MemberCall_663 first = member_call_663(game, base, offset, delta);
    const u32 value = call_pointer(game, first.function, {first.object, offset, base, delta}).v0;
    const u32 second_delta = self->second_delta;
    const MemberCall_663 second = member_call_663(game, value, self->f1C, second_delta);
    const Ptr<Object_08BF0784_selected> selected = call_pointer(game, second.function, {second.object, value}).v0;
    GT_LOCAL(Object_08BEFE64_1, local, 0x10u);
    copy_vec4_over_default_2(game, address_of(local), selected);
    const u32 field_10 = selected->f10;
    local.color = field_10;
    make_color_object(game, address_of(local_0), &local);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Fills `count` records of 0x24 bytes from `record` on with a copy of the 0x24-byte block (nine floats). A null record is skipped.
GT_FUNCTION(0x08BF0FB4u, fill_surplus_records_at_end, Void, (Game &game, u32 record, u32 count, u32 block)) {
    for (u32 index = 0u; index != count; ++index, record += 0x24u) {
        if (record == 0u) continue;
        for (u32 offset = 0u; offset <= 0x20u; offset += 4u) put(game, record + offset, word(game, block + offset));
    }
}

// Reads a float from `source`, passes it through the member functions at self+0x14/+0x18 (on *holder) and self+0x1C/+0x20,
// makes a string of the answer and assigns it to `out`.
GT_FUNCTION(0x08BF28C0u, Class_08CCE378_get_bool_for_float, Word, (Game &game, Ptr<Object_08BF28C0> self, u32 out, Ptr<Object_08BF28C0_2> holder, u32, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const float amount = get_held_float(game, source);
    const u32 delta = self->delta;
    const u32 base = holder->f0;
    const u32 offset = self->offset;
    const MemberCall_663 first = member_call_663(game, base, offset, delta);
    const u32 part = call_pointer(game, first.function, {first.object, delta, offset, first.function}).v0;
    const u32 second_delta = self->second_delta;
    const MemberCall_663 second = member_call_663(game, part, self->second_offset, second_delta);
    const u32 value = call_pointer(game, second.function, {second.object, part}, {amount}).v0;
    assign_bool_value(game, address_of(local_0), value);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Runs the member function at self+0x14/+0x18 on *holder, has the one at self+0x1C/+0x20 write a string from its answer,
// converts that string and assigns the result to `out`.
GT_FUNCTION(0x08BF2C58u, Class_08CCE2E8_get_bound_string, Void, (Game &game, Ptr<Object_08BF2C58> self, u32 out, Ptr<Object_08BF2C58_2> holder)) {
    GT_FRAME(0x20u);
    const u32 delta = self->f18;
    const u32 base = holder->f0;
    const u32 offset = self->offset;
    const MemberCall_663 first = member_call_663(game, base, offset, delta);
    const u32 part = call_pointer(game, first.function, {first.object, offset, base}).v0;
    const u32 second_delta = self->f20;
    const MemberCall_663 second = member_call_663(game, part, self->second_offset, second_delta);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, converted, 8u);
    call_pointer(game, second.function, {address_of(text), second.object, part});
    assign_string_value(game, address_of(converted), &text);
    if (out != address_of(converted)) gt_core_holder_reset(game, out, converted);
    gt_core_holder_destroy(game, &converted);
    release_string_663(game.rt, game.ctx, address_of(text), frame.at(0u));
}

// Inserts the 0x28-byte record `source` at `position` in a vector {begin, end, capacity}: appends in place when there is room
// and the position is the end, else 0x08BF5120 does it. Returns the address of the inserted element.
GT_FUNCTION(0x08BF5450u, append_vector_element_in_place, Word, (Game &game, Ptr<Object_08BE5A78> vector, Ptr<Object_089A0774> position, Ptr<Object_089A0774> source)) {
    GT_FRAME(0x10u);
    // The position as a byte offset (index * 0x28), kept because the storage may move.
    const u32 offset = (position - vector->begin) & ~7u;
    const Ptr<Object_089A0774> end = pointer_cast<Object_089A0774>(vector->end);
    const Ptr<Object_089A0774> capacity = pointer_cast<Object_089A0774>(vector->capacity);
    if (end == capacity || end != position) {
        insert_vector_element_with_reallocation(game, vector, position, source);
    } else if (end == 0u) {
        vector->end = 0x28u;
    } else {
        const u32 field_04 = source->f4[0u];
        const u32 field_0C = bits(source->fC);
        const u32 field_10 = bits(source->f10);
        const u32 field_08 = source->f4[1u];
        const u32 field_14 = bits(source->f14);
        const u32 field_18 = bits(source->f18);
        const u32 field_1C = bits(source->f1C);
        end->f4[0u] = field_04;
        end->f4[1u] = field_08;
        bits(end->fC) = field_0C;
        bits(end->f10) = field_10;
        bits(end->f14) = field_14;
        bits(end->f18) = field_18;
        bits(end->f1C) = field_1C;
        const u32 field_24 = bits(source->f24);
        const u32 field_20 = bits(source->f20);
        end->method_table = pointer_cast<Object_089A0774_0>(methods_08CCE6E0);  // vtable
        bits(end->f24) = field_24;
        bits(end->f20) = field_20;
        vector->end = vector->end + 0x28u;
    }
    return vector->begin + offset;
}

// Runs the member function at self+0x14/+0x18 on *holder, then the one at self+0x1C/+0x20 on its answer, makes a string of
// that, converts it and assigns the result to `out`.
GT_FUNCTION(0x08BF6B98u, Class_08CCE7F0_get_bound_string, Void, (Game &game, Ptr<Object_08BF6B98> self, u32 out, Ptr<Object_08BF6B98_2> holder)) {
    GT_FRAME(0x20u);
    const u32 delta = self->delta;
    const u32 base = holder->base;
    const u32 offset = self->offset;
    const MemberCall_663 first = member_call_663(game, base, offset, delta);
    const u32 part = call_pointer(game, first.function, {first.object, offset, base}).v0;
    const u32 second_delta = self->f20;
    const MemberCall_663 second = member_call_663(game, part, self->f1C, second_delta);
    const Ptr<u32> value = call_pointer(game, second.function, {second.object, second_delta, part}).v0;
    GT_LOCAL(Object_08B88F44, text, 4u);
    GT_LOCAL(u32, converted, 8u);
    String_copy(game, &text, value);
    assign_string_value(game, address_of(converted), pointer_cast<u32>(&text));
    if (out != address_of(converted)) gt_core_holder_reset(game, out, converted);
    gt_core_holder_destroy(game, &converted);
    release_string_663(game.rt, game.ctx, address_of(text), frame.at(0u));
}

} // namespace gt::game
