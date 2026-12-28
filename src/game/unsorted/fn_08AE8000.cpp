// Functions from 08AE8000 on, in address order.
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <bit>

namespace gt::game {

using namespace structured;

// Calls 08AE753C with the value at a1+4 and size 0x18, or 0 when the type at a1 is 9.
GT_FUNCTION(0x08AE8018u, func_08AE8018, Word, (Game &game, Ptr<Object_08AE753C> a0, Ptr<Object_08AE8018_1> entry)) {
    Frame frame(game, 0x10u);
    const u32 type = entry->f0;
    const u32 value = entry->f4;
    u32 size = 0x18u;
    if ((type ^ 0x9u) == 0u) size = 0u;
    return func_08AE753C(game, a0, value, size);
}

GT_FUNCTION(0x08AE8044u, func_08AE8044, DoubleWord, (Game &game, Ptr<Object_08AE74F4> a0)) {
    Frame frame(game, 0x10u);
    return func_08AE74F4(game, a0);
}

// func_08AE8060(this, const request *r): func_08AE6BCC(node + 0x14, node + 0x5C, r's +0x8..+0x14) for each
// node of the ring at +0x1C (next +0x4, a negative +0x8 ends it) whose id +0x8 is r's +0x4.
GT_FUNCTION(0x08AE8060u, func_08AE8060, Void, (Game &game, Ptr<Object_08AE8060> self, Ptr<Object_08AE8060_1> request)) {
    const Ptr<Object_08AE8060_head> head = self->f1C;
    const u32 id = request->f4;
    const u32 a = request->f8;
    const u32 b = request->fC;
    const u32 c = request->f10;
    const u32 d = request->f14;
    Ptr<Object_08AE8060_head> node = static_cast<s32>(head->f8) < 0 ? nullptr : head;
    Frame frame(game, 0x20u);
    while (node != 0u) {
        if (node->f8 == id) (void)func_08AE6BCC(game, address_of(node->f14), address_of(node->f5C), a, b, c, d);
        const Ptr<Object_08AE8060_head> next = node->f4;
        node = static_cast<s32>(next->f8) < 0 ? nullptr : next;
    }
}

// Stores a clamped or flagged byte into a 6-wide table, the rule chosen by the request kind.
GT_FUNCTION(0x08AE8118u, func_08AE8118, Word, (Game &game, Ptr<Object_08AE8118> self, Ptr<Object_08AE8118_1> request)) {
    const u32 kind = request->f8;
    u32 value = request->fC;
    const u32 row = request->f4;
    switch (kind) {
    case 0u:
        value = static_cast<s32>(value) < 0 ? 0u : static_cast<u32>(std::min(static_cast<s32>(value), 3));
        break;
    case 1u:
        value = static_cast<u32>(std::max(static_cast<s32>(value), 0));
        break;
    case 2u:
    case 3u:
    case 4u:
        self->f98 |= (1u << (row & 31u));
        if (value == 0x7Fu) value = 0x80u;
        break;
    case 5u:
        self->f9C |= (1u << (row & 31u));
        if (value == 0x7Fu) value = 0x80u;
        break;
    default:
        break;
    }
    const Ptr<Object_08AE8118_result> slot = row * 6u + self + kind;
    slot->f38 = static_cast<u8>(value);
    return slot;
}

// Calls 08AE65FC on element (a1+4) (6 bytes) of the array at +0x38.
GT_FUNCTION(0x08AE81D4u, func_08AE81D4, Word, (Game &game, Ptr<Object_08AE81D4> a0, Ptr<Object_08AE81D4_1> a1)) {
    const u32 index = a1->f4;
    Frame frame(game, 0x10u);
    return func_08AE65FC(game, address_of(a0->f38[index]));
}

// Walks a list of nodes and updates every valid id of the nodes of one kind.
GT_FUNCTION(0x08AE832Cu, func_08AE832C, Word, (Game &game, Ptr<Object_08AE832C> owner, Ptr<Object_08AE832C_1> options, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08AE832C_head> head = owner->f1C;
    const u32 fourth = options->fC;
    const u32 kind = options->f4;
    u32 flag = static_cast<s32>(head->f8) < 0 ? 1u : 0u;
    Ptr<Object_08AE832C_head> node = flag == 0u ? head : nullptr;
    const Ptr<Object_08AEDBF8_1> third = options->f8;
    while (node != 0u) {
        if (node->f8 == kind) {
            u32 count = node->f36;
            if (static_cast<s8>(count) > 0) {
                s32 index = 0;
                Ptr<s16> slot = address_of(node->f38);
                do {
                    const s32 id = *slot;
                    ++index;
                    ++slot;
                    if (id >= 0) {
                        func_08AEF874(game, static_cast<u32>(id), 7u, third, fourth);
                        count = node->f36;
                    }
                } while (index < static_cast<s8>(count));
            }
        }
        const Ptr<Object_08AE832C_head> next = node->f4;
        flag = static_cast<s32>(next->f8) < 0 ? 1u : 0u;
        node = flag != 0u ? nullptr : next;
    }
    return flag;
}

// Sets the two bytes at +0x52 / +0x53 of every node whose id is the one in the request.
GT_FUNCTION(0x08AE840Cu, func_08AE840C, Word, (Game &game, Ptr<Object_08AE840C> a0, Ptr<Object_08AE840C_1> request)) {
    const Ptr<Object_08AE840C_head> head = a0->f1C;
    const u32 second = request->fC;
    const u32 key = head->f8;
    const u32 id = request->f4;
    u32 ended = static_cast<s32>(key) < 0 ? 1u : 0u;
    Ptr<Object_08AE840C_head> node = ended != 0u ? nullptr : head;
    const u32 first = request->f8;
    while (node != 0u) {
        if (node->f8 == id) {
            node->f52 = static_cast<u8>(first);
            node->f53 = static_cast<u8>(second);
        }
        const Ptr<Object_08AE840C_head> next = node->f4;
        ended = static_cast<s32>(next->f8) < 0 ? 1u : 0u;
        node = ended != 0u ? nullptr : next;
    }
    return ended;
}

// Walks the list from +0x1C up to the first node with a negative id; answers 0.
GT_FUNCTION(0x08AE8464u, func_08AE8464, Word, (Game &game, Ptr<Object_08AE8464> a0)) {
    Ptr<Object_08AE8464_node> node = a0->f1C;
    if (static_cast<s32>(node->f8) < 0) node = 0u;
    while (node != 0u) {
        node = node->f4;
        if (static_cast<s32>(node->f8) < 0) node = 0u;
    }
    return 0u;
}

// func_08AE8464 with other constants:
GT_FUNCTION(0x08AE849Cu, func_08AE849C, Word, (Game &game, Ptr<Object_08AE849C> a0)) {
    Ptr<Object_08AE849C_node> node = a0->f1C;
    if (static_cast<s32>(node->f8) < 0) node = 0u;
    while (node != 0u) {
        node = node->f4;
        if (static_cast<s32>(node->f8) < 0) node = 0u;
    }
    return 0u;
}

GT_FUNCTION(0x08AE84D4u, func_08AE84D4, Word, (Game &game, Ptr<Object_08AE84D4> a0)) {
    Ptr<Object_08AE84D4_node> node = a0->f1C;
    if (static_cast<s32>(node->f8) < 0) node = 0u;
    while (node != 0u) {
        node = node->f4;
        if (static_cast<s32>(node->f8) < 0) node = 0u;
    }
    return 0u;
}

// func_08AE8658(key) -> the word at +0xC of the record found for `key`, or 0.
GT_FUNCTION(0x08AE8658u, func_08AE8658, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08AE8658_record> record = func_08AE655C(game, a0, 0u);
    return record != 0u ? u32(record->fC) : 0u;
}

// 0x08AE8684: looks the key (a1) up in the list that 0x08AE655C(a0, 0) finds: the node's +0x1C word, then the links at +4 while each
// node's +8 word is non-negative. Returns 3 when a node's key matches, 0 when none does, -1 when 0x08AE655C finds nothing.
GT_FUNCTION(0x08AE8684u, func_08AE8684, Word, (Game &game, u32 a0, u32 key)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08AE8684_owner> owner = func_08AE655C(game, a0, 0u);
    s32 answer = -1;
    if (owner != 0u) {
        Ptr<Object_08AE8684_next> node = owner->f1C;
        if (static_cast<s32>(node->f8) < 0) node = 0u;
        answer = 0;
        while (node != 0u) {
            if (node->f8 == key) {
                answer = 3;
                break;
            }
            const Ptr<Object_08AE8684_next> next = node->f4;
            node = static_cast<s32>(next->f8) < 0 ? nullptr : next;
        }
    }
    return static_cast<u32>(answer);
}

// Scans four signed 16-bit fields starting at a0+0x20 (stride 0xC); returns 1 on the first non-zero
// field, else 0.
GT_FUNCTION(0x08AE87C4u, func_08AE87C4, Word, (Game &game, Ptr<Object_08AE87C4> a0)) {
    Ptr<Object_08AE87C4_address> address = a0 + 0x20u;
    u32 count = 0u;
    s32 value = static_cast<s32>(static_cast<u32>(address->f0));
    for (;;) {
        ++count;
        ++address;
        if (value != 0) {
            return 1u;
        }
        if (count >= 4u) {
            return 0u;
        }
        value = static_cast<s32>(static_cast<u32>(address->f0));
    }
}

// 0x08AE8874(self = a0, records = a1 (four 12-byte records), values = a2 (four floats)): for each of the four records
// whose signed halfword +0x20 is not zero, the value at values[i] times the scale 0x08CB6148 (read again for each record) is truncated and added to
// the signed halfword +0x1E; the entry of the 129-column table 0x08CE02A0 at row +0x1C, column (that sum) >> 5 is
// interpolated by (sum & 0x1F) / 32 and the result scaled by the halfword +0x20 (>> 12); that is 0x08AE69A0(self, +0x1A)
// times a per-kind factor: kind 2/3/4/6/7/16/22/28/34 take ((amount + 0x1000) >> 1 - weight + 0x1000) >> 12, kinds 5/8/11
// add 0x08AE69A0's answer, kinds 9/10/17/23/29/35 run 0x08AD986C((amount * 3 << 10) >> 12) first. The result goes to
// 0x08AE6920(self, +0x1A, result); the other kinds call nothing. v0 = 0.
GT_FUNCTION(0x08AE8874u, func_08AE8874, Void, (Game &game, Ptr<u16> self, Ptr<Object_08AE87C4> records, Ptr<float> values)) {
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 record = records + index * 12u;
        const Ptr<Object_08AE87F8_record> fields = record + 0x1Au;  // the record's four signed halfwords: key, row, sum, weight
        const s32 weight = fields->f6;
        if (weight == 0) continue;
        const float scaled = hot::psp_mul(values[index], float_at(game, 0x08CB6148u));
        const s32 key = fields->f0;
        const s32 sum = signed_of(static_cast<u32>(fields->f4) + truncated_word(scaled));
        const s32 row = fields->f2;
        const Ptr<Object_08AE8874_entry> entry = 0x08CE02A0u + static_cast<u32>((row * 129 + (sum >> 5)) * 2);
        const s32 low = entry->f0;
        const s32 high = entry->f2;
        const s32 fraction = sum & 0x1F;
        const s32 slope = signed_of(static_cast<u32>(high - low) * static_cast<u32>(fraction)) >> 5;
        s32 amount = low + slope;
        amount = signed_of(static_cast<u32>(static_cast<s64>(amount) * static_cast<s64>(weight))) >> 12;
        const u32 product = func_08AE69A0(game, self, static_cast<u32>(key));
        u32 argument_value;
        switch (key) {
        case 2: case 3: case 4: case 6: case 7: case 16: case 22: case 28: case 34:
            // ((amount + 0x1000) >> 1) - weight + 0x1000, then the product with 0x08AE69A0's answer
            amount = ((amount + 0x1000) >> 1) - weight + 0x1000;
            argument_value = static_cast<u32>(signed_of(static_cast<u32>(static_cast<s64>(signed_of(product)) * static_cast<s64>(amount))) >> 12);
            break;
        case 5: case 8: case 11:
            argument_value = product + static_cast<u32>(amount);
            break;
        case 9: case 10: case 17: case 23: case 29: case 35: {
            const s32 step = signed_of(static_cast<u32>(amount) * 3u << 10u) >> 12;
            const u32 factor = func_08AD986C(game, static_cast<u32>(step));
            argument_value = static_cast<u32>(signed_of(product * factor) >> 12);
            break;
        }
        default:
            continue;
        }
        func_08AE6920(game, pointer_cast<s16>(self), static_cast<u32>(key), argument_value);
    }
      // the last `slti` of the loop
}

GT_FUNCTION(0x08AE8FACu, func_08AE8FAC, Void, (Game &game, Ptr<Object_08AE8FAC> owner, float scale)) {
    constexpr u32 kTimeScale = 0x08CB614Cu;
    Frame frame(game, 0x70u);
    const Ptr<Object_08AE8EAC> head = owner->f1C;
    const Ptr<Object_08AE8FAC_table> table = address_of(owner->f10->f70);
    const u32 mask_a = owner->f98;
    Ptr<Object_08AE8EAC> node = static_cast<s32>(head->f8) < 0 ? nullptr : head;
    put(game, frame.at(0x20u), owner->f9C);
    if (node == 0u) return;
    const float time_unit = std::bit_cast<float>(word(game, kTimeScale));
    for (;;) {
        const Ptr<Object_08AE8EAC> next_raw = node->f4;
        const Ptr<Object_08AE8EAC> next = static_cast<s32>(next_raw->f8) < 0 ? nullptr : next_raw;
        const Ptr<Object_08AE87C4> record = address_of(node->f5C);
        const u32 flags = func_08AE8EAC(game, node);
        if ((flags & 0x11u) != 1u) {
            func_08AE740C(game, pointer_cast<Object_08AE740C>(node));
        } else {
            owner->fC |= (flags & 0x160u);
            float time = scale;
            if (((word(game, (record + 2u)) & 0xFFFFu) & 0x400u) != 0u) {
                const float steps = static_cast<float>(static_cast<s16>((record->f14 & 0xFFFFu)));
                time = scale * (steps * time_unit);
            }
            const Ptr<float> extra = address_of(node->fA8);
            func_08AE86F8(game, address_of(node->f14), time);
            func_08AE87F8(game, record, extra, time);
            const s32 slot = static_cast<s8>(word(game, (node + 0xBu)) & 0xFFu);
            const u32 bit = static_cast<u32>(slot) & 31u;
            const bool in_a = ((mask_a >> bit) & 1u) != 0u;
            bool build = true;
            if ((table->f0 & 0xFFFFu) == 0u && (record->f0 & 0xFFFFu) == 0u && !in_a &&
                ((word(game, frame.at(0x20u)) >> bit) & 1u) == 0u) {
                build = func_08AE87C4(game, record) != 0u;
            }
            if (build) {
                put(game, frame.at(0u), 0u);
                func_08AD8E24(game, frame.at(0u), pointer_cast<s16>(table));
                func_08AD8E84(game, frame.at(0u), pointer_cast<u16>(record));
                func_08AE8874(game, frame.at(0u), record, extra);
                const u32 changed = (word(game, (frame.at(0u))) & 0xFFFFu);
                if ((changed & 0x10FCu) != 0u || in_a) func_08AE8A1C(game, pointer_cast<Object_08AE8A1C>(node), frame.at(0u));
                if ((changed & 0xB00u) != 0u || ((word(game, frame.at(0x20u)) >> bit) & 1u) != 0u)
                    func_08AE8D50(game, pointer_cast<Object_08AE8D50>(node), frame.at(0u));
                record->f0 &= 0xFFFF0000u;  // sh zero, 0x5C(node)
            }
        }
        node = next;
        if (node == 0u) break;
    }
}

// func_08AE9250(volume): every live voice of the ring at 0x08D40980 loses bits 5, 6 and 8 of +0xC; paused
// ones (bit 2) go to func_08AE91CC, the rest get the volume (times their sound's factor +0x14 by
// 0x08CB6150 when flagged +0x2 bit 10) through func_08AE8FAC, their +0x98 / +0x9C cleared and bit 1
// dropped when no live next sound follows.
GT_FUNCTION(0x08AE9250u, func_08AE9250, Void, (Game &game, float volume)) {
    auto live = [&](Ptr<Object_08AE9250_node_live> node) { return static_cast<s32>(node->f8) < 0 ? 0u : node.address; };
    const Ptr<Object_08AE8FAC> head = live(word(game, 0x08D40980u));
    if (head == 0u) return;
    const float factor = float_at(game, 0x08CB6150u);
    Frame frame(game, 0x20u);
    for (Ptr<Object_08AE8FAC> node = head; node != 0u; node = live(node->f4)) {
        const u32 flags = node->fC;
        const Ptr<Object_08AE9250_sound> sound = node->f10 + 112u;
        node->fC = flags & 0xFFFFFE9Fu;
        if ((flags & 4u) != 0u) {
            (void)func_08AE91CC(game, node);
            continue;
        }
        float level = volume;
        if ((sound->f2 & 1024u) != 0u)
            level = hot::psp_mul(volume, hot::psp_mul(static_cast<float>(sound->f14), factor));
        (void)func_08AE8FAC(game, node, level);
        const Ptr<Object_08AE8EAC> next_sound = node->f1C;
        node->f98 = 0u;
        node->f9C = 0u;
        if (live(pointer_cast<Object_08AE9250_node_live>(next_sound)) == 0u) node->fC &= ~2u;
    }
}

GT_FUNCTION(0x08AE9354u, func_08AE9354, Word, (Game &game)) {
    return word(game, 0x08D409A0u);
}

GT_FUNCTION(0x08AE9360u, func_08AE9360, Word, (Game &game)) {
    return word(game, 0x08D409B8u);
}

GT_FUNCTION(0x08AE936Cu, func_08AE936C, Word, (Game &game)) {
    return word(game, 0x08D409D0u);
}

GT_FUNCTION(0x08AE9378u, func_08AE9378, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08AEB808(game);
    const u32 result = func_08AD8C5C(game, 0x08D4098Cu, 0u);
    func_08AEB82C(game);
    return result;
}

GT_FUNCTION(0x08AE93B4u, func_08AE93B4, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08AEB808(game);
    const u32 result = func_08AD8C5C(game, 0x08D409A4u, 0u);
    func_08AEB82C(game);
    return result;
}

GT_FUNCTION(0x08AE93F0u, func_08AE93F0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08AEB808(game);
    const u32 result = func_08AD8C5C(game, 0x08D409BCu, 0u);
    func_08AEB82C(game);
    return result;
}

// 0x08AE942C (a0 = an index): clears the 0x08D40A38 record's table (0x108C bytes at 0x08D40A38 through 0x08B36018), stores the index at +8,
// allocates index * 0x38 bytes (0x08AD84B4) into +4 and, when that worked and the count at +8 is positive, writes 0, 1, 2... at the
// entries' +0 (stride 0x38), then sets the record's word to 1. v0 is 1 when the allocation worked, else 0.
GT_FUNCTION(0x08AE942Cu, func_08AE942C, Word, (Game &game, u32 index)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08AE942C_record> record = 0x08D40A38u;
    gt_libc_memset(game, pointer_cast<u8>(record), 0u, 0x108Cu);
    record->f8 = index;
    const u32 block = func_08AD84B4(game, index * 0x38u, 1u);
    record->f4 = block;
    u32 answer = 0u;
    if (block != 0u) {
        if (static_cast<s32>(record->f8) > 0) {
            u32 number = 0u;
            u32 offset = 0u;
            do {
                put(game, record->f4 + offset, number);
                number += 1u;
                offset += 0x38u;
            } while (static_cast<s32>(number) < static_cast<s32>(record->f8));
        }
        record->f0 = 1u;
        answer = 1u;
    }
    return answer;
}

GT_FUNCTION(0x08AE9528u, func_08AE9528, Word, (Game &game)) {
    return word(game, 0x08D40A3Cu);
}

GT_FUNCTION(0x08AE9534u, func_08AE9534, Word, (Game &game)) {
    return word(game, 0x08D40A40u);
}

// Fills the run of 0x08D40A38 entries for `index` (< 8) with (base, end, count, base) at slot index*16 and at the 32 records from
// index*512+0x80; answers `count`, or 0 when index >= 8 or end < base (end = base + count - 1).
GT_FUNCTION(0x08AE9540u, func_08AE9540, Word, (Game &game, u32 index, u32 base, u32 count)) {
    const u32 end = base + count - 1u;
    Frame frame(game, 0x10u);
    if (index >= 8u || static_cast<s32>(end) < static_cast<s32>(base)) return 0u;
    const Ptr<Object_08AE9540_table> table = 0x08D40A38u;
    const u32 length = end - base + 1u;
    table->fC[index].fC = base;
    table->fC[index].f0 = base;
    table->fC[index].f4 = end;
    table->fC[index].f8 = length;
    put(game, frame.at(4u), end);
    put(game, frame.at(8u), length);
    put(game, frame.at(0xCu), base);
    put(game, frame.at(0u), base);
    u32 record = table + index * 512u + 0x80u;
    for (u32 i = 0; i < 32u; ++i, record += 0x10u) {
        put(game, record + 0xCu, base);
        put(game, record + 0x10u, end);
        put(game, record + 0x14u, length);
        put(game, record + 0x18u, base);
    }
    return count;
}

// A word of an 8-entry table, zero outside it.
GT_FUNCTION(0x08AE95E0u, func_08AE95E0, Word, (Game &game, u32 index)) {
    u32 value = 0u;
    if (index < 0x8u) value = word(game, 0x08D40A38u + (index << 4) + 0xCu);
    return value;
}

// func_08AE95E0 with other constants:
GT_FUNCTION(0x08AE9608u, func_08AE9608, Word, (Game &game, u32 index)) {
    u32 value = 0u;
    if (index < 0x8u) value = word(game, 0x08D40A38u + (index << 4) + 0x10u);
    return value;
}

// Word +0x8C of the entry (id, kind) of the global table; only kinds below 3 have one.
GT_FUNCTION(0x08AE9728u, func_08AE9728, Word, (Game &game, u32 id, u32 kind)) {
    u32 result = 0u;
    if (id < 0x20u) {
        const u32 offset = ((kind << 5) + id) << 4;
        if (kind < 3u) result = word(game, offset + 0x08D40A38u + 0x8Cu);
    }
    return result;
}

// func_08AE9728 with other constants:
GT_FUNCTION(0x08AE9760u, func_08AE9760, Word, (Game &game, u32 id, u32 kind)) {
    u32 result = 0u;
    if (id < 0x20u) {
        const u32 offset = ((kind << 5) + id) << 4;
        if (kind < 3u) result = word(game, offset + 0x08D40A38u + 0x90u);
    }
    return result;
}

// 0x08AE9EFC: 64-bit difference (v1:v0) = (word(entry + 0x2C):word(entry + 0x28)) minus
// (word(entry + 0x34):word(entry + 0x30)), where entry = word(0x08D40A3C) + index * 56.
GT_FUNCTION(0x08AE9EFCu, func_08AE9EFC, Word, (Game &game, u32 index)) {
    const Ptr<Object_08AE9EFC_base> base = word(game, 0x08D40A3Cu);
    const u32 low_minuend = base->f28[(index << 3) - index].f0;
    const u32 low_subtrahend = base->f30[(index << 3) - index].f0;
    return low_minuend - low_subtrahend;
}

// Word +0x18 of record a0 (56 bytes each) in the global table.
GT_FUNCTION(0x08AE9F38u, func_08AE9F38, Word, (Game &game, u32 a0)) {
    const Ptr<Object_08AE9F38_record> table = word(game, 0x08D40A3Cu);
    const Ptr<Object_08AE9F38_record> record = a0 * 56u + table;
    return record->f18;
}

// Word at +0x1C of element a0 (56 bytes each) of the table at 0x08D40A3C.
GT_FUNCTION(0x08AE9F58u, func_08AE9F58, Word, (Game &game, u32 index)) {
    const u32 table = word(game, 0x08D40A3Cu);
    const u32 offset = ((index << 3u) - index) << 3u;
    return word(game, offset + table + 0x1Cu);
}

// func_08AE9F78(const word *a, const word *b) -> func_08B35FD8(*a, *b).
GT_FUNCTION(0x08AE9F78u, func_08AE9F78, Word, (Game &game, Ptr<Object_08AE9F78> a0, Ptr<Object_08AE9F78_1> a1)) {
    const Ptr<u8> a = a0->f0;
    const Ptr<u8> b = a1->f0;
    Frame frame(game, 0x10u);
    return gt_libc_strcmp(game, a, b);
}

// Splits a path-like string piece by piece until nothing is left; logs when the pool is missing.
GT_FUNCTION(0x08AEA91Cu, func_08AEA91C, Word, (Game &game, u32 first, u32 second)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    Ptr<s8> current = func_08ADC0F8(game, first, second);
    if (current != 0u) {
        for (;;) {
            const Ptr<s8> next = func_08AEAB24(game, current, sp, 2u, 0x08C91DA4u, 0x08C91DA8u, 0x08C91D1Cu);
            if (*next == 0 && s8_at(game, sp) == 0) break;
            func_08AEA378(game, current);
            current = next;
        }
        return 1u;
    }
    if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
        func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91D20u, 0x2C3u, 0x08C91DACu, first, second);
    return 0u;
}

