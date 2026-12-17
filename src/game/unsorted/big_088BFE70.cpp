// Big function 0x088BFE70: written from the asm (draft of batch 1044, fixed against the original).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088BFE70 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call: the argument registers are set as the original sets them before the `jal`, the answers are left in
// v0 / v1 / f0, and the callee's $a1 comes back in the result (the harness's call_guest discards the rest).
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                  std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
u32 byte_u(Runtime &rt, u32 a) { return rt.memory().load8(a); }
u32 half_u(Runtime &rt, u32 a) { return rt.memory().load16(a); }
void put8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }

// 0x088BFE70 (a0 = the object, a1 = the two-float position that is read and steered): the steering/obstacle pass.
// The record at *(a0 + 0x24) holds the axis state (byte +0x10, +0x15, +0x51, +0x94, +0x96), the motion weight
// (float +0x20), the distance band (floats +0x58 / +0x5C), the turn-back rate (float +0x7C) and the last steering
// offsets (floats +0x80 / +0x84). *(a0 + 8) is the motion holder (+0x10..+0x18 source point, +0x4F4 rate), *(a0 + 0x14)
// the object whose byte +8 / +9 gate the band and the reaction. The first 0x088BF1FC call fills sp + 0xC (the source
// point handed to both calls); the second fills sp + 4 (its x) and sp + 8 (its y).
void func_088BFE70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    const u32 point = frame.at(0xCu);   // three floats, filled by the first 0x088BF1FC call
    const u32 target = frame.at(4u);    // two floats, filled by the second
    const u32 inner = word(rt, self + 0x24u);
    const u32 motion = word(rt, self + 8u);

    put_float(rt, point, float_at(rt, motion + 0x10u));
    put_float(rt, point + 4u, float_at(rt, motion + 0x14u));
    put_float(rt, point + 8u, float_at(rt, motion + 0x18u));

    const float angle = callf(rt, ctx, 0x088BC31Cu, {self}).f0;
    GuestResult call = callf(rt, ctx, 0x088BF1FCu,
                             {self, byte_u(rt, inner + 0x10u), byte_u(rt, inner + 0x11u), point, position}, {angle});
    const float reach = call.f0;
    float weight = float_at(rt, inner + 0x20u);
    float f3 = weight;

    if (0.0f < weight) {
        callf(rt, ctx, 0x088BF1FCu,
              {self, byte_u(rt, inner + 0x15u), byte_u(rt, inner + 0x11u), point, target}, {reach});
        const u32 followed = word(rt, self + 0x14u);
        if (byte_u(rt, followed + 8u) == 1u) {
            const u32 remaining = callf(rt, ctx, 0x088C4A08u, {self}).v0;
            float limit = 2.0f;
            if (remaining != 0u) {
                const s32 difference = static_cast<s32>(100u - remaining);
                float scaled = static_cast<float>(difference);
                if (difference < 0) {
                    u32 magnitude = static_cast<u32>(difference);
                    magnitude = (magnitude & 1u) | (magnitude >> 1);
                    scaled = static_cast<float>(static_cast<s32>(magnitude)) * 2.0f;
                }
                scaled = psp_mul(scaled, 0.01f);
                limit = scaled + scaled;
            }
            const u32 axis = byte_u(rt, inner + 0x10u);
            const float high = float_at(rt, inner + 0x58u);
            const float low = float_at(rt, inner + 0x5Cu);
            if ((!(limit < high) && axis == 2u) || (!(limit < low) && axis == 1u)) {
                // 0x088C0070: the band rejects the axis state; the 0.4 threshold picks which reaction applies.
                bool react = false;
                if (0.4f <= high) {
                    react = !(0.4f <= low) && axis == 1u;
                } else if (axis == 2u) {
                    react = true;
                } else {
                    react = !(0.4f <= low) && axis == 1u;
                }
                if (react) {
                    const u32 code = byte_u(rt, inner + 0x15u);
                    if (((code - 8u) & 0xFFu) >= 2u && remaining < 0x4Bu)
                        callf(rt, ctx, 0x088BF978u, {code, 0u, self});
                }
                f3 = float_at(rt, inner + 0x20u);
            } else {
                // 0x088BFFEC: the distance to the target decides how much weight is left.
                const float py = float_at(rt, position + 4u);
                const float px = float_at(rt, position);
                const float by = float_at(rt, target + 4u);  // sp + 8: the second call's y (the draft read the point's slots)
                const float bx = float_at(rt, target);       // sp + 4: its x
                const float dy = py - by;
                const float dx = px - bx;
                const float distance2 = psp_mul(dx, dx) + psp_mul(dy, dy);
                const float distance = callf(rt, ctx, 0x08B49D7Cu, {}, {distance2}).f0;
                const u32 stop = word(rt, self + 0x14u);
                const u32 holder = word(rt, self + 8u);
                const float range = psp_mul(float_at(rt, stop + 0x78u), float_at(rt, holder + 0x4F4u));
                if (distance < range) {
                    f3 = 0.0f;
                } else {
                    const float stepped = float_at(rt, inner + 0x20u) - range / distance;
                    f3 = stepped < 0.0f ? 0.0f : stepped;
                }
                put_float(rt, inner + 0x20u, f3);
            }
        } else {
            f3 = float_at(rt, inner + 0x20u);
        }
        // 0x088C00F4: steer the position toward the second call's target by the remaining weight.
        const float px = float_at(rt, position);
        const float py = float_at(rt, position + 4u);
        put_float(rt, position, psp_mul(float_at(rt, target) - px, f3) + px);
        put_float(rt, position + 4u, psp_mul(float_at(rt, target + 4u) - py, f3) + py);
    }

    // 0x088C0130: f20 / f21 keep the position this frame, as the original keeps them in $f20 / $f21.
    float f20 = float_at(rt, position);
    float f21 = float_at(rt, position + 4u);
    const u32 holder = word(rt, self + 8u);
    const u32 axis_half = half_u(rt, inner + 2u);
    u32 moved = 0u;
    u32 result = 0u;
    bool obstacle = false;

    if (signed_byte(rt, holder + 3u) == 2 || byte_u(rt, holder + 0xEu) != 0u) {
        if (byte_u(rt, inner + 0x94u) != 0u) {
            // skip the obstacle block
        } else if ((axis_half & 2u) != 0u) {
            // skip
        } else if (byte_u(rt, inner + 0xFu) != 0u) {
            // skip
        } else if (byte_u(rt, inner + 0x6Du) != 0u) {
            // skip
        } else {
            const u32 state = byte_u(rt, inner + 0x10u);
            if (state != 3u && state != 4u) obstacle = true;
        }
    }

    if (obstacle) {
        // 0x088C018C: the obstacle the object tracks at +0x28, with +0x2C as its context.
        const u32 tracked = word(rt, self + 0x28u);
        const u32 owning = word(rt, self + 0x2Cu);
        callf(rt, ctx, 0x088B8F38u, {tracked, owning});
        if (callf(rt, ctx, 0x088B5DA4u, {tracked}).v0 != 0u) {
            const u32 blocker = word(rt, tracked + 0x198u);
            if (blocker != 0u) {
                callf(rt, ctx, 0x088B5E68u, {frame.at(4u), tracked});
                const float near_y = float_at(rt, frame.at(8u));
                const float near_x = float_at(rt, frame.at(4u));
                const float base_x = float_at(rt, frame.at(0xCu));
                const float base_y = float_at(rt, frame.at(0x10u));
                const float rel_x = near_x - base_x;
                const float rel_y = -near_y - base_y;
                const float distance2 = psp_mul(rel_x, rel_x) + psp_mul(rel_y, rel_y);
                const float turn = callf(rt, ctx, 0x08B4A430u, {}, {-rel_x, rel_y}).f0;
                put_float(rt, frame.at(0u), turn);
                const float bearing = callf(rt, ctx, 0x0893C60Cu, {frame.at(0u), owning + 0x10u}).f0;
                if (distance2 <= 16.0f || 0.17453292f <= std::fabs(bearing)) {
                    moved = 0u;
                } else if (!(distance2 <= psp_mul(reach, reach)) && !(reach <= 0.0f)) {
                    // 0x088C0264: outside the reach; blocker 1 only reacts inside 40000.
                    if (blocker != 1u || distance2 < 40000.0f) {
                        const float factor = reach / callf(rt, ctx, 0x08B49D7Cu, {}, {distance2}).f0;
                        f21 = psp_mul(rel_y, factor);
                        f20 = psp_mul(rel_x, factor);
                        moved = 1u;
                    } else {
                        moved = 0u;
                    }
                } else {
                    // 0x088C02AC: inside the reach, or standing still; the numerator is the reach capped at 10
                    // (bc1fl keeps f26 = 10 only when 10 < reach) and the vector only turns when the squared
                    // distance is above 4.
                    if (blocker == 1u || !(4.0f < distance2)) {
                        moved = 0u;
                    } else {
                        const float numerator = 10.0f < reach ? 10.0f : reach;
                        const float factor = numerator / callf(rt, ctx, 0x08B49D7Cu, {}, {distance2}).f0;
                        f21 = psp_mul(rel_y, factor);
                        f20 = psp_mul(rel_x, factor);
                        moved = 1u;
                    }
                }
            } else {
                moved = 0u;
            }
        } else {
            moved = 0u;
        }
        // 0x088C0300: the axis kind decides whether the move survives.
        const s32 kind = signed_byte(rt, inner + 0x96u);
        if ((((static_cast<u32>(kind) - 1u) & 0xFFu) < 2u) || kind == 5) {
            moved = 0u;
            result = 0u;
        } else {
            result = moved;
        }
    }

    // 0x088C0348: the steering angle from the level byte at +0xA3 (0 below 120, else (level - 120) / 60).
    const u32 level = byte_u(rt, inner + 0xA3u);
    float steer = 0.0f;
    if (level >= 0x78u) steer = static_cast<float>(static_cast<s32>(level - 0x78u)) / 60.0f;
    if ((axis_half & 1u) != 0u && !(0.4f <= steer)) steer = 0.4f;

    // 0x088C03B8: the path-lock at +0x90 is cleared first (the store sits in the delay slot of the moved test,
    // so it happens on the not-moving path too); only a moving object with steer > 0 and +0x51 == -1 skips it.
    // The clear sits in the delay slots of branch-likely instructions (0x088C03BC, 0x088C03C4, 0x088C05D4, 0x088C03E4), so it only
    // runs when the call at 0x088C03F0 is skipped.
    if (signed_byte(rt, holder + 3u) != 0 && moved == 0u && !(steer <= 0.0f) &&
        signed_byte(rt, inner + 0x51u) == -1) {
        callf(rt, ctx, 0x088BC574u, {self, point, position}, {steer});  // f12 = steer (the callee keeps it in f24)
    } else {
        put(rt, inner + 0x90u, 0u);
    }

    // 0x088C03F8: the followed object's flags pick the reaction; the turn-back rate at +0x7C drives it. The
    // reaction call only happens on the "not reacting" gate (followed +9 set, +0xF and +0x6D clear) with no move.
    const u32 followed = word(rt, self + 0x14u);
    const bool steady = byte_u(rt, followed + 9u) != 0u && byte_u(rt, inner + 0xFu) == 0u &&
                        byte_u(rt, inner + 0x6Du) == 0u;
    if (moved != 0u) {
        // 0x088C0444: wind the turn-back rate down and pull the position back toward the last offsets.
        float rate = float_at(rt, inner + 0x7Cu);
        if (rate < 0.0f) {
            put_float(rt, inner + 0x7Cu, rate + 1.0f);
        } else if (0.0f < rate) {
            const float stepped = rate - float_at(rt, holder + 0x4F4u);
            put_float(rt, inner + 0x7Cu, stepped <= 0.0f ? 0.01f : stepped);
        } else {
            put_float(rt, inner + 0x7Cu, 1.0f);
        }
        put_float(rt, inner + 0x80u, f20);
        put_float(rt, inner + 0x84u, f21);
        const float blend = float_at(rt, inner + 0x7Cu);
        const float px = float_at(rt, position);
        const float py = float_at(rt, position + 4u);
        put_float(rt, position, psp_mul(px - f20, blend) + f20);
        put_float(rt, position + 4u, psp_mul(py - f21, blend) + f21);
    } else {
        if (steady) callf(rt, ctx, 0x088BF3BCu, {self, point, position});
        // 0x088C04F0: the turn-back rate climbs back; a positive rate re-asks the object at +0x1C.
        const float rate = float_at(rt, inner + 0x7Cu);
        if (0.0f < rate) {
            put_float(rt, inner + 0x7Cu, -(1.0f - rate));  // 0x088C050C: sub.s then neg.s (a rate of 1.0 stores -0.0)
            const u32 answer_at = callf(rt, ctx, 0x088DF13Cu, {word(rt, self + 0xCu), word(rt, self + 0x10u)}).v0;
            const u32 source = word(rt, self + 8u);
            const float f12 = float_at(rt, answer_at);
            const float f13 = float_at(rt, source + 0x10u);
            const float f14 = float_at(rt, source + 0x14u);
            const u32 answer =
                callf(rt, ctx, 0x088BBED4u, {word(rt, self + 0x1Cu), 0u}, {f12, f13, f14}).v0;
            if (answer != byte_u(rt, inner + 0x10u)) callf(rt, ctx, 0x088BF978u, {answer, 0u, self});
        } else if (rate < 0.0f) {
            // 0x088C0564: a negative rate rises toward zero and pushes the position away from the offsets.
            const float stepped = rate + float_at(rt, holder + 0x4F4u);
            // 0x088C0594: the stepped value is stored first, and 0x088C0598 overwrites it with 0 only when it went above 0.
            put_float(rt, inner + 0x7Cu, 0.0f < stepped ? 0.0f : stepped);
            const float saved_x = float_at(rt, inner + 0x80u);
            const float saved_y = float_at(rt, inner + 0x84u);
            const float back = -float_at(rt, inner + 0x7Cu);
            const float px = float_at(rt, position);
            const float py = float_at(rt, position + 4u);
            put_float(rt, position + 4u, psp_mul(back, saved_y - py) + py);
            put_float(rt, position, psp_mul(back, saved_x - px) + px);
        }
    }

    // 0x088C0608: the kept position plus the source point is what the next frame reads back.
    put_float(rt, inner + 0x3Cu, float_at(rt, point) + float_at(rt, position));
    put_float(rt, inner + 0x40u, float_at(rt, point + 4u) + float_at(rt, position + 4u));
    ctx.gpr[2] = result;
}

} // namespace
} // namespace big_088BFE70
} // namespace gt::game

#define BIG088BFE70(address, name, kind) GT_DECOMP(address, gt::game::big_088BFE70::name, gt::ReturnKind::kind)
BIG088BFE70(0x088BFE70u, func_088BFE70, Word);
