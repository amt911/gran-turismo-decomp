// Structured rewrites of functions from 0890778C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0890778C {

using namespace gt::game::structured;

// Checks the big-endian magic 0x4743616D at header + 0 (v0 = magic on mismatch, 0 otherwise) and converts the header to
// little-endian: relocates +4, +0x14, +0x1C by header - size, then fixes the tables at +0x14 and +0x1C through 08907634.
void func_0890778C(Runtime &rt, AllegrexContext &ctx) {
    const u32 header = argument(ctx, 0);
    auto swap = [](u32 value) { return __builtin_bswap32(value); };
    give(ctx, 0x4743616Du);
    if (swap(word(rt, header)) != 0x4743616Du) return;
    GuestFrame frame(ctx, 0x10u);
    const u32 base = header - swap(word(rt, header + 4u));
    put(rt, header + 4u, swap(header));
    put(rt, header + 0x14u, swap(swap(word(rt, header + 0x14u)) + base));
    u32 index = 0u;
    while (index < swap(word(rt, header + 0x10u))) {
        const u32 entry = index * 0x20u;
        ++index;
        call(rt, ctx, 0x08907634u, {swap(word(rt, header + 0x14u)) + entry, base});
    }
    put(rt, header + 0x1Cu, swap(swap(word(rt, header + 0x1Cu)) + base));
    index = 0u;
    while (index < swap(word(rt, header + 0x18u))) {
        const u32 entry = index * 0x20u;
        ++index;
        call(rt, ctx, 0x08907634u, {swap(word(rt, header + 0x1Cu)) + entry, base});
    }
    give(ctx, 0u);  // the failed `index < count` test
}

// Polygon a0 (halfword total at +0, first-group count at +2, halfword plane indices from +4) against direction a1 with the
// 16-byte plane table a2: f0 = the first negative plane value, else the minimum of the first group (leaf, no frame).
void func_08909184(Runtime &rt, AllegrexContext &ctx) {
    const u32 polygon = argument(ctx, 0);
    const u32 direction = argument(ctx, 1);
    const u32 planes = argument(ctx, 2);
    s32 first_group = static_cast<s32>(u16_at(rt, polygon + 2u));
    float best = float_of(0x7F7FFFFFu);
    u32 done = 0u;
    if (first_group > 0) {
        const float dir_x = float_at(rt, direction);
        const float dir_y = float_at(rt, direction + 4u);
        const float dir_z = float_at(rt, direction + 8u);
        u32 cursor = polygon;
        float value = 0.0f;
        for (;;) {
            const u32 plane = planes + u16_at(rt, cursor + 4u) * 16u;
            value = psp_mul(float_at(rt, plane), dir_x) + psp_mul(float_at(rt, plane + 4u), dir_y);
            value += psp_mul(float_at(rt, plane + 8u), dir_z);
            value += float_at(rt, plane + 0xCu);
            if (value < 0.0f) {
                give(ctx, plane);
                give_float(ctx, value);
                return;
            }
            if (value < best) best = value;
            ++done;
            if (first_group == static_cast<s32>(done)) break;
            cursor += 2u;
        }
    }
    const s32 total = static_cast<s32>(u16_at(rt, polygon));
    if (first_group < total) {
        u32 cursor = polygon + done * 2u;
        const float dir_x = float_at(rt, direction);
        const float dir_y = float_at(rt, direction + 4u);
        const float dir_z = float_at(rt, direction + 8u);
        for (s32 remaining = total - first_group; remaining != 0; --remaining) {
            const u32 plane = planes + u16_at(rt, cursor + 4u) * 16u;
            const float value = (psp_mul(float_at(rt, plane), dir_x) + psp_mul(float_at(rt, plane + 4u), dir_y) +
                                 psp_mul(float_at(rt, plane + 8u), dir_z)) + float_at(rt, plane + 0xCu);
            if (value < 0.0f) {
                give(ctx, plane);
                give_float(ctx, value);
                return;
            }
            cursor += 2u;
        }
        give(ctx, static_cast<u32>(total));
    } else {
        give(ctx, 0u);
    }
    give_float(ctx, best);
}

