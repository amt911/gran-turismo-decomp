// Functions from 08B00000 on, in address order.
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// func_08B00220(this): the words 0, 1, 2, 3 are copied to 4, 5, 6, 7 and the words 8, 9, 10 to 11, 12, 13; this[0xE2] (a halfword) |= 0x2000;
// func_08AFED50(this, this, this + 0x20, w1, t0 = w2, t1 = w3, t2 = w8, t3 = w9) runs, then func_08AFEA88(this) and the tail call func_08AFFCF4(this).
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08B00220u, func_08B00220, Void, (Game &game, u32 self, float f0)) {
    const u32 flags = u16_at(game, self + 0xE2u);
    const u32 w0 = word(game, self), w1 = word(game, self + 4u), w2 = word(game, self + 8u), w3 = word(game, self + 0xCu);
    const u32 w8 = word(game, self + 0x20u), w9 = word(game, self + 0x24u), w10 = word(game, self + 0x28u);
    put(game, self + 0x10u, w0);
    put(game, self + 0x14u, w1);
    put(game, self + 0x18u, w2);
    put(game, self + 0x1Cu, w3);
    put(game, self + 0x2Cu, w8);
    put(game, self + 0x30u, w9);
    put(game, self + 0x34u, w10);
    put16(game, self + 0xE2u, static_cast<u16>(flags | 0x2000u));
    {
        Frame frame(game, 0x10u);
        func_08AFED50(game, self, self, self + 0x20u, f0);
        func_08AFEA88(game, self);
    }
    func_08AFFCF4(game, self);
}

GT_FUNCTION(0x08B00764u, func_08B00764, Word, (Game &game, u32 first, u32 second, u32 third)) {
    (void)first;
    (void)second;
    (void)third;
    return func_08B0066C(game, first, second, third, first, first + 0x20u);
}

// func_08B00DF0(element, list): unless the element's flag 4 (+0xE2) is set, walks the chain of
// 8-byte nodes from the element's first index (+0xEC; the nodes at list->+0x44, each with the next
// index at +6, negative to end) clearing bit 0 of every node.
GT_FUNCTION(0x08B00DF0u, func_08B00DF0, Void, (Game &game, u32 element, u32 a1)) {
    const u32 nodes_at = a1 + 0x44u;
    auto index = s16_at(game, element + 0xECu);
    if (index < 0 || (u16_at(game, element + 0xE2u) & 4u) != 0u) return;
    u32 node = word(game, nodes_at) + static_cast<u32>(index) * 8u;
    while (node != 0u) {
        put16(game, node, static_cast<u16>(u16_at(game, node) & ~1u));
        index = s16_at(game, node + 0x6u);
        if (index < 0) return;
        node = word(game, nodes_at) + static_cast<u32>(index) * 8u;
    }
}