GT_FUNCTION(0x08AEAB0Cu, func_08AEAB0C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08AEAB14u, func_08AEAB14, Void, (Game &)) {
}

GT_FUNCTION(0x08AEAB1Cu, func_08AEAB1C, Void, (Game &)) {
}

// Prints the message when the debug flag is on.
GT_FUNCTION(0x08AEACF8u, func_08AEACF8, Void, (Game &game, u32 message, u32, u32 a2, u32 a3, u32, u32, u32, u32)) {
    const u32 enabled = word(game, 0x08CDFB3Cu) & 0x4u;
    Frame frame(game, 0x10u);
    if (enabled != 0u) func_08AD8464(game, 0x08C91DE8u, message, a2, a3);
}

GT_FUNCTION(0x08AEB320u, func_08AEB320, Void, (Game &game)) {
    const Ptr<Object_08AEB320_table> table = 0x08D41AD0u;
    Frame frame(game, 0x20u);
    const s32 count = static_cast<s32>(table->f47C);
    if (count > 0) {
        s32 index = 0;
        u32 offset = 0u;
        do {
            const Ptr<Object_08AEB320_entry> entry = table->f478 + offset;
            while (entry->f38 != 0u) call_address(game, 0x08C7A988u, {0x2710u});
            ++index;
            offset += 0x60B0u;
        } while (index < static_cast<s32>(table->f47C));
    }
}