// Record `self` (a0): child pointer at +0, cached floats at +4/+8/+0xC. When the child is set and the cached floats
// differ from f12/f13/f14, stores them and caches at +0x10 the word at the pointer 0x08909B60(child) returns.
// v0 = 0 when the floats matched, the cached word after an update, untouched when the child is null.
void func_08909A5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    const float z = float_argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 child = word(rt, self);
    if (child == 0u) return;
    give(ctx, 0u);
    if (x == float_at(rt, self + 4u) && y == float_at(rt, self + 8u) && z == float_at(rt, self + 0xCu)) return;
    put_float(rt, self + 4u, x);
    put_float(rt, self + 8u, y);
    put_float(rt, self + 0xCu, z);
    const u32 list = call(rt, ctx, 0x08909B60u, {child});
    const u32 value = word(rt, list);
    put(rt, self + 0x10u, value);
    give(ctx, value);
}

// Appends (a1, f12, low byte of a2) as a 12-byte entry from +0x44 while the count at +0x5C is below 2; v0 = (count < 2).
void func_0890B3E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    const float number = float_argument(ctx, 0);
    const u32 count = word(rt, self + 0x5Cu);
    const u32 entry = self + count * 12u + 0x40u;
    const bool room = static_cast<s32>(count) < 2;
    give(ctx, room ? 1u : 0u);
    if (!room) return;
    put(rt, self + 0x5Cu, count + 1u);
    put(rt, entry + 0x4u, value);
    put8(rt, entry + 0xCu, flag);
    put_float(rt, entry + 0x8u, number);
}

// Picks the largest positive weight of the a3 floats at a0 + 4, switches to that entry of table t0 when it changed, then
// feeds the object held by a2 the weight and the entry's float at +0x18 times f12.
void func_089128E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    const s32 count = static_cast<s8>(argument(ctx, 3));
    const u32 table = argument(ctx, 4);
    const float scale = float_argument(ctx, 0);
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        u32 best = 0u;
        float largest = 0.0f;
        if (count > 0) {
            for (s32 index = 0; index < count; ++index) {
                const float weight = float_at(rt, self + 4u + static_cast<u32>(index) * 4u);
                if (largest < weight) {
                    largest = weight;
                    best = static_cast<u32>(index);
                }
            }
            give(ctx, self + static_cast<u32>(count) * 4u);  // the end of the weights
            if (0.0f < largest) {
                const u32 current = static_cast<u32>(s8_at(rt, self));
                give(ctx, best * 4u);
                if (current != best) {
                    const u32 entry = table + best * 4u;
                    give(ctx, entry);
                    put8(rt, self, best);
                    call(rt, ctx, 0x08911F48u, {owner, holder, word(rt, entry), static_cast<u32>(count)}, {scale});
                }
            }
        }
        object = word(rt, holder);
        if (object == 0u) return;
        call_virtual(rt, ctx, object, 0x48u, {object}, {largest});
        const float scaled = psp_mul(float_at(rt, self + best * 4u + 0x18u), scale);
        call_virtual(rt, ctx, object, 0x44u, {object}, {scaled});
    }
    const u32 methods = word(rt, object);
    tail_call(ctx, word(rt, methods + 0x50u), {object});
}

