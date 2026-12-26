// Structured rewrites of functions from 08B00770 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tests the objects of request (+0x38) against self, places them for each entry of self's table (+0xD8) and clips the request's node list.
// Arguments: self, request, a value handed to the callees, and a byte flag that limits the search by self+0xD0. v0 = 1 when something was placed.
GT_FUNCTION(0x08B00770u, func_08B00770, Word, (Game &game, u32 self, u32 request, u32 owner, u32 a3)) {
    Frame frame(game, 0x380u);
    const u32 flag = a3 & 0xFFu;
    const u32 flags = u16_at(game, self + 0xE2u);
    if ((flags & 0x2000u) == 0u) {
        return 0u;
    }
    const u32 list = request + 0x38u;
    const u32 count = static_cast<u32>(signed_of(word(game, list + 4u) - word(game, list)) >> 2);
    const u32 start = (flags & 0x201u) != 0u ? 1u : 0u;
    u32 limit = 0xFFFFFFFFu;
    if (flag != 0u) {
        limit = word(game, self + 0xD0u);
        if (signed_of(limit) < 0) {
            return 0u;
        }
    }
    if (signed_of(start) >= signed_of(count)) {
        return 0u;
    }

    const u32 base = self + 0x20u;
    u32 hits = 0u;
    for (u32 which = start; which != count; ++which) {
        const u32 object = word(game, word(game, list) + which * 4u);
        const float radius = float_at(game, word(game, self + 0xD8u) + 0x20u);
        if (call_virtual(game, object, 0x10u, {object, base, limit}, {radius}).v0 != 0u) hits |= 1u << (which & 31u);
    }
    if (hits == 0u) {
        return 0u;
    }

    const u32 slots = frame.at(0xA0u);
    const u32 first_key = 0xFFFFFFFFu - start;
    u32 key = first_key;
    for (u32 which = start; which != count; ++which, --key) {
        if ((hits & (1u << (which & 31u))) == 0u) continue;
        const u32 made = func_08B01804(game, request, owner, key);
        put(game, slots + which * 4u, made);
        if (made == 0u) continue;
        put16(game, made, u16_at(game, made) & ~1u);
        func_08B01154(game, made, request);
    }

    u32 any = 0u;
    const u32 entries = u16_at(game, word(game, self + 0xD8u) + 0x7Eu);
    const u32 table_a = frame.at(0x120u);
    const u32 table_b = frame.at(0x200u);
    const u32 hit_point = frame.at(0x60u);
    const u32 node_point = frame.at(0x80u);
    const u32 span_out = frame.at(0x34u);
    for (u32 outer = 0u; outer != entries; ++outer) {
        func_08B0066C(game, self, table_a, outer, self + 0x10u, self + 0x2Cu);
        const s32 units = signed_of(func_08B00764(game, self, table_b, outer));
        u32 left = first_key;
        for (u32 which = start; which != count; ++which, --left) {
            if ((hits & (1u << (which & 31u))) == 0u) continue;
            const u32 slot = slots + which * 4u;
            const u32 listed = word(game, slot);
            const u32 object = word(game, word(game, list) + which * 4u);
            s32 index = -1;
            if (listed != 0u) index = s16_at(game, listed + 4u);

            u32 processed = 0u;
            for (s32 part = 0; part < units; ++part) {
                const u32 first = func_08C45D94(game, table_a + part * 16u);
                const u32 second = func_08C45D94(game, table_b + part * 16u);
                if (signed_of(call_virtual(game, object, 0xCu, {object, hit_point, first, second, limit}).v0) < 0) continue;
                const u64 span = func_08BAC270(game, second, base);
                const u32 span_low = static_cast<u32>(span), span_high = static_cast<u32>(span >> 32);
                put(game, frame.at(0x2E0u), span_low);
                put(game, frame.at(0x2E4u), span_high);
                put(game, frame.at(0x20u), span_low);
                put(game, frame.at(0x24u), span_high);
                func_08BAC428(game, span_out, span_low, span_high);
                const u32 x = word(game, hit_point), y = word(game, hit_point + 4u), z = word(game, hit_point + 8u);
                put(game, frame.at(0x28u), x);
                put(game, frame.at(0x2Cu), y);
                put(game, frame.at(0x30u), z);
                // The stack arguments of the call below.
                put(game, frame.at(0x0Cu), frame.at(0x28u));
                put(game, frame.at(0x14u), hit_point);
                put(game, frame.at(0x00u), 0u);
                put(game, frame.at(0x04u), 0u);
                put(game, frame.at(0x08u), second);
                const u32 made = func_08B01D1C(game, request, slot, 0u, owner, outer, static_cast<u32>(part), span_out, left);
                if (made == 0u) {
                    return any;
                }
                const u32 direction = func_08C45D9C(game, second);
                const float angle = func_08C46364(game, hit_point, direction);
                processed |= 1u << (part & 31);
                put_float(game, made + 0x30u, -angle);
                any = 1u;
                const u32 table = word(game, self + 0xD8u);
                const float middle_y = (float_at(game, table + 0x68u) + float_at(game, hit_point + 0x14u)) * 0.5f;
                const float middle_x = (float_at(game, table + 0x64u) + float_at(game, hit_point + 0x10u)) * 0.5f;
                put_float(game, made + 0x24u, middle_y);
                put_float(game, made + 0x28u, middle_x);
                put_float(game, made + 0x2Cu,
                          psp_mul(float_at(game, word(game, self + 0xD8u) + 0x6Cu), float_at(game, hit_point + 0x18u)));
                const u32 target = word(game, slot);
                put16(game, target, u16_at(game, target) | 1u);
            }
            if (index < 0) continue;

            // The request's list of 0x54-byte nodes, linked by the index at +0x52. A list iterator is laid out on the stack.
            const u32 link = request + 0x60u;
            const u32 stale = word(game, frame.at(0x40u));
            u32 node = word(game, link) + static_cast<u32>(index) * 0x54u;
            put(game, hit_point, stale);
            put(game, frame.at(0x4Cu), 0u);
            put(game, frame.at(0x48u), node);
            put(game, frame.at(0x44u), link);
            put(game, frame.at(0x50u), stale);
            put(game, frame.at(0x54u), link);
            put(game, frame.at(0x58u), node);
            put(game, frame.at(0x5Cu), 0u);
            put(game, frame.at(0x64u), link);
            put(game, frame.at(0x68u), node);
            put(game, frame.at(0x6Cu), 0u);
            while (node != 0u) {
                const u32 part = u8_at(game, node + 0x4Du);
                if (signed_of(outer) == s8_at(game, node + 0x4Cu) && (processed & (1u << (part & 31u))) == 0u) {
                    const u32 shape = func_08C45DA4(game, table_b + part * 16u);
                    const u32 sized = func_08C467D4(game, shape);
                    if (signed_of(call_virtual(game, object, 0xCu, {object, node_point, base, sized, limit}).v0) >= 0) {
                        put8(game, node + 0x51u, 1u);
                        const float angle = func_08C46364(game, node_point, shape);
                        any = 1u;
                        put_float(game, node + 0x30u, -angle);
                        const u64 span = func_08BAC270(game, sized, base);
                        const u32 span_low = static_cast<u32>(span), span_high = static_cast<u32>(span >> 32);
                        put(game, frame.at(0x2E0u), span_low);
                        put(game, frame.at(0x2E4u), span_high);
                        put(game, frame.at(0x18u), span_low);
                        put(game, frame.at(0x1Cu), span_high);
                        func_08BAC428(game, node + 0xCu, span_low, span_high);
                        const u32 y = word(game, node_point + 4u), z = word(game, node_point + 8u), x = word(game, node_point);
                        put(game, frame.at(0x10u), node_point);
                        put(game, node, x);
                        put(game, node + 4u, y);
                        put(game, node + 8u, z);
                        const u32 target = word(game, slot);
                        put16(game, target, u16_at(game, target) | 1u);
                    }
                }
                const s32 next = s16_at(game, node + 0x52u);
                if (next < 0) break;
                node = word(game, link) + static_cast<u32>(next) * 0x54u;
            }
        }
    }

    for (u32 which = start; which != count; ++which) {
        if ((hits & (1u << (which & 31u))) == 0u) continue;
        const u32 object = word(game, slots + which * 4u);
        if (object != 0u && (u16_at(game, object) & 1u) != 0u) func_08B012D8(game, object, request);
    }
    return any;
}