// func_08AEB4CC(): the per-frame step of the 0x38-byte records at G[0x9C] (G = 0x08D41AD0, count G[0xA0], signed). sp[0] = sp[4] = sp[8] = 0 first, then sp[4] = (G[0x498] != 0 && !(G[0x4C0] < G[0x4B8], signed)) and sp[8] = (G[0x468] != 0); d = (G[0x4CC]:G[0x4C8]) - (G[0x4D4]:G[0x4D0]), a 64-bit difference.
// For each record r (kind k = r[0x18]): r[0x30] = r[0x28] and r[0x34] = r[0x2C]; when the word sp[4 * k] is not 0: the signed byte r[5] above 0 only counts down by one; otherwise k == 1 rebuilds the flags byte r[4] (flags = (r[4] & ~2) sign-extended | 0x20, with 2 added when the signed byte at G[0x4B0] + 0x6C * r[0x1C] is not 0; when r[4] has bit 0, 0x10 is added if neither bit 1 nor bit 2 is set) and stores the 64-bit sum (r[0x2C]:r[0x28]) + d into r[0x28] / r[0x2C]; k == 2 sets r[4] = (r[4] & 1) | (func_08AEDC78(r[0x1C]) & ~1) and (r[0x28], r[0x2C]) = (v0, v1) of func_08AEDCF4(r[0x1C]); any k but 1 (also 2) then adds one to the word r[0xC], and so does the k == 1 path. After the loop, when G[0x498] != 0 and sp[4] != 0: G[0x4B8] = func_08AEC61C(). v0 = 0, or the callee's.
// Not registered (see its HOT97 line): every path outside the compared cases was read against the asm by hand and by an independent read-only review, none was run.
GT_FUNCTION(0x08AEB4CCu, func_08AEB4CC, Void, (Game &game)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    constexpr Ptr<Object_08AEB4CC_G> G = 0x08D41AD0u;
    Frame frame(game, 0x440u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    u32 reached = 0u;
    if (G->f498 != 0u) reached = signed_of(G->f4C0) < signed_of(G->f4B8) ? 0u : 1u;
    put(game, frame.at(8u), 0u);
    const u32 lo_b = G->f4D0;
    const u32 hi_b = G->f4D4;
    const u32 lo_a = G->f4C8;
    u32 hi_a = G->f4CC;
    const u32 count = G->fA0;
    put(game, frame.at(4u), reached);
    const u32 flag = G->f468 != 0u ? 1u : 0u;
    const u32 borrow = lo_a < lo_b ? 1u : 0u;
    hi_a = hi_a - hi_b - borrow;
    const u32 lo_d = lo_a - lo_b;
    put(game, frame.at(8u), flag);
    if (signed_of(count) > 0) {
        u32 offset = 0u;
        for (u32 i = 0u;; ++i, offset += 0x38u) {
            const Ptr<Object_08AEB4CC_r> r = G->f9C + offset;
            const u32 t0 = r->f28;
            const u32 t1 = r->f2C;
            const u32 kind = r->f18;
            r->f30 = t0;
            r->f34 = t1;
            if (word(game, frame.at(kind << 2u)) != 0u) {
                const u32 timer = r->f5;
                if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(timer)))) > 0) {
                    r->f5 = timer - 1u;
                } else {
                    if (kind == 1u) {
                        const u32 bits = r->f4;
                        u32 flags = static_cast<u32>(static_cast<s32>(static_cast<s8>((bits & ~2u))));
                        const Ptr<Object_08AEB4CC_entry> entry = G->f4B0 + r->f1C * 0x6Cu;
                        const u32 entry_byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(entry->f0)));
                        flags |= 0x20u;
                        if (entry_byte != 0u) flags |= 2u;
                        if ((bits & 1u) != 0u && (flags & 6u) == 0u) flags |= 0x10u;
                        const u32 sum_lo = t0 + lo_d;
                        const u32 sum_hi = t1 + hi_a + (sum_lo < lo_d ? 1u : 0u);
                        r->f4 = flags;
                        r->f28 = sum_lo;
                        r->f2C = sum_hi;
                    } else if (kind == 2u) {
                        const u32 low_bit = r->f4;  // the delay slot of the first jal
                        const u32 v = func_08AEDC78(game, r->f1C);
                        r->f4 = (low_bit & 1u) | (v & ~1u);
                        const u64 pair = func_08AEDCF4(game, r->f1C);
                        r->f28 = static_cast<u32>(pair);
                        r->f2C = static_cast<u32>(pair >> 32);
                    }
                    r->fC += 1u;
                }
            }
            if (!(signed_of(i + 1u) < signed_of(G->fA0))) break;
        }
    }
    answer = G->f498;
    if (answer == 0u) return;
    answer_2 = word(game, frame.at(4u));
    if (answer_2 == 0u) return;
    G->f4B8 = func_08AEC61C(game);
}

