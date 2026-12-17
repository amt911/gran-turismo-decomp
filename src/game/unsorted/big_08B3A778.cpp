// New batch main 1085: one hand-written function from tools.disasm. Structured C: named locals, if/while, the
// guest list primitives as helpers; not verified yet (the synthetic gate had no shapes for it before).
//
// 0x08B3A778 (4488 bytes, 1122 instructions, frame 0x90) is the range-list merge of the visibility/target gather. A node
// is 0x1C bytes: next +0, prev +4, flag byte +8, lo +0xC, hi +0x10, bit buffer +0x14, buffer length +0x18. The function
// copies the node a1 points at (a1 is that node's +8 view: flag +0, lo +4, hi +8, buffer +0xC, count +0x10) into a
// scratch list, then for every node of the destination list (a0 is its header) merges it, in sorted (lo) order, against
// the growing scratch list: non-overlapping ranges are copied whole with their flag, an overlapping pair is split and
// the shared part keeps the destination's bits minus the accumulator's. 0x08B35DA0(0x1C) allocates a node,
// 0x08B6461C(n) a buffer, 0x08B5C078(node, header) links a node at the end of a list, 0x08B61FC0 frees,
// 0x08C52070(destination, source) merges two sorted lists, 0x08B5C018(position, first, last) splices a range and
// 0x08C52288(header) destroys a list.
//
// The block comments cite the address range of each case, so a mismatch can be traced back to the asm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B3A778 {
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

// The callee-saved registers the prologue stores at 0x60..0x80 of the frame and restores before `jr $ra` (s0-s7 and fp;
// $ra is the harness's return sentinel and this body never writes it).
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 values[9];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (u32 i = 0; i < 8; i++) values[i] = c.gpr[16 + i];
        values[8] = c.gpr[30];
    }
    ~SavedRegisters() {
        for (u32 i = 0; i < 8; i++) ctx.gpr[16 + i] = values[i];
        ctx.gpr[30] = values[8];
    }
};

constexpr u32 kNodeSize = 0x1Cu;

u32 alloc_node(Runtime &rt, AllegrexContext &ctx) { return call(rt, ctx, 0x08B35DA0u, {kNodeSize}); }
u32 alloc_buffer(Runtime &rt, AllegrexContext &ctx, u32 size) { return call(rt, ctx, 0x08B6461Cu, {size}); }
void link(Runtime &rt, AllegrexContext &ctx, u32 node, u32 header) { call(rt, ctx, 0x08B5C078u, {node, header}); }
void release(Runtime &rt, AllegrexContext &ctx, u32 block) { call(rt, ctx, 0x08B61FC0u, {block}); }
void merge_lists(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    call(rt, ctx, 0x08C52070u, {destination, source});
}
void destroy_list(Runtime &rt, AllegrexContext &ctx, u32 header) { call(rt, ctx, 0x08C52288u, {header}); }
void splice_list(Runtime &rt, AllegrexContext &ctx, u32 position, u32 first, u32 last) {
    call(rt, ctx, 0x08B5C018u, {position, first, last});
}

// The byte loop every copy uses (`lbu` / `sb`): `length` bytes from `source` to `block`. A non-positive length allocates
// nothing, as the `blez` in front of every 0x08B6461C call does.
void copy_bytes(Runtime &rt, u32 block, u32 source, s32 length) {
    for (s32 k = 0; k < length; k++) {
        const u32 at = static_cast<u32>(k);
        rt.memory().store8(block + at, rt.memory().load8(source + at));
    }
}

u32 copy_buffer(Runtime &rt, AllegrexContext &ctx, u32 source, s32 length) {
    if (length <= 0) return 0u;
    const u32 block = alloc_buffer(rt, ctx, static_cast<u32>(length));
    copy_bytes(rt, block, source, length);
    return block;
}

