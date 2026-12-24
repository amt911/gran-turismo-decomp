// Structured rewrites of functions from 08BD5C04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BD5C04 {

using namespace gt::game::structured;

// Calls 0x08BD5BEC with the entry registers, then while the word at *table_ref is non-null calls 0x08908EF0(table + 16 * i, owner)
// for each index below count, re-reading the table each time. v0 is the last callee's result, else the word at *table_ref.
void func_08BD5C04(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 table_ref = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08BD5BECu, {owner, table_ref, count});
    const u32 first = word(rt, table_ref);
    give(ctx, first);
    if (first == 0u) return;
    for (u32 index = 0u; index < count; ++index) {
        const u32 table = word(rt, table_ref);
        call(rt, ctx, 0x08908EF0u, {table + index * 16u, owner});
    }
}

// Insertion step: the 8-byte pair at source_pair (key, value) goes into the table ending at table_end, whose pairs below it
// move up one slot while guest::strcmp(key, pair) is negative. flag's low byte is stored in the frame. v0 = last comparison.
void func_08BDA4F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 table_end = argument(ctx, 0);
    const u32 source_pair = argument(ctx, 1);
    const u32 flag = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 key = word(rt, source_pair);
    const u32 value = word(rt, source_pair + 4u);
    put8(rt, frame.at(0u), flag);
    u32 hole = table_end;
    u32 pair = table_end - 8u;
    for (;;) {
        const u32 current = word(rt, pair);
        call(rt, ctx, 0x08B35FD8u, {key, current});
        if (static_cast<s32>(given(ctx)) >= 0) break;
        const u32 moved_value = word(rt, pair + 4u);
        put(rt, hole, current);
        put(rt, hole + 4u, moved_value);
        hole = pair;
        pair -= 8u;
    }
    put(rt, hole, key);
    put(rt, hole + 4u, value);
}

// If a1 is non-null: calls 0x08910D2C(object), then tail-calls 0x08B64654(object).
void func_08BDBDA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08910D2Cu, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// If a1 is non-null: calls 0x08913570(object), then tail-calls 0x08B64654(object).
void func_08BDBEC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08913570u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Loads object from field +0xC of a0; if non-null calls 0x08916AB8(object), then tail-calls 0x08B64654(object).
void func_08BDBF9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08916AB8u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Copies the 8-byte pairs [source, end) to destination onward; a non-null destination pair's second word has its count at +4 raised.
// Returns (v0 = v1) the destination after the last pair (a2 itself when the range is empty).
void func_08BDC080(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    while (source != end) {
        if (destination != 0u) {
            put(rt, destination, word(rt, source));
            const u32 second = word(rt, source + 4u);
            put(rt, destination + 4u, second);
            if (second != 0u) count_up(rt, ctx, second + 4u);
        }
        source += 8u;
        destination += 8u;
    }
    give_pair(ctx, destination, destination);
}

// Copies the 8-byte pairs [source, end) to destination onward; a null destination pair is skipped; a non-null second word has its
// count at +4 raised. Returns v0 = the destination after the last pair.
void func_08BDC1D8(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    while (source != end) {
        if (destination != 0u) {
            put(rt, destination, word(rt, source));
            const u32 second = word(rt, source + 4u);
            put(rt, destination + 4u, second);
            if (second != 0u) count_up(rt, ctx, second + 4u);
        }
        source += 8u;
        destination += 8u;
    }
    give(ctx, destination);
}

// Adjustor thunk (this - 4): writes the three vtables into the object at a0 and returns 0x08CC5978 in v0 (and v1).
void func_08BDD760(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self, 0x08CBF428u);
    put(rt, self + 0x4u, 0x08CC5978u);
    put(rt, self + 0xCu, 0x08CC2760u);
    give_pair(ctx, 0x08CC5978u, 0x08CC2760u);
}

} // namespace st_08BD5C04
} // namespace gt::game

GT_DECOMP(0x08BD5C04u, gt::game::st_08BD5C04::func_08BD5C04, gt::ReturnKind::Word);
GT_DECOMP(0x08BDA4F0u, gt::game::st_08BD5C04::func_08BDA4F0, gt::ReturnKind::Word);
GT_DECOMP(0x08BDBDA8u, gt::game::st_08BD5C04::func_08BDBDA8, gt::ReturnKind::Word);
GT_DECOMP(0x08BDBEC4u, gt::game::st_08BD5C04::func_08BDBEC4, gt::ReturnKind::Word);
GT_DECOMP(0x08BDBF9Cu, gt::game::st_08BD5C04::func_08BDBF9C, gt::ReturnKind::Word);
GT_DECOMP(0x08BDC080u, gt::game::st_08BD5C04::func_08BDC080, gt::ReturnKind::Word);
GT_DECOMP(0x08BDC1D8u, gt::game::st_08BD5C04::func_08BDC1D8, gt::ReturnKind::Word);
GT_DECOMP(0x08BDD760u, gt::game::st_08BD5C04::func_08BDD760, gt::ReturnKind::Word);