// Counted initialisation: the first use stores what 0x08C7A888 returns, every use counts up.
GT_FUNCTION(0x08AEB6ECu, func_08AEB6EC, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    u32 count = word(game, 0x08D42038u);
    if (count == 0u) {
        const u32 handle = call_address(game, 0x08C7A888u, {}).v0;
        put(game, 0x08D4203Cu, handle);
        count = word(game, 0x08D42038u);
    }
    count += 1u;
    put(game, 0x08D42038u, count);
    return count;
}

// Drops a reference to the module; the last one unloads it.
GT_FUNCTION(0x08AEB734u, func_08AEB734, Void, (Game &game)) {
    const u32 count = word(game, 0x08D42038u) - 1u;
    Frame frame(game, 0x10u);
    put(game, 0x08D42038u, count);
    if (count != 0u) return;
      // the address's high half: the import returns nothing, so the original's v0 keeps it
    call_address(game, 0x08C7A8A8u, {word(game, 0x08D4203Cu)});
}

// Calls func_08C7AA20 on a global handle.
GT_FUNCTION(0x08AEB770u, func_08AEB770, Word, (Game &game)) {
    const Frame frame(game, 0x10u);
    return call_address(game, 0x08C7AA20u, {word(game, 0x08D41ADCu), 1u, 0u}).v0;
}

