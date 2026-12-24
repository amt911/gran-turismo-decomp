// Structured rewrites of functions from 08B00770 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B00770 {

using namespace gt::game::structured;

// Tests the objects of request (+0x38) against self, places them for each entry of self's table (+0xD8) and clips the request's node list.
// Arguments: self, request, a value handed to the callees, and a byte flag that limits the search by self+0xD0. v0 = 1 when something was placed.
void func_08B00770(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x380u);
    const u32 self = argument(ctx, 0);
    const u32 request = argument(ctx, 1);
    const u32 owner = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    const u32 flags = u16_at(rt, self + 0xE2u);
    if ((flags & 0x2000u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 list = request + 0x38u;
    const u32 count = static_cast<u32>(signed_of(word(rt, list + 4u) - word(rt, list)) >> 2);
    const u32 start = (flags & 0x201u) != 0u ? 1u : 0u;
    u32 limit = 0xFFFFFFFFu;
    if (flag != 0u) {
        limit = word(rt, self + 0xD0u);
        if (signed_of(limit) < 0) {
            give(ctx, 0u);
            return;
        }
    }
    if (signed_of(start) >= signed_of(count)) {
        give(ctx, 0u);
        return;
    }

    const u32 base = self + 0x20u;
    u32 hits = 0u;
    for (u32 which = start; which != count; ++which) {
        const u32 object = word(rt, word(rt, list) + which * 4u);
        const float radius = float_at(rt, word(rt, self + 0xD8u) + 0x20u);
        if (call_virtual(rt, ctx, object, 0x10u, {object, base, limit}, {radius}) != 0u) hits |= 1u << (which & 31u);
    }
    if (hits == 0u) {
        give(ctx, 0u);
        return;
    }

    const u32 slots = frame.at(0xA0u);
    const u32 first_key = 0xFFFFFFFFu - start;
    u32 key = first_key;
    for (u32 which = start; which != count; ++which, --key) {
        if ((hits & (1u << (which & 31u))) == 0u) continue;
        const u32 made = call(rt, ctx, 0x08B01804u, {request, owner, key});
        put(rt, slots + which * 4u, made);
        if (made == 0u) continue;
        put16(rt, made, u16_at(rt, made) & ~1u);
        call(rt, ctx, 0x08B01154u, {made, request});
    }

    u32 any = 0u;
    const u32 entries = u16_at(rt, word(rt, self + 0xD8u) + 0x7Eu);
    const u32 table_a = frame.at(0x120u);
    const u32 table_b = frame.at(0x200u);
    const u32 hit_point = frame.at(0x60u);
    const u32 node_point = frame.at(0x80u);
    const u32 span_out = frame.at(0x34u);
    for (u32 outer = 0u; outer != entries; ++outer) {
        call(rt, ctx, 0x08B0066Cu, {self, table_a, outer, self + 0x10u, self + 0x2Cu});
        const s32 units = signed_of(call(rt, ctx, 0x08B00764u, {self, table_b, outer}));
        u32 left = first_key;
        for (u32 which = start; which != count; ++which, --left) {
            if ((hits & (1u << (which & 31u))) == 0u) continue;
            const u32 slot = slots + which * 4u;
            const u32 listed = word(rt, slot);
            const u32 object = word(rt, word(rt, list) + which * 4u);
            s32 index = -1;
            if (listed != 0u) index = s16_at(rt, listed + 4u);

            u32 processed = 0u;
            for (s32 part = 0; part < units; ++part) {
                const u32 first = call(rt, ctx, 0x08C45D94u, {table_a + part * 16u});
                const u32 second = call(rt, ctx, 0x08C45D94u, {table_b + part * 16u});
                if (signed_of(call_virtual(rt, ctx, object, 0xCu, {object, hit_point, first, second, limit})) < 0) continue;
                const u64 span = call_wide(rt, ctx, 0x08BAC270u, {second, base});
                const u32 span_low = static_cast<u32>(span), span_high = static_cast<u32>(span >> 32);
                put(rt, frame.at(0x2E0u), span_low);
                put(rt, frame.at(0x2E4u), span_high);
                put(rt, frame.at(0x20u), span_low);
                put(rt, frame.at(0x24u), span_high);
                call(rt, ctx, 0x08BAC428u, {span_out, span_low, span_high});
                const u32 x = word(rt, hit_point), y = word(rt, hit_point + 4u), z = word(rt, hit_point + 8u);
                put(rt, frame.at(0x28u), x);
                put(rt, frame.at(0x2Cu), y);
                put(rt, frame.at(0x30u), z);
                // The stack arguments of the call below.
                put(rt, frame.at(0x0Cu), frame.at(0x28u));
                put(rt, frame.at(0x14u), hit_point);
                put(rt, frame.at(0x00u), 0u);
                put(rt, frame.at(0x04u), 0u);
                put(rt, frame.at(0x08u), second);
                const u32 made = call(rt, ctx, 0x08B01D1Cu,
                                      {request, slot, 0u, owner, outer, static_cast<u32>(part), span_out, left});
                if (made == 0u) {
                    give(ctx, any);
                    return;
                }
                const u32 direction = call(rt, ctx, 0x08C45D9Cu, {second});
                const float angle = call_float(rt, ctx, 0x08C46364u, {hit_point, direction});
                processed |= 1u << (part & 31);
                put_float(rt, made + 0x30u, -angle);
                any = 1u;
                const u32 table = word(rt, self + 0xD8u);
                const float middle_y = (float_at(rt, table + 0x68u) + float_at(rt, hit_point + 0x14u)) * 0.5f;
                const float middle_x = (float_at(rt, table + 0x64u) + float_at(rt, hit_point + 0x10u)) * 0.5f;
                put_float(rt, made + 0x24u, middle_y);
                put_float(rt, made + 0x28u, middle_x);
                put_float(rt, made + 0x2Cu,
                          psp_mul(float_at(rt, word(rt, self + 0xD8u) + 0x6Cu), float_at(rt, hit_point + 0x18u)));
                const u32 target = word(rt, slot);
                put16(rt, target, u16_at(rt, target) | 1u);
            }
            if (index < 0) continue;

            // The request's list of 0x54-byte nodes, linked by the index at +0x52. A list iterator is laid out on the stack.
            const u32 link = request + 0x60u;
            const u32 stale = word(rt, frame.at(0x40u));
            u32 node = word(rt, link) + static_cast<u32>(index) * 0x54u;
            put(rt, hit_point, stale);
            put(rt, frame.at(0x4Cu), 0u);
            put(rt, frame.at(0x48u), node);
            put(rt, frame.at(0x44u), link);
            put(rt, frame.at(0x50u), stale);
            put(rt, frame.at(0x54u), link);
            put(rt, frame.at(0x58u), node);
            put(rt, frame.at(0x5Cu), 0u);
            put(rt, frame.at(0x64u), link);
            put(rt, frame.at(0x68u), node);
            put(rt, frame.at(0x6Cu), 0u);
            while (node != 0u) {
                const u32 part = u8_at(rt, node + 0x4Du);
                if (signed_of(outer) == s8_at(rt, node + 0x4Cu) && (processed & (1u << (part & 31u))) == 0u) {
                    const u32 shape = call(rt, ctx, 0x08C45DA4u, {table_b + part * 16u});
                    const u32 sized = call(rt, ctx, 0x08C467D4u, {shape});
                    if (signed_of(call_virtual(rt, ctx, object, 0xCu, {object, node_point, base, sized, limit})) >= 0) {
                        put8(rt, node + 0x51u, 1u);
                        const float angle = call_float(rt, ctx, 0x08C46364u, {node_point, shape});
                        any = 1u;
                        put_float(rt, node + 0x30u, -angle);
                        const u64 span = call_wide(rt, ctx, 0x08BAC270u, {sized, base});
                        const u32 span_low = static_cast<u32>(span), span_high = static_cast<u32>(span >> 32);
                        put(rt, frame.at(0x2E0u), span_low);
                        put(rt, frame.at(0x2E4u), span_high);
                        put(rt, frame.at(0x18u), span_low);
                        put(rt, frame.at(0x1Cu), span_high);
                        call(rt, ctx, 0x08BAC428u, {node + 0xCu, span_low, span_high});
                        const u32 y = word(rt, node_point + 4u), z = word(rt, node_point + 8u), x = word(rt, node_point);
                        put(rt, frame.at(0x10u), node_point);
                        put(rt, node, x);
                        put(rt, node + 4u, y);
                        put(rt, node + 8u, z);
                        const u32 target = word(rt, slot);
                        put16(rt, target, u16_at(rt, target) | 1u);
                    }
                }
                const s32 next = s16_at(rt, node + 0x52u);
                if (next < 0) break;
                node = word(rt, link) + static_cast<u32>(next) * 0x54u;
            }
        }
    }

    for (u32 which = start; which != count; ++which) {
        if ((hits & (1u << (which & 31u))) == 0u) continue;
        const u32 object = word(rt, slots + which * 4u);
        if (object != 0u && (u16_at(rt, object) & 1u) != 0u) call(rt, ctx, 0x08B012D8u, {object, request});
    }
    give(ctx, any);
}

// Records the 0x54-byte element `node` (index in self's table at +0x74, -1 for null) as the latest one of the record at self+0x6C
// (first at +2 when it was empty), links the previous index into node+0x52 and counts it at record+4. v0 = the new count.
void func_08B014BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 node = argument(ctx, 1);
    const u32 record = self + 0x6Cu;
    put16(rt, node + 0x52u, u16_at(rt, record));
    s32 index = -1;
    if (node != 0u) {
        const u32 table = word(rt, word(rt, self + 0x74u));
        // Exact division by 0x54: shift by 2, then multiply by the inverse of 21.
        const u32 words = static_cast<u32>(signed_of(node - table) >> 2);
        index = static_cast<s16>(words * 0x3CF3CF3Du);
    }
    if (s16_at(rt, record) == -1) put16(rt, record + 2u, static_cast<u32>(index));
    const u32 count = word(rt, record + 4u) + 1u;
    put16(rt, record, static_cast<u32>(index));
    put(rt, record + 4u, count);
    give(ctx, count);
}

