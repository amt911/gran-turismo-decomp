// Structured rewrites of functions from 08ABFBBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD6.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABFBBC {

using namespace gt::game::structured;

namespace {

// Destroys the array of 0x2C-byte elements held at owner+0x38 (count in the word before it), last element first, frees it
// and clears the field. With bit 0 of the half at owner+0x3E set the field is only cleared.
static void destroy_elements_828(Runtime &rt, AllegrexContext &ctx, u32 owner) {
    const u32 elements = word(rt, owner + 0x38u);
    if (elements == 0u) return;
    if ((u16_at(rt, owner + 0x3Eu) & 1u) == 0u) {
        u32 element = elements + word(rt, elements - 4u) * 0x2Cu;
        if (elements != element) {
            do {
                element -= 0x2Cu;
                call_virtual(rt, ctx, element, 0u, {element});
            } while (word(rt, owner + 0x38u) != element);
        }
        call(rt, ctx, 0x08B61FC0u, {element - 4u});
    }
    put(rt, owner + 0x38u, 0u);
}

} // namespace

} // namespace st_08ABFBBC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ABFBBC;

// Passes the object's field at +0x58 to 0x08B2235C when it is not null. self = object.
GT_FUNCTION(0x08ABFBBCu, remove_node_from_member, Word, (Game &game, Ptr<Object_08ABFBBC> self, Ptr<Object_0892B9DC> a1)) {
    const Ptr<Object_0892B9DC_1> field_58 = self->member;
    if (field_58 != 0u) return remove_object_node_locked(game, field_58, a1);
    return field_58;
}

// Calls 0x08AC0880(a0, two zeroed words on the stack, block).
GT_FUNCTION(0x08AC08D4u, forward_with_zeroed_record, Void, (Game &game, u32 a0, Ptr<Object_08AC0880_2> block)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    forward_with_global_object(game, a0, frame.at(0u), block);
}

// 0x08AC0AC4(1, 0xFFFF).
GT_FUNCTION(0x08AC0B08u, func_08AC0B08, Void, (Game &game)) {
    construct_or_destroy_static_object_2(game, 1u, 0xFFFFu);
}

// 0x08AC0AC4(0, 0xFFFF).
GT_FUNCTION(0x08AC0B14u, func_08AC0B14, Void, (Game &game)) {
    construct_or_destroy_static_object_2(game, 0u, 0xFFFFu);
}

// Calls 0x08AC1060 with `object`, `argument`, four zeroed words, a copy of the 8 bytes at `source` and the low byte of `flags`,
// all records on the stack.
GT_FUNCTION(0x08AC1264u, forward_with_zeros_and_pair, Word, (Game &game, Ptr<Object_08AC0248_1> object, u32 argument, Ptr<Object_08AC1264_2> source, u32 flags)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32[2], local_0, 0u);
    GT_LOCAL(Object_08AC0880_2, local_8, 8u);
    const u32 flag = flags & 0xFFu;
    const u32 low = source->low;
    const u32 high = source->f4;
    local_8.lower_first = low;
    local_8.lower_second = high;
    local_0[0] = 0u;
    local_0[1] = 0u;
    local_8.upper_first = 0u;
    local_8.upper_second = 0u;
    return func_08AC1060(game, object, argument, address_of(local_0[0]), &local_8, flag);
}

// Destructor of the object in a0: destroys its element array and the member at +4, then continues in the base release 0x08B64654.
GT_FUNCTION(0x08AC1364u, Class_08CD6530_destroy_and_free, Void, (Game &game, Ptr<Object_0887D38C> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08C3C850_vtable>(methods_08CD6530);
        destroy_elements_828(game.rt, game.ctx, self);
        self->entry_count = 0u;
        func_08AC2680(game, address_of(self->f4.f0));
        self->method_table = pointer_cast<Object_08C3C850_vtable>(methods_08CD6578);
    }
    operator_delete(game, self);
}

