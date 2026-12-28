// Structured rewrites of functions from 08C34650 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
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
        const u32 first = word(rt, from + offset);
        const u32 second = word(rt, from + offset + 4u);
        const u32 third = word(rt, from + offset + 8u);
        const u32 fourth = word(rt, from + offset + 12u);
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
GT_FUNCTION(0x08C34650u, func_08C34650, Void, (Game &game, Ptr<Object_08C345A8> a0, Ptr<Object_08B5F174> a1, Ptr<Object_08B5F174> a2)) {
    const Ptr<Object_08C345A8> list = a0;
    const Ptr<Object_08B5F174> first = a1;
    const Ptr<Object_08B5F174> end = a2;
    GT_FRAME(0x40u);
    const Ptr<Object_08B5F174> sentinel = address_of(list->f4);
    if (list->f4.f8.f0 == first && end == sentinel) {
        func_08C345A8(game, list, pointer_cast<Object_08B5F174>(list->f4.f4.f0));
        list->f4.fC.f0 = sentinel;
        list->f4.f10.f0 = 0u;
        list->f4.f8.f0 = sentinel;
        list->f4.f4.f0 = 0u;
        return;
    }
    if (first == end) return;
    constexpr u32 kRecordSentinel = &g_08D74FD0;
    Ptr<Object_08B5F174> node = first;
    u32 remaining;
    do {
        const Ptr<Object_08B5F174> next = func_08B5F100(game, pointer_cast<Object_08B5F100>(node));
        const Ptr<Object_08C34650_removed> removed = func_08B5F444(game, node, sentinel);
        const u32 record = removed->f10;
        const u32 block = record - 0xCu;
        if (block != kRecordSentinel) {
            if (signed_of(func_08B60804(game, record - 4u, 0xFFFFFFFFu)) <= 0) {
                func_08B8542C(game, block);
            }
        }
        func_08A5BC54(game, removed);
        remaining = list->f4.f10.f0 - 1u;
        list->f4.f10.f0 = remaining;
        node = next;
    } while (end != node);
}

// Inserts the 0x54-byte element *value before `position` in the vector {begin, end, capacity end}, doubling the storage
// when it is full.
GT_FUNCTION(0x08C47924u, func_08C47924, Void, (Game &game, Ptr<Object_089AFA10_2> a0, Ptr<Object_08C46F94_1> a1, u32 a2)) {
    const Ptr<Object_089AFA10_2> vector = a0;
    const Ptr<Object_08C46F94_1> position = a1;
    const u32 value = a2;
    GT_FRAME(0x80u);
    // Exact divisions by 0x54: a shift, then the inverse of 21.
    constexpr u32 kInverse21 = 0x3CF3CF3Du;
    Ptr<Object_08C46F94_1> end = vector->f4;
    if (end != vector->f8) {
        if (end != 0u) {
            copy_element_r15(game, end, end - 0x54u);
            end = vector->f4;
        }
        const u32 kept = frame.at(4u);
        vector->f4 = end + 0x54u;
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
    const Ptr<Object_08B014BC_1> begin = vector->f0;
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2) * kInverse21;
    if (size == 0x030C30C3u) func_08B5ADDC(game, text_08CB4AD4);
    u32 bytes = 0x54u;
    if (size != 0u) {
        const u32 doubled = size * 2u;
        bytes = doubled < size ? 0xFFFFFFFCu : doubled * 0x54u;
    }
    Ptr<Object_08B014BC_1> block = 0u;
    Ptr<Object_08B014BC_1> old_begin = begin;
    if (bytes != 0u) {
        block = static_cast<u32>(gt_libc_malloc(game, bytes));
        old_begin = vector->f0;
    }
    const Ptr<Object_08C47924_slot> slot = func_08C47034(game, pointer_cast<Object_08C46F94_1>(old_begin), position, block);
    if (slot != 0u) copy_element_r15(game, slot, value);
    const Ptr<Object_08C46F94_1> new_end = func_08C47034(game, position, vector->f4, address_of(slot->f54));
    func_08C47024(game, vector->f0, vector->f4);
    const Ptr<Object_08B014BC_1> stale = vector->f0;
    if (stale != 0u) {
        gt_libc_free(game, stale);
    }
    vector->f8 = block + bytes;
    vector->f4 = new_end;
    vector->f0 = block;
}

// Takes a slot index from source[+8] (0x08C46D74), counts pool[+4] down, links the node source[+0xC] to it (or records
// the index in the pool's halfwords), and fills out = {source byte, source[+4], slot address or 0, node}. Returns out.
GT_FUNCTION(0x08C48004u, func_08C48004, Void, (Game &game, Ptr<Object_08C48004> a0, Ptr<Object_08C48004_1> a1, Ptr<Object_08C48004_2> a2)) {
    const Ptr<Object_08C48004> out = a0;
    const Ptr<Object_08C48004_1> pool = a1;
    const Ptr<Object_08C48004_2> source = a2;
    GT_FRAME(0x20u);
    const u32 links = pool + 0xCu;
    const Ptr<Object_08C46DA4> node = source->fC;
    const u32 found = func_08C46D74(game, source->f8, links);
    const s32 index = static_cast<s16>(found);
    pool->f4 -= 1u;
    if (node != 0u) {
        func_08C46DAC(game, node, static_cast<u32>(index), links, links);
        if (index == -1) {
            const u32 first_node = pool->f8->f0;
            // Exact division by 240: a shift, then the inverse of 15.
            pool->f2 = static_cast<u32>(signed_of(node - first_node) >> 4) * 0xEEEEEEEFu;
        }
    } else {
        pool->f0 = static_cast<u32>(index);
        if (index == -1) pool->f2 = static_cast<u32>(index);
    }
    u32 slot = 0u;
    if (index >= 0) slot = pool->f8->f0 + static_cast<u32>(index) * 240u;
    const u32 kind = source->f0;
    const u32 next = source->f4;
    out->f8 = slot;
    out->f0 = kind;
    out->f4 = next;
    out->fC = node;
}

} // namespace gt::game