// Appends `value` to the vector at self+0xA8 (end +4, limit +8), growing it through 0x08C475C8 when full, then calls the value's
// virtual function at +8 with self.
void func_08B01680(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 vector = self + 0xA8u;
    const u32 slot = frame.at(0u);
    u32 end = word(rt, vector + 4u);
    const u32 limit = word(rt, vector + 8u);
    put(rt, slot, value);
    if (end == limit) {
        call(rt, ctx, 0x08C475C8u, {vector, end, slot, vector});
    } else {
        if (end != 0u) {
            put(rt, end, value);
            end = word(rt, vector + 4u);
        }
        put(rt, vector + 4u, end + 4u);
    }
    const u32 object = word(rt, slot);
    call_virtual(rt, ctx, object, 8u, {object, self});
}

// Returns the 16-byte entry of `entries` with the smallest float at +4 (the first on ties); the count is bits 8-11 of entries+0x1FC.
void func_08B03124(Runtime &rt, AllegrexContext &ctx) {
    const u32 entries = argument(ctx, 0);
    const u32 end = entries + bit_field(word(rt, entries + 0x1FCu), 8u, 4u) * 16u;
    u32 best = entries;
    for (u32 entry = entries; entry != end; entry += 16u) {
        const float lowest = float_at(rt, best + 4u);
        if (float_at(rt, entry + 4u) < lowest) best = entry;
    }
    give(ctx, best);
}

