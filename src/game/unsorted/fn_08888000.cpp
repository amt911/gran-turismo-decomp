// Functions from 08888000 on, in address order.
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// The number of 8-byte elements in bucket `a0+0x54` (0 for a negative one).
GT_FUNCTION(0x08888280u, func_08888280, Word, (Game &game, u32 self)) {
    const u32 index = word(game, self + 0x54u);
    u32 count = 0u;
    if (static_cast<s32>(index) >= 0) {
        const u32 bucket = self + index * 12u + 0x20u;
        const u32 begin = word(game, bucket + 0x8u);
        count = static_cast<u32>(static_cast<s32>(word(game, bucket + 0xCu) - begin) >> 3);
    }
    return count;
}

GT_FUNCTION(0x088882B8u, func_088882B8, Word, (Game &game, u32 a0)) {
    return func_08888280(game, a0);
}

// func_088870C0 with other constants:
GT_FUNCTION(0x088882C0u, func_088882C0, Word, (Game &game, u32 self, u32 index)) {
    const u32 group = word(game, self + 0x54u);
    if (static_cast<s32>(group) < 0) return 0u;
    const u32 record = self + (group << 4) - (group << 2) + 0x20u;
    const u32 begin = word(game, record + 0x8u);
    const u32 end = word(game, record + 0xCu);
    if (!(static_cast<s32>(index) < (static_cast<s32>(end - begin) >> 3))) return 0u;
    const u32 object = word(game, (index << 3) + begin);
    if (object == 0u) return 0u;
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0x24u);
    low_word_before(game, method);
    return call_pointer(game, method, {object, begin, group, index}).v0;
}

GT_FUNCTION(0x0888832Cu, func_0888832C, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    const u32 member = self + 8u;
    put(game, self, 0x08CC18E0u);
    for (const u32 offset : {4u, 8u}) put(game, self + offset, 0u);
    for (const u32 offset : {4u, 8u}) put(game, member + offset, 0u);
    put(game, self + 0x14u, a1);
    put(game, self + 0x24u, a3);
    put(game, self + 0x20u, a2);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    func_08BA81B4(game, member, 0x10u);
}

// func_08888370(this, a, b, c): vtable 0x08CC18E0, members cleared, +0x14 = a, +0x24 = c, +0x20 = b, then func_08BA81B4(this
// + 8, 16) (tail call).
GT_FUNCTION(0x08888370u, func_08888370, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    put(game, self, 0x08CC18E0u);
    for (const u32 offset : {4u, 8u, 12u, 16u}) put(game, self + offset, 0u);
    put(game, self + 20u, a1);
    put(game, self + 36u, a3);
    put(game, self + 32u, a2);
    put(game, self + 24u, 0u);
    put(game, self + 28u, 0u);
    func_08BA81B4(game, self + 8u, 16u);
}

// func_0888843C with other constants:
GT_FUNCTION(0x088883B4u, func_088883B4, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    {
        Frame frame(game, 0x10u);
        func_0888832C(game, self, a1, a2, a3);
        const u32 s1 = self + 0x28u;
        put(game, self, 0x08CC1918u);
        for (u32 block = 0; block < 3u; ++block) {
            const u32 base = s1 + 0xCu * block;
            put(game, base, 0u);
            put(game, base + 4u, 0u);
            put(game, base + 8u, 0u);
        }
        func_08B1C2BC(game, self + 0x4Cu);
        func_08BA8600(game, s1, 0x10u);
        func_08BA8600(game, self + 0x34u, 0x10u);
    }
    return func_08BA8600(game, self + 0x40u, 0x10u);
}

GT_FUNCTION(0x0888843Cu, func_0888843C, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    {
        Frame frame(game, 0x10u);
        func_0888832C(game, self, a1, a2, a3);
        const u32 s1 = self + 0x28u;
        put(game, self, 0x08CC1918u);
        for (u32 block = 0; block < 3u; ++block) {
            const u32 base = s1 + 0xCu * block;
            put(game, base, 0u);
            put(game, base + 4u, 0u);
            put(game, base + 8u, 0u);
        }
        func_08B1C2BC(game, self + 0x4Cu);
        func_08BA8600(game, s1, 0x10u);
        func_08BA8600(game, self + 0x34u, 0x10u);
    }
    return func_08BA8600(game, self + 0x40u, 0x10u);
}

GT_FUNCTION(0x088884C4u, func_088884C4, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0 + 0xCu) + a1 * 8u;
}

GT_FUNCTION(0x088884D4u, func_088884D4, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0xCu);
    return static_cast<u32>(static_cast<s32>(word(game, a0 + 0xCu + 4u) - kept_v1) >> 3);
}

GT_FUNCTION(0x088884E8u, func_088884E8, Word, (Game &game, u32 a0)) {
    return func_088884D4(game, a0);
}

GT_FUNCTION(0x088884F0u, func_088884F0, Word, (Game &game, u32 a0)) {
    return func_088884D4(game, a0);
}

// Asks each child in turn until one answers zero; always returns 0.
GT_FUNCTION(0x088884F8u, func_088884F8, Word, (Game &game, u32 self)) {
    const Frame frame(game, 0x10u);
    const s32 count = static_cast<s32>(func_088884D4(game, self));
    for (s32 index = 0; index < count; ++index) {
        const u32 child = word(game, word(game, self + 0xCu) + (static_cast<u32>(index) << 3));
        if (child == 0u) continue;
        const u32 method = word(game, word(game, child) + 0x20u);
        if (call_pointer(game, method, {child}).v0 == 0u) break;
    }
    return 0u;
}

GT_FUNCTION(0x08888578u, func_08888578, Word, (Game &game, u32 self, u32 index)) {
    const u32 group = word(game, self + 0x48u);
    if (static_cast<s32>(group) < 0) return 0u;
    const u32 record = self + (group << 4) - (group << 2) + 0x10u;
    const u32 begin = word(game, record + 0xCu);
    const u32 end = word(game, record + 0x10u);
    if (!(static_cast<s32>(index) < (static_cast<s32>(end - begin) >> 3))) return 0u;
    const u32 object = word(game, (index << 3) + begin);
    if (object == 0u) return 0u;
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0x38u);
    low_word_before(game, method);
    return call_pointer(game, method, {object, begin, group, index}).v0;
}

