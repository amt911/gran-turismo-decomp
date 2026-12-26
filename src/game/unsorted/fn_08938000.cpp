// Functions from 08938000 on, in address order.
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x08938088 (a0 = a directory, a1 = the text, a2 = an index shifted by 3, a3 = a length - 1): the directory's word
// at +4 gives the table (its count at +4, its entries at +0x10): entry = table + 0x10 + count*8 + table[index*2].
// A length that matches a3 hands (text, entry + 2, length) to 0x08B36170 in a tail call, otherwise v0 = a3 - length.
GT_FUNCTION(0x08938088u, func_08938088, Word, (Game &game, u32 self, u32 text, u32 a2, u32 wanted)) {
    const u32 index = a2 << 3;
    const u32 table = word(game, self + 4u);
    const u32 count = word(game, table + 4u);
    const u32 offset = word(game, table + index + 0x10u);
    const u32 entry = table + 0x10u + (count << 3) + offset;
    const u32 length = u16_at(game, entry) - 1u;
    if (length == wanted) return gt_libc_memcmp(game, text, entry + 2u, length);
    return wanted - length;
}

// func_089380D8(this, key) -> the index of key among the sorted names (func_08938088 compares, with key's
// length func_08B35F60), or -1.
GT_FUNCTION(0x089380D8u, func_089380D8, Word, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x20u);
    const u32 length = gt_libc_strlen(game, key);
    s32 high = static_cast<s32>(word(game, word(game, self + 0x4u) + 0x4u));
    s32 low = -1;
    u32 result = 0xFFFFFFFFu;
    if (high > 0) {
        do {
            const s32 mid = (low + high) >> 1;
            const auto order = static_cast<s32>(func_08938088(game, self, key, static_cast<u32>(mid), length));
            if (order == 0) {
                result = static_cast<u32>(mid);
                break;
            }
            if (order <= 0) high = mid;
            else low = mid;
        } while (high != low + 1);
    }
    return result;
}

// 0x08938260 (a0, a1, a2): a3 = the result of 0x08B35F60(a1); tail call 0x08938088(a0, a1, a2, a3).
GT_FUNCTION(0x08938260u, func_08938260, Word, (Game &game, u32 self, u32 second, u32 third)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = gt_libc_strlen(game, second);
    }
    return func_08938088(game, self, second, third, result);
}

// Reads the byte pair at table self+0x14 indexed by a1 (index * 2). When its second byte is 0 it calls 0x089382B0 and returns its result as a byte;
// otherwise it stores the first byte through a2 and returns the second byte.
GT_FUNCTION(0x089383E4u, func_089383E4, Word, (Game &game, u32 self, u32 index, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 entry = word(game, self + 0x14u) + ((index & 0xFFu) << 1);
    const u32 first = u8_at(game, entry);
    const u32 second = u8_at(game, entry + 1u);
    if (second == 0u) {
        return func_089382B0(game, self, index, out) & 0xFFu;
    } else {
        put8(game, out, first);
    }
    return second;
}

// ---- 0x089385B0: vtable 0x08CC67E8; when this->+4 exists, 0x08938E48(it); tail 0x0893A068(this + 0x28). ----
GT_FUNCTION(0x089385B0u, func_089385B0, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 4u);
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC67E8u);
        if (inner != 0u) func_08938E48(game, inner);
    }
    return func_0893A068(game, self + 0x28u);
}

GT_FUNCTION(0x08938638u, func_08938638, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 object = word(game, self + 4u);
        put(game, self, 0x08CC67E8u);
        if (object != 0u) func_08938E48(game, object);
        func_0893A068(game, self + 0x28u);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08938684u, func_08938684, Word, (Game &game, u32 a0, u32 key)) {
    const u32 table = word(game, a0 + 4u);
    s32 high = static_cast<s32>(word(game, table + 8u));
    s32 low = -1;
    if (high <= 0) return 0xFFFFFFFFu;
    for (;;) {
        const s32 middle = (low + high) >> 1;
        const u32 value = word(game, static_cast<u32>(middle) * 8u + table + 0x10u);
        if (value == key) {
            return static_cast<u32>(middle);
        }
        if (value < key) low = middle;
        else high = middle;
        if (!(low + 1 < high)) break;
    }
    return 0xFFFFFFFFu;
}

// 0x08938684(self) answers a starting index; from the one before it backwards, the elements of *(self + 4) (0x8-byte stride,
// key at +0x10, count at +8) are compared with a1 and the scan stops at the first one that differs, when the index leaves the
// table, or after start + 1 steps. v0 = the index it stopped on, or -1 when nothing started the scan.
GT_FUNCTION(0x089386DCu, func_089386DC, Word, (Game &game, u32 self, u32 wanted)) {
    {
        Frame frame(game, 0x10u);
        const u32 start = func_08938684(game, self, wanted);
        u32 index = 0xFFFFFFFFu;
        if (start != 0xFFFFFFFFu) {
            index = start;
            const u32 limit = start + 1u;
            for (u32 step = 0u;;) {
                const u32 next = index - 1u;
                u32 value = 0xFFFFFFFFu;
                if (static_cast<s32>(next) >= 0) {
                    const u32 table = word(game, self + 4u);
                    if (static_cast<s32>(next) < static_cast<s32>(word(game, table + 8u))) value = word(game, table + (next << 3) + 0x10u);
                }
                step += 1u;
                if (value != wanted) break;
                if (limit == step) break;
                index = next;
            }
        }
        return index;
    }
}

// ---- 0x08938940: 0x08938428(a0, a1, &frame, a3); 0x08938808(this, &frame, a2). ----
GT_FUNCTION(0x08938940u, func_08938940, Void, (Game &game, u32 self, u32 a1, u32 last)) {
    Frame frame(game, 0x1F0u);
    func_08938428(game, self, a1, frame.at(0u));
    func_08938808(game, self, frame.at(0u), last);
}

// 0x08938AA4 (a0 = the object, a1 = a record): stores the record at obj+4 and its base (record + 0x10) at obj+0xC, then the entry at
// base + 8 * word(record + 8). When bit 0 of the record's half-word at +4 is set, obj+0x10..0x20 get the entry pointers and the
// chained address (v0 = entry + word(entry), then + word of that, stored at +0x24); otherwise v0 = 0 and obj+0x24 = the entry.
GT_FUNCTION(0x08938AA4u, func_08938AA4, Void, (Game &game, u32 object, u32 record)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    put(game, object + 4u, record);
    const u32 base = record + 0x10u;
    const u32 count = word(game, record + 8u);
    put(game, object + 0xCu, base);
    const u32 entry = base + (count << 3);
    if ((u16_at(game, record + 4u) & 1u) != 0u) {
        put(game, object + 0x14u, entry + 8u);
        put(game, object + 0x18u, entry + 0x208u);
        put(game, object + 0x10u, entry);
        const u32 chain = entry + word(game, entry);
        put(game, object + 0x1Cu, chain);
        put(game, object + 0x20u, chain + 8u);
        kept_v1 = word(game, chain);
        answer = chain + kept_v1;
        put(game, object + 0x24u, answer);
    } else {
        kept_v1 = count;
        put(game, object + 0x24u, entry);
    }
}

GT_FUNCTION(0x08938E48u, func_08938E48, Void, (Game &game, u32 a0)) {
    gt_libc_free(game, a0);
}

GT_FUNCTION(0x08938E50u, func_08938E50, Void, (Game &game, u32 self)) {
    for (const u32 offset : {0x14u, 8u, 0xCu, 0x18u, 0x10u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08938EF0u, func_08938EF0, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0 + 8u);
    const u32 next_a1 = a1 << (4);
    return answer + (next_a1);
}

// Field 0x0u of the object at +0x18.
GT_FUNCTION(0x08938F00u, func_08938F00, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x18u);
    return word(game, object + 0x0u);
}

