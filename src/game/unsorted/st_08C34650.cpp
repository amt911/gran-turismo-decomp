// Structured rewrites of functions from 08C34650 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08C34650
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C34650;

// Erases the nodes [a1, a2) of the list a0: the whole list through 0x08C345A8 when a1 is the first node and a2 the sentinel,
// otherwise unlinks each node, releases its record and frees it while counting a0's +0x14 down.
GT_FUNCTION(0x08C34650u, func_08C34650, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 list = a0, first = a1, end = a2;
    Frame frame(game, 0x40u);
    const u32 sentinel = list + 4u;
    if (word(game, list + 0xCu) == first && end == sentinel) {
        func_08C345A8(game, list, word(game, list + 8u));
        put(game, list + 0x10u, sentinel);
        put(game, list + 0x14u, 0u);
        put(game, list + 0xCu, sentinel);
        put(game, list + 8u, 0u);
        return;
    }
    if (first == end) return;
    constexpr u32 kRecordSentinel = 0x08D74FD0u;
    u32 node = first;
    u32 remaining;
    do {
        const u32 next = func_08B5F100(game, node);
        const u32 removed = func_08B5F444(game, node, sentinel);
        const u32 record = word(game, removed + 0x10u);
        const u32 block = record - 0xCu;
        if (block != kRecordSentinel) {
            if (signed_of(func_08B60804(game, record - 4u, 0xFFFFFFFFu)) <= 0) {
                func_08B8542C(game, block);
            }
        }
        func_08A5BC54(game, removed);
        remaining = word(game, list + 0x14u) - 1u;
        put(game, list + 0x14u, remaining);
        node = next;
    } while (end != node);
}

// Inserts the 0x54-byte element *value before `position` in the vector {begin, end, capacity end}, doubling the storage
// when it is full.
GT_FUNCTION(0x08C47924u, func_08C47924, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 vector = a0, position = a1, value = a2;
    Frame frame(game, 0x80u);
    // Exact divisions by 0x54: a shift, then the inverse of 21.
    constexpr u32 kInverse21 = 0x3CF3CF3Du;
    u32 end = word(game, vector + 4u);
    if (end != word(game, vector + 8u)) {
        if (end != 0u) {
            copy_element_r15(game, end, end - 0x54u);
            end = word(game, vector + 4u);
        }
        const u32 kept = frame.at(4u);
        put(game, vector + 4u, end + 0x54u);
        copy_element_r15(game, kept, value);
        u32 to = end - 0x54u;
        const s32 moves = signed_of(static_cast<u32>(signed_of(to - position) >> 2) * kInverse21);
        u32 from = to;
        for (s32 i = 0; i < moves; ++i) {
            from -= 0x54u;
            copy_element_r15(game, to, from);
            to -= 0x54u;
        }
        (void)(copy_element_r15(game, position, kept));
        return;
    }
    const u32 begin = word(game, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2) * kInverse21;
    if (size == 0x030C30C3u) func_08B5ADDC(game, 0x08CB4AD4u);
    u32 bytes = 0x54u;
    if (size != 0u) {
        const u32 doubled = size * 2u;
        bytes = doubled < size ? 0xFFFFFFFCu : doubled * 0x54u;
    }
    u32 block = 0u;
    u32 old_begin = begin;
    if (bytes != 0u) {
        block = static_cast<u32>(gt_libc_malloc(game, bytes));
        old_begin = word(game, vector);
    }
    const u32 slot = func_08C47034(game, old_begin, position, block);
    if (slot != 0u) copy_element_r15(game, slot, value);
    const u32 new_end = func_08C47034(game, position, word(game, vector + 4u), slot + 0x54u);
    func_08C47024(game, word(game, vector), word(game, vector + 4u));
    const u32 stale = word(game, vector);
    if (stale != 0u) {
        gt_libc_free(game, stale);
    }
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, new_end);
    put(game, vector, block);
}

// Takes a slot index from source[+8] (0x08C46D74), counts pool[+4] down, links the node source[+0xC] to it (or records
// the index in the pool's halfwords), and fills out = {source byte, source[+4], slot address or 0, node}. Returns out.
GT_FUNCTION(0x08C48004u, func_08C48004, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 out = a0, pool = a1, source = a2;
    Frame frame(game, 0x20u);
    const u32 links = pool + 0xCu;
    const u32 node = word(game, source + 0xCu);
    const u32 found = func_08C46D74(game, word(game, source + 8u), links);
    const s32 index = static_cast<s16>(found);
    put(game, pool + 4u, word(game, pool + 4u) - 1u);
    if (node != 0u) {
        func_08C46DAC(game, node, static_cast<u32>(index), links, links);
        if (index == -1) {
            const u32 first_node = word(game, word(game, pool + 8u));
            // Exact division by 240: a shift, then the inverse of 15.
            put16(game, pool + 2u, static_cast<u32>(signed_of(node - first_node) >> 4) * 0xEEEEEEEFu);
        }
    } else {
        put16(game, pool, static_cast<u32>(index));
        if (index == -1) put16(game, pool + 2u, static_cast<u32>(index));
    }
    u32 slot = 0u;
    if (index >= 0) slot = word(game, word(game, pool + 8u)) + static_cast<u32>(index) * 240u;
    const u32 kind = u8_at(game, source), next = word(game, source + 4u);
    put(game, out + 8u, slot);
    put8(game, out, kind);
    put(game, out + 4u, next);
    put(game, out + 0xCu, node);
}

} // namespace gt::game