// The clearing loop (`nor` + `and`, targets 0x08B3ABE8 / 0x08B3AFB0 / 0x08B3B41C / 0x08B3B64C): bits of the copy that
// the mask holds are dropped.
void clear_bits(Runtime &rt, u32 block, u32 mask, s32 length) {
    for (s32 k = 0; k < length; k++) {
        const u32 at = static_cast<u32>(k);
        const std::uint8_t value =
            static_cast<std::uint8_t>(rt.memory().load8(block + at) & ~rt.memory().load8(mask + at));
        rt.memory().store8(block + at, value);
    }
}

// Fills a freshly allocated node from the words a node's +8 view holds: flag byte +0, lo +4, hi +8, buffer +0xC,
// length +0x10. `base` is node + 8 for a node, and a1 itself for the entry node (0x08B3A778's a1 is such a view).
// 0x08B3A77C: the entry copy; 0x08B3A878: the destination node's copy into list_b.
void push_node_fields(Runtime &rt, AllegrexContext &ctx, u32 header, u32 base) {
    const u32 node = alloc_node(rt, ctx);
    if (node + 8u != 0u) {
        put(rt, node + 0xCu, word(rt, base + 4u));
        put(rt, node + 0x10u, word(rt, base + 8u));
        rt.memory().store8(node + 8u, rt.memory().load8(base));
        put(rt, node + 0x14u, 0u);
        put(rt, node + 0x18u, word(rt, base + 0x10u));
        if (static_cast<s32>(word(rt, node + 0x18u)) > 0) {
            put(rt, node + 0x14u, alloc_buffer(rt, ctx, word(rt, node + 0x18u)));
            if (static_cast<s32>(word(rt, node + 0x18u)) > 0)
                copy_bytes(rt, word(rt, node + 0x14u), word(rt, base + 0xCu),
                           static_cast<s32>(word(rt, node + 0x18u)));
        }
    }
    link(rt, ctx, node, header);
}

// The same node, from a buffer a previous copy left in a local (`length` and `block` are the asm's snapshots):
// 0x08B3AAFC / 0x08B3AD30 / 0x08B3AE... / 0x08B3B560 / 0x08B3B69C / 0x08B3B788 allocate the node's own buffer again
// and copy the snapshot into it, so the call order and the allocations match the original exactly.
void push_node_copy(Runtime &rt, AllegrexContext &ctx, u32 header, u32 lo, u32 hi, u32 length, u32 block) {
    const u32 node = alloc_node(rt, ctx);
    if (node + 8u != 0u) {
        put(rt, node + 0x10u, hi);
        put(rt, node + 0xCu, lo);
        rt.memory().store8(node + 8u, 0u);
        put(rt, node + 0x14u, 0u);
        put(rt, node + 0x18u, length);
        if (static_cast<s32>(length) > 0) {
            put(rt, node + 0x14u, alloc_buffer(rt, ctx, length));
            if (static_cast<s32>(word(rt, node + 0x18u)) > 0)
                copy_bytes(rt, word(rt, node + 0x14u), block, static_cast<s32>(word(rt, node + 0x18u)));
        }
    }
    link(rt, ctx, node, header);
}

// One split range of a node: a temporary copy of its buffer (cleared by `mask`'s buffer when mask != 0), copied again
// into the node's own buffer, with flag 0. The asm's two extra allocations are kept: a gate compares the call order.
void push_piece(Runtime &rt, AllegrexContext &ctx, u32 header, u32 source, u32 lo, u32 hi, u32 mask) {
    const u32 length = word(rt, source + 0x18u);
    const s32 size = static_cast<s32>(length);
    const u32 first = copy_buffer(rt, ctx, word(rt, source + 0x14u), size);
    u32 second = first;
    if (mask != 0u && size > 0) {
        clear_bits(rt, first, word(rt, mask + 0x14u), size);
        second = copy_buffer(rt, ctx, first, size);
    }
    push_node_copy(rt, ctx, header, lo, hi, length, second);
    if (mask != 0u) {
        if (second != 0u) release(rt, ctx, second);
        if (first != 0u) release(rt, ctx, first);
    } else if (first != 0u) {
        release(rt, ctx, first);
    }
}

