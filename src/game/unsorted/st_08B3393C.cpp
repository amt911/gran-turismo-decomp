// Structured rewrites of functions from 08B3393C on, in address order (each was a register-style body before; same address, same behaviour).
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

// Calls 0x08B338EC(0, 0xFFFF).
void func_08B3393C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B338ECu, {0u, 0xFFFFu});
}

// Retries 0x08B33D3C(a0, a1, a2) while the 64-bit value of 0x08B33B30(a0, a1) stays the same. Returns the step's result, a
// negative answer of 0x08B33B30, or 0x80020130 when that value changed.
void func_08B33E50(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 option = argument(ctx, 1);
    const u32 request = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u64 initial = call_wide(rt, ctx, 0x08B33B30u, {object, option, 0u, 0u, 1u});
    const u32 low = static_cast<u32>(initial);
    const u32 high = static_cast<u32>(initial >> 32);
    if (signed_of(high) < 0) return;
    for (;;) {
        const u32 before = call(rt, ctx, 0x08B2DDE8u);
        const u32 step = call(rt, ctx, 0x08B33D3Cu, {object, option, request});
        const u32 after = call(rt, ctx, 0x08B2DDE8u);
        if (signed_of(step) < 0 || (before == after && call(rt, ctx, 0x08B2DE00u, {object}) == 0u)) {
            give(ctx, step);
            return;
        }
        // The second argument is not set again here: it is whatever the calls above left in that register.
        const u64 current = call_wide(rt, ctx, 0x08B33B30u, {object, argument(ctx, 1), low, high, 0u});
        const u32 current_low = static_cast<u32>(current);
        const u32 current_high = static_cast<u32>(current >> 32);
        if (signed_of(current_high) < 0) return;
        if (current_low != low || current_high != high) {
            give(ctx, 0x80020130u);
            return;
        }
    }
}

// Calls 0x08B34158(1, 0xFFFF).
void func_08B34190(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B34158u, {1u, 0xFFFFu});
}

// Returns the 64-bit product of three words of the record filled by 0x08B3433C, or -1 when it fails.
void func_08B343D0(Runtime &rt, AllegrexContext &ctx) {
    give_record_product_860(rt, ctx);
}

// Returns the 64-bit product of three words of the record filled by 0x08B3433C, or -1 when it fails.
void func_08B34430(Runtime &rt, AllegrexContext &ctx) {
    give_record_product_860(rt, ctx);
}

// Counts uses of `object` under the key 0x08B2E6DC gives (key +0x18, count +0x20); returns 1 if the key was new or the same.
// With the flag (a1 byte) it gets a value from 0x08B2E0B0, kept at +0x1C while +0x24 < 0, or passed to 0x08B2E0A4 on a mismatch.
void func_08B34890(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const bool flag = (argument(ctx, 1) & 0xFFu) != 0u;
    GuestFrame frame(ctx, 0x20u);
    u32 extra = 0xFFFFFFFFu;
    const u32 key = call(rt, ctx, 0x08B2E6DCu, {object});
    if (flag) extra = call(rt, ctx, 0x08B2E0B0u);
    const u32 state = call(rt, ctx, 0x08C7A888u);
    const u32 count = word(rt, object + 0x20u);
    bool matched = false;
    if (count == 0u) {
        put(rt, object + 0x18u, key);
        put(rt, object + 0x20u, 1u);
        matched = true;
    } else if (key == word(rt, object + 0x18u)) {
        put(rt, object + 0x20u, count + 1u);
        matched = true;
    }
    if (flag && matched && s32_at(rt, object + 0x24u) < 0) {
        put(rt, object + 0x24u, count);
        put(rt, object + 0x1Cu, extra);
    }
    call(rt, ctx, 0x08C7A8A8u, {state});
    const u32 answer = matched ? 1u : 0u;
    give(ctx, answer);
    if (flag && !matched) {
        call(rt, ctx, 0x08B2E0A4u, {extra});
        give(ctx, answer);
    }
}

// 0x08B34890 on `object` with the flag clear.
void func_08B349A8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B34890u, {argument(ctx, 0), 0u});
}

// Calls 0x08B3553C(1, 0xFFFF).
void func_08B35580(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B3553Cu, {1u, 0xFFFFu});
}

// Calls 0x08B3553C(0, 0xFFFF).
void func_08B3558C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B3553Cu, {0u, 0xFFFFu});
}