// func_088885E4(out, a, b) -> out: *out takes the {word, counted pointer} func_088884C4(a, b) returns (the count word +0x4 of the pointer is
// incremented).
GT_FUNCTION(0x088885E4u, func_088885E4, Word, (Game &game, u32 out, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 source = func_088884C4(game, a1, a2);
    put(game, out, word(game, source));
    const u32 counted = word(game, source + 4u);
    put(game, out + 4u, counted);
    if (counted != 0u) put(game, counted + 4u, word(game, counted + 4u) + 1u);
    return out;
}

// func_0888712C with other constants:
GT_FUNCTION(0x08888640u, func_08888640, Word, (Game &game, u32 out, u32 self, u32 index)) {
    const u32 bank = word(game, self + 0x48u);
    const u32 pair_value = word(game, self + bank * 12u + 0x1Cu) + index * 8u;
    put(game, out, word(game, pair_value));
    const u32 counter = word(game, pair_value + 4u);
    put(game, out + 4u, counter);
    if (counter != 0u) put(game, counter + 4u, word(game, counter + 4u) + 1u);
    return out;
}

// func_08888694(out, a, b) -> out: a copy of the shared pointer func_088884C4(a, b) returns (its
// reference count, at +4 of the control block, is incremented).
GT_FUNCTION(0x08888694u, func_08888694, Word, (Game &game, u32 out, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 found = func_088884C4(game, a1, a2);
    put(game, out, word(game, found));
    const u32 control = word(game, found + 0x4u);
    put(game, out + 0x4u, control);
    if (control != 0u) put(game, control + 0x4u, word(game, control + 0x4u) + 1u);
    return out;
}

// 0x0888879C (a0 = a holder): release the object the holder's first word points at (its virtual at vtable +8), then
// the object at the holder's second word: its counter at +4 is decremented, and when it was 1 the object's virtual at
// vtable +8 runs, its counter at +8 is decremented, and when that was 1 the work continues in the tail call at
// vtable +0xC (v0 = the vtable word, as the original's `jr $t9` leaves it).
GT_FUNCTION(0x0888879Cu, func_0888879C, Void, (Game &game, u32 holder)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    const u32 first = word(game, holder);
    if (first != 0u) {
        answer = word(game, word(game, first) + 8u);
        call_pointer(game, answer, {first});
    }
    const u32 second = word(game, holder + 4u);
    if (second == 0u) return;
    const u32 old = word(game, second + 4u);
    put(game, second + 4u, old - 1u);
    if (old != 1u) return;
    answer_2 = word(game, word(game, second) + 8u);
    call_pointer(game, answer_2, {second});
    const u32 old_second = word(game, second + 8u);
    put(game, second + 8u, old_second - 1u);
    if (old_second != 1u) return;
    const u32 vtable = word(game, second);
    frame.close();
    call_address(game, word(game, vtable + 0xCu), {second});
}

// Builds an array of `count` 20-byte entries from self's slot 0x30 results and passes it to func_089101F0, then lets each
// entry's object consume query items using the selected index's value.
GT_FUNCTION(0x08888D58u, func_08888D58, Word, (Game &game, u32 self, u32 out, u32 query, u32 source)) {
    Frame frame(game, 0x70u);
    const u32 fp = frame.at(0u);
    auto &[runtime, context] = game;
    SavedAndReloaded saved(runtime, context, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu},
                                                     {20u, 0x50u}, {21u, 0x54u}, {22u, 0x58u}, {23u, 0x5Cu},
                                                     {30u, 0x60u}, {31u, 0x64u}});
    put(game, fp + 0x24u, out);
    const u32 count = call_virtual(game, self, 0x2Cu, {self}).v0;
    if (static_cast<s32>(count) <= 0) return count;
    const u32 index = call_virtual(game, source, 0x64u, {source}).v0;
    if (static_cast<s32>(index) < 0 || static_cast<s32>(index) >= static_cast<s32>(count)) {
        put(game, fp + 0x20u, 4u);
    } else {
        u32 flag = 0u;
        const u32 item = call_virtual(game, query, 0x1Cu, {query, index}).v0;
        if (item != 0u) {
            call_virtual(game, item, 0x50u, {item, fp});
            flag = u8_at(game, fp);
        }
        const u32 value = call_virtual(game, source, 0x60u, {source}).v0;
        put(game, fp + 0x20u, value);
        if (flag != 0u) put(game, fp + 0x20u, value == 1u ? 0u : value);
    }
    Frame array_frame(game, (count * 20u + 0x22u) & ~0xFu);
    const u32 array = array_frame.at(0u);
    u32 entry = array;
    for (u32 i = 0u; i != count; ++i, entry += 0x14u) {
        call_virtual(game, self, 0x30u, {fp, self, i});
        const u32 object = word(game, fp);
        u32 part0 = 0u;
        u32 part1 = 0u;
        u32 part2 = 0u;
        u32 part3 = 0u;
        if (object != 0u) {
            call_virtual(game, object, 0x2Cu, {object, fp + 8u});
            part0 = word(game, fp + 8u);
            part1 = word(game, fp + 0xCu);
            part2 = word(game, fp + 0x10u);
            part3 = word(game, fp + 0x14u);
        }
        const u32 control = word(game, fp + 4u);
        put(game, entry, part0);
        put(game, entry + 4u, part1);
        put(game, entry + 8u, part2);
        put(game, entry + 0xCu, part3);
        release_block(game, control);
    }
    func_089101F0(game, word(game, word(game, fp + 0x24u)), array, count);
    entry = array;
    u32 result = 0u;
    for (u32 i = 0u; i != count; ++i, entry += 0x14u) {
        call_virtual(game, self, 0x30u, {fp, self, i});
        const u32 object = word(game, fp);
        result = 0u;
        if (object != 0u) {
            const u32 item = call_virtual(game, query, 0x1Cu, {query, i}).v0;
            if (item != 0u) {
                const u32 second = call_virtual(game, query, 0x18u, {query, i}).v0;
                u32 enabled = 0u;
                if (call_virtual(game, second, 0xCu, {second}).v0 != 0u) {
                    enabled = call_virtual(game, second, 0x10u, {second}).v0 != 0u ? 1u : 0u;
                }
                const u32 result_object = word(game, fp);
                const u32 tail = static_cast<u32>(s8_at(game, entry + 0x11u));
                const u32 destination = word(game, fp + 0x24u);
                const u32 value = word(game, fp + 0x20u);
                const u32 same = i == index ? 1u : 0u;
                const u32 table = word(game, result_object);
                const u32 target = word(game, table + 0x18u);
                low_word_before(game, table);
                high_word_before(game, target);
                result = call_address(game, target, {result_object, destination, item, enabled, same, tail, value}).v0;
            }
        }
        const u32 control = word(game, fp + 4u);
        if (control != 0u) {
            if (count_down(game, control + 4u)) {
                result = call_virtual(game, control, 8u, {control}).v0;
                if (count_down(game, control + 8u)) {
                    result = call_virtual(game, control, 0xCu, {control}).v0;
                } else {
                    result = 1u;
                }
            } else {
                result = 1u;
            }
        }
    }
    return result;
}

