// Structured rewrites of functions from 08BD5C04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08BD5BEC with the entry registers, then while the word at *table_ref is non-null calls 0x08908EF0(table + 16 * i, owner)
// for each index below count, re-reading the table each time. v0 is the last callee's result, else the word at *table_ref.
GT_FUNCTION(0x08BD5C04u, apply_to_each_table_entry, Void, (Game &game, u32 owner, Ptr<Object_08BD5BEC_1> table_ref, u32 count)) {
    GT_FRAME(0x20u);
    func_08BD5BEC(game, owner, table_ref);
    const Ptr<Object_08908EF0> first = table_ref->first_entry;
    if (first == 0u) return;
    for (u32 index = 0u; index < count; ++index) {
        const Ptr<Object_08908EF0> table = table_ref->first_entry;
        func_08908EF0(game, table + index * 16u, owner);
    }
}

// Insertion step: the 8-byte pair at source_pair (key, value) goes into the table ending at table_end, whose pairs below it
// move up one slot while guest::strcmp(key, pair) is negative. flag's low byte is stored in the frame. v0 = last comparison.
GT_FUNCTION(0x08BDA4F0u, insert_pair_in_order, Void, (Game &game, Ptr<Object_08BDA4F0> table_end, Ptr<Object_08BDA4F0_1> source_pair, u32 flag)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    const Ptr<u8> key = source_pair->f0;
    const u32 value = source_pair->f4;
    local_0 = flag;
    Ptr<Object_08BDA4F0> hole = table_end;
    u32 pair = table_end - 8u;
    for (;;) {
        const Ptr<u8> current = word(game, pair);
        const u32 answer = gt_libc_strcmp(game, key, current);
        if (static_cast<s32>(answer) >= 0) break;
        const u32 moved_value = word(game, pair + 4u);
        hole->low = current;
        hole->high = moved_value;
        hole = pair;
        pair -= 8u;
    }
    hole->low = key;
    hole->high = value;
}

// If a1 is non-null: calls 0x08910D2C(object), then tail-calls 0x08B64654(object).
GT_FUNCTION(0x08BDBDA8u, Class_08CC57C8_destroy_and_delete_object, Void, (Game &game, u32, Ptr<Object_08910C84> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        clear_and_release_slots(game, object);
    }
    operator_delete(game, object);
}

// If a1 is non-null: calls 0x08913570(object), then tail-calls 0x08B64654(object).
GT_FUNCTION(0x08BDBEC4u, Class_08CC5810_delete_object, Void, (Game &game, Ptr<u32>, Ptr<Object_08911594_1> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        destroy_class_08cc5810_object(game, object);
    }
    operator_delete(game, object);
}

// Loads object from field +0xC of self; if non-null calls 0x08916AB8(object), then tail-calls 0x08B64654(object).
GT_FUNCTION(0x08BDBF9Cu, Class_08CC5890_delete_held_object, Void, (Game &game, Ptr<Object_08BDBF9C> self)) {
    const Ptr<Object_08916A50> object = self->held_object;
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        func_08916AB8(game, object);
    }
    operator_delete(game, object);
}

// Copies the 8-byte pairs [source, end) to destination onward; a non-null destination pair's second word has its count at +4 raised.
// Returns (v0 = v1) the destination after the last pair (a2 itself when the range is empty).
GT_FUNCTION(0x08BDC080u, copy_counted_pair_range, Void, (Game &game, Ptr<Object_08BDC080> source, u32 end, Ptr<Object_08BDC080_2> destination)) {
    while (source != end) {
        if (destination != 0u) {
            destination->f0 = source->f0;
            const u32 second = source->f4;
            destination->f4 = second;
            if (second != 0u) count_up(game, second + 4u);
        }
        ++source;
        ++destination;
    }
}

// Copies the 8-byte pairs [source, end) to destination onward; a null destination pair is skipped; a non-null second word has its
// count at +4 raised. Returns v0 = the destination after the last pair.
GT_FUNCTION(0x08BDC1D8u, copy_shared_pointer_range_2, Word, (Game &game, Ptr<Object_08BDC1D8> source, u32 end, Ptr<Object_08BDC1D8_2> destination)) {
    while (source != end) {
        if (destination != 0u) {
            destination->f0 = source->f0;
            const u32 second = source->f4;
            destination->f4 = second;
            if (second != 0u) count_up(game, second + 4u);
        }
        ++source;
        ++destination;
    }
    return destination;
}

// Adjustor thunk (this - 4): writes the three vtables into the object at a0 and returns 0x08CC5978 in v0 (and v1).
GT_FUNCTION(0x08BDD760u, Class_08CC6200_set_vtables, Word, (Game &game, Ptr<Object_089293E4> self)) {
    self->method_table = methods_08CBF428;
    self->secondary_method_table = methods_08CC5978;
    self->tertiary_method_table = methods_08CC2760;
    return methods_08CC5978;
}

} // namespace gt::game
