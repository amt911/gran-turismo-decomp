// Structured rewrites of functions from 08B37C24 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B37C24 {

using namespace gt::game::structured;

// Depth-first walk of a graph: marks node `index` (argument 2) in the bit set (argument 1) and recurses into each unmarked
// target of its edge list (table at argument 0 + 4) whose type is, or converts to, the one at 0x08D694D8.
void func_08B37C24(Runtime &rt, AllegrexContext &ctx) {
    const u32 graph = argument(ctx, 0);
    const u32 visited = argument(ctx, 1);
    const s32 index = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {31u, 0x14u}, {18u, 8u}, {17u, 4u}, {16u, 0u}});
    const u32 mark = word(rt, visited) + static_cast<u32>(index / 8);
    put8(rt, mark, (1u << (static_cast<u32>(index % 8) & 31u)) | u8_at(rt, mark));
    const u32 table = word(rt, graph + 4u);
    u32 edge = word(rt, table + static_cast<u32>(index) * 4u);
    give(ctx, table);
    for (; edge != 0u; edge = word(rt, edge + 0xCu)) {
        const u32 type = word(rt, edge + 4u);
        const u32 wanted = word(rt, 0x08D694D8u);
        if (type != wanted) {
            if (type == 0u || wanted == 0u) {
                give(ctx, wanted);
                continue;
            }
            const u32 type_id = call_virtual(rt, ctx, type, 8u, {type});
            const u32 wanted_type = word(rt, 0x08D694D8u);
            if (type_id != call_virtual(rt, ctx, wanted_type, 8u, {wanted_type})) continue;
            const u32 source = word(rt, edge + 4u);
            if (call_virtual(rt, ctx, source, 0xCu, {source, word(rt, 0x08D694D8u)}) == 0u) continue;
        }
        const s32 target = s32_at(rt, edge + 8u);
        const u32 byte = u8_at(rt, word(rt, visited) + static_cast<u32>(target / 8));
        const s32 bit = target % 8;
        give(ctx, static_cast<u32>(bit));
        if (((byte >> (static_cast<u32>(bit) & 31u)) & 1u) == 0u) {
            call(rt, ctx, 0x08B37C24u, {graph, visited, static_cast<u32>(target)});
        }
    }
}

// out (a0), angles a = f12 and b = f13: takes the sine and cosine of half of each (0x08B498AC) and stores
// (sin a cos b, cos a sin b, sin a sin b, cos a cos b) at out+0/+4/+8/+0xC.
void func_08B4C1F0(Runtime &rt, AllegrexContext &ctx) {
    const float half = 0.5f;
    const float angle_a = float_argument(ctx, 0);
    const float angle_b = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 out = argument(ctx, 0);
    call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {angle_a * half});
    call(rt, ctx, 0x08B498ACu, {frame.at(8u), frame.at(0xCu)}, {angle_b * half});
    const float sine_a = float_at(rt, frame.at(0u));
    const float cosine_b = float_at(rt, frame.at(0xCu));
    const float cosine_a = float_at(rt, frame.at(4u));
    const float sine_b = float_at(rt, frame.at(8u));
    put_float(rt, out + 0u, psp_mul(sine_a, cosine_b));
    put_float(rt, out + 0xCu, psp_mul(cosine_b, cosine_a));
    put_float(rt, out + 4u, psp_mul(cosine_a, sine_b));
    put_float(rt, out + 8u, psp_mul(sine_a, sine_b));
}

// out (a0), angles a = f12 and b = f13: takes the sine and cosine of half of each (0x08B498AC) and stores
// (sin a sin b, sin a cos b, sin b cos a, cos b cos a) at out+0/+4/+8/+0xC.
void func_08B4C3DC(Runtime &rt, AllegrexContext &ctx) {
    const float half = 0.5f;
    const float angle_a = float_argument(ctx, 0);
    const float angle_b = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 out = argument(ctx, 0);
    call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {angle_a * half});
    call(rt, ctx, 0x08B498ACu, {frame.at(8u), frame.at(0xCu)}, {angle_b * half});
    const float sine_a = float_at(rt, frame.at(0u));
    const float sine_b = float_at(rt, frame.at(8u));
    const float cosine_b = float_at(rt, frame.at(0xCu));
    const float cosine_a = float_at(rt, frame.at(4u));
    put_float(rt, out + 0u, psp_mul(sine_a, sine_b));
    put_float(rt, out + 0xCu, psp_mul(cosine_b, cosine_a));
    put_float(rt, out + 4u, psp_mul(sine_a, cosine_b));
    put_float(rt, out + 8u, psp_mul(sine_b, cosine_a));
}