// Resizes the vector of 8-byte {object, shared pointer} entries at self + 0xC to source's count (slot 8) and refreshes each
// entry from source and list->+0 (16-byte elements), making new objects through self->+0x18. With no source or an empty
// list the vector is cleared.
GT_FUNCTION(0x08889244u, func_08889244, Void, (Game &game, u32 self, u32 list, u32 source)) {
    Frame frame(game, 0x50u);
    const u32 entries = self + 0xCu;
    bool empty = true;
    if (source != 0u) {
        const u32 vector = word(game, list);
        empty = static_cast<u32>(signed_of(word(game, vector + 4u) - word(game, vector)) >> 4) == 0u;
    }
    if (empty) {
        const u32 last = word(game, self + 0x10u);
        const u32 first = word(game, entries);
        func_08BA9498(game, entries, first, last);
        return;
    }
    const u32 wanted = call_virtual(game, source, 8u, {source}).v0;
    const u32 begin = word(game, entries);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    if (wanted < static_cast<u32>(signed_of(word(game, entries + 4u) - begin) >> 3)) {
        const u32 last = word(game, self + 0x10u);
        func_08BA9498(game, entries, begin + (wanted << 3), last);
    } else {
        const u32 last = word(game, entries + 4u);
        const u32 first = word(game, entries);
        const u32 size = static_cast<u32>(signed_of(last - first) >> 3);
        func_08BA996C(game, entries, last, wanted - size, frame.at(0u));
    }
    func_0888879C(game, frame.at(0u));
    if (signed_of(wanted) <= 0) return;
    u32 index = 0u;
    do {
        const u32 current = index++;
        const u32 base = word(game, entries);
        const u32 entry = base + current * 8u;
        u32 item = call_virtual(game, source, 0x1Cu, {source, current, base}).v0;
        const u32 holder = call_virtual(game, source, 0x18u, {source, current}).v0;
        s32 element = -1;
        if (holder != 0u) element = signed_of(call_virtual(game, holder, 8u, {holder}).v0);
        bool kept = false;
        if (word(game, entry) != 0u) {
            if (item == 0u || call_virtual(game, item, 0x24u, {item}).v0 != 0u) {
                const u32 shared = word(game, entry + 4u);
                put(game, entry, 0u);
                put(game, entry + 4u, 0u);
                release_block(game, shared);
                continue;
            }
            kept = word(game, entry) != 0u;
        }
        if (!kept) {
            if (item == 0u || element < 0) continue;
            const u32 vector = word(game, list);
            const u32 first = word(game, vector);
            const s32 count = signed_of(word(game, vector + 4u) - first) >> 4;
            if (element >= count) continue;
            const u32 maker = word(game, self + 0x18u);
            call_virtual(game, maker, 8u, {frame.at(8u), maker, item, first + (static_cast<u32>(element) << 4), vector + 0xCu});
            const u32 made = word(game, frame.at(8u));
            const u32 old_block = word(game, entry + 4u);
            u32 block = word(game, frame.at(0xCu));
            put(game, entry, made);
            put(game, frame.at(0x10u), entry + 4u);
            if (block != old_block) {
                retain_block(game, block);
                const u32 previous = word(game, word(game, frame.at(0x10u)));
                release_block(game, previous);
                put(game, word(game, frame.at(0x10u)), block);
                block = word(game, frame.at(0xCu));
            }
            release_block(game, block);
            if (word(game, entry) == 0u) continue;
        }
        if (item != 0u) {
            const u32 target = word(game, entry);
            call_virtual(game, target, 0x1Cu, {target, list, item});
        }
    } while (wanted != index);
}

// func_08888280 with other constants:
GT_FUNCTION(0x08889994u, func_08889994, Word, (Game &game, u32 self)) {
    const u32 index = word(game, self + 0x48u);
    u32 count = 0u;
    if (static_cast<s32>(index) >= 0) {
        const u32 bucket = self + index * 12u + 0x10u;
        const u32 begin = word(game, bucket + 0xCu);
        count = static_cast<u32>(static_cast<s32>(word(game, bucket + 0x10u) - begin) >> 3);
    }
    return count;
}

GT_FUNCTION(0x088899CCu, func_088899CC, Word, (Game &game, u32 a0)) {
    return func_08889994(game, a0);
}

// func_08889A14(this, x): vtables 0x08CC1950 (+0x0) and 0x08CC198C (+0x8), members cleared, +0x18 = x, then func_08BA9878(this
// + 0xC, 16) (tail call).
GT_FUNCTION(0x08889A14u, func_08889A14, Void, (Game &game, u32 self, u32 a1)) {
    put(game, self, 0x08CC1950u);
    put(game, self + 8u, 0x08CC198Cu);
    for (const u32 offset : {4u, 12u, 16u, 20u}) put(game, self + offset, 0u);
    put(game, self + 24u, a1);
    func_08BA9878(game, self + 12u, 16u);
}

// func_08889AE8 with other constants:
GT_FUNCTION(0x08889A54u, func_08889A54, Word, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        func_088899D4(game, self, a1);
        put(game, self, 0x08CC19B0u);
        put(game, self + 8u, 0x08CC19ECu);
        for (u32 n = 0; n < 3u; ++n) {
            const u32 cell = self + 0x1Cu + n * 0xCu;
            put(game, cell, 0u);
            put(game, cell + 4u, 0u);
            put(game, cell + 8u, 0u);
        }
        func_08B1C2BC(game, self + 0x40u);
        func_08BA9CC4(game, self + 0x1Cu, 0x10u);
        func_08BA9CC4(game, self + 0x28u, 0x10u);
    }
    return func_08BA9CC4(game, self + 0x34u, 0x10u);
}

// 08889AE8: stores two vtables, zeroes three 12-byte records, then three calls on the sub-objects and a tail call to 08BA9CC4.
GT_FUNCTION(0x08889AE8u, func_08889AE8, Word, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        func_088899D4(game, self, a1);
        put(game, self, 0x08CC19B0u);
        put(game, self + 8u, 0x08CC19ECu);
        for (u32 n = 0; n < 3u; ++n) {
            const u32 cell = self + 0x1Cu + n * 0xCu;
            put(game, cell, 0u);
            put(game, cell + 4u, 0u);
            put(game, cell + 8u, 0u);
        }
        func_08B1C2BC(game, self + 0x40u);
        func_08BA9CC4(game, self + 0x1Cu, 0x10u);
        func_08BA9CC4(game, self + 0x28u, 0x10u);
    }
    return func_08BA9CC4(game, self + 0x34u, 0x10u);
}

GT_FUNCTION(0x08889B7Cu, func_08889B7C, Word, (Game &game, u32 self)) {
    return word(game, self);
}

GT_FUNCTION(0x08889B84u, func_08889B84, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 272u, value);
    return word(game, self);
}

GT_FUNCTION(0x08889B90u, func_08889B90, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 276u, value);
    return word(game, self);
}