// Field 0x4u of the object at +0x18.
GT_FUNCTION(0x08938F0Cu, func_08938F0C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x18u);
    return word(game, object + 0x4u);
}

GT_FUNCTION(0x08938F18u, func_08938F18, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        const u32 member = word(game, self + 0x4u);
        if (member != 0u) {
            gt_libc_free(game, member);
            put(game, self + 0x4u, 0u);
        }
    }
}

GT_FUNCTION(0x08938F50u, func_08938F50, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        const u32 member = word(game, self + 0x1Cu);
        if (member != 0u) {
            gt_libc_free(game, member);
            put(game, self + 0x1Cu, 0u);
        }
    }
}

GT_FUNCTION(0x08938FCCu, func_08938FCC, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC67F8u);
        func_08938F18(game, self);
        func_08938F50(game, self);
    }
    return func_0893A068(game, self + 0xA0u);
}

GT_FUNCTION(0x08939178u, func_08939178, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x90u);
    const u32 record = frame.at(0x40u);
    const u32 copy = frame.at(0u);
    func_08B10204(game, record, a1, 1u);
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(game, copy + offset, word(game, record + offset));
    return word(game, copy + 0x20u);
}

// ---- 0x089391F4: when this->+0x1C is clear, 0x08939178(this) is stored there, this->+0x20 is cleared,
// and v0 = (the new value != 0); a set +0x1C answers 0. ----
GT_FUNCTION(0x089391F4u, func_089391F4, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (word(game, self + 0x1Cu) == 0u) {
        const u32 made = func_08939178(game, self, a1);
        put(game, self + 0x1Cu, made);
        put8(game, self + 0x20u, 0u);
        result = made != 0u ? 1u : 0u;
    }
    return result;
}

// Like 0x089383E4 with the table at self+0x10: a byte pair indexed by a1 * 2; a zero second byte calls 0x0893923C (result as a byte),
// otherwise the first byte is stored through a2 and the second is returned.
GT_FUNCTION(0x08939370u, func_08939370, Word, (Game &game, u32 self, u32 index, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 entry = word(game, self + 0x10u) + ((index & 0xFFu) << 1);
    const u32 first = u8_at(game, entry);
    const u32 second = u8_at(game, entry + 1u);
    if (second == 0u) {
        return func_0893923C(game, self, index, out) & 0xFFu;
    } else {
        put8(game, out, first);
    }
    return second;
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08939484 (a0 = self, a1..a3): when self+0x1C is empty, builds three stack blocks and hands them through
// 0x08939044; stores its result at +0x1C, clears +0x20 and returns 1 (0 when already initialised).
GT_FUNCTION(0x08939484u, func_08939484, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0xE0u);
    u32 v1 = 0u;
    if (word(game, self + 0x1Cu) == 0u) {
        func_08B0CE58(game, frame.at(0x40u));
        func_08B0EC60(game, frame.at(0x80u), a1);
        for (u32 off = 0u; off < 0x30u; off += 4u) put(game, frame.at(0x00u) + off, word(game, frame.at(0x80u) + off));
        for (u32 off = 0u; off < 0xCu; off += 4u) put(game, frame.at(0x30u) + off, word(game, frame.at(0xB0u) + off));
        for (u32 off = 0u; off < 0x30u; off += 4u) put(game, frame.at(0x40u) + off, word(game, frame.at(0x00u) + off));
        for (u32 off = 0u; off < 0xCu; off += 4u)
            put(game, frame.at(0x40u) + 0x30u + off, word(game, frame.at(0x30u) + off));
        const u32 answer = func_08939044(game, self, a1, a2, a3);
        put(game, self + 0x1Cu, answer);
        put8(game, self + 0x20u, 0);
        v1 = 1u;
    }
    return v1;
}

// 0x089396F8 (a0 = a reader, a1 = a packed bit source, a2 = the byte destination): the top two bits of the byte at a1
// pick the path. Kind 1 ends in a jump to 0x08B79A88(destination, a1 + 1, word(reader's + 4's + 0x18)); kinds 0 and 2
// first ask 0x089396D8(reader, byte & 0x3F) for a value and pass it on the same way. Kind 2 then unpacks that many bits
// of a1 + 1, copying the bytes at a1 + 1 + ceil(count / 8) whose bit is set, and answers 0 (or (count & 7) != 0 when
// count <= 0); any other kind answers 2.
GT_FUNCTION(0x089396F8u, func_089396F8, Void, (Game &game, u32 reader, u32 packed, u32 destination)) {
    u32 tail_target = 0u;
    u32 tail_arguments[3] = {0u, 0u, 0u};
    {
        Frame frame(game, 0x10u);
        const u32 count = word(game, word(game, reader + 4u) + 0x18u);
        const u32 header = u8_at(game, packed);
        const u32 kind = header >> 6;
        const u32 masked = header & 0x3Fu;
        if (kind == 1u) {
            tail_target = 0x08B79A88u;
            tail_arguments[0] = destination;
            tail_arguments[1] = packed + 1u;
            tail_arguments[2] = count;
        } else if (kind == 0u) {
            tail_target = 0x08B79A88u;
            tail_arguments[0] = destination;
            tail_arguments[1] = func_089396D8(game, reader, masked);
            tail_arguments[2] = count;
        } else if (kind == 2u) {
            const u32 lead = func_089396D8(game, reader, masked);
            gt_libc_memcpy(game, destination, lead, count);
            if (static_cast<s32>(count) > 0) {
                u32 source = packed + 1u + (count >> 3) + ((count & 7u) != 0u ? 1u : 0u);
                for (u32 i = 0u; i != count; ++i) {
                    const u32 bit = (u8_at(game, packed + 1u + (i >> 3)) >> (i & 7u)) & 1u;
                    if (bit != 0u) {
                        put8(game, destination + i, u8_at(game, source));
                        source += 1u;
                    }
                }
            }
            return;
        } else {
            return;
        }
    }
    call_address(game, tail_target, {tail_arguments[0], tail_arguments[1], tail_arguments[2]});
}

// Binary search over the count at word(word(object + 4) + 0x14): 0x089398DC(object, mid) gives the answer at mid, compared
// with the key (a1). Returns the index whose answer equals the key, or -1 when none does.
GT_FUNCTION(0x08939920u, func_08939920, Word, (Game &game, u32 object, u32 key)) {
    Frame frame(game, 0x20u);
    s32 high = static_cast<s32>(word(game, word(game, object + 4u) + 0x14u));
    s32 low = -1;
    u32 result = 0xFFFFFFFFu;
    if (high > 0) {
        do {
            const u32 sum = static_cast<u32>(low) + static_cast<u32>(high);
            const u32 middle = static_cast<u32>(static_cast<s32>(sum) >> 1);
            const u32 answer = func_089398DC(game, object, middle);
            if (answer == key) {
                result = middle;
                break;
            }
            if (answer < key) low = static_cast<s32>(middle);
            else high = static_cast<s32>(middle);
        } while (static_cast<s32>(static_cast<u32>(low) + 1u) < high);
    }
    return result;
}

// Calls 0x08939920(object, key) for the last index with that answer; then walks down from it: while 0x089398DC(object,
// index - 1) equals the key, takes that index, at most once per index up to the found one. Returns the lowest index reached,
// or -1 when 0x08939920 finds none.
GT_FUNCTION(0x089399B8u, func_089399B8, Word, (Game &game, u32 object, u32 key)) {
    Frame frame(game, 0x20u);
    const u32 found = func_08939920(game, object, key);
    u32 lowest = 0xFFFFFFFFu;
    if (found != 0xFFFFFFFFu) {
        lowest = found;
        const u32 limit = found + 1u;
        for (u32 steps = 1u;; ++steps) {
            const u32 previous = lowest - 1u;
            const u32 answer = func_089398DC(game, object, previous);
            if (answer != key || steps == limit) break;
            lowest = previous;
        }
    }
    return lowest;
}

// Reads a field chain off a0->+4: when the +8 field is 1 and the masked +0xC field equals it, tail-calls
// 0x0893A31C with a0 = a0+0xA0, a1 = the +0x18 field and a2 = 10; otherwise returns v0 = 1 (first test)
// or the masked +0xC field (second test).
GT_FUNCTION(0x08939BC0u, func_08939BC0, Void, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 4u);
    const u32 base = a0 + 0xA0u;
    const u32 mode = word(game, object + 8u);
    if (mode != 1u) return;
    const u32 kind = word(game, object + 0xCu) & 0xFu;
    if (kind != mode) return;
    func_0893A31C(game, base, word(game, object + 0x18u), 0xAu);
}