// Clears the word at +0x40 of a0, then calls virtual +0x24 on each of the (half +0x3C) 0x2C-byte records at +0x38 and sets
// bit 1 of a record's word +0x20 when its word +8 is not zero.
GT_FUNCTION(0x08AC1654u, Class_08CD6530_refresh_all_entries, Word, (Game &game, Ptr<Object_0887D38C> self)) {
    GT_FRAME(0x10u);
    const u32 count = self->entry_count;
    self->accumulator = 0u;
    if (count != 0u) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            const u32 object = self->entry_table + offset;
            call_virtual(game, object, 0x24u, {object});
            ++index;
            const Ptr<Object_08AC1654_record> record = self->entry_table + offset;
            offset += 0x2Cu;
            if (record->f8 != 0u) record->flags |= 2u;
        } while (index < u32(self->entry_count));
    }
    return 0u;
}

// Reads the "TRGT" records of the block in a2 (offset of the first at half +0, count at half +2, size at byte +6 of each)
// into the two words at a1: for keys 0 and 1 of a record, the value 0x08AC2900 gives when 0x08AC2864 is not negative.
GT_FUNCTION(0x08AC1934u, read_target_records, Void, (Game &game, Ptr<Object_0887D38C>, Ptr<Object_08AC1934_1> out, Ptr<Object_08AC1934_2> block)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, second_key, 0u);
    GT_LOCAL(u32, first_key, 4u);
    GT_LOCAL(Object_08AC2730_1, reader, 8u);
    GT_LOCAL(Object_08AC2900, value, 0xCu);
    out->f0 = 0u;
    out->f4 = 0u;
    const u32 first = block->f0;
    const u32 count = block->count;
    if (count == 0u) {
        return;
    }
    u32 record = block + first;
    s32 index = 0;
    do {
        func_08AC26A4(game, pointer_cast<Object_08AC26A4>(&reader), record);
        const u32 kind = func_08AC2690(game, pointer_cast<Object_08AC2690>(&reader));
        ++index;
        if (kind == 0x54524754u) {  // "TRGT"
            func_08AC26D4(game, pointer_cast<Object_08AC26D4>(&value), 0u);
            lookup_variable_stride_entry(game, address_of(first_key), &reader, 0u);
            value.f0 = first_key;
            func_08AC26DC(game);
            if (signed_of(func_08AC2864(game, pointer_cast<Object_08AC2864>(&value))) >= 0) out->f0 = func_08AC2900(game, &value);
            lookup_variable_stride_entry(game, address_of(second_key), &reader, 1u);
            value.f0 = second_key;
            func_08AC26DC(game);
            if (signed_of(func_08AC2864(game, pointer_cast<Object_08AC2864>(&value))) >= 0) out->f4 = func_08AC2900(game, &value);
            func_08AC26DC(game);
        }
        const u32 size = u8_at(game, record + 6u);
        record += size;
        func_08AC26B4(game);
    } while (index < signed_of(block->count));
}

// Tears down the object in a0: destroys its element array and the member at +4 and leaves it with the base vtable.
GT_FUNCTION(0x08AC1FE0u, destroy_elements_and_member, Word, (Game &game, Ptr<Object_08AC1FE0> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD6530;
    destroy_elements_828(game.rt, game.ctx, self);
    self->f3C = 0u;
    func_08AC2680(game, address_of(self->f4));
    self->method_table = methods_08CD6578;
    return methods_08CD6578;
}

// Virtual +0x1C of `object` with `value` passed on as 16.16 fixed point.
GT_FUNCTION(0x08AC2520u, Class_08CD65F0_call_virtual_with_fixed_point, Word, (Game &game, Ptr<Object_08AC2520> object, u32 argument, float value)) {
    const float scaled = value * 65536.0f;
    const Ptr<Object_08AC2520_table> table = object->method_table;
    const u32 fixed = static_cast<u32>(gt::trunc_word(scaled));
    low_word_before(game, table);
    return call_address(game, table->method, {object, argument, fixed}).v0;
}

// 1 when the pointer at self is not null and the word at +4 of its target is not zero, else 0.
GT_FUNCTION(0x08AC2894u, has_nonzero_target_word, Word, (Game &game, Ptr<Object_08AC2894> self)) {
    const Ptr<Object_08AC2894_object> object = self->f0;
    return object != 0u && object->target_word != 0u ? 1u : 0u;
}

// The float at +4 of the object the pointer at self refers to, or 0 when that pointer is null.
GT_FUNCTION(0x08AC28E8u, func_08AC28E8, Float, (Game &game, Ptr<Object_08AC28E8> self)) {
    const Ptr<Object_08AC28E8_object> object = self->f0;
    return object != 0u ? float(object->f4) : 0.0f;
}

} // namespace gt::game