// Removes the elements of a container's chain that the owner does not keep, updating the owner's head index.
// `owner` is the owner object and `container` the container whose chain and records are inspected.
GT_FUNCTION(0x08B00E90u, func_08B00E90, Void, (Game &game, u32 owner, u32 container)) {
    Frame frame(game, 0xB0u);
    const u32 chain = frame.at(0x60u);
    const u32 iterator = frame.at(0x80u);
    const u32 answer = frame.at(0x90u);

    const s32 head = s16_at(game, owner + 0xECu);
    if (head < 0) return;

    // The chain block for the head element, and the iterator on it.
    const u32 vector = container + 0x44u;
    const u32 base = word(game, vector);
    const u32 first = base + (static_cast<u32>(head) << 3);
    s32 first_index = -1;
    if (first != 0u) first_index = static_cast<std::int16_t>(static_cast<s32>(first - base) >> 3);
    put16(game, chain, static_cast<std::uint16_t>(first_index));
    put16(game, chain + 2u, 0xFFFFu);
    put(game, chain + 4u, 0u);
    put(game, chain + 8u, vector);
    u32 element = 0u;
    if (first_index >= 0) element = word(game, vector) + (static_cast<u32>(first_index) << 3);
    put(game, iterator, word(game, frame.at(0x40u)));
    put(game, iterator + 4u, vector);
    put(game, iterator + 8u, element);
    put(game, iterator + 0xCu, 0u);

    while (element != 0u) {
        bool keep = (u16_at(game, element) & 1u) != 0u;
        if (!keep) {
            const u32 record = word(game, container) + static_cast<u32>(s16_at(game, element + 2u)) * 0xF0u;
            keep = (u16_at(game, record + 0xE2u) & u16_at(game, owner + 0xE2u) & 4u) != 0u;
        }
        if (!keep) {
            func_08C46854(game, answer, chain, iterator);
            put(game, iterator, word(game, answer));
            put(game, iterator + 4u, word(game, answer + 4u));
            put(game, iterator + 8u, word(game, answer + 8u));
            put(game, iterator + 0xCu, word(game, answer + 0xCu));
            func_08B016F4(game, container, element);
            element = word(game, iterator + 8u);
            continue;
        }
        put(game, iterator + 0xCu, element);
        const s32 next = s16_at(game, element + 6u);
        put(game, iterator + 8u, next >= 0 ? word(game, word(game, iterator + 4u)) + (static_cast<u32>(next) << 3) : 0u);
        element = word(game, iterator + 8u);
    }
    put16(game, owner + 0xECu, static_cast<std::uint16_t>(u16_at(game, chain)));
}

// 0x08B01070 (a0 = a node holding a signed half index at +4, a1 = the container): a negative index answers itself; else
// the record at container[+0x60] + index * 84 is walked through its signed half link at +0x52, each handed to
// 0x08B014BC(container, record, next * 84, next); +4 becomes 0xFFFF and v0 = -1.
GT_FUNCTION(0x08B01070u, func_08B01070, Void, (Game &game, u32 self, u32 container)) {
    Frame frame(game, 0x50u);
    const s32 first = s16_at(game, self + 4u);
    if (first < 0) {
        return;
    }
    u32 record = word(game, container + 0x60u) + 84u * static_cast<u32>(first);
    while (record != 0u) {
        const s32 next = s16_at(game, record + 0x52u);
        const u32 following =
            next >= 0 ? word(game, container + 0x60u) + 84u * static_cast<u32>(next) : 0u;
        func_08B014BC(game, container, record);
        record = following;
    }
    put16(game, self + 4u, 0xFFFFFFFFu);
}

// 0x08B01154 (a0 = a record, a1 = an object): follows the chain of 84-byte nodes at *(a1 + 0x60) starting from the record's
// signed halfword at +4 (a negative start ends at once, v0 = it): each node's byte +0x51 is cleared and its halfword +0x52
// gives the next index; v0 = 12 * the negative index that ended the chain, or 0 when a node is missing.
GT_FUNCTION(0x08B01154u, func_08B01154, Void, (Game &game, u32 a0, u32 object)) {
    Frame frame(game, 0x30u);
    u32 index = static_cast<u32>(static_cast<s16>(u16_at(game, a0 + 4u)));
    if (static_cast<s32>(index) < 0) {
        return;
    }
    u32 node = word(game, object + 0x60u) + 84u * index;
    for (;;) {
        if (node == 0u) return;
        put8(game, node + 0x51u, 0u);
        index = static_cast<u32>(static_cast<s16>(u16_at(game, node + 0x52u)));
        if (static_cast<s32>(index) < 0) return;
        node = word(game, object + 0x60u) + 84u * index;
    }
}

// func_08B0151C(this): the virtual +0xC (object, this) of every object in the array +0xA8..+0xAC.
GT_FUNCTION(0x08B0151Cu, func_08B0151C, Void, (Game &game, u32 self)) {
    const u32 end = word(game, self + 0xACu);
    Frame frame(game, 0x10u);
    for (u32 at = word(game, self + 0xA8u); at != end; at += 4u) {
        const u32 object = word(game, at);
        call_pointer(game, word(game, word(game, object) + 0xCu), {object, self});
    }
}

