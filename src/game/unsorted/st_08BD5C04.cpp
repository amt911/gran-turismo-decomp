// Structured rewrites of functions from 08BD5C04 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08BD5C04u, func_08BD5C04, Void, (Game &game, u32 owner, u32 table_ref, u32 count)) {
    Frame frame(game, 0x20u);
    func_08BD5BEC(game, owner, table_ref);
    const u32 first = word(game, table_ref);
    if (first == 0u) return;
    for (u32 index = 0u; index < count; ++index) {
        const u32 table = word(game, table_ref);
        func_08908EF0(game, table + index * 16u, owner);
    }
}

// Insertion step: the 8-byte pair at source_pair (key, value) goes into the table ending at table_end, whose pairs below it
// move up one slot while guest::strcmp(key, pair) is negative. flag's low byte is stored in the frame. v0 = last comparison.
GT_FUNCTION(0x08BDA4F0u, func_08BDA4F0, Void, (Game &game, u32 table_end, u32 source_pair, u32 flag)) {
    Frame frame(game, 0x30u);
    const u32 key = word(game, source_pair);
    const u32 value = word(game, source_pair + 4u);
    put8(game, frame.at(0u), flag);
    u32 hole = table_end;
    u32 pair = table_end - 8u;
    for (;;) {
        const u32 current = word(game, pair);
        const u32 answer = gt_libc_strcmp(game, key, current);
        if (static_cast<s32>(answer) >= 0) break;
        const u32 moved_value = word(game, pair + 4u);
        put(game, hole, current);
        put(game, hole + 4u, moved_value);
        hole = pair;
        pair -= 8u;
    }
    put(game, hole, key);
    put(game, hole + 4u, value);
}

// If a1 is non-null: calls 0x08910D2C(object), then tail-calls 0x08B64654(object).
GT_FUNCTION(0x08BDBDA8u, func_08BDBDA8, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_08910D2C(game, object);
    }
    func_08B64654(game, object);
}

// If a1 is non-null: calls 0x08913570(object), then tail-calls 0x08B64654(object).
GT_FUNCTION(0x08BDBEC4u, func_08BDBEC4, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_08913570(game, object);
    }
    func_08B64654(game, object);
}

// Loads object from field +0xC of a0; if non-null calls 0x08916AB8(object), then tail-calls 0x08B64654(object).
GT_FUNCTION(0x08BDBF9Cu, func_08BDBF9C, Void, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_08916AB8(game, object);
    }
    func_08B64654(game, object);
}

// Copies the 8-byte pairs [source, end) to destination onward; a non-null destination pair's second word has its count at +4 raised.
// Returns (v0 = v1) the destination after the last pair (a2 itself when the range is empty).
GT_FUNCTION(0x08BDC080u, func_08BDC080, Void, (Game &game, u32 source, u32 end, u32 destination)) {
    while (source != end) {
        if (destination != 0u) {
            put(game, destination, word(game, source));
            const u32 second = word(game, source + 4u);
            put(game, destination + 4u, second);
            if (second != 0u) count_up(game, second + 4u);
        }
        source += 8u;
        destination += 8u;
    }
}

// Copies the 8-byte pairs [source, end) to destination onward; a null destination pair is skipped; a non-null second word has its
// count at +4 raised. Returns v0 = the destination after the last pair.
GT_FUNCTION(0x08BDC1D8u, func_08BDC1D8, Word, (Game &game, u32 source, u32 end, u32 destination)) {
    while (source != end) {
        if (destination != 0u) {
            put(game, destination, word(game, source));
            const u32 second = word(game, source + 4u);
            put(game, destination + 4u, second);
            if (second != 0u) count_up(game, second + 4u);
        }
        source += 8u;
        destination += 8u;
    }
    return destination;
}

// Adjustor thunk (this - 4): writes the three vtables into the object at a0 and returns 0x08CC5978 in v0 (and v1).
GT_FUNCTION(0x08BDD760u, func_08BDD760, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBF428u);
    put(game, self + 0x4u, 0x08CC5978u);
    put(game, self + 0xCu, 0x08CC2760u);
    return 0x08CC5978u;
}

} // namespace gt::game