GT_FUNCTION(0x08889B9Cu, func_08889B9C, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 280u, value);
    return word(game, self);
}

GT_FUNCTION(0x08889BA8u, func_08889BA8, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 284u, value);
    return word(game, self);
}

GT_FUNCTION(0x08889BC0u, func_08889BC0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08889BB4(game, word(game, a0 + 0u) + 0x8u, a1);
}

// Updates a model's transform value, name and child links, then passes the event to its parts.
GT_FUNCTION(0x08889BCCu, func_08889BCC, Void, (Game &game, u32 handle, u32 event)) {
    u32 last = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 target = word(game, handle);
        put(game, target + 0x10Cu, word(game, event + 0x20u));
        func_08B1BF1C(game, word(game, handle) + 0x100u, word(game, event + 0x10u));
        u32 object = word(game, handle);
        const s32 selected = static_cast<s32>(word(game, object + 0x108u));
        u32 slot = 0u;
        if (selected >= 0) slot = object + static_cast<u32>(selected) * 80u + 0x10u;
        put(game, object + 0x4u, slot);
        if (slot != 0u) {
            for (s32 i = 0;; ++i) {
                const u32 begin = word(game, slot + 0x40u);
                const u32 end = word(game, slot + 0x44u);
                const u32 element = begin + static_cast<u32>(i) * 0xACu;
                const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2) * 0x2FA0BE83u;
                if (!(i < static_cast<s32>(count))) break;
                put(game, element + 0xA8u, element);
            }
        }
        object = word(game, handle);
        u32 part = word(game, object + 0x110u);
        if (part != 0u) {
            func_088898DC(game, part, event);
            object = word(game, handle);
        }
        part = word(game, object + 0x114u);
        if (part != 0u) {
            func_088881C8(game, part, event);
            object = word(game, handle);
        }
        last = word(game, object + 0x118u);
    }
    if (last != 0u) { func_088F9528(game, last, event); return; }
}

// func_08889CF0(this) -> func_08BAA56C(&{*(object +0), 0}, &{0, 1}, &{32, ...}) with locals filled from the object's first words.
GT_FUNCTION(0x08889CF0u, func_08889CF0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    Frame frame(game, 0x40u);
    put(game, frame.at(20u), 0u);
    put(game, frame.at(16u), word(game, object));
    put(game, frame.at(4u), 1u);
    put(game, frame.at(12u), word(game, object + 4u));
    put(game, frame.at(0u), 32u);
    put(game, frame.at(8u), 0u);
    return func_08BAA56C(game, frame.at(16u), frame.at(8u), frame.at(0u));
}

GT_FUNCTION(0x08889D40u, func_08889D40, Word, (Game &game, u32 a0)) {
    return func_08889CF0(game, word(game, a0 + 0u) + 0x8u);
}

GT_FUNCTION(0x08889D84u, func_08889D84, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08889D4C(game, word(game, a0 + 0u) + 0x8u, a1);
}

GT_FUNCTION(0x08889F58u, func_08889F58, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08889E74(game, word(game, a0 + 0u) + 0x8u, a1, a2);
}

// Forwards to 08889F64 on the object's first word plus 8.
GT_FUNCTION(0x0888A048u, func_0888A048, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 inner = word(game, a0);
    return func_08889F64(game, inner + 0x8u, a1, inner);
}

// func_0888A058(this): builds a request on the frame from this[0]'s two words and the pair at 0x08C89A6C; func_08BAA488(&out, a1, a2, a3, t0 = &request)
// fills a 20-byte result at frame + 0x40, whose five words are copied to frame + 0x18, and func_08BAA850(&out2, &request, &zero_word, &copy) ends the function.
// v0 / v1 / f0 are the last call's.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x0888A058u, func_0888A058, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    constexpr u32 kPair = 0x08C89A6Cu;
    Frame frame(game, 0x90u);
    const u32 head = word(game, self);
    const u32 pair_second = word(game, kPair + 4u);
    const u32 head_first = word(game, head);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x10u), head_first);
    const u32 head_second = word(game, head + 4u);
    const u32 pair_first = word(game, kPair);
    put(game, frame.at(4u), pair_second);
    put(game, frame.at(0xCu), head_second);
    put(game, frame.at(0u), pair_first);
    put(game, frame.at(8u), 0u);
    func_08BAA488(game, frame.at(0x40u), a1, a2, a3, frame.at(0u));
    const u32 r0 = word(game, frame.at(0x40u)), r1 = word(game, frame.at(0x44u));
    put(game, frame.at(0x18u), r0);
    const u32 r2 = word(game, frame.at(0x48u));
    put(game, frame.at(0x1Cu), r1);
    put(game, frame.at(0x20u), r2);
    const u32 r3 = word(game, frame.at(0x4Cu)), r4 = word(game, frame.at(0x50u));
    put(game, frame.at(0x24u), r3);
    put(game, frame.at(0x28u), r4);
    return func_08BAA850(game, frame.at(0x60u), frame.at(0x10u), frame.at(8u), frame.at(0x18u));
}

GT_FUNCTION(0x0888A0E8u, func_0888A0E8, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return func_0888A058(game, word(game, a0 + 0u) + 0x8u, a1, a2, a3);
}

// func_0888A0F4(this, a, object, b): when the object is spatial (virtual +0x78), a probe from it
// (func_08BAA464 with the origin 0x08C89A74 and this's +0x0 position) is transformed (func_08BAA93C) into
// locals; then this's handler (+0x10 of +0x0) takes (a, object, b) through its virtual +0x8.
GT_FUNCTION(0x0888A0F4u, func_0888A0F4, Word, (Game &game, u32 self, u32 a, u32 object, u32 b)) {
    {
        Frame frame(game, 0xA0u);
        if (call_pointer(game, word(game, word(game, object) + 120u), {object, a}).v0 != 0u) {
            const u32 origin = 0x08C89A74u;
            const u32 position = word(game, self);
            put(game, frame.at(20u), 0u);
            put(game, frame.at(16u), word(game, position));
            put(game, frame.at(0u), word(game, origin));
            put(game, frame.at(12u), word(game, position + 4u));
            put(game, frame.at(4u), word(game, origin + 4u));
            put(game, frame.at(8u), 0u);
            (void)func_08BAA464(game, frame.at(64u), a, object, b, frame.at(0u));
            for (u32 i = 0u; i < 20u; i += 4u) put(game, frame.at(24u + i), word(game, frame.at(64u + i)));
            (void)func_08BAA93C(game, frame.at(96u), frame.at(16u), frame.at(8u), frame.at(24u));
            for (u32 i = 0u; i < 20u; i += 4u) put(game, frame.at(44u + i), word(game, frame.at(96u + i)));
        }
    }
    const u32 handler = word(game, word(game, self) + 16u);
    if (handler == 0u) return handler;
    const u32 table = word(game, handler);
    low_word_before(game, table);
    return call_address(game, word(game, table + 8u), {handler, a, object, b}).v0;
}