// Records the 0x54-byte element `node` (index in self's table at +0x74, -1 for null) as the latest one of the record at self+0x6C
// (first at +2 when it was empty), links the previous index into node+0x52 and counts it at record+4. v0 = the new count.
GT_FUNCTION(0x08B014BCu, func_08B014BC, Void, (Game &game, u32 self, u32 node)) {
    const u32 record = self + 0x6Cu;
    put16(game, node + 0x52u, u16_at(game, record));
    s32 index = -1;
    if (node != 0u) {
        const u32 table = word(game, word(game, self + 0x74u));
        // Exact division by 0x54: shift by 2, then multiply by the inverse of 21.
        const u32 words = static_cast<u32>(signed_of(node - table) >> 2);
        index = static_cast<s16>(words * 0x3CF3CF3Du);
    }
    if (s16_at(game, record) == -1) put16(game, record + 2u, static_cast<u32>(index));
    const u32 count = word(game, record + 4u) + 1u;
    put16(game, record, static_cast<u32>(index));
    put(game, record + 4u, count);
}

// Appends `value` to the vector at self+0xA8 (end +4, limit +8), growing it through 0x08C475C8 when full, then calls the value's
// virtual function at +8 with self.
GT_FUNCTION(0x08B01680u, func_08B01680, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 vector = self + 0xA8u;
    const u32 slot = frame.at(0u);
    u32 end = word(game, vector + 4u);
    const u32 limit = word(game, vector + 8u);
    put(game, slot, value);
    if (end == limit) {
        func_08C475C8(game, vector, end, slot);
    } else {
        if (end != 0u) {
            put(game, end, value);
            end = word(game, vector + 4u);
        }
        put(game, vector + 4u, end + 4u);
    }
    const u32 object = word(game, slot);
    return call_virtual(game, object, 8u, {object, self}).v0;
}