GT_FUNCTION(0x08939BF4u, func_08939BF4, Word, (Game &game, u32 obj, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0xE0u);
    if (word(game, obj + 4u) != 0u) {
        return 0u;
    }
    const u32 sp = frame.at(0u);
    func_08B0CE58(game, sp + 0x40u);
    func_08B0EC60(game, sp + 0x80u, a1);
    for (u32 i = 0; i < 0x3Cu; i += 4u) put(game, sp + i, word(game, sp + 0x80u + i));
    for (u32 i = 0; i < 0x3Cu; i += 4u) put(game, sp + 0x40u + i, word(game, sp + i));
    const u32 result = func_08939044(game, obj, a1, a2, a3);
    put(game, obj + 4u, result);
    if (word(game, result) != 0x54535447u) {
        return 0u;
    }
    func_08939AE8(game, obj);
    func_08939BC0(game, obj);
    return 1u;
}

// 0x08939F10 (a0 = object, a2 = third argument): 0x08939920(a0, a1) answers the record, then the body is the tail call
// 0x08939DB8(a0, record, a2).
GT_FUNCTION(0x08939F10u, func_08939F10, Word, (Game &game, u32 self, u32 a1, u32 third)) {
    u32 record;
    {
        Frame frame(game, 0x10u);
        record = func_08939920(game, self, a1);
    }
    return func_08939DB8(game, self, record, third);
}

GT_FUNCTION(0x08939F4Cu, func_08939F4C, Void, (Game &game, u32 a0)) {
    gt_libc_page_heap_heap_lock(game, a0 + 20u);
}

GT_FUNCTION(0x08939F54u, func_08939F54, Void, (Game &game, u32 a0)) {
    gt_libc_page_heap_heap_unlock(game, a0 + 20u);
}

// func_08939FA4 with other constants:
GT_FUNCTION(0x08939F5Cu, func_08939F5C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC6808u);
    func_08B28DCC(game, self + 0x14u);
    constexpr u32 unset = 0xFFFFFFFFu;
    put(game, self + 0xCu, unset);
    put(game, self + 0x10u, 0u);
    put(game, self + 4u, unset);
    put(game, self + 8u, unset);
    return unset;
}

// Constructor of the object at self: vtable 0x08CC6808, base 0x08B28DCC built on self + 0x14, then self + 0xC, 0x4 and 0x8 set to -1 and self + 0x10 to 0.
GT_FUNCTION(0x08939FA4u, func_08939FA4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC6808u);
    func_08B28DCC(game, self + 0x14u);
    constexpr u32 unset = 0xFFFFFFFFu;
    put(game, self + 0xCu, unset);
    put(game, self + 0x10u, 0u);
    put(game, self + 4u, unset);
    put(game, self + 8u, unset);
}

GT_FUNCTION(0x08939FECu, func_08939FEC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08939F4C(game, self);
        const u32 member = word(game, self + 0x10u);
        if (member != 0u) {
            gt_libc_free(game, member);
            put(game, self + 0x10u, 0u);
        }
    }
    func_08939F54(game, self);
}

GT_FUNCTION(0x0893A02Cu, func_0893A02C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC6808u);
        func_08939FEC(game, self);
        func_08B28DC4(game, self + 0x14u);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x0893A068u, func_0893A068, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC6808u);
        func_08939FEC(game, self);
    }
    return func_08B28DC4(game, self + 0x14u);
}

GT_FUNCTION(0x0893A174u, func_0893A174, Word, (Game &game, u32 table, u32 key)) {
    Frame frame(game, 0x20u);
    const s32 count = static_cast<s32>(word(game, table + 8u));
    s32 found = -1;
    for (s32 index = 0; index < count; ++index) {
        const u32 first = word(game, func_0893A104(game, table, static_cast<u32>(index)));
        if (first == 0xFFFFFFFFu) continue;
        const u32 second = word(game, func_0893A0D0(game, table, static_cast<u32>(index)));
        if (second == key) {
            found = index;
            break;
        }
    }
    return static_cast<u32>(found);
}

// 0x0893A210 (a0 = a table with its count at +8): the index of the smallest value 0x0893A104 answers (the word at its
// answer) among the count entries, stopping early at -1; -1 when the count is not positive.
GT_FUNCTION(0x0893A210u, func_0893A210, Word, (Game &game, u32 table)) {
    Frame frame(game, 0x20u);
    const s32 count = static_cast<s32>(word(game, table + 8u));
    s32 best = 0x7FFFFFFF;
    u32 best_index = 0xFFFFFFFFu;
    for (s32 index = 0; index < count; ++index) {
        const s32 value = static_cast<s32>(word(game, func_0893A104(game, table, static_cast<u32>(index))));
        if (value < best) {
            best = value;
            best_index = static_cast<u32>(index);
        }
        if (best == -1) break;
    }
    return best_index;
}

// 0x0893A4AC (a0 = object, a1, a2, a3): func_08939F4C(a0), func_0893A210(a0) gives a handle; a1 is stored where
// func_0893A0D0(a0, handle) answers, a2 where func_0893A3A4(a0, handle) answers, 1 where func_0893A104(a0, handle)
// answers; func_08B79A88 gets func_0893A3DC(a0, handle), a3 and the object's word at +4; the work continues in the
// tail call func_08939F54(a0).
GT_FUNCTION(0x0893A4ACu, func_0893A4AC, Void, (Game &game, u32 self, u32 first, u32 second, u32 source)) {
    Frame frame(game, 0x20u);
    func_08939F4C(game, self);
    const u32 handle = func_0893A210(game, self);
    put(game, func_0893A0D0(game, self, handle), first);
    put(game, func_0893A3A4(game, self, handle), second);
    const u32 slot = func_0893A104(game, self, handle);
    put(game, slot, 1u);  // the next call's delay slot
    const u32 stored = func_0893A3DC(game, self, handle);
    gt_libc_memcpy(game, stored, source, word(game, self + 4u));
    frame.close();
    func_08939F54(game, self);
}

GT_FUNCTION(0x0893A55Cu, func_0893A55C, Word, (Game &game, u32 self, u32 wanted_first, u32 wanted_second)) {
    Frame frame(game, 0x20u);
    const s32 count = static_cast<s32>(word(game, self + 8u));
    if (count <= 0) return 0xFFFFFFFFu;
    // The first index whose three keys equal (any, wanted_first, wanted_second); a key of -1 means unused.
    for (u32 index = 0u; static_cast<s32>(index) != count; ++index) {
        const u32 first = word(game, func_0893A104(game, self, index));
        if (first == 0xFFFFFFFFu) continue;
        if (word(game, func_0893A0D0(game, self, index)) != wanted_first) continue;
        if (word(game, func_0893A3A4(game, self, index)) != wanted_second) continue;
        return index;
    }
    return 0xFFFFFFFFu;
}

// func_0893A6BC(this, i) -> for entry i (func_08955300) in mode 2 (+0xE8) and not of kinds 1-4, 6,
// 10, 11, 13 or 14: -(+0xE4), or 0 when that is below 0.5; 0 otherwise.
GT_FUNCTION(0x0893A6BCu, func_0893A6BC, Float, (Game &game, u32 a0, u32 a1)) {
    float result = 0.0f;
    {
        Frame frame(game, 0x10u);
        const u32 record = func_08955300(game, a0, a1);
        switch (u8_at(game, record + 0xE9u)) {
        case 1u: case 2u: case 3u: case 4u: case 6u: case 10u: case 11u: case 13u: case 14u: break;
        default:
            if (u8_at(game, record + 0xE8u) == 2u) {
                const float value = -float_at(game, record + 0xE4u);
                result = value < 0.5f ? 0.0f : value;
            }
        }
    }
    return result;
}

