// Structured rewrites of functions from 088C38AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088C.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088C38AC {

using namespace gt::game::structured;

namespace {

// Raises the 2-bit field at `position` of the halfword at `address` (last read as `value`) to `level`; v0 is the halfword.
static void raise_field_r214(Runtime &rt, AllegrexContext &ctx, u32 address, u32 value, u32 position, u32 level) {
    if (bit_field(value, position, 2u) < level) {
        value = with_bit_field(value, level, position, 2u);
        put16(rt, address, value);
    }
    give(ctx, value);
}

} // namespace

} // namespace st_088C38AC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088C38AC;

// Leaf comparing two float records a (a0) and b (a1): measures the offset between them and its projections on a's axes and
// raises 2-bit "seen" fields of the halfword at a2+0x48; v0 is a+0x34, a+0x40, a field or that halfword.
GT_FUNCTION(0x088C38ACu, func_088C38AC, Void, (Game &game, u32 a, u32 b, u32 a2)) {
    const u32 flags = a2 + 0x48u;
    const float dx = float_at(game, b + 0x28u) - float_at(game, a + 0x28u);
    const float dy = float_at(game, b + 0x2Cu) - float_at(game, a + 0x2Cu);
    const float dz = float_at(game, b + 0x30u) - float_at(game, a + 0x30u);
    const float dist2 = psp_mul(dx, dx) + psp_mul(dy, dy) + psp_mul(dz, dz);
    if (400.0f < dist2) return;
    const float proj = psp_mul(dx, float_at(game, a + 0x34u)) + psp_mul(dy, float_at(game, a + 0x38u)) + psp_mul(dz, float_at(game, a + 0x3Cu));
    const float sum_l = float_at(game, a + 0x4Cu) + float_at(game, b + 0x4Cu);
    const float fwd = sum_l + 3.0f;
    const float lateral = -proj;
    if (lateral < -fwd) return;
    if (fwd < lateral) return;
    const float side = psp_mul(dx, float_at(game, a + 0x40u)) + psp_mul(dy, float_at(game, a + 0x44u)) + psp_mul(dz, float_at(game, a + 0x48u));
    const float sum_front = float_at(game, a + 0x54u) + float_at(game, b + 0x60u);
    const float sum_back = float_at(game, a + 0x60u) + float_at(game, b + 0x54u);
    const float limit_front = psp_mul(sum_front, float_of(0x3F666666u));
    const float limit_back = psp_mul(sum_back, float_of(0x3F666666u));
    const float three_quarters = psp_mul(sum_l, 0.75f);
    const float half_l = psp_mul(sum_l, 0.5f);
    if (limit_front < side) {
        const float rest = side - sum_front;
        if (lateral < -three_quarters) {
            if (rest < 5.0f) raise_field_r214(game.rt, game.ctx, flags, u16_at(game, flags), 2u, 2u);
            else if (rest < 20.0f) raise_field_r214(game.rt, game.ctx, flags, u16_at(game, flags), 2u, 1u);
            return;
        }
        if (!(three_quarters < lateral)) {
            if (rest < 20.0f) raise_field_r214(game.rt, game.ctx, flags, u16_at(game, flags), 0u, 2u);
            if (lateral < -half_l) {
                if (rest < 5.0f) raise_field_r214(game.rt, game.ctx, flags, u16_at(game, flags), 2u, 2u);
                else if (rest < 20.0f) raise_field_r214(game.rt, game.ctx, flags, u16_at(game, flags), 2u, 1u);
            }
            if (!(half_l < lateral)) return;
        }
        if (rest < 5.0f) raise_field_r214(game.rt, game.ctx, flags, u16_at(game, flags), 4u, 2u);
        else if (rest < 20.0f) raise_field_r214(game.rt, game.ctx, flags, u16_at(game, flags), 4u, 1u);
        return;
    }
    if (side < -limit_back) {
        if (lateral < -sum_l) {
            raise_field_r214(game.rt, game.ctx, flags, u16_at(game, flags), 10u, 2u);
            return;
        }
        u32 value = u16_at(game, flags);
        if (sum_l < lateral) {
            raise_field_r214(game.rt, game.ctx, flags, value, 12u, 2u);
            return;
        }
        if (bit_field(value, 14u, 2u) < 2u) {
            value = (value & 0x3FFFu) | 0xFFFF8000u;
            put16(game, flags, value);
        }
        raise_field_r214(game.rt, game.ctx, flags, value, 0.0f < lateral ? 12u : 10u, 1u);
        return;
    }
    const float front_half = psp_mul(sum_front, 0.5f);
    const float back_half = psp_mul(sum_back, 0.5f);
    if (lateral < 0.0f) {
        raise_field_r214(game.rt, game.ctx, flags, u16_at(game, flags), 6u, 2u);
        if (front_half < side) raise_field_r214(game.rt, game.ctx, flags, u16_at(game, flags), 2u, 1u);
        else if (side < -back_half) raise_field_r214(game.rt, game.ctx, flags, u16_at(game, flags), 10u, 1u);
        return;
    }
    raise_field_r214(game.rt, game.ctx, flags, u16_at(game, flags), 8u, 2u);
    if (front_half < side) raise_field_r214(game.rt, game.ctx, flags, u16_at(game, flags), 4u, 1u);
    else if (side < -back_half) raise_field_r214(game.rt, game.ctx, flags, u16_at(game, flags), 12u, 1u);
}

} // namespace gt::game