// func_0888A24C(this) -> func_08BAA56C(&{the first word, 0}, &{0, the second word}, &{28, 1}, *this) for
// the object *this.
GT_FUNCTION(0x0888A24Cu, func_0888A24C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    Frame frame(game, 0x40u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x10u), word(game, object));
    put(game, frame.at(0x4u), 1u);
    put(game, frame.at(0xCu), word(game, object + 0x4u));
    put(game, frame.at(0x0u), 28u);
    put(game, frame.at(0x8u), 0u);
    return func_08BAA56C(game, frame.at(0x10u), frame.at(0x8u), frame.at(0x0u));
}

GT_FUNCTION(0x0888A29Cu, func_0888A29C, Word, (Game &game, u32 a0)) {
    return func_0888A24C(game, word(game, a0 + 0u) + 0x8u);
}

GT_FUNCTION(0x0888A2A8u, func_0888A2A8, Void, (Game &game, u32 self, u32 source)) {
    constexpr u32 kRecordInverse = 0x2FA0BE83u;
    constexpr u32 kTemplateVtable = 0x08CC3528u;
    constexpr u32 kRecordVtable = 0x08CC1AA8u;
    constexpr u32 kRecordSize = 0xACu;
    Frame frame(game, 0x180u);
    const u32 vector = self + 0x40u;
    if (source == 0u) {
        const u32 begin = word(game, vector);
        const u32 end = word(game, vector + 4u);
        const u32 size = (static_cast<u32>(static_cast<s32>(end - begin) >> 2) * kRecordInverse);
        put(game, frame.at(0x150u), kTemplateVtable);
        put(game, frame.at(0x154u), 0u);
        if (size != 0u) func_08BAAD9C(game, vector, begin, end);
        else func_08BAB0A0(game, vector, end, 0u, frame.at(0xACu));
        put(game, frame.at(0x150u), kRecordVtable);
    }
    func_088CD73C(game, self, source);
    const u32 count = call_pointer(game, word(game, word(game, source) + 8u), {source}).v0;
    const u32 begin = word(game, vector);
    const u32 end = word(game, vector + 4u);
    const u32 size = (static_cast<u32>(static_cast<s32>(end - begin) >> 2) * kRecordInverse);
    put(game, frame.at(0xA4u), kTemplateVtable);
    put(game, frame.at(0xA8u), 0u);
    if (count < size) func_08BAAD9C(game, vector, begin + count * kRecordSize, end);
    else func_08BAB0A0(game, vector, end, count - size, frame.at(0u));
    put(game, frame.at(0xA4u), kRecordVtable);
    u32 offset = 0u;
    for (s32 index = 0;; ++index) {
        const u32 first = word(game, vector);
        const u32 record = first + offset;
        offset += kRecordSize;
        if (!(index < static_cast<s32>((static_cast<u32>(static_cast<s32>(word(game, vector + 4u) - first) >> 2) * kRecordInverse)))) break;
        const u32 object = call_pointer(game, word(game, word(game, source) + 0x18u), {source, static_cast<u32>(index)}).v0;
        if (object == 0u) continue;
        const u32 value = call_pointer(game, word(game, word(game, source) + 0x3Cu), {source}).v0;
        func_088CD9C8(game, record, object, value);
    }
}

// 0x0888A490 (a0 = holder, a1 = source, a2 = object): func_08889D90(*holder + 8); when the object and its virtual +0x68 and
// the source's word at +0x10 are all non-zero, func_08B1BEEC(*holder + 0x100, that word) and func_0888A2A8(*holder + 0x10 +
// index * 0x50, object) (a1 is still the object: the asm copies s0 into a1 before it loads the index into s0 from
// *holder + 0x104), then the frame is popped for a tail call of
// func_08B1C324(*holder + 0x100, index). Any of the three zero ends the function right there.
GT_FUNCTION(0x0888A490u, func_0888A490, Word, (Game &game, u32 holder, u32 source, u32 object)) {
    u32 result = 0u;
    u32 index;
    {
        Frame frame(game, 0x10u);
        result = func_08889D90(game, word(game, holder) + 8u, source, object);
        if (object == 0u) return result;
        if ((result = call_virtual(game, object, 0x68u, {object}).v0) == 0u) return result;
        const u32 value = word(game, source + 0x10u);
        if (value == 0u) return value;
        func_08B1BEEC(game, word(game, holder) + 0x100u, value);
        const u32 base = word(game, holder);
        index = word(game, base + 0x104u);
        const u32 slot = base + ((index << 6u) + (index << 4u)) + 0x10u;
        func_0888A2A8(game, slot, object);
    }
    return func_08B1C324(game, word(game, holder) + 0x100u, index);
}

// Allocates an object of 0x20 bytes, sets its words (+0x1C = -1, +0x18 = -1), stores it at self and sets the flag
// logic of the vtable at 0x08D75E84 as func_08A1C8A8 does.
GT_FUNCTION(0x0888A554u, func_0888A554, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x20u));
    put(game, object + 0x1Cu, 0xFFFFFFFFu);
    put(game, object, 0u);
    put(game, object + 4u, 0u);
    put(game, object + 8u, 0u);
    put(game, object + 0x10u, 0u);
    put(game, object + 0x18u, 0xFFFFFFFFu);
    put(game, self, object);
    const u32 flag = static_cast<u32>(s8_at(game, 0x08D75E78u));
    const u32 slot = 0x08D75E84u;
    if (flag != 0u) {
        result = flag;
    } else {
        const u32 registered = static_cast<u32>(func_08B6441C(game, 0x08D75E78u)); result = registered;
        if (registered != 0u) {
            put(game, slot, 0x08CC1B48u);
            result = static_cast<u32>(func_08B64494(game, 0x08D75E78u));
        }
    }
    put(game, self + 4u, slot);
    return result;
}

// Templates of their families (pending members; the other members are the batch 164 rows below).
GT_FUNCTION(0x0888A86Cu, func_0888A86C, Void, (Game &game, u32 a0)) {
    gt_libc_memset(game, a0, 0u, 0xA8u);
}