// func_0893A764(this, i) -> for entry i (func_08955300) of kinds other than 1, 10 and 11: -(+0xD4 + 1.5)
// moved up by 0.5 and capped at 1, or 0 when it is negative.
GT_FUNCTION(0x0893A764u, func_0893A764, Float, (Game &game, u32 a0, u32 a1)) {
    float result = 0.0f;
    {
        Frame frame(game, 0x10u);
        const u32 record = func_08955300(game, a0, a1);
        const u32 kind = u8_at(game, record + 0xE9u);
        if (kind != 1u && kind != 10u && kind != 11u) {
            const float t = -(float_at(game, record + 0xD4u) + 1.5f);
            if (!(t < 0.0f)) {
                const float u = t + 0.5f;
                result = 1.0f < u ? 1.0f : u;
            }
        }
    }
    return result;
}

GT_FUNCTION(0x0893A808u, func_0893A808, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 12u);
    return u8_at(game, inner + 5230u);
}

// func_0893A814(this, bool reset): the bytes at +0x1..+0x3 = 4, +0x8/+0x10/+0x18 = 0 when reset, and the
// byte at +0x21 capped at 50.
GT_FUNCTION(0x0893A814u, func_0893A814, Void, (Game &game, u32 self, u32 a1)) {
    const u32 next_a1 = a1 & (0xFFu);
    put8(game, self + 0x3u, 4u);
    put8(game, self + 0x1u, 4u);
    put8(game, self + 0x2u, 4u);
    if (next_a1 != 0u)
        for (const u32 offset : {0x8u, 0x10u, 0x18u}) put8(game, self + offset, 0u);
    if (u8_at(game, self + 0x21u) >= 51u) put8(game, self + 0x21u, 50u);
}

// func_0893A854(this, const curve *c, mirrored, _, x, y): fills the two n-point (byte +0x1) axes (+0x0 from bytes
// +0x4.., x scaled; +0x10 from bytes +0x8.., y scaled), then func_08946734(this + 0x20, n, this, this + 0x10,
// mirrored ? 2 : 0, 0).
GT_FUNCTION(0x0893A854u, func_0893A854, Void, (Game &game, u32 self, u32 curve, u32 a2, float x, float y)) {
    const u32 n = u8_at(game, curve + 1u);
    for (u32 i = 0; i < n; ++i) {
        put(game, self + 4u * i, std::bit_cast<u32>(hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, curve + 4u + i))), x)));
        put(game, self + 16u + 4u * i, std::bit_cast<u32>(hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, curve + 8u + i))), y)));
    }
    func_08946734(game, self + 32u, n, self, self + 16u);
}

// func_0893A8D8(this, const curve *c, mirrored, x, y, z): fills a two-part curve — the first n1 (byte +0x2)
// points mirrored (bytes +0xC.. and +0x10.. read backwards; x negated, y), then n2 (byte +0x3) more (bytes
// +0x14.., +0x18..; x, z) — and builds it (func_08946734 on +0x6C).
GT_FUNCTION(0x0893A8D8u, func_0893A8D8, Void, (Game &game, u32 self, u32 curve, u32 a2, float x, float y, float z)) {
    const u32 first = u8_at(game, curve + 2u), second = u8_at(game, curve + 3u);
    auto byte_float = [&](u32 at) { return static_cast<float>(static_cast<s32>(u8_at(game, at))); };
    for (u32 i = 0; i < first; ++i) {
        put(game, self + 44u + 4u * i, std::bit_cast<u32>(hot::psp_mul(x, -byte_float(curve + 12u + first - 1u - i))));
        put(game, self + 76u + 4u * i, std::bit_cast<u32>(hot::psp_mul(byte_float(curve + 16u + first - 1u - i), y)));
    }
    for (u32 j = 0; j < second; ++j) {
        put(game, self + 44u + 4u * (first + j), std::bit_cast<u32>(hot::psp_mul(byte_float(curve + 20u + j), x)));
        put(game, self + 76u + 4u * (first + j), std::bit_cast<u32>(hot::psp_mul(byte_float(curve + 24u + j), z)));
    }
    func_08946734(game, self + 108u, first + second, self + 44u, self + 76u);
}