GT_FUNCTION(0x08B0157Cu, func_08B0157C, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 argument_value = frame.at(0x0u);
    put(game, argument_value, a1);
    const u32 found = func_08C47208(game, word(game, self + 0xA8u), word(game, self + 0xACu), argument_value);
    if (word(game, self + 0xACu) != found) func_08C47150(game, self + 0xA8u, found);
}

// 0x08B0162C: appends a1 to the queue at a0+0x38. When its word at +4 equals the one at +8 (and after the same check
// for a null +4, which stores 4) 0x08C47468(queue, +4 word, &a1, queue) grows it; otherwise the word at +4 is written
// and the pointer advanced by 4. v0 is the queue's word at +8 (the grow call's result on that path).
GT_FUNCTION(0x08B0162Cu, func_08B0162C, Void, (Game &game, u32 a0, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 queue = a0 + 0x38u;
    put(game, frame.at(0x0u), value);
    const u32 begin = word(game, queue + 0x4u), capacity = word(game, queue + 0x8u);
    if (begin == capacity) {
        func_08C47468(game, queue, begin, frame.at(0x0u));
        return;
    }
    if (begin == 0u) {
        put(game, queue + 0x4u, 4u);
        return;
    }
    put(game, begin, value);
    put(game, queue + 0x4u, word(game, queue + 0x4u) + 4u);
}

// 0x08B018A4 (a0 = the table's owner, a1 = an index): the record is the word at +0 of a0 plus 240 bytes per index.
// When bit 7 of its u16 at +0xE2 is set, the halfword index is pushed into the container at a0 + 0x2C — the cursor at
// +0x30 is compared with +0x34, a full container goes to 0x08C47EA4(container, cursor, &half), otherwise the half is
// stored and the cursor reloaded and advanced by two (a null cursor becomes 2, as the branch-likely pair leaves it) —
// and the bits 0x2084 are cleared, that being v0. A clear bit changes nothing and answers 0.
GT_FUNCTION(0x08B018A4u, func_08B018A4, Word, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x20u);
    const u32 record = word(game, self) + index * 240u;
    const u32 flags = u16_at(game, record + 0xE2u);
    if ((flags & 0x80u) == 0u) return 0u;
    const u16 half = static_cast<u16>(index);
    const u32 container = self + 0x2Cu;
    const u32 cursor = word(game, container + 0x4u);
    if (cursor == word(game, container + 0x8u)) {
        put16(game, frame.at(0u), half);
        func_08C47EA4(game, container, cursor, frame.at(0u));
    } else {
        if (cursor != 0u) {
            put16(game, cursor, half);
            put(game, container + 0x4u, word(game, container + 0x4u) + 2u);
        } else {
            put(game, container + 0x4u, 0x2u);
        }
    }
    const u32 cleared = u16_at(game, record + 0xE2u) & 0xDF7Bu;
    put16(game, record + 0xE2u, static_cast<u16>(cleared));
    return cleared;
}

// 08B01A9C: a lookup; when it answers nothing, a second lookup and a store of the half-word fields of the record.
GT_FUNCTION(0x08B01A9Cu, func_08B01A9C, Word, (Game &game, u32 self, u32 key, u32 index)) {
    Frame frame(game, 0x10u);
    u32 record = func_08B01804(game, self, key, index);
    if (record == 0u) {
        record = func_08B01934(game, self, key, index);
        if (record != 0u) {
            const u32 base = word(game, self) + ((key << 8u) - (key << 4u));
            put16(game, record + 6u, static_cast<u32>(s16_at(game, base + 0xECu)));
            const s32 delta = static_cast<s32>(record - word(game, self + 0x44u));
            put16(game, base + 0xECu, static_cast<u32>(delta >> 3));
        }
    }
    return record;
}