// Address of element `index` (0xF0 bytes each) of the table that object->+0 points to.
void func_08B03B98(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = word(rt, argument(ctx, 0));
    const u32 index = argument(ctx, 1);
    give(ctx, word(rt, holder) + index * 0xF0u);
}

// Takes the object 0x08B03BB4 returns for self: if its flags (+0xE2) have bit 14, clears bit 14 of its 6-byte entry (+0xEA)
// in self's table (+0x7C); always clears bit 2 of the flags. v0 = the new flags.
void func_08B03C78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B03BB4u, {self});
    if ((u16_at(rt, object + 0xE2u) & 0x4000u) != 0u) {
        const u32 owner = word(rt, self);
        const s32 index = s16_at(rt, object + 0xEAu);
        const u32 entry = word(rt, owner + 0x7Cu) + static_cast<u32>(index) * 6u;
        put16(rt, entry + 2u, u16_at(rt, entry + 2u) & ~0x4000u);
    }
    const u32 flags = u16_at(rt, object + 0xE2u) & ~4u;
    put16(rt, object + 0xE2u, flags);
    give(ctx, flags);
}

// Calls 0x08B556C0 on the two 16-byte entries named by each byte pair at self+0x1C0; the number of pairs is bits 25-29 of
// self+0x1FC, read again after every call.
void func_08B05370(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 pair = self + 0x1C0u;
    for (s32 done = 0; done < signed_of(bit_field(word(rt, self + 0x1FCu), 25u, 5u)); ++done, pair += 2u) {
        const u32 first = u8_at(rt, pair), second = u8_at(rt, pair + 1u);
        call(rt, ctx, 0x08B556C0u, {self + first * 16u, self + second * 16u});
    }
    give(ctx, 0u);
}