// 0x0893AA4C: decodes the record at a0 (bytes from +0x10 and +0x0 and a few at +0x30) into the float table at 0x08CF2990 (values
// scaled by constants, two of them products).
GT_FUNCTION(0x0893AA4Cu, func_0893AA4C, Void, (Game &game, u32 record)) {
    constexpr u32 kTable = 0x08CF2990u;
    const u32 byte_1 = static_cast<u32>(u8_at(game, (record + 0x10u) + 0x1u));
    const float value_2 = std::bit_cast<float>(0x41200000u);
    const float value_3 = std::bit_cast<float>(0x42C80000u);
    const u32 byte_5 = static_cast<u32>(u8_at(game, record + 0x10u));
    const float value_6 = std::bit_cast<float>(0x4031C71Du);
    const float value_7 = static_cast<float>(static_cast<s32>(byte_1));
    const float value_9 = value_7 / value_2;
    const float value_10 = static_cast<float>(static_cast<s32>(byte_5));
    const float value_11 = value_10 / value_2;
    const float value_12 = value_9 / value_3;
    const float value_13 = hot::psp_mul(value_11, value_12);
    const float value_14 = hot::psp_mul(value_12, value_13);
    put_float(game, kTable + 0x0u, value_14);
    const u32 byte_15 = static_cast<u32>(u8_at(game, (record + 0x10u) + 0x2u));
    const float value_17 = static_cast<float>(static_cast<s32>(byte_15));
    const float value_18 = hot::psp_mul(value_17, value_6);
    put_float(game, kTable + 0x4u, value_18);
    const u32 byte_19 = static_cast<u32>(u8_at(game, (record + 0x10u) + 0x3u));
    const float value_21 = static_cast<float>(static_cast<s32>(byte_19));
    const float value_22 = hot::psp_mul(value_21, value_6);
    put_float(game, kTable + 0x8u, value_22);
    const u32 byte_23 = static_cast<u32>(u8_at(game, (record + 0x10u) + 0x4u));
    const float value_25 = static_cast<float>(static_cast<s32>((byte_23 * 100u)));
    put_float(game, kTable + 0xCu, value_25);
    const u32 byte_26 = static_cast<u32>(u8_at(game, (record + 0x10u) + 0x5u));
    const float value_28 = static_cast<float>(static_cast<s32>((byte_26 * 100u)));
    put_float(game, kTable + 0x10u, value_28);
    const u32 byte_29 = static_cast<u32>(u8_at(game, (record + 0x10u) + 0x6u));
    const float value_31 = static_cast<float>(static_cast<s32>(byte_29));
    const float value_32 = std::bit_cast<float>(0x411CCCCDu);
    const float value_33 = value_31 / value_2;
    put_float(game, kTable + 0x14u, value_33);
    const u32 byte_34 = static_cast<u32>(u8_at(game, (record + 0x10u) + 0x7u));
    const float value_36 = static_cast<float>(static_cast<s32>(byte_34));
    const float value_37 = value_36 / value_3;
    put_float(game, kTable + 0x18u, value_37);
    const u32 byte_38 = static_cast<u32>(u8_at(game, (record + 0x10u) + 0x9u));
    const float value_40 = static_cast<float>(static_cast<s32>(byte_38));
    const float value_41 = value_40 / value_2;
    const float value_42 = value_41 / value_3;
    const float value_43 = hot::psp_mul(value_11, value_42);
    const float value_44 = hot::psp_mul(value_42, value_43);
    put_float(game, kTable + 0x1Cu, value_44);
    const u32 byte_45 = static_cast<u32>(u8_at(game, (record + 0x10u) + 0xAu));
    const float value_47 = static_cast<float>(static_cast<s32>(byte_45));
    const float value_48 = hot::psp_mul(value_47, value_6);
    put_float(game, kTable + 0x20u, value_48);
    const u32 byte_49 = static_cast<u32>(u8_at(game, (record + 0x10u) + 0xBu));
    const float value_51 = static_cast<float>(static_cast<s32>(byte_49));
    const float value_52 = hot::psp_mul(value_51, value_6);
    put_float(game, kTable + 0x24u, value_52);
    const u32 byte_53 = static_cast<u32>(u8_at(game, (record + 0x10u) + 0xCu));
    const float value_55 = static_cast<float>(static_cast<s32>(byte_53));
    const float value_56 = value_55 / value_3;
    put_float(game, kTable + 0x28u, value_56);
    const u32 byte_57 = static_cast<u32>(u8_at(game, (record + 0x10u) + 0xDu));
    const float value_59 = static_cast<float>(static_cast<s32>(byte_57));
    const float value_60 = value_59 / value_3;
    put_float(game, kTable + 0x2Cu, value_60);
    const u32 byte_61 = static_cast<u32>(u8_at(game, (record + 0x10u) + 0xEu));
    const float value_63 = static_cast<float>(static_cast<s32>(byte_61));
    const float value_64 = value_63 / value_2;
    put_float(game, kTable + 0x30u, value_64);
    const u32 byte_65 = static_cast<u32>(u8_at(game, record + 0x8u));
    const float value_67 = static_cast<float>(static_cast<s32>(byte_65));
    const float value_68 = value_67 / value_3;
    put_float(game, kTable + 0x34u, value_68);
    const u32 byte_69 = static_cast<u32>(u8_at(game, record + 0x9u));
    const float value_71 = static_cast<float>(static_cast<s32>(byte_69));
    const float value_72 = value_71 / value_3;
    put_float(game, kTable + 0x38u, value_72);
    const u32 byte_73 = static_cast<u32>(u8_at(game, record + 0xAu));
    const float value_75 = static_cast<float>(static_cast<s32>(byte_73));
    const float value_76 = value_75 / value_3;
    put_float(game, kTable + 0x3Cu, value_76);
    const u32 byte_77 = static_cast<u32>(u8_at(game, record + 0xBu));
    const float value_79 = static_cast<float>(static_cast<s32>(byte_77));
    const float value_80 = hot::psp_mul(value_79, value_6);
    put_float(game, kTable + 0x40u, value_80);
    const u32 byte_81 = static_cast<u32>(u8_at(game, record + 0xCu));
    const float value_83 = static_cast<float>(static_cast<s32>(byte_81));
    const float value_84 = hot::psp_mul(value_83, value_6);
    put_float(game, kTable + 0x44u, value_84);
    const u32 byte_85 = static_cast<u32>(u8_at(game, record + 0xDu));
    const float value_87 = static_cast<float>(static_cast<s32>(byte_85));
    const float value_88 = value_87 / value_3;
    put_float(game, kTable + 0x48u, value_88);
    const u32 byte_89 = static_cast<u32>(u8_at(game, record + 0xEu));
    const float value_91 = static_cast<float>(static_cast<s32>(byte_89));
    const float value_92 = value_91 / value_3;
    put_float(game, kTable + 0x4Cu, value_92);
    const u32 byte_93 = static_cast<u32>(u8_at(game, record + 0xFu));
    const float value_95 = static_cast<float>(static_cast<s32>(byte_93));
    const float value_96 = value_95 / value_2;
    put_float(game, kTable + 0x50u, value_96);
    const u32 byte_97 = static_cast<u32>(u8_at(game, record + 0x0u));
    const float value_99 = static_cast<float>(static_cast<s32>(byte_97));
    const float value_100 = value_99 / value_3;
    put_float(game, kTable + 0x54u, value_100);
    const u32 byte_101 = static_cast<u32>(u8_at(game, record + 0x1u));
    const float value_103 = static_cast<float>(static_cast<s32>(byte_101));
    const float value_104 = value_103 / value_3;
    put_float(game, kTable + 0x58u, value_104);
    const u32 byte_105 = static_cast<u32>(u8_at(game, record + 0x2u));
    const float value_107 = static_cast<float>(static_cast<s32>(byte_105));
    const float value_108 = hot::psp_mul(value_107, value_32);
    put_float(game, kTable + 0x5Cu, value_108);
    const u32 byte_109 = static_cast<u32>(u8_at(game, record + 0x4u));
    const u32 byte_111 = static_cast<u32>(u8_at(game, record + 0x3u));
    const float value_112 = static_cast<float>(static_cast<s32>(byte_109));
    const float value_114 = std::bit_cast<float>(0x4482E653u);
    const float value_115 = static_cast<float>(static_cast<s32>(byte_111));
    const float value_116 = value_112 / value_2;
    const float value_117 = value_115 / value_2;
    put_float(game, kTable + 0x64u, value_116);
    const float value_118 = value_117 - value_116;
    const float value_119 = value_118 / value_114;
    put_float(game, kTable + 0x60u, value_119);
    const u32 byte_120 = static_cast<u32>(u8_at(game, record + 0x30u));
    const float value_122 = static_cast<float>(static_cast<s32>(byte_120));
    const float value_123 = value_122 / value_3;
    put_float(game, kTable + 0x68u, value_123);
    const u32 byte_124 = static_cast<u32>(u8_at(game, record + 0x31u));
    const float value_126 = static_cast<float>(static_cast<s32>(byte_124));
    const float value_127 = value_126 / value_3;
    put_float(game, kTable + 0x6Cu, value_127);
    const u32 byte_128 = static_cast<u32>(u8_at(game, record + 0x32u));
    const float value_130 = static_cast<float>(static_cast<s32>(byte_128));
    const float value_131 = value_130 / value_3;
    put_float(game, kTable + 0x70u, value_131);
    const u32 byte_132 = static_cast<u32>(u8_at(game, record + 0x33u));
    const float value_134 = static_cast<float>(static_cast<s32>(byte_132));
    const float value_135 = value_134 / value_2;
    put_float(game, kTable + 0x74u, value_135);
    const u32 byte_136 = static_cast<u32>(u8_at(game, record + 0x3Au));
    const float value_138 = static_cast<float>(static_cast<s32>(byte_136));
    const float value_139 = value_138 / value_3;
    put_float(game, kTable + 0x78u, value_139);
    const u32 byte_140 = static_cast<u32>(u8_at(game, record + 0x3Cu));
    const float value_142 = static_cast<float>(static_cast<s32>(byte_140));
    const float value_143 = value_142 / value_3;
    put_float(game, kTable + 0x7Cu, value_143);
    const u32 byte_144 = static_cast<u32>(u8_at(game, record + 0x3Du));
    const float value_146 = static_cast<float>(static_cast<s32>(byte_144));
    const float value_147 = value_146 / value_3;
    put_float(game, kTable + 0x80u, value_147);
       // the last byte the original loads into v0
}

GT_FUNCTION(0x0893AD74u, func_0893AD74, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 8u);
    return u8_at(game, inner + 1870u);
}