// Pushes a 6-byte node on the list at +0x88 and returns the new count.
GT_FUNCTION(0x08B0208Cu, func_08B0208C, Word, (Game &game, u32 self, u32 node)) {
    const u32 list = self + 0x88u;
    put16(game, node + 0x4u, u16_at(game, self + 0x88u));
    s32 index = -1;
    if (node != 0u) {
        const u32 base = word(game, word(game, self + 0x90u));
        const u32 halves = static_cast<u32>(static_cast<s32>(node - base) >> 1);
        index = static_cast<s16>(halves * 0xAAAAAAABu);
    }
    const s32 head = s16_at(game, list);
    const u32 index16 = static_cast<u32>(index);
    if (head == -1) put16(game, list + 0x2u, static_cast<u16>(index16));
    const u32 count = word(game, list + 0x4u);
    put16(game, list, static_cast<u16>(index16));
    put(game, list + 0x4u, count + 1u);
    return count + 1u;
}

// func_08B023C4(pool, item) -> the item's 6-byte slot (pool +0x7C): the one it holds (flag 0x4000 of
// +0xE2, index +0xEA), else a new one from func_08B0225C linked at the head of the pool's list (+0x98:
// head, tail, count) and stamped with the item's index (240-byte items from pool +0x0) and a use count.
GT_FUNCTION(0x08B023C4u, func_08B023C4, Word, (Game &game, u32 pool, u32 item)) {
    u32 result = 0u;
    constexpr u32 kThirdInverse = 0xAAAAAAABu, kFifteenthInverse = 0xEEEEEEEFu;  // exact division by 3, 15
    if ((u16_at(game, item + 226u) & 0x4000u) != 0u) {
        return word(game, pool + 124u) + static_cast<u32>(s16_at(game, item + 234u)) * 6u;
    }
    u32 slot;
    {
        Frame frame(game, 0x10u);
        slot = func_08B0225C(game, pool);
    }
    result = slot;
    if (slot == 0u) return result;
    const u32 list = pool + 152u;
    put16(game, slot + 4u, static_cast<u16>((static_cast<u32>(s16_at(game, list)))));
    const auto from_list = static_cast<u32>(static_cast<s32>(slot - word(game, word(game, pool + 160u))) >> 1) * kThirdInverse;
    const u32 index = static_cast<u32>(static_cast<s16>(from_list));
    if (s16_at(game, list) == -1) put16(game, list + 2u, static_cast<u16>(index));
    put16(game, list, static_cast<u16>(index));
    put(game, list + 4u, word(game, list + 4u) + 1u);
    const u32 flags = u16_at(game, item + 226u);
    put16(game, item + 238u, 0xFFFFu);
    const u32 own = static_cast<u32>(static_cast<s32>(slot - word(game, pool + 124u)) >> 1) * kThirdInverse;
    put16(game, item + 226u, static_cast<u16>((flags | 0x4000u)));
    put16(game, item + 234u, static_cast<u16>(own));
    const u32 number = static_cast<u32>(static_cast<s32>(item - word(game, pool)) >> 4) * kFifteenthInverse;
    const u32 uses = u16_at(game, slot + 2u);
    const auto count = static_cast<u32>((static_cast<s32>(uses << 18) >> 18) + 1);
    put16(game, slot, static_cast<u16>(number));
    put16(game, slot + 2u, static_cast<u16>(((uses & ~0x3FFFu) | (count & 0x3FFFu))));
    return result;
}

