// Structured rewrites of functions from 08B3393C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B3393C {

using namespace gt::game::structured;

namespace {

// The 64-bit product (wrapping) of the words at +8, +0xC and +4 of the record 0x08B3433C fills, or -1 when that call fails.
static void give_record_product_860(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    u64 product = ~u64{0};
    if (signed_of(call(rt, ctx, 0x08B3433Cu, {frame.at(0u)})) >= 0) {
        product = static_cast<u64>(word(rt, frame.at(8u))) * word(rt, frame.at(0xCu)) * word(rt, frame.at(4u));
    }
    give_pair(ctx, static_cast<u32>(product), static_cast<u32>(product >> 32));
}

// Adds the edge from -> to labelled with a temporary marker (kind, tag): builds the counted 12-byte marker, hands the
// {vtable, marker} pair at `label` to 0x08B380C4 and drops the temporary's reference.
static void add_marker_edge_860(Runtime &rt, AllegrexContext &ctx, u32 label, u32 kind, u32 tag, u32 builder, u32 from,
                                u32 to) {
    const u32 marker = call(rt, ctx, 0x08B62344u, {0xCu});
    put(rt, marker, 0x08CD93B0u);
    put(rt, marker + 4u, 0u);
    put16(rt, marker + 8u, kind);
    put16(rt, marker + 0xAu, tag);
    put(rt, label, 0x08CDA8F8u);
    put(rt, label + 4u, marker);
    put(rt, marker + 4u, word(rt, marker + 4u) + 1u);
    put(rt, label, 0x08CDA8E8u);
    call(rt, ctx, 0x08B380C4u, {builder, from, to, label});
    const u32 held = word(rt, label + 4u);
    put(rt, label, 0x08CDA8F8u);
    if (held != 0u) {
        const u32 references = word(rt, held + 4u) - 1u;
        put(rt, held + 4u, references);
        give(ctx, references);
        if (references == 0u) call_virtual(rt, ctx, held, 4u, {held});
    }
}

} // namespace

// Returns the 64-bit product of three words of the record filled by 0x08B3433C, or -1 when it fails.
void func_08B343D0(Runtime &rt, AllegrexContext &ctx) {
    give_record_product_860(rt, ctx);
}

// Returns the 64-bit product of three words of the record filled by 0x08B3433C, or -1 when it fails.
void func_08B34430(Runtime &rt, AllegrexContext &ctx) {
    give_record_product_860(rt, ctx);
}

} // namespace st_08B3393C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B3393C;

// Calls 0x08B338EC(0, 0xFFFF).
GT_FUNCTION(0x08B3393Cu, func_08B3393C, Void, (Game &game)) {
    func_08B338EC(game, 0u, 0xFFFFu);
}

// Retries 0x08B33D3C(a0, a1, a2) while the 64-bit value of 0x08B33B30(a0, a1) stays the same. Returns the step's result, a
// negative answer of 0x08B33B30, or 0x80020130 when that value changed.
GT_FUNCTION(0x08B33E50u, func_08B33E50, Word, (Game &game, u32 object, u32 option, u32 request)) {
    Frame frame(game, 0x20u);
    const u64 initial = func_08B33B30(game, object, option, 0u, 0u, 1u);
    const u32 low = static_cast<u32>(initial);
    const u32 high = static_cast<u32>(initial >> 32);
    if (signed_of(high) < 0) return static_cast<u32>(initial);
    for (;;) {
        const u32 before = func_08B2DDE8(game);
        const u32 step = func_08B33D3C(game, object, option, request);
        const u32 after = func_08B2DDE8(game);
        if (signed_of(step) < 0 || (before == after && func_08B2DE00(game) == 0u)) {
            return step;
        }
        // The second argument is not set again here: it is whatever the calls above left in that register.
        const u64 current = func_08B33B30(game, object, option, low, high, 0u);
        const u32 current_low = static_cast<u32>(current);
        const u32 current_high = static_cast<u32>(current >> 32);
        if (signed_of(current_high) < 0) return static_cast<u32>(current);
        if (current_low != low || current_high != high) {
            return 0x80020130u;
        }
    }
}

// Calls 0x08B34158(1, 0xFFFF).
GT_FUNCTION(0x08B34190u, func_08B34190, Word, (Game &game)) {
    return func_08B34158(game, 1u, 0xFFFFu);
}