// out (a0), angles a = f12 and b = f13: takes the sine and cosine of half of each (0x08B498AC) and stores
// (sin a cos b, sin a sin b, sin b cos a, cos b cos a) at out+0/+4/+8/+0xC.
void func_08B4C5C8(Runtime &rt, AllegrexContext &ctx) {
    const float half = 0.5f;
    const float angle_a = float_argument(ctx, 0);
    const float angle_b = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 out = argument(ctx, 0);
    call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {angle_a * half});
    call(rt, ctx, 0x08B498ACu, {frame.at(8u), frame.at(0xCu)}, {angle_b * half});
    const float sine_a = float_at(rt, frame.at(0u));
    const float cosine_b = float_at(rt, frame.at(0xCu));
    const float sine_b = float_at(rt, frame.at(8u));
    const float cosine_a = float_at(rt, frame.at(4u));
    put_float(rt, out + 0u, psp_mul(sine_a, cosine_b));
    put_float(rt, out + 0xCu, psp_mul(cosine_b, cosine_a));
    put_float(rt, out + 4u, psp_mul(sine_a, sine_b));
    put_float(rt, out + 8u, psp_mul(sine_b, cosine_a));
}

// Fires the callback of the object at a0 while holding a reference; unless its flags (or a1's +0xA8 state) say to keep it,
// releases the object at +8.
void func_08BCFFF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 state = argument(ctx, 1);
    u32 block;
    {
        GuestFrame frame(ctx, 0x10u);
        block = word(rt, self + 0x2Cu);
        retain_block(rt, ctx, block);
        const u32 selector = word(rt, self + 0x34u);
        put8(rt, self + 0xCu, 1u);
        put8(rt, self + 0xEu, 0u);
        const u32 base = word(rt, self + 0x28u);
        const u32 target = base + static_cast<u32>(signed_of(selector) >> 1);
        u32 function;
        if ((selector & 1u) != 0u) {
            function = word(rt, word(rt, target) + word(rt, self + 0x30u));
        } else {
            function = word(rt, self + 0x30u);
        }
        call_pointer(rt, ctx, function, {target, selector, base});

        u32 keep;
        if (word(rt, state + 0xA8u) != 0u) {
            keep = u8_at(rt, self + 0xEu);
        } else {
            keep = u8_at(rt, self + 0xDu);
            if (keep == 0u) keep = u8_at(rt, self + 0xEu);
        }
        give(ctx, keep);
        if (keep == 0u) {
            const u32 object = word(rt, self + 8u);
            call_virtual(rt, ctx, object, 0xCu, {object, 0u});
            call(rt, ctx, 0x08AC05F4u, {self});
            put(rt, self + 8u, 0u);
        }
        if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
    }
    const u32 table = word(rt, block);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0xCu), {block});
}

} // namespace st_08B37C24
} // namespace gt::game

GT_DECOMP(0x08B37C24u, gt::game::st_08B37C24::func_08B37C24, gt::ReturnKind::Word);
GT_DECOMP(0x08B4C1F0u, gt::game::st_08B37C24::func_08B4C1F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B4C3DCu, gt::game::st_08B37C24::func_08B4C3DC, gt::ReturnKind::Word);
GT_DECOMP(0x08B4C5C8u, gt::game::st_08B37C24::func_08B4C5C8, gt::ReturnKind::Word);
GT_DECOMP(0x08BCFFF8u, gt::game::st_08B37C24::func_08BCFFF8, gt::ReturnKind::Void);