// Walks a list of nodes, returning each to the pool's free list, then empties the list.
GT_FUNCTION(0x08B024DCu, func_08B024DC, Word, (Game &game, u32 self)) {
    const u32 list = self + 0x98u;
    const s32 first = s16_at(game, self + 0x98u);
    Frame frame(game, 0x20u);
    u32 node = 0u;
    if (first >= 0) node = word(game, word(game, self + 0xA0u)) + static_cast<u32>(first) * 6u;
    const u32 table = word(game, list + 0x8u);
    const u32 pool = self + 0x88u;
    while (node != 0u) {
        const s32 next = s16_at(game, node + 0x4u);
        u32 following = 0u;
        if (next >= 0) following = word(game, table) + static_cast<u32>(next) * 6u;
        put16(game, node + 0x4u, u16_at(game, self + 0x88u));
        const u32 base = word(game, word(game, self + 0x90u));
        const u32 halves = static_cast<u32>(static_cast<s32>(node - base) >> 1);
        const u32 index = halves * 0xAAAAAAABu;
        const auto half_index = static_cast<u16>(index);
        node = following;
        if (s16_at(game, pool + 0x0u) == -1) put16(game, pool + 0x2u, half_index);
        const u32 count = word(game, pool + 0x4u);
        put16(game, pool + 0x0u, half_index);
        put(game, pool + 0x4u, count + 1u);
    }
    put16(game, list + 0x2u, 0xFFFFu);
    put(game, list + 0x4u, 0u);
    put16(game, list + 0x0u, 0xFFFFu);
    return 0xFFFFFFFFu;
}

