// New batch 1084 (main session). One function, written from tools.disasm: the std::list<Value> range insert at
// 0x08B3B900. Its callees are the library ones (malloc 0x08B35DA0, operator new[] 0x08B6461C, operator delete
// 0x08B61FC0, list push_back 0x08B5C078, list operator= 0x08C52070, ~list 0x08C52288, splice 0x08B5C018).
// Before registering: the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B3B900 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_of(u32 value) { return static_cast<s32>(value); }

// A node of the std::list<Value> this function rewrites (0x1C bytes): next at +0, prev at +4, then the value — a byte
// at +8, the two bounds at +0xC / +0x10 and a byte block (pointer at +0x14, count at +0x18). A list header has the
// same shape with both links pointing at itself. The bounds are bounds: every piece the function cuts is built around
// a ±1 of one.
constexpr u32 kNodeBytes = 0x1Cu;
constexpr u32 kFlag = 0x08u;
constexpr u32 kStart = 0x0Cu;
constexpr u32 kEnd = 0x10u;
constexpr u32 kBlock = 0x14u;
constexpr u32 kCount = 0x18u;

// What one value holds, as the function reads it (a node's value starts at node + 8).
struct Range {
    u32 flag;
    u32 start;
    u32 end;
    u32 block;
    u32 count;
};
Range range_at(Runtime &rt, u32 value) {
    return Range{rt.memory().load8(value), word(rt, value + 4u), word(rt, value + 8u), word(rt, value + 0xCu),
                 word(rt, value + 0x10u)};
}

// A fresh block holding `count` bytes of `source`; no allocation (and 0) when the count is not positive.
u32 duplicate(Runtime &rt, AllegrexContext &ctx, u32 source, u32 count) {
    if (signed_of(count) <= 0) return 0u;
    const u32 block = call(rt, ctx, 0x08B6461Cu, {count});
    for (u32 i = 0; i < count; ++i) rt.memory().store8(block + i, rt.memory().load8(source + i));
    return block;
}

// One list node: malloc(0x1C), then {flag, start, end} and a copy of the `count` bytes at `source`.
// `zero_count` mirrors the original: the value copies store a zero count before the real one (overwritten right after).
u32 make_node(Runtime &rt, AllegrexContext &ctx, u32 flag, u32 start, u32 end, u32 source, u32 count,
              bool zero_count) {
    const u32 node = call(rt, ctx, 0x08B35DA0u, {kNodeBytes});
    if (node + 8u == 0u) return node;  // the original's null check on the allocation
    rt.memory().store8(node + kFlag, static_cast<std::uint8_t>(flag));
    put(rt, node + kStart, start);
    put(rt, node + kEnd, end);
    if (zero_count) put(rt, node + kCount, 0u);
    put(rt, node + kBlock, 0u);
    // The count is stored in the delay slot of the `blez` that skips the block copy, so it is written even when it is
    // not positive (08B3B978, 08B3BA4C, 08B3BCBC, ...): a node with an empty block still carries the count.
    put(rt, node + kCount, count);
    if (signed_of(count) > 0) {
        const u32 block = call(rt, ctx, 0x08B6461Cu, {count});
        put(rt, node + kBlock, block);
        if (signed_of(word(rt, node + kCount)) > 0) {
            for (u32 i = 0; i < word(rt, node + kCount); ++i) {
                rt.memory().store8(block + i, rt.memory().load8(source + i));
            }
        }
    }
    return node;
}

// A node built from an existing value: same flag and bounds, a copy of its block.
u32 copy_node(Runtime &rt, AllegrexContext &ctx, u32 value, bool zero_count) {
    const Range source = range_at(rt, value);
    return make_node(rt, ctx, source.flag, source.start, source.end, source.block, source.count, zero_count);
}

// push_back(node) on the list whose header is `list` (the original passes the node first).
void push(Runtime &rt, AllegrexContext &ctx, u32 list, u32 node) { call(rt, ctx, 0x08B5C078u, {node, list}); }
void release(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (block != 0u) call(rt, ctx, 0x08B61FC0u, {block});
}

// A cut piece: the flag cleared, the given bounds and a copy of `source`'s block (a copy of a copy, as the original).
void push_piece(Runtime &rt, AllegrexContext &ctx, u32 list, u32 start, u32 end, const Range &source) {
    const u32 block = duplicate(rt, ctx, source.block, source.count);
    push(rt, ctx, list, make_node(rt, ctx, 0u, start, end, block, source.count, false));
    release(rt, ctx, block);
}