// One destination node `dest_node` against one accumulator node `source`. lo/hi are signed (every comparison is `slt`).
//   no overlap         whole copies keep their flag: the accumulator's to h18, the destination's to h20 (0x08B3A97C,
//                      0x08B3B0B8);
//   overlap            the non-overlapping parts keep their own bits in h18/h20, the shared part [max lo, min hi] keeps
//                      the destination's bits minus the accumulator's in h8 (0x08B3AAC0, 0x08B3ADC0, 0x08B3B3D0,
//                      0x08B3B5F4).
void merge_node(Runtime &rt, AllegrexContext &ctx, u32 dest_node, u32 source, u32 h8, u32 h18, u32 h20) {
    const s32 lo_d = static_cast<s32>(word(rt, dest_node + 0xCu));
    const s32 lo_s = static_cast<s32>(word(rt, source + 0xCu));
    const s32 hi_s = static_cast<s32>(word(rt, source + 0x10u));

    if (lo_d >= lo_s) {
        // --- 0x08B3B0AC: the accumulator starts left of the destination.
        if (hi_s < lo_d) {
            push_node_fields(rt, ctx, h18, source + 8u);
            push_node_fields(rt, ctx, h20, dest_node + 8u);
            return;
        }
        const s32 hi_d = static_cast<s32>(word(rt, dest_node + 0x10u));
        if (hi_s < hi_d) {
            // --- 0x08B3B514: the destination runs past the accumulator's end.
            if (lo_s < lo_d)
                push_piece(rt, ctx, h18, source, static_cast<u32>(lo_s), static_cast<u32>(lo_d - 1), 0u);
            push_piece(rt, ctx, h8, dest_node, static_cast<u32>(lo_d), static_cast<u32>(hi_s), source);
            push_piece(rt, ctx, h20, dest_node, static_cast<u32>(hi_s + 1), static_cast<u32>(hi_d), 0u);
        } else {
            // --- 0x08B3B1FC / 0x08B3B3D0: the destination ends inside the accumulator.
            if (lo_s < lo_d)
                push_piece(rt, ctx, h18, source, static_cast<u32>(lo_s), static_cast<u32>(lo_d - 1), 0u);
            if (hi_d < hi_s)
                push_piece(rt, ctx, h18, source, static_cast<u32>(hi_d + 1), static_cast<u32>(hi_s), 0u);
            push_piece(rt, ctx, h8, dest_node, static_cast<u32>(lo_d), static_cast<u32>(hi_d), source);
        }
        return;
    }

    // --- 0x08B3A954: the destination starts left of the accumulator.
    const s32 hi_d = static_cast<s32>(word(rt, dest_node + 0x10u));
    if (hi_d < lo_s) {
        push_node_fields(rt, ctx, h18, source + 8u);
        push_node_fields(rt, ctx, h20, dest_node + 8u);
        return;
    }
    if (hi_s < hi_d) {
        // --- 0x08B3ADC0: the accumulator ends inside the destination.
        push_piece(rt, ctx, h20, dest_node, static_cast<u32>(lo_d), static_cast<u32>(lo_s - 1), 0u);
        push_piece(rt, ctx, h20, dest_node, static_cast<u32>(hi_s + 1), static_cast<u32>(hi_d), 0u);
        push_piece(rt, ctx, h8, dest_node, static_cast<u32>(lo_s), static_cast<u32>(hi_s), source);
    } else {
        // --- 0x08B3AAC0: the destination ends inside the accumulator.
        push_piece(rt, ctx, h20, dest_node, static_cast<u32>(lo_d), static_cast<u32>(lo_s - 1), 0u);
        push_piece(rt, ctx, h8, dest_node, static_cast<u32>(lo_s), static_cast<u32>(hi_d), source);
        if (hi_d < hi_s)
            push_piece(rt, ctx, h18, source, static_cast<u32>(hi_d + 1), static_cast<u32>(hi_s), 0u);
    }
}