// 0x08B025D4(self, index): with the 0x4000 flag set on the record at word(self) + index*0xF0, reorders that record in
// the 0xE8/0xEA/0xE2 link fields: the 6-byte table entry at self+0x7C + (s16)record[0xEA]*6 is looked up in the map
// rooted at self+0xA0 (08C46D74 / 08C48004), the chosen index is written back and the matching map node is taken
// (08C48120). Then 08B01778 rebuilds and the record is linked into the ring at self+0xC (index at self+0x1C, nodes at
// word(self+0x24), 0xF0 bytes each). The stack words with no store (0x30, 0x34, 0x50, 0x70's upper bytes) are read as the
// original reads them: the frame's own stale contents, not a modelled value.
GT_FUNCTION(0x08B025D4u, func_08B025D4, Void, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0xF0u);
    const u32 base = word(game, self);
    const u32 record = base + index * 0xF0u;
    func_08AFD994(game, record, self);
    if ((u16_at(game, record + 0xE2u) & 0x4000u) != 0u) {
        const u32 table = word(game, self + 0x7Cu);
        const u32 slot = table + static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, record + 0xEAu)))) * 6u;
        const s32 entry = static_cast<s16>(u16_at(game, slot));
        put8(game, frame.at(0x70u), self);
        const u32 p10 = word(game, frame.at(0x70u));
        const u32 p30 = word(game, frame.at(0x30u));
        const u32 p34 = word(game, frame.at(0x34u));
        const u32 target = base + static_cast<u32>(entry) * 0xF0u;
        put(game, frame.at(0x10u), p10);
        put(game, frame.at(0x00u), p30);
        put(game, frame.at(0x04u), p34);
        put(game, frame.at(0x7Cu), 0u);
        put(game, frame.at(0x78u), target);
        put(game, frame.at(0x74u), self);
        put(game, frame.at(0x40u), p10);
        put(game, frame.at(0x44u), self);
        put(game, frame.at(0x48u), target);
        put(game, frame.at(0x4Cu), 0u);
        put(game, frame.at(0xA0u), p10);
        put(game, frame.at(0xA4u), self);
        put(game, frame.at(0xA8u), target);
        put(game, frame.at(0xACu), 0u);
        put(game, frame.at(0x3Cu), 0u);
        put(game, frame.at(0x38u), 0u);
        put(game, frame.at(0x90u), p30);
        put(game, frame.at(0x94u), p34);
        put(game, frame.at(0x98u), 0u);
        put(game, frame.at(0x9Cu), 0u);
        put(game, frame.at(0x14u), self);
        put(game, frame.at(0x18u), target);
        put(game, frame.at(0x1Cu), 0u);
        put(game, frame.at(0x08u), 0u);
        put(game, frame.at(0x0Cu), 0u);
        put(game, frame.at(0x84u), 0u);
        put8(game, frame.at(0x8Cu), u8_at(game, frame.at(0x10u)));
        put(game, frame.at(0x88u), self);
        s32 node_index = -1;
        if (target != 0u) {
            const u32 shifted = static_cast<u32>(static_cast<s32>(target - base) >> 4);
            node_index = static_cast<s16>(shifted * 0xEEEEEEEFu);
        }
        put16(game, frame.at(0x82u), static_cast<u16>(-1));
        put16(game, frame.at(0x80u), static_cast<u16>(node_index));
        u32 walk = 0u;
        if (node_index >= 0) walk = word(game, self) + static_cast<u32>(node_index) * 0xF0u;
        put(game, frame.at(0xA4u), self);
        put8(game, frame.at(0x60u), u8_at(game, frame.at(0x8Cu)));
        put(game, frame.at(0xA8u), walk);
        put(game, frame.at(0xA0u), word(game, frame.at(0x60u)));
        put(game, frame.at(0x6Cu), 0u);
        put(game, frame.at(0x68u), walk);
        put(game, frame.at(0x64u), self);
        put(game, frame.at(0xACu), 0u);
        for (;;) {
            const u32 current = word(game, frame.at(0xA8u));
            if (current == 0u) break;
            if (record == current) {
                func_08C48004(game, frame.at(0xB0u), frame.at(0x80u), frame.at(0xA0u));
                put(game, frame.at(0xA0u), word(game, frame.at(0xB0u)));
                put(game, frame.at(0xA4u), word(game, frame.at(0xB4u)));
                put(game, frame.at(0xA8u), word(game, frame.at(0xB8u)));
                put(game, frame.at(0xACu), word(game, frame.at(0xBCu)));
            } else {
                put(game, frame.at(0xACu), current);
                const u32 next = func_08C46D74(game, current, frame.at(0xA0u), self);
                const s32 next_index = static_cast<s16>(static_cast<u16>(next));
                if (next_index >= 0) put(game, frame.at(0xA8u), word(game, word(game, frame.at(0xA4u))) + static_cast<u32>(next_index) * 0xF0u);
                else put(game, frame.at(0xA8u), 0u);
            }
        }
        const u32 chosen = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, frame.at(0x80u)))));
        put16(game, slot, static_cast<u16>(chosen));
        if (static_cast<s32>(chosen) < 0) put16(game, slot + 2u, static_cast<u16>(u16_at(game, slot + 2u) | 0x8000u));
    }
    func_08B01778(game, self, index);
    const s32 link = static_cast<s16>(u16_at(game, self + 0x1Cu));
    const u32 links = word(game, self + 0x24u);
    u32 node = 0u;
    if (link >= 0) node = word(game, links) + static_cast<u32>(link) * 0xF0u;
    put(game, frame.at(0xA8u), node);
    put(game, frame.at(0xA4u), links);
    put(game, frame.at(0xA0u), word(game, frame.at(0x50u)));
    put(game, frame.at(0x5Cu), 0u);
    put(game, frame.at(0x58u), node);
    put(game, frame.at(0x54u), links);
    put(game, frame.at(0xACu), 0u);
    for (;;) {
        const u32 current = word(game, frame.at(0xA8u));
        if (current == 0u) break;
        if (record == current) {
            func_08C48120(game, frame.at(0xC0u), self + 0x1Cu, frame.at(0xA0u));
            put(game, frame.at(0x20u), word(game, frame.at(0xC0u)));
            put(game, frame.at(0x24u), word(game, frame.at(0xC4u)));
            put(game, frame.at(0x28u), word(game, frame.at(0xC8u)));
            put(game, frame.at(0x2Cu), word(game, frame.at(0xCCu)));
            break;
        }
        put(game, frame.at(0xACu), current);
        const s32 step = static_cast<s16>(static_cast<u16>(u16_at(game, current + 0xE8u)));
        u32 next = 0u;
        if (step >= 0) next = word(game, word(game, frame.at(0xA4u))) + static_cast<u32>(step) * 0xF0u;
        put(game, frame.at(0xA8u), next);
    }
    const u32 first = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, self + 0x0Cu))));
    const u32 ring = self + 0x0Cu;
    s32 position = -1;
    put16(game, record + 0xE8u, static_cast<u16>(first));
    if (record != 0u) {
        const u32 delta = static_cast<u32>(static_cast<s32>(record - word(game, word(game, self + 0x14u))) >> 4);
        position = static_cast<s16>(delta * 0xEEEEEEEFu);
    }
    if (static_cast<s16>(u16_at(game, ring)) == -1) put16(game, ring + 2u, static_cast<u16>(position));
    put16(game, ring, static_cast<u16>(position));
    const u32 count = word(game, ring + 4u) + 1u;
    put(game, ring + 4u, count);
}