// The overlap of an old piece and a new one: the old block OR-ed byte-wise with the new one over the old count (the
// original copies the old block, ORs the new bytes in, copies that again and lets the node copy it a third time).
void push_overlap(Runtime &rt, AllegrexContext &ctx, u32 list, u32 start, u32 end, const Range &old_range,
                  const Range &new_range) {
    const u32 scratch = duplicate(rt, ctx, old_range.block, old_range.count);
    u32 merged = 0u;
    if (signed_of(old_range.count) > 0) {
        for (u32 i = 0; i < old_range.count; ++i) {
            const u32 byte = rt.memory().load8(scratch + i) | rt.memory().load8(new_range.block + i);
            rt.memory().store8(scratch + i, static_cast<std::uint8_t>(byte));
        }
        merged = duplicate(rt, ctx, scratch, old_range.count);
    }
    push(rt, ctx, list, make_node(rt, ctx, 0u, start, end, merged, old_range.count, false));
    release(rt, ctx, merged);
    release(rt, ctx, scratch);
}

// One pass of the merge: every pending piece of an old range against one pending piece of the new one. Both are cut at
// the other's bounds; an old piece keeps going to old_pieces (the next new piece sees it), a new piece to new_pieces
// (the next old range sees it), and the overlap of a pair — flag cleared, the two blocks OR-ed — joins `finished`.
void split_pass(Runtime &rt, AllegrexContext &ctx, u32 pending_old, u32 old_pieces, u32 new_pieces, u32 finished,
                u32 new_node) {
    const Range new_range = range_at(rt, new_node + 8u);
    for (u32 piece = word(rt, pending_old); piece != pending_old; piece = word(rt, piece)) {
        const Range old_range = range_at(rt, piece + 8u);
        if (signed_of(old_range.start) < signed_of(new_range.start)) {
            if (signed_of(old_range.end) < signed_of(new_range.start)) {
                // The old piece ends before the new range: both are kept as they are.
                push(rt, ctx, new_pieces, copy_node(rt, ctx, new_node + 8u, true));
                push(rt, ctx, old_pieces, copy_node(rt, ctx, piece + 8u, true));
                continue;
            }
            push_piece(rt, ctx, old_pieces, old_range.start, new_range.start - 1u, old_range);
            if (signed_of(new_range.end) < signed_of(old_range.end)) {
                // The new range sits inside the old piece: old head, old tail, then the overlap.
                push_piece(rt, ctx, old_pieces, new_range.end + 1u, old_range.end, old_range);
                push_overlap(rt, ctx, finished, new_range.start, new_range.end, old_range, new_range);
            } else {
                // The old piece starts first: old head, the overlap, then whatever of the new range runs past it.
                push_overlap(rt, ctx, finished, new_range.start, old_range.end, old_range, new_range);
                if (signed_of(old_range.end) < signed_of(new_range.end)) {
                    push_piece(rt, ctx, new_pieces, old_range.end + 1u, new_range.end, new_range);
                }
            }
            continue;
        }
        if (signed_of(new_range.end) < signed_of(old_range.start)) {
            // The new range ends before the old piece: both are kept as they are.
            push(rt, ctx, new_pieces, copy_node(rt, ctx, new_node + 8u, true));
            push(rt, ctx, old_pieces, copy_node(rt, ctx, piece + 8u, true));
            continue;
        }
        if (signed_of(new_range.end) < signed_of(old_range.end)) {
            // The new range starts first and ends inside the old piece: new head, the overlap, the old tail.
            if (signed_of(new_range.start) < signed_of(old_range.start)) {
                push_piece(rt, ctx, new_pieces, new_range.start, old_range.start - 1u, new_range);
            }
            push_overlap(rt, ctx, finished, old_range.start, new_range.end, old_range, new_range);
            push_piece(rt, ctx, old_pieces, new_range.end + 1u, old_range.end, old_range);
            continue;
        }
        // The old piece sits inside the new range: new head, new tail, then the overlap covering the whole old piece.
        if (signed_of(new_range.start) < signed_of(old_range.start)) {
            push_piece(rt, ctx, new_pieces, new_range.start, old_range.start - 1u, new_range);
        }
        if (signed_of(old_range.end) < signed_of(new_range.end)) {
            push_piece(rt, ctx, new_pieces, old_range.end + 1u, new_range.end, new_range);
        }
        push_overlap(rt, ctx, finished, old_range.start, old_range.end, old_range, new_range);
    }
}