// Fills the two float outputs (a3 = first, t0 = second) for the given kind from the object 0x08955300 returns: the entry
// 0x08CDD93C[kind] selects allowed object types; kinds 1 and 4/6/7 tail-call a handler, the others evaluate a row of two
// curves at the object's position. a0, a2 (the object's arguments) and a3/t0 are forwarded to the tail call.
void func_08915970(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 out_a = argument(ctx, 3);
    const u32 out_b = argument(ctx, 4);
    {
        GuestFrame frame(ctx, 0x30u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u},
                                     {22u, 0x18u}, {31u, 0x1Cu}});
        const u32 object = call(rt, ctx, 0x08955300u, {first, third, third, out_a, out_b});
        put(rt, out_a, 0u);
        put_float(rt, out_b, 1.0f);
        const u32 entry = 0x08CDD93Cu + kind * 4u;
        const u32 type = u8_at(rt, object + 0xE9u);
        const u32 allowed = word(rt, entry);
        const u32 bit = 1u << (type & 31u);
        give(ctx, bit & allowed);
        if ((bit & allowed) == 0u) return;
        if (kind == 1u) {
            give(ctx, 4u);
            tail_call(ctx, 0x0893B160u, {first, third, out_a, out_b});
            return;
        }
        if (kind == 4u || kind == 6u || kind == 7u) {
            give(ctx, kind == 4u ? 6u : 7u);
            tail_call(ctx, 0x0893BCDCu, {object, out_a, out_b});
            return;
        }
        if (u8_at(rt, object + 0x10Cu) == 0u) {
            give(ctx, 0u);
            put(rt, out_a, 0u);
            put_float(rt, out_b, 1.0f);
            return;
        }
        u32 table_index = 0u;
        if (type < 0x17u) {
            if ((bit & 0x00200C02u) != 0u) {
                give(ctx, bit & 0x00200C02u);
                put(rt, out_a, 0u);
                put_float(rt, out_b, 1.0f);
                return;
            }
            if ((bit & 0x00500040u) != 0u) table_index = 2u;
            else if ((bit & 0x603Cu) != 0u) table_index = 1u;
        }
        give(ctx, table_index * 4u);
        const u32 offset = table_index * 4u + table_index * 128u;
        const u32 base_a = 0x08CF1E40u;
        const float first_a = call_float(rt, ctx, 0x089467ACu, {offset + 0x20u + base_a, type, 1u},
                                         {float_at(rt, object + 0x104u)});
        const float second_a = call_float(rt, ctx, 0x089467ACu, {offset + 0x6Cu + base_a},
                                          {float_at(rt, object + 0x100u)});
        const float sum_a = call_float(rt, ctx, 0x08B49D7Cu, {}, {second_a * second_a + first_a * first_a});
        const u32 row_a = offset + base_a;
        give(ctx, row_a);
        float value_a = sum_a;
        const float diff_a = float_at(rt, object + 0x4Cu) - float_at(rt, row_a + 0x7Cu);
        if (0.0f < diff_a) value_a += diff_a * float_at(rt, row_a + 0x80u);
        if (value_a == 0.0f) {
            put_float(rt, out_a, value_a);
        } else {
            value_a += float_at(rt, row_a + 0x78u);
            put_float(rt, out_a, value_a);
        }
        const u32 base_b = 0x08CF1C30u;
        const float first_b = call_float(rt, ctx, 0x089467ACu, {offset + 0x20u + base_b},
                                         {float_at(rt, object + 0x104u)});
        const float second_b = call_float(rt, ctx, 0x089467ACu, {offset + 0x6Cu + base_b},
                                          {float_at(rt, object + 0x100u)});
        const u32 row_b = offset + base_b;
        const float constant_b = float_at(rt, row_b + 0x78u);
        const float sum_b = call_float(rt, ctx, 0x08B49D7Cu, {}, {second_b * second_b + first_b * first_b});
        float value_b = constant_b + sum_b;
        const float diff_b = float_at(rt, object + 0x4Cu) - float_at(rt, row_b + 0x7Cu);
        if (0.0f < diff_b) value_b += diff_b * float_at(rt, row_b + 0x80u);
        put_float(rt, out_b, value_b);
    }
}

} // namespace st_0890778C
} // namespace gt::game

GT_DECOMP(0x0890778Cu, gt::game::st_0890778C::func_0890778C, gt::ReturnKind::Word);
GT_DECOMP(0x08909184u, gt::game::st_0890778C::func_08909184, gt::ReturnKind::Word);
GT_DECOMP(0x08909A5Cu, gt::game::st_0890778C::func_08909A5C, gt::ReturnKind::Word);
GT_DECOMP(0x0890B3E0u, gt::game::st_0890778C::func_0890B3E0, gt::ReturnKind::Void);
GT_DECOMP(0x089128E8u, gt::game::st_0890778C::func_089128E8, gt::ReturnKind::Word);
GT_DECOMP(0x08915970u, gt::game::st_0890778C::func_08915970, gt::ReturnKind::Word);