// 0x08B02FA4: tail-calls 0x08B02F64 with a1 / a2 the signed halves at a1 + 0xEA / a2 + 0xEA, scaled by 6 and
// added to the table at a0 + 0x7C.
GT_FUNCTION(0x08B02FA4u, func_08B02FA4, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    const u32 table = word(game, a0 + 0x7Cu);
    const u32 first = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (a1 + 0xEAu))))) * 6u;
    const u32 second = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (a2 + 0xEAu))))) * 6u;
    return func_08B02F64(game, a0, table + first, table + second, a3, a4, a5, a6, a7);
}

// 0x08B0305C: the first call's answer becomes the second argument of the tail call (a0 = this, a2/a3 pass through).
GT_FUNCTION(0x08B0305Cu, func_08B0305C, Word, (Game &game, u32 self, u32 second, u32 third)) {
    Frame frame(game, 0x10u);
    const u32 answer = func_08B023C4(game, self, second);
    frame.close();
    return func_08B02FD4(game, self, answer, second, third);
}

// func_08B030A8(this, compare): sorts the halfword array +0x2C..+0x30 (func_08C496A4 introsort to depth
// 2 * log2(n), then func_08C49140 insertion sort) with the comparator {compare, this}.
GT_FUNCTION(0x08B030A8u, func_08B030A8, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 begin = word(game, a0 + 0x2Cu);
    const u32 end = word(game, a0 + 0x30u);
    Frame frame(game, 0x20u);
    put(game, frame.at(4u), a0);
    put(game, frame.at(0u), a1);
    if (begin == end) return;
    auto n = static_cast<s32>(end - begin) >> 1;
    u32 depth = 0u;
    if (n != 1) {
        do {
            n >>= 1;
            ++depth;
        } while (n != 1);
        depth <<= 1;
    }
    (void)func_08C496A4(game, begin, end, depth, frame.at(0u));
    func_08C49140(game, begin, end, frame.at(0u));
}

// 0x08B03170 (a0 = the object, a1 = a point, a2 = a second argument, a3 = optional float out): walks the 0x10-byte entries of the object from +0xE0 for ((word +0x1FC >> 12)
// & 0xF) of them, the entry address in the stack word at frame + 0 (the callees read it there). For each entry 0x08C46364(0x08C45D84(&cursor), a2) gives a value that
// ends the walk with -1 (nothing written) when it is above 0; otherwise 0x08BBBEC4(a1, 0x08C45D7C(&cursor)) is the distance: when it is above 0 and the value is higher than the
// best so far (-FLT_MAX at first) the best and its index are kept. v0 = the best index (-1 when none); *a3, when set, gets the negated best value.
GT_FUNCTION(0x08B03170u, func_08B03170, Word, (Game &game, u32 object, u32 point, u32 argument_value, u32 out)) {
    Frame frame(game, 0x40u);
    u32 best_index = 0xFFFFFFFFu;
    float best = std::bit_cast<float>(0xFF7FFFFFu);
    const u32 end = object + 0xE0u + (((word(game, object + 0x1FCu) >> 12) & 0xFu) << 4);
    u32 cursor = object + 0xE0u;
    put(game, frame.at(0u), cursor);
    if (cursor != end) {
        u32 index = 0u;
        do {
            const u32 handle = func_08C45D84(game, frame.at(0u));
            const float answer = func_08C46364(game, handle, argument_value);
            const float reach = answer;
            if (0.0f < reach) {
                return 0xFFFFFFFFu;
            }
            const u32 second = func_08C45D7C(game, frame.at(0u));
            const float answer_2 = func_08BBBEC4(game, point, second);
            const float distance = answer_2;
            cursor = word(game, frame.at(0u)) + 0x10u;
            if (!(distance <= 0.0f) && !(reach <= best)) {
                best = reach;
                best_index = index;
            }
            ++index;
            put(game, frame.at(0u), cursor);
        } while (cursor != end);
    }
    if (out != 0u) put_float(game, out, -best);
    return best_index;
}

