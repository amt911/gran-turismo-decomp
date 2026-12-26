// Structured rewrites of functions from 08992AA4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/089A.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08992AA4 {

using namespace gt::game::structured;

// Sizes the container `self` from its children (list at +0xF4) and its three special ones (+0x120/+0x124/+0x128, offset at
// +0x134/+0x138), and hands the size to 0x08966CF0 when it is above zero. The result register is left as last written.
void func_08992AA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    call(rt, ctx, 0x08A00AB0u);
    if (call(rt, ctx, 0x08968DE4u, {self}) == 0u) return;
    float max_x = 0.0f;
    float max_y = 0.0f;
    // Adds the sum of the bounds at 0xC/0x10 (x) and 0x14/0x18 (y) to the pair at `slot`.
    const auto add_bounds = [&](u32 slot) {
        const s32 sum_x = s32_at(rt, at(0xCu)) + s32_at(rt, at(0x10u));
        const s32 sum_y = s32_at(rt, at(0x14u)) + s32_at(rt, at(0x18u));
        const float x = static_cast<float>(sum_x) + float_at(rt, at(slot));
        const float y = static_cast<float>(sum_y) + float_at(rt, at(slot + 4u));
        put_float(rt, at(slot), x);
        put_float(rt, at(slot + 4u), y);
        give(ctx, word(rt, at(0x18u)));  // the last word the original loads into the result register
    };
    for (u32 child = word(rt, self + 0xF4u); child != 0u; child = call(rt, ctx, 0x08968A38u, {child})) {
        if (child == word(rt, self + 0x120u) || child == word(rt, self + 0x124u) || child == word(rt, self + 0x128u)) continue;
        if (call(rt, ctx, 0x08A00448u, {self, child}) == 0u) continue;
        call(rt, ctx, 0x0896B7ACu, {child, at(4u), at(8u)});
        call(rt, ctx, 0x08966B20u, {child, at(0xCu), at(0x10u), at(0x14u), at(0x18u)});
        add_bounds(4u);
        call(rt, ctx, 0x0896726Cu, {child, at(0u), at(1u)});
        const float x = float_at(rt, at(4u));
        const float y = float_at(rt, at(8u));
        if (max_x < x) max_x = x;
        if (max_y < y) max_y = y;
    }
    // The special child at self + field, when there is one and it is accepted: its bounds go to the pair at `slot`.
    const auto add_special = [&](u32 child, u32 field, u32 slot) {
        if (child == 0u || call(rt, ctx, 0x08A00448u, {self, child}) == 0u) return;
        call(rt, ctx, 0x0896B7ACu, {word(rt, self + field), at(slot), at(slot + 4u)});
        call(rt, ctx, 0x08966B20u, {word(rt, self + field), at(0xCu), at(0x10u), at(0x14u), at(0x18u)});
        add_bounds(slot);
    };
    u32 special = word(rt, self + 0x120u);
    put(rt, at(0x1Cu), 0u);
    put(rt, at(0x20u), 0u);
    add_special(special, 0x120u, 0x1Cu);
    special = word(rt, self + 0x124u);
    put(rt, at(0x24u), 0u);
    put(rt, at(0x28u), 0u);
    add_special(special, 0x124u, 0x24u);
    special = word(rt, self + 0x128u);
    put_float(rt, at(0x2Cu), 0.0f);
    put_float(rt, at(0x30u), 0.0f);
    add_special(special, 0x128u, 0x2Cu);
    const float third_x = float_at(rt, at(0x2Cu));
    const float third_y = float_at(rt, at(0x30u));
    const float first_x = float_at(rt, at(0x1Cu));
    const float second_x = float_at(rt, at(0x24u));
    const float wider = first_x < second_x ? second_x : first_x;
    const float first_y = float_at(rt, at(0x20u));
    const float taller = first_y < third_y ? third_y : first_y;
    put_float(rt, at(4u), wider);
    const float off_x = float_at(rt, self + 0x134u);
    const float off_y = float_at(rt, self + 0x138u);
    const float second_y = float_at(rt, at(0x28u));
    const float width = wider + (off_x + third_x);
    const float height = taller + (off_y + second_y);
    put_float(rt, at(4u), width);
    put_float(rt, at(8u), height);
    const float out_x = max_x < width ? width : max_x;
    const float out_y = max_y < height ? height : max_y;
    if (!(0.0f < out_x) && !(0.0f < out_y)) return;
    call(rt, ctx, 0x08A0D048u, {self, at(0xCu), at(0x10u), at(0x14u), at(0x18u)}, {wider, taller});
    const s32 sum_x = s32_at(rt, at(0xCu)) + s32_at(rt, at(0x10u));
    const s32 sum_y = s32_at(rt, at(0x14u)) + s32_at(rt, at(0x18u));
    give(ctx, word(rt, at(0x18u)));
    call(rt, ctx, 0x08966CF0u, {self}, {out_x + static_cast<float>(sum_x), out_y + static_cast<float>(sum_y)});
}

} // namespace st_08992AA4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08992AA4;