// func_08AEB808() / func_08AEB82C(): call the function pointers at 0x08D41B04 / 0x08D41B08 (the
// enter/leave pair around every change of a sound parameter block).
GT_FUNCTION(0x08AEB808u, func_08AEB808, Void, (Game &game)) {
    constexpr u32 kEnterHook = 0x08D41B04u;
    Frame frame(game, 0x10u);
    call_address(game, word(game, kEnterHook), {});
}

GT_FUNCTION(0x08AEB82Cu, func_08AEB82C, Word, (Game &game)) {
    constexpr u32 kLeaveHook = 0x08D41B08u;
    Frame frame(game, 0x10u);
    low_word_before(game, 0x08D40000u);
    return call_address(game, word(game, kLeaveHook), {}).v0;
}

// func_08AEB954() -> the import at 0x08C7A9E8 (arguments passed through).
GT_FUNCTION(0x08AEB954u, func_08AEB954, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    return call_address(game, 0x08C7A9E8u, {}).v0;
}

GT_FUNCTION(0x08AEB970u, func_08AEB970, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    if (static_cast<s32>(a0) < 0) return;
    if (a1 == 0u) {
                                                                                                     const GuestResult result = call_address(game, 0x08C7AA58u, {a0, a1});
                                                                                                 } else {
                                                                                                                                           const GuestResult result = call_address(game, 0x08C7AA90u, {a0, a1});
                                                                                                                                       }
}

