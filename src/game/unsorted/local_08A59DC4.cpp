// Functions that share the helpers of this file.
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
GT_FUNCTION(0x08A59DC4u, func_08A59DC4, Word, (Game &game, Ptr<Object_08A59D4C>, Ptr<Object_08A59DC4_1> holder, Ptr<Object_08A59DC4_2> out)) {
    Frame frame(game, 0x10u);
    Ptr<float> slot = holder->f1C;
    if (slot == 0u) {
        const Ptr<Object_08A59DC4_source> source = holder->f18;
        if (source == 0u) gt_core_null_object_check(game);
        slot = source->fC;
    }
    const Ptr<Object_08A59DC4_object> object = out->f0;
    if (object == 0u) return 0u;
    const Ptr<Object_08A59DC4_table> table = object->f0;
    const u32 method = table->f54;
    low_word_before(game, table);
    high_word_before(game, method);
    low_word_before(game, table);
    const GuestResult result = call_address(game, method, {object});
    *slot = result.f0;
    return result.v0;
}

// Asks 0x08AD39E4(self, key) for a table; when the index is inside its count (+0x10), returns 0x08AD393C(self, entry), else 0.
GT_FUNCTION(0x08AD3A8Cu, func_08AD3A8C, Word, (Game &game, Ptr<Object_08AD393C> self, u32 key, u32 index)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08AD3A8C_table> table = func_08AD39E4(game, self, key);
    if (table == 0u || static_cast<s32>(index) < 0 || index >= table->f10) return 0u;
    const u32 entry = table->f14[index];
    frame.close();
    return func_08AD393C(game, self, entry);
}

// For index 0 and 1 runs the object's virtual +0x28 with the index, then marks byte +8 of that 0x10-byte record with 0xFF.
GT_FUNCTION(0x08AD8294u, func_08AD8294, Word, (Game &game, Ptr<Object_08AD7CC0> object)) {
    Frame frame(game, 0x20u);
    u32 left = 0u;
    for (u32 index = 0u; index != 2u; ++index) {
        left = call_virtual(game, object, 0x28u, {object, index}).v0;
        object->f4[index].f4 = 0xFFu;
    }
    return left;
}

// Returns the address given by 0x08B21894 advanced by the halfword stored at it.
GT_FUNCTION(0x08B218A4u, func_08B218A4, Word, (Game &game, Ptr<Object_08B218A4> self)) {
    Frame frame(game, 0x10u);
    const Ptr<u16> base = func_08B21894(game, pointer_cast<Object_08B21894>(self));
    return base + *base;
}

// Calls 0x08B5DE48 and returns the address 0x08D726D8.
GT_FUNCTION(0x08B5DF1Cu, func_08B5DF1C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08B5DE48(game);
    return 0x08D726D8u;
}

// Fills `count` float slots from `out` on with the float at `source`.
GT_FUNCTION(0x08BA5290u, func_08BA5290, Void, (Game &game, Ptr<u32> out, u32 count, Ptr<u32> source)) {
    fill_floats(game, out, count, source);
}

// Fills `count` float slots from `out` on with the float at `source`.
GT_FUNCTION(0x08BA52E8u, func_08BA52E8, Void, (Game &game, Ptr<u32> out, u32 count, Ptr<u32> source)) {
    fill_floats(game, out, count, source);
}

// Fills `count` float slots from `out` on with the float at `source`.
GT_FUNCTION(0x08BEF150u, func_08BEF150, Void, (Game &game, Ptr<u32> out, u32 count, Ptr<u32> source)) {
    fill_floats(game, out, count, source);
}

} // namespace gt::game