// Whatever is left of the pending new range is appended to the list and the list freed; its result is the function's v0.
void finish(Runtime &rt, AllegrexContext &ctx, u32 list, u32 pending_new) {
    if (word(rt, pending_new) != pending_new) {
        call(rt, ctx, 0x08B5C018u, {list, word(rt, pending_new), pending_new});
    }
    call(rt, ctx, 0x08C52288u, {pending_new});
}

// 0x08B3B900 (list = a0, value = a1): inserts one range into `list`, a list of ranges {flag, start, end, block, count}.
// Every old range the new one touches is cut at the other one's bounds; the piece both cover has the two blocks OR-ed
// byte-wise and the flag cleared, and the cut-off pieces go on to meet the next range on the other side:
//   pending_new (sp+0x00) — a copy of `value`, then the pieces of it no old range has met yet;
//   finished    (sp+0x08) — the answers, in the order they were decided;
//   pending_old (sp+0x10) — a copy of the old range this pass splits, then the pieces of it no new piece has met yet;
//   new_pieces  (sp+0x18) — the pieces of the new range decided during this old range;
//   old_pieces  (sp+0x20) — the pieces of the old range this new piece cuts it into.
// A finished old range's pieces are appended to `finished` when its pass ends, a new range's pieces replace the pending
// ones, and the leftovers of the whole walk are appended last (so `list` ends up with the old ranges and, after them,
// what is left of the new one).
void func_08B3B900(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x80u);
    const u32 pending_new = frame.at(0x00u);
    const u32 finished = frame.at(0x08u);
    const u32 pending_old = frame.at(0x10u);
    const u32 new_pieces = frame.at(0x18u);
    const u32 old_pieces = frame.at(0x20u);

    put(rt, pending_new, pending_new);
    put(rt, pending_new + 4u, pending_new);
    push(rt, ctx, pending_new, copy_node(rt, ctx, value, false));
    if (word(rt, list) == list) {  // no old range at all: the answer is the new range alone
        finish(rt, ctx, list, pending_new);
        return;
    }
    put(rt, finished, finished);
    put(rt, finished + 4u, finished);
    u32 old_node = word(rt, list);
    for (;;) {
        put(rt, pending_old, pending_old);
        put(rt, pending_old + 4u, pending_old);
        push(rt, ctx, pending_old, copy_node(rt, ctx, old_node + 8u, true));
        put(rt, new_pieces, new_pieces);
        put(rt, new_pieces + 4u, new_pieces);
        for (u32 new_node = word(rt, pending_new); new_node != pending_new; new_node = word(rt, new_node)) {
            put(rt, old_pieces, old_pieces);
            put(rt, old_pieces + 4u, old_pieces);
            split_pass(rt, ctx, pending_old, old_pieces, new_pieces, finished, new_node);
            call(rt, ctx, 0x08C52070u, {pending_old, old_pieces});  // pending_old = old_pieces
            call(rt, ctx, 0x08C52288u, {old_pieces});
        }
        call(rt, ctx, 0x08C52070u, {pending_new, new_pieces});  // pending_new = new_pieces
        if (word(rt, pending_old) != pending_old) {
            call(rt, ctx, 0x08B5C018u, {finished, word(rt, pending_old), pending_old});  // finished += pending_old
        }
        call(rt, ctx, 0x08C52288u, {new_pieces});
        call(rt, ctx, 0x08C52288u, {pending_old});
        const u32 next_old = word(rt, old_node);
        if (next_old == list) break;
        old_node = next_old;
    }
    call(rt, ctx, 0x08C52070u, {list, finished});  // the old ranges take the finished pieces
    call(rt, ctx, 0x08C52288u, {finished});
    finish(rt, ctx, list, pending_new);
}
} // namespace
} // namespace big_08B3B900
} // namespace gt::game

#define NEW1084(address, name) GT_DECOMP(address, gt::game::big_08B3B900::name, gt::ReturnKind::Word)
NEW1084(0x08B3B900u, func_08B3B900);