// func_0893B058(this, float *out) -> a limit from the row (52 bytes at 0x08CF2990) func_08946708 picks:
// out = the row's curve (+0x20..+0x2C) at |speed| (+0x6C4 of +0x8); returns +0x30 at most of
// speed * speed * row[+0x1C] * (+0x13FC of +0xC) * (1 - row[+0x18] * (+0x680 of +0x8)).
GT_FUNCTION(0x0893B058u, func_0893B058, Float, (Game &game, u32 self, u32 out)) {
    u32 pick;
    {
        Frame frame(game, 0x10u);
        pick = func_08946708(game);
    }
    const u32 row = 0x08CF2990u + pick * 52u;
    const u32 state = word(game, self + 8u);
    const float scale = float_at(game, word(game, self + 12u) + 5116u);
    float speed = float_at(game, state + 1732u);
    const float weighted = hot::psp_mul(hot::psp_mul(float_at(game, row + 28u), scale), speed);
    const float damping = hot::psp_mul(float_at(game, row + 24u), float_at(game, state + 1664u));
    float limit = hot::psp_mul(hot::psp_mul(speed, weighted), 1.0f - damping);
    if (speed < 0.0f) speed = -speed;
    const float low_key = float_at(game, row + 32u);
    float value;
    if (speed < low_key) {
        value = float_at(game, row + 40u);
    } else if (const float high_key = float_at(game, row + 36u); high_key < speed) {
        value = float_at(game, row + 44u);
    } else {
        const float low = float_at(game, row + 40u), high = float_at(game, row + 44u);
        value = low + hot::psp_mul(speed - low_key, high - low) / (high_key - low_key);
    }
    put_float(game, out, value);
    if (const float cap = float_at(game, row + 48u); cap < limit) limit = cap;
    return limit;
}

// func_0893B2F8(this, float *grip) -> the slip factor of the car (+0x8): func_08947918 or func_0893EB68 when
// func_08948170 / func_0893EB40 (setup +0xC +0x270) claim it; without the setup flag +0x146D or the car's
// +0x5F9, 0 with grip 1; else the clamped |+0x5F4| over the gear's (+0x5F8) ratio blends the table at
// 0x08CF2990 (+0x54..+0x58) and grip = +0x64 + |func_08949D40| x +0x60.
GT_FUNCTION(0x0893B2F8u, func_0893B2F8, Float, (Game &game, u32 self, u32 grip)) {
    const u32 car = word(game, self + 8u);
    u32 handler;
    {
        Frame frame(game, 0x20u);
        if (func_08948170(game, self) != 0u) handler = 0x08947918u;
        else if (func_0893EB40(game, word(game, self + 12u) + 624u) != 0u) handler = 0x0893EB68u;
        else {
            const u32 setup = word(game, self + 12u);
            if (u8_at(game, setup + 5229u) == 0u || u8_at(game, car + 1529u) == 0u) {
                put_float(game, grip, 1.0f);
                return 0.0f;
            }
            constexpr u32 kTable = 0x08CF2990u;
            float speed = float_at(game, car + 1524u);
            const float limit = float_at(game, kTable + 92u);
            if (speed < 0.0f) speed = -speed;
            if (limit < speed) speed = limit;
            const u32 gears = setup + 624u;
            float ratio = hot::psp_mul(speed, float_at(game, gears + 88u + (static_cast<u32>(u8_at(game, car + 1528u)) << 2))) /
                          hot::psp_mul(limit, float_at(game, gears + 92u));
            if (ratio < 0.0f) ratio = -ratio;
            const float low = float_at(game, kTable + 84u);
            const float factor = low + hot::psp_mul(ratio, float_at(game, kTable + 88u) - low);
            float load = func_08949D40(game, self);
            if (load < 0.0f) load = -load;
            put_float(game, grip, float_at(game, kTable + 100u) + hot::psp_mul(load, float_at(game, kTable + 96u)));
            return factor;
        }
    }
    return call_address(game, handler, {self, grip}).f0;
}

// Updates the bytes +0x734..+0x736 and the float +0x5A0 of the record self[8] from the record self[0xC]. When func_0893EB40(source + 0x270)
// answers non-zero and the source's limit is above record[0x590], only the bytes +0x734 and +0x735 are cleared.
GT_FUNCTION(0x0893B494u, func_0893B494, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 source = word(game, self + 0xCu);
    const u32 record = word(game, self + 8u);
    const u32 halved_object = source + 0x270u;
    const float limit = psp_mul(static_cast<float>(static_cast<s32>(u16_at(game, source + 0x23Eu))), float_of(0x3DD67750u));
    const u32 first = func_0893EB40(game, halved_object);
    if (first != 0u && !(limit <= float_at(game, record + 0x590u))) {
        put8(game, record + 0x734u, 0u);
        put8(game, record + 0x735u, 0u);
        return;
    }
    float x = float_at(game, record + 0x584u);
    if (1.0f < x) x = 1.0f;
    const float weight = float_at(game, record + 0x580u);
    const float share = weight / (weight + float_at(game, record + 0x57Cu));
    const float excess = x - share;
    float magnitude = excess;
    if (excess < 0.0f) magnitude = -excess;
    float level = magnitude + share;
    if (u8_at(game, record + 0x5F9u) != 1u) level = psp_mul(level, 0.5f);
    if (func_0893EB40(game, halved_object) != 0u) level = psp_mul(level, 0.5f);
    const u32 table = 0x08CF2990u;
    const float full = float_of(0x42FE0000u);
    const auto half_sum = [](u32 value, u32 old) {
        const u32 sum = value + old;
        return static_cast<u32>(static_cast<s32>(sum + (sum >> 31u)) >> 1);
    };
    {
        const u32 old = u8_at(game, record + 0x734u);
        const s32 scaled = static_cast<s32>(truncated_word(psp_mul(psp_mul(level, full), float_at(game, table + 0x68u))));
        put8(game, record + 0x734u, half_sum(static_cast<u32>(scaled < 0x7F ? scaled : 0x7F), old));
    }
    float clamped = 0.0f;
    if (!(excess < 0.0f)) clamped = excess;
    float curve = 1.0f - (clamped / (1.0f - share));
    curve = psp_mul(curve, curve);
    curve = psp_mul(curve, curve);
    curve = psp_mul(curve, curve);
    curve = psp_mul(curve, curve);
    level = psp_mul(1.0f - curve, float_of(0x3F19999Au)) + float_of(0x3ECCCCCDu);
    if (func_0893EB40(game, halved_object) != 0u) level = psp_mul(level, 0.5f);
    const u32 old = u8_at(game, record + 0x735u);
    const u32 old_third = u8_at(game, record + 0x736u);
    const float old_float = float_at(game, record + 0x5A0u);
    const s32 scaled = static_cast<s32>(truncated_word(psp_mul(psp_mul(level, full), float_at(game, table + 0x6Cu))));
    const u32 limited = scaled < 0x80 ? static_cast<u32>(scaled) : 0x7Fu;
    put8(game, record + 0x735u, half_sum(limited, old));
    const float decayed = psp_mul(static_cast<float>(static_cast<s32>(old_third)), float_at(game, table + 0x70u));
    const s32 third = static_cast<s32>(truncated_word(decayed));
    put8(game, record + 0x736u, third < 0x80 ? (static_cast<u32>(third) & 0xFFu) : 0x7Fu);
    put_float(game, record + 0x5A0u, psp_mul(old_float, float_at(game, table + 0x74u)));
}

GT_FUNCTION(0x0893B824u, func_0893B824, Void, (Game &game, u32 self, u32 mode, u32 argument_value, float value)) {
    u32 answer = 0u;
    Frame frame(game, 0x30u);
    const u32 record = word(game, self + 8u);
    s32 kind = s8_at(game, record + 3u);
    if (kind == 4 && mode == 0u) {
        func_089596B0(game, word(game, self), u8_at(game, record));
        kind = s8_at(game, record + 3u);
    }
    if (kind == 4 && mode < 2u) func_0895936C(game, word(game, self), u8_at(game, record));

    float scaled = value;
    if (mode == 0u) {
        scaled = value / float_at(game, word(game, self + 0xCu) + 0x68u);
    } else if (mode == 1u) {
        scaled = hot::psp_mul(value, float_of(0x42C80000u));
    }
    const s32 whole = static_cast<s32>(truncated_word(scaled));  // trunc.w.s
    if ((mode == 0u && whole >= 4) || (mode == 1u && whole >= 0x28)) put8(game, record + 0x74Eu, 0xDu);

    answer = u8_at(game, record + 0x74Au) < 0xDu ? 1u : 0u;
    if (answer != 0u) func_0893B6EC(game, self, mode, argument_value, value);

    float limited = hot::psp_mul(value, float_of(0x38D1B717u));
    if (!(float_of(0x3E4CCCCDu) <= limited)) return;
    if (float_of(0x3F800000u) < limited) limited = float_of(0x3F800000u);
    if (u8_at(game, record + 0x74Au) != 0u && !(float_at(game, record + 0x744u) <= limited)) return;
    put8(game, record + 0x74Au, 0x18u);
    put_float(game, record + 0x744u, limited);
}