// 0x08B3A778 (a0 = destination list header, a1 = a node's +8 view): merges a1's range into a0's sorted list while
// coalescing overlaps, accumulating the split parts in the scratch list at the frame's +8 and merging that into a0 at the
// end.
void func_08B3A778(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 entry = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x90u);

    const u32 list_a = frame.at(0x00u);    // the accumulator: copies of the merged ranges (header is its own marker)
    const u32 result = frame.at(0x08u);    // the split parts of every destination node
    const u32 list_b = frame.at(0x10u);    // the copy of the current destination node
    const u32 temp_a = frame.at(0x18u);    // split parts to merge back into list_a
    const u32 temp_b = frame.at(0x20u);    // split parts to merge back into list_b
    const u32 cursor_slot = frame.at(0x30u);  // 0x30($sp): the accumulator node being compared
    const u32 dest_slot = frame.at(0x34u);    // 0x34($sp): the destination node being copied

    put(rt, list_a, list_a);
    put(rt, list_a + 4u, list_a);
    push_node_fields(rt, ctx, list_a, entry);

    if (word(rt, destination) == destination) {  // 0x08B3A84C: an empty destination still releases the copy
        destroy_list(rt, ctx, list_a);
        return;
    }
    put(rt, result, result);
    put(rt, result + 4u, result);

    u32 dest_node = word(rt, destination);
    put(rt, dest_slot, dest_node);
    while (true) {
        // --- 0x08B3A864: copy the destination node into list_b.
        put(rt, list_b, list_b);
        put(rt, list_b + 4u, list_b);
        push_node_fields(rt, ctx, list_b, dest_node + 8u);

        // --- 0x08B3A918: walk the accumulator (0x30) from its head.
        u32 source = word(rt, list_a);
        put(rt, temp_a, temp_a);
        put(rt, temp_a + 4u, temp_a);
        put(rt, cursor_slot, source);
        while (source != list_a) {
            // --- 0x08B3A930: merge every node of list_b against this accumulator node.
            put(rt, temp_b, temp_b);
            put(rt, temp_b + 4u, temp_b);
            for (u32 node = word(rt, list_b); node != list_b; node = word(rt, node))
                merge_node(rt, ctx, node, source, result, temp_a, temp_b);

            // --- 0x08B3B83C: the accumulator advances (`lw v1,0x0(v1)` of the cursor, stored back at 0x30($sp)).
            merge_lists(rt, ctx, list_b, temp_b);
            destroy_list(rt, ctx, temp_b);
            source = word(rt, source);
            put(rt, cursor_slot, source);
        }

        // --- 0x08B3B84C: the accumulator is exhausted; temp_a's nodes go back into it and list_b's into the result.
        merge_lists(rt, ctx, list_a, temp_a);
        if (word(rt, list_b) != list_b) splice_list(rt, ctx, result, word(rt, list_b), list_b);
        destroy_list(rt, ctx, temp_a);
        destroy_list(rt, ctx, list_b);

        // --- 0x08B3B880: the next destination node (`lw v1,0x0(v1)` of 0x34($sp), compared with the header).
        dest_node = word(rt, dest_node);
        put(rt, dest_slot, dest_node);
        if (dest_node == destination) break;
    }

    // --- 0x08B3B894: hand the result back and release the scratch lists.
    merge_lists(rt, ctx, destination, result);
    destroy_list(rt, ctx, result);
    destroy_list(rt, ctx, list_a);
}

} // namespace
} // namespace big_08B3A778
} // namespace gt::game

#define NEW1085(address, name, kind) GT_DECOMP(address, gt::game::big_08B3A778::name, gt::ReturnKind::kind)
NEW1085(0x08B3A778u, func_08B3A778, Word);
