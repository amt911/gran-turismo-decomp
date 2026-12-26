// Structured rewrites of functions from 0890778C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Checks the big-endian magic 0x4743616D at header + 0 (v0 = magic on mismatch, 0 otherwise) and converts the header to
// little-endian: relocates +4, +0x14, +0x1C by header - size, then fixes the tables at +0x14 and +0x1C through 08907634.
GT_FUNCTION(0x0890778Cu, func_0890778C, Void, (Game &game, u32 header)) {
    auto swap = [](u32 value) { return __builtin_bswap32(value); };
    if (swap(word(game, header)) != 0x4743616Du) return;
    Frame frame(game, 0x10u);
    const u32 base = header - swap(word(game, header + 4u));
    put(game, header + 4u, swap(header));
    put(game, header + 0x14u, swap(swap(word(game, header + 0x14u)) + base));
    u32 index = 0u;
    while (index < swap(word(game, header + 0x10u))) {
        const u32 entry = index * 0x20u;
        ++index;
        func_08907634(game, swap(word(game, header + 0x14u)) + entry, base);
    }
    put(game, header + 0x1Cu, swap(swap(word(game, header + 0x1Cu)) + base));
    index = 0u;
    while (index < swap(word(game, header + 0x18u))) {
        const u32 entry = index * 0x20u;
        ++index;
        func_08907634(game, swap(word(game, header + 0x1Cu)) + entry, base);
    }
      // the failed `index < count` test
}

// Polygon a0 (halfword total at +0, first-group count at +2, halfword plane indices from +4) against direction a1 with the
// 16-byte plane table a2: f0 = the first negative plane value, else the minimum of the first group (leaf, no frame).
GT_FUNCTION(0x08909184u, func_08909184, Float, (Game &game, u32 polygon, u32 direction, u32 planes)) {
    s32 first_group = static_cast<s32>(u16_at(game, polygon + 2u));
    float best = float_of(0x7F7FFFFFu);
    u32 done = 0u;
    if (first_group > 0) {
        const float dir_x = float_at(game, direction);
        const float dir_y = float_at(game, direction + 4u);
        const float dir_z = float_at(game, direction + 8u);
        u32 cursor = polygon;
        float value = 0.0f;
        for (;;) {
            const u32 plane = planes + u16_at(game, cursor + 4u) * 16u;
            value = psp_mul(float_at(game, plane), dir_x) + psp_mul(float_at(game, plane + 4u), dir_y);
            value += psp_mul(float_at(game, plane + 8u), dir_z);
            value += float_at(game, plane + 0xCu);
            if (value < 0.0f) {
                return value;
            }
            if (value < best) best = value;
            ++done;
            if (first_group == static_cast<s32>(done)) break;
            cursor += 2u;
        }
    }
    const s32 total = static_cast<s32>(u16_at(game, polygon));
    if (first_group < total) {
        u32 cursor = polygon + done * 2u;
        const float dir_x = float_at(game, direction);
        const float dir_y = float_at(game, direction + 4u);
        const float dir_z = float_at(game, direction + 8u);
        for (s32 remaining = total - first_group; remaining != 0; --remaining) {
            const u32 plane = planes + u16_at(game, cursor + 4u) * 16u;
            const float value = (psp_mul(float_at(game, plane), dir_x) + psp_mul(float_at(game, plane + 4u), dir_y) +
                                 psp_mul(float_at(game, plane + 8u), dir_z)) + float_at(game, plane + 0xCu);
            if (value < 0.0f) {
                return value;
            }
            cursor += 2u;
        }
    }
    return best;
}

// Record `self` (a0): child pointer at +0, cached floats at +4/+8/+0xC. When the child is set and the cached floats
// differ from f12/f13/f14, stores them and caches at +0x10 the word at the pointer 0x08909B60(child) returns.
// v0 = 0 when the floats matched, the cached word after an update, untouched when the child is null.
GT_FUNCTION(0x08909A5Cu, func_08909A5C, Void, (Game &game, u32 self, float x, float y, float z)) {
    Frame frame(game, 0x10u);
    const u32 child = word(game, self);
    if (child == 0u) return;
    if (x == float_at(game, self + 4u) && y == float_at(game, self + 8u) && z == float_at(game, self + 0xCu)) return;
    put_float(game, self + 4u, x);
    put_float(game, self + 8u, y);
    put_float(game, self + 0xCu, z);
    const u32 list = func_08909B60(game, child, x, y, z);
    const u32 value = word(game, list);
    put(game, self + 0x10u, value);
}

// Appends (a1, f12, low byte of a2) as a 12-byte entry from +0x44 while the count at +0x5C is below 2; v0 = (count < 2).
GT_FUNCTION(0x0890B3E0u, func_0890B3E0, Void, (Game &game, u32 self, u32 value, u32 a2, float number)) {
    const u32 flag = a2 & 0xFFu;
    const u32 count = word(game, self + 0x5Cu);
    const u32 entry = self + count * 12u + 0x40u;
    const bool room = static_cast<s32>(count) < 2;
    if (!room) return;
    put(game, self + 0x5Cu, count + 1u);
    put(game, entry + 0x4u, value);
    put8(game, entry + 0xCu, flag);
    put_float(game, entry + 0x8u, number);
}