// func_0888A878(dst, src) -> dst (a leaf): copies a record field by field: 16 bytes at +0 (unaligned), the bytes +0x10,
// +0x11, +0x12, +0x13, the halfword +0x14, the words +0x18 to +0x24, and the two 16-word arrays at +0x28 and +0x68.
GT_FUNCTION(0x0888A878u, func_0888A878, Void, (Game &game, u32 dst, u32 src)) {
    for (u32 offset = 0u; offset < 0x10u; ++offset) put8(game, dst + offset, u8_at(game, src + offset));
    put8(game, dst + 0x10u, u8_at(game, src + 0x10u));
    put8(game, dst + 0x11u, u8_at(game, src + 0x11u));
    put(game, dst + 0x20u, word(game, src + 0x20u));
    put(game, dst + 0x24u, word(game, src + 0x24u));
    put16(game, dst + 0x14u, u16_at(game, src + 0x14u));
    put8(game, dst + 0x13u, u8_at(game, src + 0x13u));
    put8(game, dst + 0x12u, u8_at(game, src + 0x12u));
    put(game, dst + 0x18u, word(game, src + 0x18u));
    put(game, dst + 0x1Cu, word(game, src + 0x1Cu));
    for (u32 index = 0u; index < 16u; ++index) {
        const u32 first = word(game, src + 0x28u + index * 4u);
        const u32 second = word(game, src + 0x68u + index * 4u);
        put(game, dst + 0x28u + index * 4u, first);
        put(game, dst + 0x68u + index * 4u, second);
    }
}

GT_FUNCTION(0x0888A93Cu, func_0888A93C, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return gt_libc_strcmp(game, a0, a1) == 0u ? 1u : 0u;
}

GT_FUNCTION(0x0888A998u, func_0888A998, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = u8_at(game, a0 + 0x1C35u);
    kept_v1 = 0xFFFFFFFFu;
    if (answer == 0u) {  kept_v1 = 0x481907FFu; }
    return (kept_v1 ^ a1) != 0u ? 1u : 0u;
}

// func_0888AC24(this): func_0888A86C on 20 records of 168 bytes from this, 4 from +0xD78, 4 from +0x1018, 4 from +0x12B8, byte +0x1C34 = 0, then
// func_0888AB4C(this, 0) (tail call).
GT_FUNCTION(0x0888AC24u, func_0888AC24, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        for (u32 k = 0u; k < 20u; ++k) (void)func_0888A86C(game, self + 168u * k);
        for (u32 k = 0u; k < 4u; ++k) (void)func_0888A86C(game, self + 3448u + 168u * k);
        for (u32 k = 0u; k < 4u; ++k) (void)func_0888A86C(game, self + 4120u + 168u * k);
        for (u32 k = 0u; k < 4u; ++k) (void)func_0888A86C(game, self + 4792u + 168u * k);
        put8(game, self + 7220u, 0u);
    }
    func_0888AB4C(game, self, 0u);
}

// func_0888ACDC(this = a0): 20, 4, 3 and 4 members of 0xA8 bytes each from +0, +0xD78, +0x1018 and +0x12B8 go
// through 0x0888A86C, the byte at +0x1C34 is cleared, and the object tail-calls 0x0888AB4C with (this, 0).
GT_FUNCTION(0x0888ACDCu, func_0888ACDC, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        for (u32 index = 0u; index < 20u; ++index) (void)func_0888A86C(game, self + index * 0xA8u);
        for (u32 index = 0u; index < 4u; ++index) (void)func_0888A86C(game, self + 0xD78u + index * 0xA8u);
        for (u32 index = 0u; index < 4u; ++index) (void)func_0888A86C(game, self + 0x1018u + index * 0xA8u);
        for (u32 index = 0u; index < 4u; ++index) (void)func_0888A86C(game, self + 0x12B8u + index * 0xA8u);
        put8(game, self + 0x1C34u, 0u);
    }
    return func_0888AB4C(game, self, 0u);
}

// 0x0888AD94: records slot a1 of the 168-byte table at a0+0x12B8 from the object a2. When a2's flag byte at +0x12 is
// clear the slot count is its byte at +0x13 (and fewer than 2 skips everything); each entry compares the table's +0x28
// value against the object's, and a mismatch of the ordering flag at a0+0x1C35 copies the object's links. Then 16 words
// at +0x28 are summed into the 64-bit total at +0x20 (+0x24) and the record's 16-byte head is copied with the count,
// mark and index bytes rewritten. v0 ends as the object's byte at +0x10 (1 on the early skip).
GT_FUNCTION(0x0888AD94u, func_0888AD94, Void, (Game &game, u32 self, u32 index, u32 object)) {
    Frame frame(game, 0x40u);
    const u32 flagged = u8_at(game, object + 0x12u);
    if (flagged == 0u && s16_at(game, object + 0x14u) < 2) {
        return;
    }
    const u32 record = self + 168u * index + 0x12B8u;
    const u32 slot = u8_at(game, object + 0x13u);
    put8(game, frame.at(0), slot);
    const s32 entries = flagged != 0u ? 0x10 : static_cast<s32>(slot);
    if (entries > 0) {
        for (s32 i = 0; i != entries; ++i) {
            const u32 mine = word(game, record + 0x28u + 4u * i);
            const u32 other = word(game, object + 0x28u + 4u * i);
            const bool take = func_0888A998(game, self, mine) == 0u ||
                              (other != mine && u8_at(game, self + 0x1C35u) != (other < mine ? 1u : 0u));
            if (take) {
                const u32 link = word(game, object + 0x18u);
                const u32 link2 = word(game, object + 0x1Cu);
                put(game, record + 0x28u + 4u * i, other);
                put(game, record + 0x68u + 4u * i, word(game, object + 0x68u + 4u * i));
                put(game, record + 0x18u, link);
                put(game, record + 0x1Cu, link2);
            }
        }
    }
    put(game, record + 0x20u, 0u);
    put(game, record + 0x24u, 0u);
    for (u32 i = 0; i < 16u; ++i) {
        const u32 value = word(game, record + 0x28u + 4u * i);
        if (func_0888A998(game, self, value) == 0u) break;
        // the total is read again after the call
        const u32 low = word(game, record + 0x20u);
        const u32 high = word(game, record + 0x24u);
        const u32 next = low + value;
        put(game, record + 0x20u, next);
        put(game, record + 0x24u, high + (next < low ? 1u : 0u));
    }
    for (u32 i = 0; i < 16u; ++i) put8(game, record + i, u8_at(game, object + i));
    put8(game, record + 0x11u, 1u);
    put8(game, record + 0x12u, 1u);
    put8(game, record + 0x13u, u8_at(game, frame.at(0)));  // from the frame, after the calls
    put8(game, record + 0x10u, u8_at(game, object + 0x10u));
    put16(game, record + 0x14u, 0u);
}

