// Structured rewrites of functions from 08B3393C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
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
    put(rt, marker, methods_08CD93B0);
    put(rt, marker + 4u, 0u);
    put16(rt, marker + 8u, kind);
    put16(rt, marker + 0xAu, tag);
    put(rt, label, methods_08CDA8F8);
    put(rt, label + 4u, marker);
    put(rt, marker + 4u, word(rt, marker + 4u) + 1u);
    put(rt, label, methods_08CDA8E8);
    call(rt, ctx, 0x08B380C4u, {builder, from, to, label});
    const u32 held = word(rt, label + 4u);
    put(rt, label, methods_08CDA8F8);
    if (held != 0u) {
        const u32 references = word(rt, held + 4u) - 1u;
        put(rt, held + 4u, references);
        give(ctx, references);
        if (references == 0u) call_virtual(rt, ctx, held, 4u, {held});
    }
}

} // namespace

} // namespace st_08B3393C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B3393C;

// Calls 0x08B338EC(0, 0xFFFF).
GT_FUNCTION(0x08B3393Cu, func_08B3393C, Void, (Game &game)) {
    construct_or_destroy_static(game, 0u, 0xFFFFu);
}

// Retries 0x08B33D3C(a0, a1, a2) while the 64-bit value of 0x08B33B30(a0, a1) stays the same. Returns the step's result, a
// negative answer of 0x08B33B30, or 0x80020130 when that value changed.
GT_FUNCTION(0x08B33E50u, read_file_with_retry, Word, (Game &game, u32 object, u32 option, u32 request)) {
    GT_FRAME(0x20u);
    const u64 initial = seek_file_with_retry(game, object, option, 0u, 0u, 1u);
    const u32 low = static_cast<u32>(initial);
    const u32 high = static_cast<u32>(initial >> 32);
    if (signed_of(high) < 0) return static_cast<u32>(initial);
    for (;;) {
        const u32 before = func_08B2DDE8(game);
        const u32 step = read_file_3(game, object, option, request);
        const u32 after = func_08B2DDE8(game);
        if (signed_of(step) < 0 || (before == after && func_08B2DE00(game) == 0u)) {
            return step;
        }
        // The second argument is not set again here: it is whatever the calls above left in that register.
        const u64 current = seek_file_with_retry(game, object, option, low, high, 0u);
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
    return register_static_power_listener(game, 1u, 0xFFFFu);
}

// Counts uses of `object` under the key 0x08B2E6DC gives (key +0x18, count +0x20); returns 1 if the key was new or the same.
// With the flag (flag_byte byte) it gets a value from 0x08B2E0B0, kept at +0x1C while +0x24 < 0, or passed to 0x08B2E0A4 on a mismatch.
GT_FUNCTION(0x08B34890u, try_acquire, Word, (Game &game, Ptr<Object_08B34890> object, u32 flag_byte)) {
    const bool flag = (flag_byte & 0xFFu) != 0u;
    GT_FRAME(0x20u);
    u32 extra = 0xFFFFFFFFu;
    const u32 key = get_current_thread_id_2(game);
    if (flag) extra = raise_thread_priority(game);
    const u32 state = platform::cpu_suspend_intr(game);
    const u32 count = object->count;
    bool matched = false;
    if (count == 0u) {
        object->f18 = key;
        object->count = 1u;
        matched = true;
    } else if (key == object->f18) {
        object->count = count + 1u;
        matched = true;
    }
    if (flag && matched && signed_of(object->f24) < 0) {
        object->f24 = count;
        object->extra = extra;
    }
    platform::cpu_resume_intr(game, state);
    const u32 answer = matched ? 1u : 0u;
    if (flag && !matched) {
        func_08B2E0A4(game, extra);
        return answer;
    }
    return answer;
}

// 0x08B34890 on `object` with the flag clear.
GT_FUNCTION(0x08B349A8u, try_acquire_without_flag, Void, (Game &game, Ptr<Object_08B34890> object)) {
    GT_FRAME(0x10u);
    try_acquire(game, object, 0u);
}

// Calls 0x08B3553C(1, 0xFFFF).
GT_FUNCTION(0x08B35580u, func_08B35580, Word, (Game &game)) {
    return construct_or_destroy_static_mutex(game, 1u, 0xFFFFu);
}

// Calls 0x08B3553C(0, 0xFFFF).
GT_FUNCTION(0x08B3558Cu, func_08B3558C, Word, (Game &game)) {
    return construct_or_destroy_static_mutex(game, 0u, 0xFFFFu);
}

// Builds the state graph of the term at node+4 between the states `from` and `to` (a1 = node, a0 = builder), by the term's
// kind: label, sequence, either, repeat, marked group or empty edge. 0x08B37B34 makes a state, 0x08B380C4 adds an edge.
GT_FUNCTION(0x08B38160u, build_state_graph, Void, (Game &game, Ptr<Object_08B37B34> builder, Ptr<Object_08B38160_1> node, u32 from, u32 to)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08B38160_term> term = node->term;
    const Ptr<Object_08B380C4_3> empty_label = pointer_cast<Object_08B380C4_3>(&g_empty_label);
    switch (term->f8) {
    case 0:
        push_bucket_node(game, builder, from, to, address_of(term->fC));
        break;
    case 1: {
        const u32 middle = func_08B37B34(game, builder);
        build_state_graph(game, builder, address_of(node->term->node), from, middle);
        build_state_graph(game, builder, address_of(node->term->f1C), middle, to);
        break;
    }
    case 2:
        build_state_graph(game, builder, address_of(term->node), from, to);
        build_state_graph(game, builder, address_of(node->term->f1C), from, to);
        break;
    case 3: {
        const u32 entry = func_08B37B34(game, builder);
        const u32 exit = func_08B37B34(game, builder);
        push_bucket_node(game, builder, from, entry, empty_label);
        build_state_graph(game, builder, address_of(node->term->node), entry, exit);
        push_bucket_node(game, builder, exit, entry, empty_label);
        push_bucket_node(game, builder, entry, to, empty_label);
        break;
    }
    case 4: {
        const u32 tag = term->fA;
        const u32 entry = func_08B37B34(game, builder);
        const u32 exit = func_08B37B34(game, builder);
        add_marker_edge_860(game.rt, game.ctx, frame.at(8u), 2u, tag, builder, from, entry);
        build_state_graph(game, builder, address_of(node->term->node), entry, exit);
        add_marker_edge_860(game.rt, game.ctx, frame.at(0u), 3u, tag, builder, exit, to);
        break;
    }
    case 5:
        push_bucket_node(game, builder, from, to, empty_label);
        break;
    default:
        break;
    }
}

// Calls 0x08B3883C(0, 0xFFFF).
GT_FUNCTION(0x08B388BCu, func_08B388BC, Word, (Game &game)) {
    return construct_or_destroy_static_holder(game, 0u, 0xFFFFu);
}

// Calls 0x08B3883C(1, 0xFFFF).
GT_FUNCTION(0x08B388C8u, func_08B388C8, Word, (Game &game)) {
    return construct_or_destroy_static_holder(game, 1u, 0xFFFFu);
}

} // namespace gt::game