GT_FUNCTION(0x0893B9C8u, func_0893B9C8, Void, (Game &game, u32 high, u32 low)) {
    const u32 low_value = u8_at(game, low);
    const u32 high_value = u8_at(game, high);
    if (high_value < low_value) return;
    if (high_value != 0xFFu) {
        put8(game, low, high_value + 1u);
        return;
    }
    const u32 result = low_value - 1u;
    put8(game, high, result);
}

// func_0893BA0C(): a one-time initialiser. func_0893B9C8(0x08CDDF03, 0x08CDDF04), then for the two rows r = 0x08CDDF08, 0x08CDDF18: func_0893B9C8(r + 2, r + 3) and func_0893B9C8(r + 0xA, r + 0xB); func_0893B9C8(0x08CDDF2D, 0x08CDDF2F); the byte at 0x08CDDEFA becomes 1 when it was 0; func_0893AA4C(0x08CDDEF8).
// Then the five bytes b = 0x08CDDEF8 + 0x34 .. 0x38 give the floats 0x08CF2A14 + 0 = b[0x34] * 0.1f, +4 = b[0x35] * 2.7777777f (0x4031C71D), +8 = b[0x36] * 0.1f, +0xC = b[0x37] * 2.7777777f, +0x10 = b[0x38] * 0.1f. v0 = 0x08CF2A14.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x0893BA0Cu, func_0893BA0C, Void, (Game &game)) {
    const Frame original_frame(game, 0x20u);
    constexpr u32 kBlock = 0x08CDDEF8u;
    constexpr u32 kOut = 0x08CF2A14u;
    func_0893B9C8(game, 0x08CDDF03u, 0x08CDDF04u);
    for (u32 row = 0u; row != 2u; ++row) {
        const u32 r = kBlock + 0x10u + 0x10u * row;
        func_0893B9C8(game, r + 2u, r + 3u);
        func_0893B9C8(game, r + 0xAu, r + 0xBu);
    }
    func_0893B9C8(game, 0x08CDDF2Du, 0x08CDDF2Fu);
    if (u8_at(game, kBlock + 2u) == 0u) put8(game, kBlock + 2u, 1u);
    func_0893AA4C(game, kBlock);
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);
    const float scale = std::bit_cast<float>(0x4031C71Du);
    const float f8 = static_cast<float>(u8_at(game, kBlock + 0x38u));
    const float f3 = static_cast<float>(u8_at(game, kBlock + 0x34u));
    const float f4 = static_cast<float>(u8_at(game, kBlock + 0x35u));
    const float f5 = static_cast<float>(u8_at(game, kBlock + 0x37u));
    const float f6 = static_cast<float>(u8_at(game, kBlock + 0x36u));
    put_float(game, kOut + 0x10u, hot::psp_mul(f8, tenth));
    put_float(game, kOut + 4u, hot::psp_mul(f4, scale));
    put_float(game, kOut + 0xCu, hot::psp_mul(f5, scale));
    put_float(game, kOut + 8u, hot::psp_mul(f6, tenth));
    put_float(game, kOut, hot::psp_mul(f3, tenth));
}

// func_0893BB3C(this): each wheel's (func_08955300) tyre forces — a hold counter +0x10C (12 frames after the
// load +0x54 drops to 0, cleared when func_08955380 holds) keeps them on; then from the wheel's velocity
// (func_089554A8 +0xC / +0x10) against its axes (+0x2C / +0x30) and the tyre table (func_0894268C of the
// setup +0xC with the compound +0xE9): lateral +0x104, longitudinal +0x100 (slip past +0x34) and the
// heat +0x108 over +0x264; all three cleared while off.
GT_FUNCTION(0x0893BB3Cu, func_0893BB3C, Void, (Game &game, u32 self)) {
    const u32 setup = word(game, self + 12u);
    Frame frame(game, 0x20u);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 wheel = func_08955300(game, self, i);
        const auto clear = [&] {
            put(game, wheel + 264u, 0u);
            put(game, wheel + 256u, 0u);
            put(game, wheel + 260u, 0u);
        };
        if (func_08955380(game, self) != 0u) {
            put8(game, wheel + 268u, 0u);
        } else if (float_at(game, wheel + 84u) == 0.0f) {
            const u32 hold = u8_at(game, wheel + 268u);
            if (hold == 0u) {
                clear();
                continue;
            }
            put8(game, wheel + 268u, static_cast<u8>(static_cast<u8>((hold - 1u))));
        } else {
            put8(game, wheel + 268u, 12u);
        }
        if (u8_at(game, wheel + 268u) == 0u) {
            clear();
            continue;
        }
        const u32 tyre = func_0894268C(game, setup, i, u8_at(game, wheel + 233u));
        const u32 velocity = func_089554A8(game, self, i);
        const float ax = float_at(game, wheel + 44u), az = float_at(game, wheel + 48u);
        float lateral = hot::psp_mul(float_at(game, velocity + 16u), ax) + hot::psp_mul(float_at(game, velocity + 12u), az);
        if (lateral < 0.0f) lateral = -lateral;
        put_float(game, wheel + 260u, hot::psp_mul(lateral, float_at(game, tyre + 604u)));
        const float along = hot::psp_mul(float_at(game, velocity + 16u), az) - hot::psp_mul(float_at(game, velocity + 12u), ax);
        float slip = along - float_at(game, wheel + 52u);
        if (along < 0.0f) slip = -slip;
        put_float(game, wheel + 256u, hot::psp_mul(slip, float_at(game, tyre + (slip < 0.0f ? 596u : 600u))));
        const float heat = float_at(game, wheel + 64u) - float_at(game, tyre + 612u);
        put_float(game, wheel + 264u, 0.0f < heat ? hot::psp_mul(heat, float_at(game, tyre + 608u)) : 0.0f);
    }
}

// 0x0893BCDC (a0 = object, a1 = out1, a2 = out2): two scaled, clamped factors from the floats at +0x54 and +0x34 (|x|): out1 =
// 0x08CF2A14[0] * clamp(f[+0x54] * k - 0.25, 0.2, 1) * clamp((|f[+0x34]| - 1.389) * m, 0, 1); out2 = the piecewise-linear curve
// of |f[+0x34]| over the table entries 0x08CF2A14[1..4] (values [2] .. [4]). v0 = 0x08CF2A14, f0 = out2.
GT_FUNCTION(0x0893BCDCu, func_0893BCDC, Word, (Game &game, u32 object, u32 out1, u32 out2)) {
    float level = hot::psp_mul(float_at(game, object + 0x54u), float_of(0x39D5FEBFu));
    float low = level - float_of(0x3E800000u);
    const float floor_value = float_of(0x3E4CCCCDu);
    if (low < floor_value) low = floor_value;
    else if (1.0f < low) low = 1.0f;
    float speed = float_at(game, object + 0x34u);
    if (speed < 0.0f) speed = -speed;
    float factor = speed - float_of(0x3FB1C71Du);
    factor = hot::psp_mul(factor, float_of(0x3E1374BCu));
    if (factor < 0.0f) factor = 0.0f;
    else if (1.0f < factor) factor = 1.0f;
    float product = hot::psp_mul(low, factor);
    const u32 table = 0x08CF2A14u;
    product = hot::psp_mul(product, float_at(game, table));
    put_float(game, out1, product);
    const float begin = float_at(game, table + 4u);
    float result;
    if (speed <= begin) {
        result = float_at(game, table + 8u);
    } else {
        const float end = float_at(game, table + 0xCu);
        if (end <= speed) {
            result = float_at(game, table + 0x10u);
        } else {
            const float from = float_at(game, table + 8u);
            const float to = float_at(game, table + 0x10u);
            float offset = speed - begin;
            const float span = end - begin;
            const float range = to - from;
            offset = hot::psp_mul(offset, range);
            offset = offset / span;
            result = from + offset;
        }
    }
    put_float(game, out2, result);
    return table;
}