// Returns the 16-byte entry of `entries` with the smallest float at +4 (the first on ties); the count is bits 8-11 of entries+0x1FC.
GT_FUNCTION(0x08B03124u, func_08B03124, Word, (Game &game, u32 entries)) {
    const u32 end = entries + bit_field(word(game, entries + 0x1FCu), 8u, 4u) * 16u;
    u32 best = entries;
    for (u32 entry = entries; entry != end; entry += 16u) {
        const float lowest = float_at(game, best + 4u);
        if (float_at(game, entry + 4u) < lowest) best = entry;
    }
    return best;
}

// Address of element `index` (0xF0 bytes each) of the table that object->+0 points to.
GT_FUNCTION(0x08B03B98u, func_08B03B98, Word, (Game &game, u32 a0, u32 index)) {
    const u32 holder = word(game, a0);
    return word(game, holder) + index * 0xF0u;
}

// Takes the object 0x08B03BB4 returns for self: if its flags (+0xE2) have bit 14, clears bit 14 of its 6-byte entry (+0xEA)
// in self's table (+0x7C); always clears bit 2 of the flags. v0 = the new flags.
GT_FUNCTION(0x08B03C78u, func_08B03C78, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 object = func_08B03BB4(game, self, a1);
    if ((u16_at(game, object + 0xE2u) & 0x4000u) != 0u) {
        const u32 owner = word(game, self);
        const s32 index = s16_at(game, object + 0xEAu);
        const u32 entry = word(game, owner + 0x7Cu) + static_cast<u32>(index) * 6u;
        put16(game, entry + 2u, u16_at(game, entry + 2u) & ~0x4000u);
    }
    const u32 flags = u16_at(game, object + 0xE2u) & ~4u;
    put16(game, object + 0xE2u, flags);
}

// Calls 0x08B556C0 on the two 16-byte entries named by each byte pair at self+0x1C0; the number of pairs is bits 25-29 of
// self+0x1FC, read again after every call.
GT_FUNCTION(0x08B05370u, func_08B05370, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 pair = self + 0x1C0u;
    for (s32 done = 0; done < signed_of(bit_field(word(game, self + 0x1FCu), 25u, 5u)); ++done, pair += 2u) {
        const u32 first = u8_at(game, pair), second = u8_at(game, pair + 1u);
        func_08B556C0(game, self + first * 16u, self + second * 16u);
    }
}

// Calls 0x08B05444 on each element of a chain in the table at self+0x24 (0xF0 bytes each, next index at +0xE8), starting at
// the index in self+0x1C.
GT_FUNCTION(0x08B05500u, func_08B05500, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x50u);
    const s32 first_index = s16_at(game, self + 0x1Cu);
    const u32 table = word(game, self + 0x24u);
    u32 element = 0u;
    if (first_index >= 0) element = word(game, word(game, self + 0x24u)) + static_cast<u32>(first_index) * 0xF0u;
    result = word(game, frame.at(0u));  // what v0 holds when the chain is empty
    while (element != 0u) {
        func_08B05444(game, element);
        const s32 next = s16_at(game, element + 0xE8u);
        result = static_cast<u32>(next);
        if (next < 0) break;
        const u32 elements = word(game, table);
        result = elements;
        element = elements + static_cast<u32>(next) * 0xF0u;
    }
    return result;
}

// Calls every handler that is set in the 16-entry table of 8 bytes at object+0x20 (function at +0xC, its argument at +0x10).
GT_FUNCTION(0x08B084F0u, func_08B084F0, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    u32 entry = object + 0x20u;
    for (u32 i = 0u; i != 16u; ++i, entry += 8u) {
        const u32 handler = word(game, entry + 0xCu);
        if (handler != 0u) call_pointer(game, handler, {word(game, entry + 0x10u)});
    }
}

// When `value` is non-zero, goes on into 0x08B088F0 with the word at holder+0 and the value.
GT_FUNCTION(0x08B089BCu, func_08B089BC, Void, (Game &game, u32 holder, u32 value)) {
    if (value == 0u) return;
    func_08B088F0(game, word(game, holder), value);
}

// Word +0x40 of the object's table (at object+0) when the byte flag is set, else 0.
GT_FUNCTION(0x08B08A3Cu, func_08B08A3C, Word, (Game &game, u32 object, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    u32 value = 0u;
    if (flag != 0u) value = word(game, word(game, object) + 0x40u);
    return value;
}

// memset of the second argument's block with zero; the length is the third argument, passed through.
GT_FUNCTION(0x08B08AACu, func_08B08AAC, Word, (Game &game, u32, u32 a1, u32 a2)) {
    return gt_libc_memset(game, a1, 0u, a2);
}

} // namespace gt::game