// func_0888AF70(self, record): 0 when the byte record->+0x12 is clear. self holds a list of up to 20 entry indices at
// +0xD20 (count at +0xD70, spare index at +0xD6C) over 168-byte entries at self; each entry has a 64-bit key at +0x20.
// func_0888A93C(entry, record) picks the position of the first matching entry; that entry (or a new one at the end, or the
// spare when the list is full) is returned 0 early when its key equals the record's key or when the key order disagrees
// with the byte self->+0x1C35. Otherwise func_0888A878(entry, record) runs and the entry index is moved towards the front
// while the previous entries' keys order wrongly (stopping with 1 on an equal key or the right order). Returns 0 or 1.
GT_FUNCTION(0x0888AF70u, func_0888AF70, Void, (Game &game, u32 self, u32 record)) {
    const Frame original_frame(game, 0x20u);
    if (u8_at(game, record + 0x12u) == 0u) {
        return;
    }
    const u32 count = word(game, self + 0xD70u);
    const u32 list = self + 0xD20u;
    u32 position = 0u;
    u32 entry_index = 0u;
    bool matched = false;
    if (signed_of(count) > 0) {
        for (position = 0u; position != count;) {
            const u32 index = word(game, list + position * 4u);
            if (func_0888A93C(game, self + index * 168u, record) != 0u) {
                matched = position != 0xFFFFFFFFu;
                break;
            }
            ++position;
        }
        if (position == count) matched = false;
    }
    // Whether the entry's key orders after the record's key the way the order byte wants (false: return 0).
    const auto accepts = [&](u32 index) {
        // The record's key is read after the calls: they can change it.
        const u32 key_low = word(game, record + 0x20u);
        const u32 key_high = word(game, record + 0x24u);
        const u32 low = word(game, self + index * 168u + 0x20u);
        const u32 high = word(game, self + index * 168u + 0x24u);
        const u32 order = u8_at(game, self + 0x1C35u);
        if (low == key_low && high == key_high) return false;
        const bool before = high > key_high || (high == key_high && low > key_low);
        return order != (before ? 1u : 0u);
    };
    if (matched) {
        entry_index = word(game, list + position * 4u);
        if (!accepts(entry_index)) {
            return;
        }
    } else if (signed_of(count) < 20) {
        entry_index = word(game, list + count * 4u);
        position = count;
        put(game, self + 0xD70u, count + 1u);
    } else {
        entry_index = word(game, self + 0xD6Cu);
        if (!accepts(entry_index)) {
            return;
        }
        position = 0x13u;
        put(game, self + 0xD70u, 0x14u);
    }
    func_0888A878(game, self + entry_index * 168u, record);
    if (signed_of(position) <= 0) {
        return;
    }
    const u32 order = u8_at(game, self + 0x1C35u);
    u32 slot = list + position * 4u - 4u;
    for (u32 step = 1u;; ++step) {
        const u32 previous = word(game, slot);
        const u32 entry = self + previous * 168u;
        const u32 key_high = word(game, record + 0x24u);
        const u32 key_low = word(game, record + 0x20u);
        const u32 high = word(game, entry + 0x24u);
        const u32 low = word(game, entry + 0x20u);
        if (low == key_low && high == key_high) {
            return;
        }
        const bool less = key_high < high || (key_high == high && key_low < low);
        if (order == (less ? 1u : 0u)) {
            return;
        }
        put(game, slot, entry_index);
        put(game, slot + 4u, previous);
        slot -= 4u;
        if (position == step) {
              // 0x0888B1A4, the delay slot of the order test
            return;
        }
    }
}

// func_08B77BFC with other constants:
GT_FUNCTION(0x0888B1ECu, func_0888B1EC, Word, (Game &game, u32 a0)) {
    return gt_libc_memset(game, a0, 0u, 168u);
}

GT_FUNCTION(0x0888B1F8u, func_0888B1F8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1C48u);
    func_08B64654(game, self);
}

// func_0888B208(this): +0x34, +0x1C, +0x20, +0x24, +0x28, +0x2C = 0.
GT_FUNCTION(0x0888B208u, func_0888B208, Void, (Game &game, u32 a0)) {
    for (const u32 offset : {52u, 28u, 32u, 36u, 40u, 44u}) put(game, a0 + offset, 0u);
}

GT_FUNCTION(0x0888B224u, func_0888B224, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0xB0u);
    {
        u32 slot = frame.at(0x0u);
        put(game, slot, 1u);
        return func_088936A4(game, word(game, a0 + 0x18u), slot);
    }
}

// func_0888B24C(this, a, b, key{x, y}) -> func_088936A4(the object +0x18, &{18, _, a, b, x or 0, y}) unless b is 0x481907FF.
GT_FUNCTION(0x0888B24Cu, func_0888B24C, Void, (Game &game, u32 self, u32 a, u32 b, u32 key)) {
    const u32 y = word(game, key + 4u);
    u32 x = word(game, key);
    if (y != 0u) x = 0u;
    Frame frame(game, 0xB0u);
    put(game, frame.at(0u), 18u);
    put(game, frame.at(8u), a);
    put(game, frame.at(16u), x);
    put(game, frame.at(12u), b);
    put(game, frame.at(20u), y);
    if (b == 0x481907FFu) return;
    func_088936A4(game, word(game, self + 24u), frame.at(0u));
}

// func_0888B2D4(self, first, second, third): func_08B62344(0x30) allocates a record, func_08897B8C builds it,
// func_088972BC(record, third) fills it, and func_088936A4(self->+0x18, {0x1E, first, second, record}) queues it; then
// func_088978B4(record) and func_08B64654(record) release it.
GT_FUNCTION(0x0888B2D4u, func_0888B2D4, Void, (Game &game, u32 self, u32 first, u32 second, u32 third)) {
    Frame frame(game, 0xB0u);
    const u32 record = static_cast<u32>(func_08B62344(game, 0x30u));
    func_08897B8C(game, record);
    func_088972BC(game, record, third);
    put(game, frame.at(0u), 0x1Eu);
    put(game, frame.at(8u), first);
    put(game, frame.at(0xCu), second);
    put(game, frame.at(0x10u), record);
    func_088936A4(game, word(game, self + 0x18u), frame.at(0u));
    if (record != 0u) {
        func_088978B4(game, record);
        func_08B64654(game, record);
    }
}

// 0x0888B360 (a0 = object, a1..a3): fills a 0x20-byte stack record (0x1F, a1, a2, a3 & 0xFF) and passes it to
// 0x088936A4 with the word at +0x18; when the object's handler word at +0x28 is set, calls it with a1, a2, a3 & 0xFF and
// the word at +0x30 as the fourth argument.
GT_FUNCTION(0x0888B360u, func_0888B360, Word, (Game &game, u32 self, u32 first, u32 second, u32 a3)) {
    const u32 flags = a3 & 0xFFu;
    Frame frame(game, 0xC0u);
    put(game, frame.at(0), 0x1Fu);
    put(game, frame.at(8), first);
    put(game, frame.at(0xC), second);
    put(game, frame.at(0x10), flags);
    func_088936A4(game, word(game, self + 0x18u), frame.at(0));
    const u32 handler = word(game, self + 0x28u);
      // the result without a handler: 0
    if (handler == 0u) return handler;
    return call_pointer(game, handler, {first, second, flags, word(game, self + 0x30u)}).v0;
}

