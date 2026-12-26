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

// Leaf over two car-like records p (a0) and q (a1): projects q - p on p's axes, takes the clearances between the boxes and
// either keeps the smallest in out (t0) +0x58/+0x5C/+0x60 with a byte at +0x4A/+0x4B, or raises out+0x44 (tag a2 at +0x51
// unless -1); a3 & 0xFF suppresses some of the raises.
void func_088C3D5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 p = argument(ctx, 0);
    const u32 q = argument(ctx, 1);
    const u32 tag = argument(ctx, 2);
    const u32 quiet = argument(ctx, 3) & 0xFFu;
    const u32 out = argument(ctx, 4);
    const float d0 = float_at(rt, q + 0x28u) - float_at(rt, p + 0x28u);
    const float d1 = float_at(rt, q + 0x2Cu) - float_at(rt, p + 0x2Cu);
    const float d2 = float_at(rt, q + 0x30u) - float_at(rt, p + 0x30u);
    const float ax = float_at(rt, p + 0x34u);
    const float ay = float_at(rt, p + 0x38u);
    const float az = float_at(rt, p + 0x3Cu);
    const float bx = float_at(rt, p + 0x40u);
    const float by = float_at(rt, p + 0x44u);
    const float bz = float_at(rt, p + 0x48u);
    const float f8 = d0 * ax + d1 * ay + d2 * az;
    const float f7 = d0 * bx + d1 * by + d2 * bz;
    float f6;
    if (0.0f < f8) f6 = f8 - (float_at(rt, p + 0x4Cu) + float_at(rt, q + 0x58u));
    else f6 = -f8 - (float_at(rt, p + 0x58u) + float_at(rt, q + 0x4Cu));
    float f5;
    if (0.0f < f7) f5 = f7 - (float_at(rt, p + 0x54u) + float_at(rt, q + 0x60u));
    else f5 = -f7 - (float_at(rt, p + 0x60u) + float_at(rt, q + 0x54u));
    const float f1 = bx * (float_at(rt, q + 0x64u) - float_at(rt, p + 0x64u)) +
                     by * (float_at(rt, q + 0x68u) - float_at(rt, p + 0x68u)) +
                     bz * (float_at(rt, q + 0x6Cu) - float_at(rt, p + 0x6Cu));
    give(ctx, q + 0x64u);
    float f3 = f5;
    if (-0.1f < f6) {
        if (0.0f < f7) {
            if (f1 < 0.0f) f3 = f5 + f1;
        } else if (0.0f < f1) {
            f3 = f5 + f1 * -0.1f;
        }
    }
    if (f3 < 0.3f && -0.1f < f6) {
        const u32 slot = 0.0f < f8 ? 0x58u : 0x5Cu;
        if (!(f6 < float_at(rt, out + slot))) return;
        put_float(rt, out + slot, f6);
        u32 value = 0u;
        if (f5 < 0.0f) {
            const u32 truncated = ctx.fpu_float_to_word(f5 * -100.0f, 1u);
            value = 0xFAu;
            if (truncated < 0xFBu) value = truncated & 0xFFu;
            give(ctx, static_cast<u32>(truncated < 0xFBu));
        }
        put8(rt, out + (slot == 0x58u ? 0x4Au : 0x4Bu), value);
        return;
    }
    if (f7 < 0.0f) return;
    if (0.2f < f6) return;
    if (f5 < float_at(rt, out + 0x60u)) put_float(rt, out + 0x60u, f5);
    float limit = 0.0f;
    if (f5 < 0.5f && f8 < 0.5f) {
        limit = 1.0f;
        if (-0.5f < f8) {
            if (quiet != 0u) return;
            give(ctx, 0xFFFFFFFFu);
            if (!(float_at(rt, out + 0x44u) < limit)) return;
            if (tag != 0xFFFFFFFFu) put8(rt, out + 0x51u, tag);
            put_float(rt, out + 0x44u, limit);
            return;
        }
    }
    if (0.0f < f1) {
        if (f5 < 0.5f) limit = 0.08f;
        else if (f5 < 4.0f) limit = 0.02f;
        give(ctx, 0xFFFFFFFFu);
        if (!(float_at(rt, out + 0x44u) < limit)) return;
        if (tag != 0xFFFFFFFFu) put8(rt, out + 0x51u, tag);
        put_float(rt, out + 0x44u, limit);
        return;
    }
    float speed = f5;
    if (speed < 0.05f) speed = 0.05f;
    const float neg = -f1;
    const float ratio = speed / neg;
    if (5.0f < ratio) {
        limit = 0.1f;
        if (!(speed < 0.5f)) {
            limit = 0.05f;
            if (!(speed < 4.0f)) limit = 0.0f;
        }
    } else {
        limit = 1.0f;
        if (!(ratio < 1.0f) && !(5.55f < neg)) limit = 0.5f;
    }
    if (quiet != 0u) return;
    give(ctx, 0xFFFFFFFFu);
    if (!(float_at(rt, out + 0x44u) < limit)) return;
    if (tag != 0xFFFFFFFFu) put8(rt, out + 0x51u, tag);
    put_float(rt, out + 0x44u, limit);
}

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

GT_DECOMP(0x088C3D5Cu, gt::game::st_088C38AC::func_088C3D5C, gt::ReturnKind::Word);
