// Structured rewrites of functions from 08C34650 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C34650 {

using namespace gt::game::structured;

namespace {

// Copies a 0x54-byte element in the original's order (four words read, then written; then the last word) and returns that
// last word.
static u32 copy_element_r15(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x50u; offset += 0x10u) {
        const u32 first = word(rt, from + offset), second = word(rt, from + offset + 4u);
        const u32 third = word(rt, from + offset + 8u), fourth = word(rt, from + offset + 12u);
        put(rt, to + offset, first);
        put(rt, to + offset + 4u, second);
        put(rt, to + offset + 8u, third);
        put(rt, to + offset + 12u, fourth);
    }
    const u32 last = word(rt, from + 0x50u);
    put(rt, to + 0x50u, last);
    return last;
}

} // namespace

// Erases the nodes [a1, a2) of the list a0: the whole list through 0x08C345A8 when a1 is the first node and a2 the sentinel,
// otherwise unlinks each node, releases its record and frees it while counting a0's +0x14 down.
void func_08C34650(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0), first = argument(ctx, 1), end = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 sentinel = list + 4u;
    if (word(rt, list + 0xCu) == first && end == sentinel) {
        call(rt, ctx, 0x08C345A8u, {list, word(rt, list + 8u), end});
        put(rt, list + 0x10u, sentinel);
        put(rt, list + 0x14u, 0u);
        put(rt, list + 0xCu, sentinel);
        put(rt, list + 8u, 0u);
        return;
    }
    give(ctx, 0x08D70000u);
    if (first == end) return;
    constexpr u32 kRecordSentinel = 0x08D74FD0u;
    u32 node = first;
    u32 remaining;
    do {
        const u32 next = call(rt, ctx, 0x08B5F100u, {node});
        const u32 removed = call(rt, ctx, 0x08B5F444u, {node, sentinel});
        const u32 record = word(rt, removed + 0x10u);
        const u32 block = record - 0xCu;
        if (block != kRecordSentinel) {
            if (signed_of(call(rt, ctx, 0x08B60804u, {record - 4u, 0xFFFFFFFFu})) <= 0) {
                call(rt, ctx, 0x08B8542Cu, {block, frame.at(0u)});
            }
        }
        call(rt, ctx, 0x08A5BC54u, {removed, 0x1Cu, 4u});
        remaining = word(rt, list + 0x14u) - 1u;
        put(rt, list + 0x14u, remaining);
        node = next;
    } while (end != node);
    give(ctx, remaining);
}

// Inserts the 0x54-byte element *value before `position` in the vector {begin, end, capacity end}, doubling the storage
// when it is full.
void func_08C47924(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0), position = argument(ctx, 1), value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x80u);
    // Exact divisions by 0x54: a shift, then the inverse of 21.
    constexpr u32 kInverse21 = 0x3CF3CF3Du;
    u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        if (end != 0u) {
            copy_element_r15(rt, end, end - 0x54u);
            end = word(rt, vector + 4u);
        }
        const u32 kept = frame.at(4u);
        put(rt, vector + 4u, end + 0x54u);
        copy_element_r15(rt, kept, value);
        u32 to = end - 0x54u;
        const s32 moves = signed_of(static_cast<u32>(signed_of(to - position) >> 2) * kInverse21);
        u32 from = to;
        for (s32 i = 0; i < moves; ++i) {
            from -= 0x54u;
            copy_element_r15(rt, to, from);
            to -= 0x54u;
        }
        give(ctx, copy_element_r15(rt, position, kept));
        return;
    }
    const u32 begin = word(rt, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2) * kInverse21;
    if (size == 0x030C30C3u) call(rt, ctx, 0x08B5ADDCu, {0x08CB4AD4u});
    u32 bytes = 0x54u;
    if (size != 0u) {
        const u32 doubled = size * 2u;
        bytes = doubled < size ? 0xFFFFFFFCu : doubled * 0x54u;
    }
    u32 block = 0u;
    u32 old_begin = begin;
    if (bytes != 0u) {
        block = call(rt, ctx, guest::malloc, {bytes});
        old_begin = word(rt, vector);
    }
    const u32 slot = call(rt, ctx, 0x08C47034u, {old_begin, position, block, frame.at(2u)});
    if (slot != 0u) copy_element_r15(rt, slot, value);
    const u32 new_end = call(rt, ctx, 0x08C47034u, {position, word(rt, vector + 4u), slot + 0x54u, frame.at(1u)});
    call(rt, ctx, 0x08C47024u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 stale = word(rt, vector);
    if (stale != 0u) {
        call(rt, ctx, guest::free, {stale});
    }
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, block);
    give(ctx, block + bytes);
}

// Takes a slot index from source[+8] (0x08C46D74), counts pool[+4] down, links the node source[+0xC] to it (or records
// the index in the pool's halfwords), and fills out = {source byte, source[+4], slot address or 0, node}. Returns out.
void func_08C48004(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), pool = argument(ctx, 1), source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 links = pool + 0xCu;
    const u32 node = word(rt, source + 0xCu);
    const u32 found = call(rt, ctx, 0x08C46D74u, {word(rt, source + 8u), links});
    const s32 index = static_cast<s16>(found);
    put(rt, pool + 4u, word(rt, pool + 4u) - 1u);
    if (node != 0u) {
        call(rt, ctx, 0x08C46DACu, {node, static_cast<u32>(index), links, links});
        if (index == -1) {
            const u32 first_node = word(rt, word(rt, pool + 8u));
            // Exact division by 240: a shift, then the inverse of 15.
            put16(rt, pool + 2u, static_cast<u32>(signed_of(node - first_node) >> 4) * 0xEEEEEEEFu);
        }
    } else {
        put16(rt, pool, static_cast<u32>(index));
        if (index == -1) put16(rt, pool + 2u, static_cast<u32>(index));
    }
    u32 slot = 0u;
    if (index >= 0) slot = word(rt, word(rt, pool + 8u)) + static_cast<u32>(index) * 240u;
    const u32 kind = u8_at(rt, source), next = word(rt, source + 4u);
    put(rt, out + 8u, slot);
    put8(rt, out, kind);
    put(rt, out + 4u, next);
    put(rt, out + 0xCu, node);
    give(ctx, out);
}

} // namespace st_08C34650
} // namespace gt::game

GT_DECOMP(0x08C34650u, gt::game::st_08C34650::func_08C34650, gt::ReturnKind::Word);
GT_DECOMP(0x08C47924u, gt::game::st_08C34650::func_08C47924, gt::ReturnKind::Word);
GT_DECOMP(0x08C48004u, gt::game::st_08C34650::func_08C48004, gt::ReturnKind::Word);