// func_0888B3E0(this): the function pointer +0x20 (with the word +0x30) when set, then for each of the func_088D9F80(the object +0x4) entries
// func_088DA588(object, i): its virtual +0x10(entry, 1) and virtual +0x1C(entry, 0).
GT_FUNCTION(0x0888B3E0u, func_0888B3E0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 callback = word(game, self + 32u);
    if (callback != 0u) (void)call_address(game, callback, {word(game, self + 48u)});
    const u32 count = func_088D9F80(game, word(game, self + 4u));
    if (static_cast<s32>(count) <= 0) return;
    u32 i = 0u;
    do {
        const u32 entry = func_088DA588(game, word(game, self + 4u), i);
        ++i;
        if (entry != 0u) {
            (void)call_slot(game, entry, 16u, {entry, 1u});
            (void)call_pointer(game, word(game, word(game, entry) + 28u), {entry, 0u});
        }
    } while (i != count);
}

GT_FUNCTION(0x0888B488u, func_0888B488, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0xB0u);
    {
        u32 slot = frame.at(0x0u);
        put(game, slot, 0x19u);
        return func_088936A4(game, word(game, a0 + 0x18u), slot);
    }
}

// func_0888B4B0(this, _, b, c) -> func_088936A4(the object +0x18, &{10, _, b, c}).
GT_FUNCTION(0x0888B4B0u, func_0888B4B0, Word, (Game &game, u32 a0, u32, u32 a2, u32 a3)) {
    Frame frame(game, 0xB0u);
    put(game, frame.at(0u), 10u);
    put(game, frame.at(8u), a2);
    put(game, frame.at(12u), a3);
    return func_088936A4(game, word(game, a0 + 24u), frame.at(0u));
}

GT_FUNCTION(0x0888B638u, func_0888B638, Void, (Game &)) {
}

// 0x0888B670: a call with a0 = the member at +0x18 and a1 = a 0xB0-byte frame whose first words are 0x10 and the old a1.
GT_FUNCTION(0x0888B670u, func_0888B670, Word, (Game &game, u32 a0, u32 second)) {
    const u32 member = word(game, a0 + 0x18u);
    Frame frame(game, 0xB0u);
    put(game, frame.at(8), second);
    put(game, frame.at(0), 0x10u);
    return func_088936A4(game, member, frame.at(0));
}

GT_FUNCTION(0x0888B69Cu, func_0888B69C, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0xB0u);
    {
        u32 slot = frame.at(0x0u);
        put(game, slot + 8u, a1);
        put(game, slot, 0x11u);
        return func_088936A4(game, word(game, a0 + 0x18u), slot);
    }
}

// Builds a message record on the stack from the packed bytes at a2 and posts it.
GT_FUNCTION(0x0888B6C8u, func_0888B6C8, Word, (Game &game, u32 self, u32 argument_value, u32 packed)) {
    const u32 half3 = static_cast<u32>(s16_at(game, packed + 6u));
    const u32 byte1 = static_cast<u32>(s8_at(game, packed + 1u));
    const u32 byte2 = static_cast<u32>(s8_at(game, packed + 2u));
    const u32 byte3 = static_cast<u32>(s8_at(game, packed + 3u));
    const u32 half2 = static_cast<u32>(s16_at(game, packed + 4u));
    Frame frame(game, 0xB0u);
    put(game, frame.at(8u), argument_value);
    put(game, frame.at(0u), 0x24u);
    put(game, frame.at(0xCu), byte1);
    put(game, frame.at(0x10u), byte2);
    put(game, frame.at(0x14u), byte3);
    put(game, frame.at(0x18u), half2);
    put(game, frame.at(0x1Cu), half3);
    return func_088936A4(game, word(game, self + 0x18u), frame.at(0u));
}

GT_FUNCTION(0x0888B71Cu, func_0888B71C, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0xB0u);
    {
        u32 slot = frame.at(0x0u);
        put(game, slot + 8u, a1);
        put(game, slot, 0x22u);
        return func_088936A4(game, word(game, a0 + 0x18u), slot);
    }
}

// 0x0888B748 (a0 = a registry with its key table at +4 and its reporter at +0x18, a1 = a key): func_088DA588(key
// table, key) names the entry and func_088DA788's +0x54 is its kind. When the entry's byte +8 is set,
// func_088DC858(key table, key) finds nothing, func_088DB2C8(key table) is non-null and the kind is 5, a kind
// 0x23 descriptor carrying the key at +8 goes to func_088936A4 at the reporter. Then the entry is looked up again
// and its virtual +0x1C is called with (entry, 0).
GT_FUNCTION(0x0888B748u, func_0888B748, Word, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0xB0u);
    const u32 entry = func_088DA588(game, word(game, self + 4u), key);
    const u32 kind = word(game, func_088DA788(game, word(game, self + 4u), key) + 0x54u);
    if (u8_at(game, entry + 8u) != 0u) {
        if (func_088DC858(game, word(game, self + 4u), key) == 0u &&
            func_088DB2C8(game, word(game, self + 4u), key) != 0u && kind == 5u) {
            put(game, frame.at(0u), 0x23u);
            put(game, frame.at(8u), key);
            func_088936A4(game, word(game, self + 0x18u), frame.at(0u));
        }
    }
    const u32 found = func_088DA588(game, word(game, self + 4u), key);
    return call_pointer(game, word(game, word(game, found) + 0x1Cu), {found, 0u}).v0;
}

GT_FUNCTION(0x0888B800u, func_0888B800, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0xB0u);
    {
        u32 slot = frame.at(0x0u);
        put(game, slot, 0x27u);
        return func_088936A4(game, word(game, a0 + 0x18u), slot);
    }
}

// 0x0888B85C (a0, a1, a2): a 0x1C-byte record at sp gets 0x1C, a1 at +8 and a2 at +0xC; func_088936A4(a0[0x18], &record) runs
// and its result is the return value.
GT_FUNCTION(0x0888B85Cu, func_0888B85C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0xB0u);
    put(game, frame.at(0x0u), 0x1Cu);
    put(game, frame.at(0x8u), a1);
    put(game, frame.at(0xCu), a2);
    return func_088936A4(game, word(game, a0 + 0x18u), frame.at(0u));
}

// In state 2, forwards to the object at +0x14.
GT_FUNCTION(0x0888B960u, func_0888B960, Word, (Game &game, u32 self)) {
    const u32 state = word(game, self + 0x1Cu);
    if (state == 2u) return func_08892988(game, word(game, self + 0x14u));
    return 2u;
}

} // namespace gt::game