GT_FUNCTION(0x0893BE10u, func_0893BE10, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self + 8u) + static_cast<std::uint32_t>(1848));
}

// func_0893BE1C(self, flag_out) -> float f22 (f0): with e = self->+8 and the four records r(i) = func_08955300(self, i): the first two
// that have +0x54 != 0 add +0x88 / +0x8C / +0x3C^2 into sums (n counted); the first sum scaled by (mean square + 0.1) and made
// positive, bounded sums give f24; for each record whose byte +0x10C is 0 func_0893A6BC(self, i) feeds a limited level into
// e->+0x744 (byte +0x74A = 0x12 when raised); func_0893AEF8(self); then a target level f22 (0 or e->+0x744 + 0.25), the per-record
// sums f20 (from +0xE0, +0x40 and the e->+0xD flag) and f21 (records 0..1 whose byte +0xE9 is 1 / 0xA / 0xB / 0x15) give the
// clamped blend f1; *flag_out = 1 when f21 is positive; e->+0x738 / +0x73C are stepped toward f1 by a spring (x1000, -50, 0.0167...).
GT_FUNCTION(0x0893BE1Cu, func_0893BE1C, Void, (Game &game, u32 self, u32 flag_out)) {
    Frame frame(game, 0x40u);
    float f20 = 0.0f;
    float f21 = 0.0f;
    float f22 = 0.0f;
    const float f23 = 0.0f;
    u32 used = 0u;
    const u32 entry = word(game, self + 8u);
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 record = func_08955300(game, self, index);
        if (index >= 2u) continue;
        if (float_at(game, record + 0x54u) == f23) continue;
        float f0 = float_at(game, record + 0x3Cu);
        const float f2 = float_at(game, record + 0x8Cu);
        const float f1 = float_at(game, record + 0x88u);
        f0 = hot::psp_mul(f0, f0);
        f21 = f21 + f2;
        f20 = f20 + f1;
        ++used;
        f22 = f22 + f0;
    }
    const float zero = 0.0f;
    if (used != 0u) {
        float f0 = static_cast<float>(signed_of(used));
        f0 = f22 / f0;
        f0 = f0 + std::bit_cast<float>(0x3DCCCCCDu);
        f20 = hot::psp_mul(f20, f0);
    }
    if (f20 < zero) f20 = -f20;
    float f1 = hot::psp_mul(f20, std::bit_cast<float>(0x3A2A7EFAu));
    const float third = std::bit_cast<float>(0x3EAA7EFAu);
    if (third < f1) f1 = third;
    float f0 = hot::psp_mul(f21, std::bit_cast<float>(0x3855FEBFu));
    f0 = hot::psp_mul(f0, f0);
    if (third < f0) f0 = third;
    const float f24 = f0 + f1;
    f21 = zero;
    f20 = std::bit_cast<float>(0x3EB33333u);
    f22 = std::bit_cast<float>(0x3E800000u);
    for (u32 index = 0u; index != 4u; ) {
        const u32 record = func_08955300(game, self, index);
        const u32 flagged = u8_at(game, record + 0x10Cu);
        const u32 current = index;
        ++index;
        if (flagged != 0u) continue;
        f0 = func_0893A6BC(game, self, current);
        f1 = f0;
        const float limit = std::bit_cast<float>(0x3E99999Au);
        f0 = f0 - f20;
        if (f21 < f1) {
            f1 = hot::psp_mul(f0, f22);
            if (limit < f1) f1 = limit;
        }
        if (float_at(game, entry + 0x744u) < f1) {
            put_float(game, entry + 0x744u, f1);
            put8(game, entry + 0x74Au, 0x12u);
        }
    }
    func_0893AEF8(game, self);
    f1 = float_at(game, entry + 0x744u);
    f22 = 0.0f;
    if (std::bit_cast<float>(0x3C23D70Au) < f1) f22 = f1 + std::bit_cast<float>(0x3E800000u);
    f21 = 0.0f;
    const float f23b = std::bit_cast<float>(0x3E4CCCCDu);
    f20 = f21;
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 record = func_08955300(game, self, index);
        if (u8_at(game, entry + 0xDu) != 0u) continue;
        f1 = float_at(game, record + 0xE0u);
        bool early = index < 2u;
        if (0.0f < f1) {
            float f3 = 0.0f;
            if (u8_at(game, record + 0x10Cu) != 0u) f3 = f1 / std::bit_cast<float>(0x46992000u);
            f0 = float_at(game, record + 0x40u);
            f0 = hot::psp_mul(f0, std::bit_cast<float>(0x3D9374BCu));
            const float f2 = std::bit_cast<float>(0x3ECCCCCDu);
            if (f2 < f0) {
                f0 = f0 - f23b;
                f0 = hot::psp_mul(f0, f23b);
                f3 = f3 + f0;
            }
            f0 = 1.0f;
            if (f0 < f3) f3 = f0;
            f20 = f20 + f3;
        }
        if (!early) continue;
        const u32 kind = u8_at(game, record + 0xE9u);
        if (kind != 1u && kind != 0xAu && kind != 0xBu && kind != 0x15u) continue;
        float f3 = float_at(game, record + 0x54u);
        f0 = std::bit_cast<float>(0x4537C000u);
        float f2 = float_at(game, entry + 0x6C4u);
        f3 = f3 / f0;
        f2 = hot::psp_mul(f2, std::bit_cast<float>(0x3C800000u));
        f3 = hot::psp_mul(f3, f2);
        if (f3 < 0.0f) f3 = -f3;
        f0 = std::bit_cast<float>(0x3E800000u);
        if (f0 < f3) f3 = f0;
        f21 = f21 + f3;
    }
    float f3 = hot::psp_mul(f24, std::bit_cast<float>(0x3FC00000u));
    f0 = std::bit_cast<float>(0x3E99999Au);
    if (f0 < f3) f3 = f0;
    float f2 = hot::psp_mul(f20, std::bit_cast<float>(0x40200000u));
    f0 = std::bit_cast<float>(0x3ECCCCCDu);
    if (f0 < f2) f2 = f0;
    f1 = f21 + f21;
    f0 = 0.5f;
    if (f0 < f1) f1 = f0;
    const u32 positive = 0.0f < f1 ? 1u : 0u;
    f1 = f2 + f1;
    put8(game, flag_out, positive);
    if (f1 < f3) f1 = f3;
    if (f1 < f22) f1 = f22;
    const float f5 = float_at(game, entry + 0x738u);
    float f4 = float_at(game, entry + 0x73Cu);
    f0 = std::bit_cast<float>(0x447A0000u);
    f1 = f1 - f5;
    f2 = hot::psp_mul(f4, std::bit_cast<float>(0xC2480000u));
    f3 = std::bit_cast<float>(0x3C88AB7Cu);
    f1 = hot::psp_mul(f1, f0);
    f1 = f1 + f2;
    f1 = hot::psp_mul(f1, f3);
    f4 = f4 + f1;
    f3 = hot::psp_mul(f4, f3);
    put_float(game, entry + 0x73Cu, f4);
    put_float(game, entry + 0x738u, f5 + f3);
    float_before(game, f22);
}

} // namespace gt::game
