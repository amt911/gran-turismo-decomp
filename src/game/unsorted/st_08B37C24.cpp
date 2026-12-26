// Structured rewrites of functions from 08B37C24 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Depth-first walk of a graph: marks node `index` (argument 2) in the bit set (argument 1) and recurses into each unmarked
// target of its edge list (table at argument 0 + 4) whose type is, or converts to, the one at 0x08D694D8.
GT_FUNCTION(0x08B37C24u, func_08B37C24, Void, (Game &game, u32 graph, u32 visited, s32 index)) {
    Frame frame(game, 0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {31u, 0x14u}, {18u, 8u}, {17u, 4u}, {16u, 0u}});
    const u32 mark = word(game, visited) + static_cast<u32>(index / 8);
    put8(game, mark, (1u << (static_cast<u32>(index % 8) & 31u)) | u8_at(game, mark));
    const u32 table = word(game, graph + 4u);
    u32 edge = word(game, table + static_cast<u32>(index) * 4u);
    for (; edge != 0u; edge = word(game, edge + 0xCu)) {
        const u32 type = word(game, edge + 4u);
        const u32 wanted = word(game, 0x08D694D8u);
        if (type != wanted) {
            if (type == 0u || wanted == 0u) {
                continue;
            }
            const u32 type_id = call_virtual(game, type, 8u, {type}).v0;
            const u32 wanted_type = word(game, 0x08D694D8u);
            if (type_id != call_virtual(game, wanted_type, 8u, {wanted_type}).v0) continue;
            const u32 source = word(game, edge + 4u);
            if (call_virtual(game, source, 0xCu, {source, word(game, 0x08D694D8u)}).v0 == 0u) continue;
        }
        const s32 target = s32_at(game, edge + 8u);
        const u32 byte = u8_at(game, word(game, visited) + static_cast<u32>(target / 8));
        const s32 bit = target % 8;
        if (((byte >> (static_cast<u32>(bit) & 31u)) & 1u) == 0u) {
            func_08B37C24(game, graph, visited, static_cast<u32>(target));
        }
    }
}

// out (a0), angles a = f12 and b = f13: takes the sine and cosine of half of each (0x08B498AC) and stores
// (sin a cos b, cos a sin b, sin a sin b, cos a cos b) at out+0/+4/+8/+0xC.
GT_FUNCTION(0x08B4C1F0u, func_08B4C1F0, Void, (Game &game, u32 out, float angle_a, float angle_b)) {
    const float half = 0.5f;
    Frame frame(game, 0x30u);
    func_08B498AC(game, frame.at(0u), frame.at(4u), angle_a * half);
    func_08B498AC(game, frame.at(8u), frame.at(0xCu), angle_b * half);
    const float sine_a = float_at(game, frame.at(0u));
    const float cosine_b = float_at(game, frame.at(0xCu));
    const float cosine_a = float_at(game, frame.at(4u));
    const float sine_b = float_at(game, frame.at(8u));
    put_float(game, out + 0u, psp_mul(sine_a, cosine_b));
    put_float(game, out + 0xCu, psp_mul(cosine_b, cosine_a));
    put_float(game, out + 4u, psp_mul(cosine_a, sine_b));
    put_float(game, out + 8u, psp_mul(sine_a, sine_b));
}

// out (a0), angles a = f12 and b = f13: takes the sine and cosine of half of each (0x08B498AC) and stores
// (sin a sin b, sin a cos b, sin b cos a, cos b cos a) at out+0/+4/+8/+0xC.
GT_FUNCTION(0x08B4C3DCu, func_08B4C3DC, Void, (Game &game, u32 out, float angle_a, float angle_b)) {
    const float half = 0.5f;
    Frame frame(game, 0x30u);
    func_08B498AC(game, frame.at(0u), frame.at(4u), angle_a * half);
    func_08B498AC(game, frame.at(8u), frame.at(0xCu), angle_b * half);
    const float sine_a = float_at(game, frame.at(0u));
    const float sine_b = float_at(game, frame.at(8u));
    const float cosine_b = float_at(game, frame.at(0xCu));
    const float cosine_a = float_at(game, frame.at(4u));
    put_float(game, out + 0u, psp_mul(sine_a, sine_b));
    put_float(game, out + 0xCu, psp_mul(cosine_b, cosine_a));
    put_float(game, out + 4u, psp_mul(sine_a, cosine_b));
    put_float(game, out + 8u, psp_mul(sine_b, cosine_a));
}

// out (a0), angles a = f12 and b = f13: takes the sine and cosine of half of each (0x08B498AC) and stores
// (sin a cos b, sin a sin b, sin b cos a, cos b cos a) at out+0/+4/+8/+0xC.
GT_FUNCTION(0x08B4C5C8u, func_08B4C5C8, Void, (Game &game, u32 out, float angle_a, float angle_b)) {
    const float half = 0.5f;
    Frame frame(game, 0x30u);
    func_08B498AC(game, frame.at(0u), frame.at(4u), angle_a * half);
    func_08B498AC(game, frame.at(8u), frame.at(0xCu), angle_b * half);
    const float sine_a = float_at(game, frame.at(0u));
    const float cosine_b = float_at(game, frame.at(0xCu));
    const float sine_b = float_at(game, frame.at(8u));
    const float cosine_a = float_at(game, frame.at(4u));
    put_float(game, out + 0u, psp_mul(sine_a, cosine_b));
    put_float(game, out + 0xCu, psp_mul(cosine_b, cosine_a));
    put_float(game, out + 4u, psp_mul(sine_a, sine_b));
    put_float(game, out + 8u, psp_mul(sine_b, cosine_a));
}

// Fires the callback of the object at a0 while holding a reference; unless its flags (or a1's +0xA8 state) say to keep it,
// releases the object at +8.
GT_FUNCTION(0x08BCFFF8u, func_08BCFFF8, Void, (Game &game, u32 self, u32 state)) {
    u32 block;
    {
        Frame frame(game, 0x10u);
        block = word(game, self + 0x2Cu);
        retain_block(game, block);
        const u32 selector = word(game, self + 0x34u);
        put8(game, self + 0xCu, 1u);
        put8(game, self + 0xEu, 0u);
        const u32 base = word(game, self + 0x28u);
        const u32 target = base + static_cast<u32>(signed_of(selector) >> 1);
        u32 function;
        if ((selector & 1u) != 0u) {
            function = word(game, word(game, target) + word(game, self + 0x30u));
        } else {
            function = word(game, self + 0x30u);
        }
        call_pointer(game, function, {target, selector, base});

        u32 keep;
        if (word(game, state + 0xA8u) != 0u) {
            keep = u8_at(game, self + 0xEu);
        } else {
            keep = u8_at(game, self + 0xDu);
            if (keep == 0u) keep = u8_at(game, self + 0xEu);
        }
        if (keep == 0u) {
            const u32 object = word(game, self + 8u);
            call_virtual(game, object, 0xCu, {object, 0u});
            func_08AC05F4(game, self);
            put(game, self + 8u, 0u);
        }
        if (block == 0u || !count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
    }
    const u32 table = word(game, block);
    call_address(game, word(game, table + 0xCu), {block});
}

} // namespace gt::game
