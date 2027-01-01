// Functions that share the helpers of this file.
#include "gt/globals/08D72.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08B2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Writes the float at `source` into each of the `count` slots from `out` on; a slot at address 0 is left alone.
static void fill_floats(Game &game, u32 out, u32 count, u32 source) {
    if (count == 0u) return;
    u32 index = 0u;
    do {
        if (out != 0u) put(game, out, word(game, source));
        ++index;
        out += 4u;
    } while (index != count);
}

} // namespace

// The slot is holder's float slot at +0x1C, or +0xC of the object at holder+0x18. When *out is non-null, the float result of
// its virtual +0x54 is stored in the slot. Returns what that call leaves, or 0.
GT_FUNCTION(0x08A59DC4u, stFloat_set_value, Word, (Game &game, Ptr<stFloat>, Ptr<Object_08A59DC4_1> holder, Ptr<Object_08A59DC4_2> out)) {
    GT_FRAME(0x10u);
    Ptr<float> slot = holder->f1C;
    if (slot == 0u) {
        const Ptr<Object_08A59DC4_source> source = holder->source;
        if (source == 0u) gt_core_null_object_check(game);
        slot = source->fC;
    }
    const Ptr<Object_08A59DC4_object> object = out->f0;
    if (object == 0u) return 0u;
    const Ptr<Object_08A59DC4_table> table = object->method_table;
    const u32 method = table->method;
    low_word_before(game, table);
    high_word_before(game, method);
    low_word_before(game, table);
    const GuestResult result = call_address(game, method, {object});
    *slot = result.f0;
    return result.v0;
}

// Asks 0x08AD39E4(self, key) for a table; when the index is inside its count (+0x10), returns 0x08AD393C(self, entry), else 0.
GT_FUNCTION(0x08AD3A8Cu, get_record_from_table, Word, (Game &game, Ptr<Object_08AD393C> self, u32 key, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AD3A8C_table> table = get_table_word_by_index(game, self, key);
    if (table == 0u || static_cast<s32>(index) < 0 || index >= table->count) return 0u;
    const u32 entry = table->entries[index];
    frame.close();
    return get_record_by_index(game, self, entry);
}

// For index 0 and 1 runs the object's virtual +0x28 with the index, then marks byte +8 of that 0x10-byte record with 0xFF.
GT_FUNCTION(0x08AD8294u, Class_08CD6FC8_reset_both_records, Word, (Game &game, Ptr<Object_08AD7CC0> object)) {
    GT_FRAME(0x20u);
    u32 left = 0u;
    for (u32 index = 0u; index != 2u; ++index) {
        left = call_virtual(game, object, 0x28u, {object, index}).v0;
        object->records[index].f4 = 0xFFu;
    }
    return left;
}

// Returns the address given by 0x08B21894 advanced by the halfword stored at it.
GT_FUNCTION(0x08B218A4u, get_end_of_sized_block, Word, (Game &game, Ptr<Object_08B218A4> self)) {
    GT_FRAME(0x10u);
    const Ptr<u16> base = func_08B21894(game, pointer_cast<Object_08B21894>(self));
    return base + *base;
}

// Calls 0x08B5DE48 and returns the address 0x08D726D8.
GT_FUNCTION(0x08B5DF1Cu, get_once_initialized_object, Word, (Game &game)) {
    GT_FRAME(0x10u);
    run_once_initialization(game);
    return &g_once_initialized_object;
}

// Fills `count` float slots from `out` on with the float at `source`.
GT_FUNCTION(0x08BA5290u, fill_float_slots, Void, (Game &game, Ptr<u32> out, u32 count, Ptr<u32> source)) {
    fill_floats(game, out, count, source);
}

// Fills `count` float slots from `out` on with the float at `source`.
GT_FUNCTION(0x08BA52E8u, fill_float_slots_2, Void, (Game &game, Ptr<u32> out, u32 count, Ptr<u32> source)) {
    fill_floats(game, out, count, source);
}

// Fills `count` float slots from `out` on with the float at `source`.
GT_FUNCTION(0x08BEF150u, fill_floats_2, Void, (Game &game, Ptr<u32> out, u32 count, Ptr<u32> source)) {
    fill_floats(game, out, count, source);
}

} // namespace gt::game