// Calls 0x08B05444 on each element of a chain in the table at self+0x24 (0xF0 bytes each, next index at +0xE8), starting at
// the index in self+0x1C.
void func_08B05500(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const s32 first_index = s16_at(rt, self + 0x1Cu);
    const u32 table = word(rt, self + 0x24u);
    u32 element = 0u;
    if (first_index >= 0) element = word(rt, word(rt, self + 0x24u)) + static_cast<u32>(first_index) * 0xF0u;
    give(ctx, word(rt, frame.at(0u)));  // what v0 holds when the chain is empty
    while (element != 0u) {
        call(rt, ctx, 0x08B05444u, {element});
        const s32 next = s16_at(rt, element + 0xE8u);
        give(ctx, static_cast<u32>(next));
        if (next < 0) break;
        const u32 elements = word(rt, table);
        give(ctx, elements);
        element = elements + static_cast<u32>(next) * 0xF0u;
    }
}

// Calls every handler that is set in the 16-entry table of 8 bytes at object+0x20 (function at +0xC, its argument at +0x10).
void func_08B084F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 entry = object + 0x20u;
    for (u32 i = 0u; i != 16u; ++i, entry += 8u) {
        const u32 handler = word(rt, entry + 0xCu);
        give(ctx, handler);
        if (handler != 0u) call_pointer(rt, ctx, handler, {word(rt, entry + 0x10u)});
    }
}

// When `value` is non-zero, goes on into 0x08B088F0 with the word at holder+0 and the value.
void func_08B089BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    if (value == 0u) return;
    tail_call(ctx, 0x08B088F0u, {word(rt, holder), value});
}

// Word +0x40 of the object's table (at object+0) when the byte flag is set, else 0.
void func_08B08A3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    u32 value = 0u;
    if (flag != 0u) value = word(rt, word(rt, object) + 0x40u);
    give(ctx, value);
}

// memset of the second argument's block with zero; the length is the third argument, passed through.
void func_08B08AAC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, guest::memset, {argument(ctx, 1), 0u});
}

} // namespace st_08B00770
} // namespace gt::game

GT_DECOMP(0x08B00770u, gt::game::st_08B00770::func_08B00770, gt::ReturnKind::Word);
GT_DECOMP(0x08B014BCu, gt::game::st_08B00770::func_08B014BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B01680u, gt::game::st_08B00770::func_08B01680, gt::ReturnKind::Word);
GT_DECOMP(0x08B03124u, gt::game::st_08B00770::func_08B03124, gt::ReturnKind::Word);
GT_DECOMP(0x08B03B98u, gt::game::st_08B00770::func_08B03B98, gt::ReturnKind::Word);
GT_DECOMP(0x08B03C78u, gt::game::st_08B00770::func_08B03C78, gt::ReturnKind::Word);
GT_DECOMP(0x08B05370u, gt::game::st_08B00770::func_08B05370, gt::ReturnKind::Word);
GT_DECOMP(0x08B05500u, gt::game::st_08B00770::func_08B05500, gt::ReturnKind::Word);
GT_DECOMP(0x08B084F0u, gt::game::st_08B00770::func_08B084F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B089BCu, gt::game::st_08B00770::func_08B089BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B08A3Cu, gt::game::st_08B00770::func_08B08A3C, gt::ReturnKind::Word);
GT_DECOMP(0x08B08AACu, gt::game::st_08B00770::func_08B08AAC, gt::ReturnKind::Word);