// Fills the holder `out` with the value object for `text` of `owner` and returns `out`: a1 owner, a2 text, a3 and t0 two
// byte flags stored at +0x10 / +0x11 of the object, t1 whether to look it up first and register it afterwards.
GT_FUNCTION(0x089A50A0u, func_089A50A0, Void, (Game &game, u32 out, u32 owner, u32 text, u32 a3, u32 a4, u32 a5)) {
    const u32 flag_a = a3 & 0xFFu;
    const u32 flag_b = a4 & 0xFFu;
    u32 cached = a5 & 0xFFu;
    Frame frame(game, 0x60u);
    func_089E4C14(game, out, 0x08CF6ED8u);
    if (cached != 0u) {
        if (func_089A41A8(game, owner, out, text) != 0u || func_089A4284(game, owner, out, text) != 0u) {
            return;
        }
    }
    put(game, frame.at(0x20u), 0u);  // the saved state, stored on both paths
    if ((word(game, owner + 0x138u) & 2u) != 0u) put(game, frame.at(0x20u), func_08B3544C(game));
    func_08B85EB8(game, frame.at(4u), 0x08CA4EF8u, frame.at(1u));
    const u32 chars = word(game, text);
    const u32 other = word(game, frame.at(4u));
    const u32 length = word(game, chars - 0xCu);
    const u32 other_length = word(game, other - 0xCu);
    put(game, frame.at(0x14u), length);
    put(game, frame.at(0x18u), other_length);
    u32 difference = length - other_length;
    const u32 order = gt_libc_memcmp(game, chars, other, other_length < length ? other_length : length);
    if (order != 0u) difference = order;
    const u32 other_header = other - 0xCu;
    if (other_header != 0x08D74FD0u && signed_of(func_08B60804(game, other - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08B8542C(game, other_header);
    }
    u32 temporary;
    if (difference == 0u) {
        temporary = frame.at(0x10u);
        func_089F52BC(game, temporary, owner);
    } else {
        temporary = frame.at(0xCu);
        func_089E4C2C(game, temporary, owner);
    }
    if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
    gt_core_holder_destroy(game, temporary);
    u32 object = word(game, out);
    if (object == 0u) gt_core_null_object_check(game);
    put8(game, object + 0x10u, flag_a);
    object = word(game, out);
    if (object == 0u) gt_core_null_object_check(game);
    put8(game, object + 0x11u, flag_b);
    object = word(game, out);
    if (object == 0u) gt_core_null_object_check(game);
    if (call_virtual(game, object, 0x18u, {object, text}).v0 == 0u) {
        const u32 fallback = frame.at(8u);
        func_089E4C14(game, fallback, 0x08CF6ED8u);
        if (out != fallback) gt_core_holder_reset(game, out, word(game, fallback));
        gt_core_holder_destroy(game, fallback);
        cached = 0u;
    }
    if ((word(game, owner + 0x138u) & 2u) != 0u) func_08B3544C(game);
    if (cached != 0u) func_089A4EFC(game, owner, text, out);
}

} // namespace gt::game

GT_DECOMP(0x08992AA4u, gt::game::st_08992AA4::func_08992AA4, gt::ReturnKind::Word);