// Builds the state graph of the term at node+4 between the states `from` and `to` (a1 = node, a0 = builder), by the term's
// kind: label, sequence, either, repeat, marked group or empty edge. 0x08B37B34 makes a state, 0x08B380C4 adds an edge.
void func_08B38160(Runtime &rt, AllegrexContext &ctx) {
    const u32 builder = argument(ctx, 0);
    const u32 node = argument(ctx, 1);
    const u32 from = argument(ctx, 2);
    const u32 to = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 term = word(rt, node + 4u);
    const u32 empty_label = 0x08D694D4u;
    switch (u16_at(rt, term + 8u)) {
    case 0:
        call(rt, ctx, 0x08B380C4u, {builder, from, to, term + 0xCu});
        break;
    case 1: {
        const u32 middle = call(rt, ctx, 0x08B37B34u, {builder});
        call(rt, ctx, 0x08B38160u, {builder, word(rt, node + 4u) + 0x14u, from, middle});
        call(rt, ctx, 0x08B38160u, {builder, word(rt, node + 4u) + 0x1Cu, middle, to});
        break;
    }
    case 2:
        call(rt, ctx, 0x08B38160u, {builder, term + 0x14u, from, to});
        call(rt, ctx, 0x08B38160u, {builder, word(rt, node + 4u) + 0x1Cu, from, to});
        break;
    case 3: {
        const u32 entry = call(rt, ctx, 0x08B37B34u, {builder});
        const u32 exit = call(rt, ctx, 0x08B37B34u, {builder});
        call(rt, ctx, 0x08B380C4u, {builder, from, entry, empty_label});
        call(rt, ctx, 0x08B38160u, {builder, word(rt, node + 4u) + 0x14u, entry, exit});
        call(rt, ctx, 0x08B380C4u, {builder, exit, entry, empty_label});
        call(rt, ctx, 0x08B380C4u, {builder, entry, to, empty_label});
        break;
    }
    case 4: {
        const u32 tag = u16_at(rt, term + 0xAu);
        const u32 entry = call(rt, ctx, 0x08B37B34u, {builder});
        const u32 exit = call(rt, ctx, 0x08B37B34u, {builder});
        add_marker_edge_860(rt, ctx, frame.at(8u), 2u, tag, builder, from, entry);
        call(rt, ctx, 0x08B38160u, {builder, word(rt, node + 4u) + 0x14u, entry, exit});
        add_marker_edge_860(rt, ctx, frame.at(0u), 3u, tag, builder, exit, to);
        break;
    }
    case 5:
        call(rt, ctx, 0x08B380C4u, {builder, from, to, empty_label});
        break;
    default:
        give(ctx, 0u);
        break;
    }
}

// Calls 0x08B3883C(0, 0xFFFF).
void func_08B388BC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B3883Cu, {0u, 0xFFFFu});
}

// Calls 0x08B3883C(1, 0xFFFF).
void func_08B388C8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B3883Cu, {1u, 0xFFFFu});
}

} // namespace st_08B3393C
} // namespace gt::game

GT_DECOMP(0x08B3393Cu, gt::game::st_08B3393C::func_08B3393C, gt::ReturnKind::Word);
GT_DECOMP(0x08B33E50u, gt::game::st_08B3393C::func_08B33E50, gt::ReturnKind::Word);
GT_DECOMP(0x08B34190u, gt::game::st_08B3393C::func_08B34190, gt::ReturnKind::Word);
GT_DECOMP(0x08B343D0u, gt::game::st_08B3393C::func_08B343D0, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B34430u, gt::game::st_08B3393C::func_08B34430, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B34890u, gt::game::st_08B3393C::func_08B34890, gt::ReturnKind::Word);
GT_DECOMP(0x08B349A8u, gt::game::st_08B3393C::func_08B349A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B35580u, gt::game::st_08B3393C::func_08B35580, gt::ReturnKind::Word);
GT_DECOMP(0x08B3558Cu, gt::game::st_08B3393C::func_08B3558C, gt::ReturnKind::Word);
GT_DECOMP(0x08B38160u, gt::game::st_08B3393C::func_08B38160, gt::ReturnKind::Word);
GT_DECOMP(0x08B388BCu, gt::game::st_08B3393C::func_08B388BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B388C8u, gt::game::st_08B3393C::func_08B388C8, gt::ReturnKind::Word);