// Passes a0 to every record of two tables.
GT_FUNCTION(0x08AEB9A8u, func_08AEB9A8, Void, (Game &game, u32 argument_value)) {
    Frame frame(game, 0x20u);
    s32 index = 0;
    if (static_cast<s32>(word(game, 0x08D41AD0u + 0x8Cu)) > 0) {
        Ptr<Object_08AEB9A8_record> record = 0x08D41AD0u + 0x48u;
        do {
            func_08AEB970(game, record->f0, argument_value);
            ++index;
            ++record;
        } while (index < static_cast<s32>(word(game, 0x08D41AD0u + 0x8Cu)));
    }
    index = 0;
    if (static_cast<s32>(word(game, 0x08D41AD0u + 0x47Cu)) > 0) {
        u32 offset = 0;
        do {
            const u32 entry = word(game, offset + word(game, 0x08D41AD0u + 0x478u) + 0x14u);
            ++index;
            func_08AEB970(game, entry, argument_value);
            offset += 0x60B0u;
        } while (index < static_cast<s32>(word(game, 0x08D41AD0u + 0x47Cu)));
    }
}

// Gathers one word from each record of two tables into `out` (which may be null: then only counts).
GT_FUNCTION(0x08AEBA64u, func_08AEBA64, Word, (Game &game, Ptr<u32> out)) {
    u32 total = 0;
    if (static_cast<s32>(word(game, 0x08D41AD0u + 0x8Cu)) > 0) {
        Ptr<u32> destination = out;
        Ptr<Object_08AEBA64_source> source = 0x08D41AD0u + 0x48u;
        s32 index = 0;
        do {
            ++index;
            ++total;
            if (out != 0) *destination = source->f0;
            ++destination;
            ++source;
        } while (index < static_cast<s32>(word(game, 0x08D41AD0u + 0x8Cu)));
    }
    if (static_cast<s32>(word(game, 0x08D41AD0u + 0x47Cu)) > 0) {
        Ptr<u32> destination = address_of(out[total]);
        u32 offset = 0;
        s32 index = 0;
        do {
            ++index;
            ++total;
            if (out != 0) *destination = word(game, offset + word(game, 0x08D41AD0u + 0x478u) + 0x14u);
            ++destination;
            offset += 0x60B0u;
        } while (index < static_cast<s32>(word(game, 0x08D41AD0u + 0x47Cu)));
    }
    return total;
}