// 0x08B03408(dst, a1, source): copies a float3 into the stack's first three slots, appends 1.0f and calls func_08B03170.
GT_FUNCTION(0x08B03408u, func_08B03408, Word, (Game &game, u32 a0, u32 a1, u32 source, u32 a3)) {
    const u32 x = word(game, source);
    const u32 y = word(game, source + 4u);
    const u32 z = word(game, source + 8u);
    {
        Frame frame(game, 0x20u);
        put(game, frame.at(0x0u), x);
        put(game, frame.at(0x4u), y);
        put(game, frame.at(0x8u), z);
        put(game, frame.at(0xCu), 0x3F800000u);
        return func_08B03170(game, a0, a1, frame.at(0x0u), a3);
    }
}

GT_FUNCTION(0x08B039F0u, func_08B039F0, Word, (Game &game, u32 self)) {
    return func_08B05500(game, word(game, self + 0x00000000u));
}

// func_08B039F8(this): func_08B05DC4(the object +0x0 + 0xC8) (tail call).
GT_FUNCTION(0x08B039F8u, func_08B039F8, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_08B05DC4(game, word(game, a0) + 200u, a1, a2);
}

GT_FUNCTION(0x08B03A04u, func_08B03A04, Void, (Game &game, u32 self, u32 a1)) {
    func_08B025D4(game, word(game, self), a1);
}

GT_FUNCTION(0x08B03A0Cu, func_08B03A0C, Word, (Game &game, u32 self, u32 a1)) {
    return func_08B018A4(game, word(game, self + 0x00000000u), a1);
}

GT_FUNCTION(0x08B03A14u, func_08B03A14, Word, (Game &game, u32 self, u32 a1)) {
    return func_08B01778(game, word(game, self + 0x00000000u), a1);
}

GT_FUNCTION(0x08B03A1Cu, func_08B03A1C, Void, (Game &game, u32 self, u32 a1)) {
    func_08B0162C(game, word(game, self), a1);
}

GT_FUNCTION(0x08B03A24u, func_08B03A24, Word, (Game &game, u32 self, u32 a1)) {
    return func_08B015D4(game, word(game, self + 0x00000000u), a1);
}

// func_08B03A2C(this, v): the byte +0xC4 of the object +0x0 = v.
GT_FUNCTION(0x08B03A2Cu, func_08B03A2C, Void, (Game &game, u32 a0, u32 a1)) {
    put8(game, word(game, a0) + 196u, a1 & 255u);
}

GT_FUNCTION(0x08B03A38u, func_08B03A38, Word, (Game &game, u32 self, u32 a1)) {
    return func_08B01680(game, word(game, self + 0x00000000u), a1);
}

GT_FUNCTION(0x08B03A40u, func_08B03A40, Void, (Game &game, u32 self, u32 a1)) {
    func_08B0157C(game, word(game, self + 0x00000000u), a1);
}

// func_08B03BB4(holder **h, i) -> &(**h)[i] (stride 0xF0).
GT_FUNCTION(0x08B03BB4u, func_08B03BB4, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, word(game, a0)) + a1 * 0xF0u;
}

} // namespace gt::game