// Counts uses of `object` under the key 0x08B2E6DC gives (key +0x18, count +0x20); returns 1 if the key was new or the same.
// With the flag (a1 byte) it gets a value from 0x08B2E0B0, kept at +0x1C while +0x24 < 0, or passed to 0x08B2E0A4 on a mismatch.
GT_FUNCTION(0x08B34890u, func_08B34890, Word, (Game &game, u32 object, u32 a1)) {
    const bool flag = (a1 & 0xFFu) != 0u;
    Frame frame(game, 0x20u);
    u32 extra = 0xFFFFFFFFu;
    const u32 key = func_08B2E6DC(game);
    if (flag) extra = func_08B2E0B0(game);
    const u32 state = call_address(game, 0x08C7A888u, {}).v0;
    const u32 count = word(game, object + 0x20u);
    bool matched = false;
    if (count == 0u) {
        put(game, object + 0x18u, key);
        put(game, object + 0x20u, 1u);
        matched = true;
    } else if (key == word(game, object + 0x18u)) {
        put(game, object + 0x20u, count + 1u);
        matched = true;
    }
    if (flag && matched && s32_at(game, object + 0x24u) < 0) {
        put(game, object + 0x24u, count);
        put(game, object + 0x1Cu, extra);
    }
    call_address(game, 0x08C7A8A8u, {state});
    const u32 answer = matched ? 1u : 0u;
    if (flag && !matched) {
        func_08B2E0A4(game, extra);
        return answer;
    }
    return answer;
}

// 0x08B34890 on `object` with the flag clear.
GT_FUNCTION(0x08B349A8u, func_08B349A8, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    func_08B34890(game, a0, 0u);
}

// Calls 0x08B3553C(1, 0xFFFF).
GT_FUNCTION(0x08B35580u, func_08B35580, Word, (Game &game)) {
    return func_08B3553C(game, 1u, 0xFFFFu);
}

// Calls 0x08B3553C(0, 0xFFFF).
GT_FUNCTION(0x08B3558Cu, func_08B3558C, Word, (Game &game)) {
    return func_08B3553C(game, 0u, 0xFFFFu);
}

// Builds the state graph of the term at node+4 between the states `from` and `to` (a1 = node, a0 = builder), by the term's
// kind: label, sequence, either, repeat, marked group or empty edge. 0x08B37B34 makes a state, 0x08B380C4 adds an edge.
GT_FUNCTION(0x08B38160u, func_08B38160, Void, (Game &game, u32 builder, u32 node, u32 from, u32 to)) {
    Frame frame(game, 0x40u);
    const u32 term = word(game, node + 4u);
    const u32 empty_label = 0x08D694D4u;
    switch (u16_at(game, term + 8u)) {
    case 0:
        func_08B380C4(game, builder, from, to, term + 0xCu);
        break;
    case 1: {
        const u32 middle = func_08B37B34(game, builder);
        func_08B38160(game, builder, word(game, node + 4u) + 0x14u, from, middle);
        func_08B38160(game, builder, word(game, node + 4u) + 0x1Cu, middle, to);
        break;
    }
    case 2:
        func_08B38160(game, builder, term + 0x14u, from, to);
        func_08B38160(game, builder, word(game, node + 4u) + 0x1Cu, from, to);
        break;
    case 3: {
        const u32 entry = func_08B37B34(game, builder);
        const u32 exit = func_08B37B34(game, builder);
        func_08B380C4(game, builder, from, entry, empty_label);
        func_08B38160(game, builder, word(game, node + 4u) + 0x14u, entry, exit);
        func_08B380C4(game, builder, exit, entry, empty_label);
        func_08B380C4(game, builder, entry, to, empty_label);
        break;
    }
    case 4: {
        const u32 tag = u16_at(game, term + 0xAu);
        const u32 entry = func_08B37B34(game, builder);
        const u32 exit = func_08B37B34(game, builder);
        add_marker_edge_860(game.rt, game.ctx, frame.at(8u), 2u, tag, builder, from, entry);
        func_08B38160(game, builder, word(game, node + 4u) + 0x14u, entry, exit);
        add_marker_edge_860(game.rt, game.ctx, frame.at(0u), 3u, tag, builder, exit, to);
        break;
    }
    case 5:
        func_08B380C4(game, builder, from, to, empty_label);
        break;
    default:
        break;
    }
}

// Calls 0x08B3883C(0, 0xFFFF).
GT_FUNCTION(0x08B388BCu, func_08B388BC, Word, (Game &game)) {
    return func_08B3883C(game, 0u, 0xFFFFu);
}

// Calls 0x08B3883C(1, 0xFFFF).
GT_FUNCTION(0x08B388C8u, func_08B388C8, Word, (Game &game)) {
    return func_08B3883C(game, 1u, 0xFFFFu);
}

} // namespace gt::game

GT_DECOMP(0x08B343D0u, gt::game::st_08B3393C::func_08B343D0, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B34430u, gt::game::st_08B3393C::func_08B34430, gt::ReturnKind::DoubleWord);