// Picks the largest positive weight of the a3 floats at a0 + 4, switches to that entry of table t0 when it changed, then
// feeds the object held by a2 the weight and the entry's float at +0x18 times f12.
GT_FUNCTION(0x089128E8u, func_089128E8, Void, (Game &game, u32 self, u32 owner, u32 holder, u32 a3, u32 table, float scale)) {
    const s32 count = static_cast<s8>(a3);
    u32 object = 0u;
    {
        Frame frame(game, 0x20u);
        u32 best = 0u;
        float largest = 0.0f;
        if (count > 0) {
            for (s32 index = 0; index < count; ++index) {
                const float weight = float_at(game, self + 4u + static_cast<u32>(index) * 4u);
                if (largest < weight) {
                    largest = weight;
                    best = static_cast<u32>(index);
                }
            }
              // the end of the weights
            if (0.0f < largest) {
                const u32 current = static_cast<u32>(s8_at(game, self));
                if (current != best) {
                    const u32 entry = table + best * 4u;
                    put8(game, self, best);
                    func_08911F48(game, owner, holder, word(game, entry));
                }
            }
        }
        object = word(game, holder);
        if (object == 0u) return;
        call_virtual(game, object, 0x48u, {object}, {largest});
        const float scaled = psp_mul(float_at(game, self + best * 4u + 0x18u), scale);
        call_virtual(game, object, 0x44u, {object}, {scaled});
    }
    const u32 methods = word(game, object);
    call_address(game, word(game, methods + 0x50u), {object});
}

// Fills the two float outputs (a3 = first, t0 = second) for the given kind from the object 0x08955300 returns: the entry
// 0x08CDD93C[kind] selects allowed object types; kinds 1 and 4/6/7 tail-call a handler, the others evaluate a row of two
// curves at the object's position. a0, a2 (the object's arguments) and a3/t0 are forwarded to the tail call.
GT_FUNCTION(0x08915970u, func_08915970, Void, (Game &game, u32 first, u32 kind, u32 third, u32 out_a, u32 out_b)) {
    {
        Frame frame(game, 0x30u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u},
                                     {22u, 0x18u}, {31u, 0x1Cu}});
        const u32 object = func_08955300(game, first, third);
        put(game, out_a, 0u);
        put_float(game, out_b, 1.0f);
        const u32 entry = 0x08CDD93Cu + kind * 4u;
        const u32 type = u8_at(game, object + 0xE9u);
        const u32 allowed = word(game, entry);
        const u32 bit = 1u << (type & 31u);
        if ((bit & allowed) == 0u) return;
        if (kind == 1u) {
            frame.close();
            func_0893B160(game, first, third, out_a, out_b);
            return;
        }
        if (kind == 4u || kind == 6u || kind == 7u) {
            frame.close();
            func_0893BCDC(game, object, out_a, out_b);
            return;
        }
        if (u8_at(game, object + 0x10Cu) == 0u) {
            put(game, out_a, 0u);
            put_float(game, out_b, 1.0f);
            return;
        }
        u32 table_index = 0u;
        if (type < 0x17u) {
            if ((bit & 0x00200C02u) != 0u) {
                put(game, out_a, 0u);
                put_float(game, out_b, 1.0f);
                return;
            }
            if ((bit & 0x00500040u) != 0u) table_index = 2u;
            else if ((bit & 0x603Cu) != 0u) table_index = 1u;
        }
        const u32 offset = table_index * 4u + table_index * 128u;
        const u32 base_a = 0x08CF1E40u;
        const float first_a = func_089467AC(game, offset + 0x20u + base_a, float_at(game, object + 0x104u));
        const float second_a = func_089467AC(game, offset + 0x6Cu + base_a, float_at(game, object + 0x100u));
        const float sum_a = func_08B49D7C(game, second_a * second_a + first_a * first_a);
        const u32 row_a = offset + base_a;
        float value_a = sum_a;
        const float diff_a = float_at(game, object + 0x4Cu) - float_at(game, row_a + 0x7Cu);
        if (0.0f < diff_a) value_a += diff_a * float_at(game, row_a + 0x80u);
        if (value_a == 0.0f) {
            put_float(game, out_a, value_a);
        } else {
            value_a += float_at(game, row_a + 0x78u);
            put_float(game, out_a, value_a);
        }
        const u32 base_b = 0x08CF1C30u;
        const float first_b = func_089467AC(game, offset + 0x20u + base_b, float_at(game, object + 0x104u));
        const float second_b = func_089467AC(game, offset + 0x6Cu + base_b, float_at(game, object + 0x100u));
        const u32 row_b = offset + base_b;
        const float constant_b = float_at(game, row_b + 0x78u);
        const float sum_b = func_08B49D7C(game, second_b * second_b + first_b * first_b);
        float value_b = constant_b + sum_b;
        const float diff_b = float_at(game, object + 0x4Cu) - float_at(game, row_b + 0x7Cu);
        if (0.0f < diff_b) value_b += diff_b * float_at(game, row_b + 0x80u);
        put_float(game, out_b, value_b);
    }
}

} // namespace gt::game