GT_FUNCTION(0x08AEBCB8u, func_08AEBCB8, Void, (Game &game, Ptr<Object_08AEBCB8> self)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = self->f0;
    if (answer != 0u) {
        call_address(game, 0x08C7A9D8u, {self->fC, 0u});
        call_address(game, 0x08C7AAA0u, {self->fC, 0u});
        self->fC = 0xFFFFFFFFu;
        func_08AD85C8(game, self->f20);
        self->f20 = 0u;
        self->f24 = 0u;
    }
}

// Services one step of a streaming job: waits, decodes or clears a buffer and presents it; returns 0.
GT_FUNCTION(0x08AEBD10u, func_08AEBD10, Word, (Game &game, u32, Ptr<Object_08AEBD10_1> job)) {
    const Frame frame(game, 0x20u);
    if (word(game, 0x08D41AD0u + 0x4u) == 1u) {
        const u32 status = call_address(game, 0x08C7AB88u, {job->f10}).v0;
        if (status == 0u) {
            if ((word(game, 0x08CDFB3Cu) & 0x4u) != 0u) func_08AD8464(game, 0x08C92044u);
        } else {
            if ((word(game, 0x08CDFB3Cu) & 0x1u) != 0u) {
                const u32 log = word(game, 0x08CDFB40u);
                func_08AD83B8(game, log, 0x08C91F50u, 0x476u, 0x08C92064u, status);
            }
            put(game, 0x08D41AD0u + 0x4u, 0u);
        }
    }
    if (word(game, 0x08D41AD0u + 0x4u) == 0u) {
        func_08B82E54(game, job->f14, job->f10);
        func_08B82EC4(game, job->f14, 0x8000u, 0x8000u);
        func_08B831BC(game, job->f14, 0u);
        if ((word(game, 0x08CDFB3Cu) & 0x4u) != 0u) func_08AD8464(game, 0x08C9202Cu);
    }
    if (word(game, 0x08D41AD0u + 0x90u) != 0u) {
        u32 side = 0u;
        do {
            const u32 size = job->f10;
            const Ptr<Object_08AEC210> buffer = job->f24 + ((size * side) << 2);
            u32 filled = 1u;
            if (job->f18 != 0u) {
                call_address(game, 0x08C7AC10u, {job->f18});
                call_address(game, 0x08C7A988u, {job->f1C});
            }
            u32 kind = job->f4;
            if (kind == 0u || kind == 2u) {
                if (word(game, 0x08D41AD0u + 0x468u) != 0u) filled = func_08AEDD28(game, buffer, job->f10, 1u);
                filled = func_08AEFFE0(game, buffer, job->f10, filled);
                kind = job->f4;
            }
            if (kind < 2u && word(game, 0x08D41AD0u + 0x498u) != 0u) {
                func_08AEC210(game, buffer, filled);
                filled = 0u;
            }
            if (filled != 0u) gt_libc_memset(game, pointer_cast<u8>(buffer), 0u, job->f10 << 2);
            const u32 callback = word(game, 0x08D41AD0u + 0x98u);
            if (callback != 0u) call_pointer(game, callback, {buffer, job->f10});
            call_address(game, 0x08C7AAE0u, {});
            if (word(game, 0x08D41AD0u + 0x4u) != 0u) {
                call_address(game, 0x08C7AB90u, {0x8000u, buffer});
            } else {
                func_08B82F94(game, job->f14, 0x8000u, 0x8000u, buffer);
            }
            side ^= 1u;
        } while (word(game, 0x08D41AD0u + 0x90u) != 0u);
    }
    const u32 mode = word(game, 0x08D41AD0u + 0x4u);
    if (mode == 0u) {
        func_08B82F94(game, job->f14, 0x8000u, 0x8000u, 0u);
    } else if (mode == 1u) {
        call_address(game, 0x08C7AB90u, {0x8000u, 0u});
        call_address(game, 0x08C7AB98u, {});
    }
    if ((word(game, 0x08CDFB3Cu) & 0x4u) != 0u) {
        const u32 now = call_address(game, 0x08C7AA28u, {0u}).v0;
        func_08AD8464(game, 0x08C92014u, now, word(game, 0x08D41AD0u + 0x94u));
    }
    return 0u;
}

} // namespace gt::game
