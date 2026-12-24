// Structured rewrites of functions from 089193B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089193B8_r2019 {

using namespace gt::game::structured;

// Plays the replay camera `self` (a0) along its current shot for the car `car` (a1); a negative `cut` (a3) with no timer
// restarts the chase camera, otherwise the shot's curves give position, target, angles, field of view, far plane, lens and
// the view matrix at self+0x10 (flags go to self+0x410).
void func_089193B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 car = argument(ctx, 1);
    const u32 cut = argument(ctx, 3);
    GuestFrame frame(ctx, 0x160u);
    const Saved saved(rt, ctx, frame,
                      {{16u, 0x110u}, {17u, 0x114u}, {18u, 0x118u}, {19u, 0x11Cu}, {20u, 0x120u}, {21u, 0x124u}, {22u, 0x128u},
                       {23u, 0x12Cu}, {30u, 0x130u}, {31u, 0x134u}});
    for (u32 k = 0u; k < 7u; ++k) put_float(rt, frame.at(0x140u + k * 4u), float_argument(ctx, 8u + k));  // f20-f26
    constexpr float kPi = std::bit_cast<float>(0x40490FDBu);
    constexpr float kTwoPi = std::bit_cast<float>(0x40C90FDBu);
    constexpr float kDegree = std::bit_cast<float>(0x3C8EFA35u);
    const u32 director = call(rt, ctx, 0x088DCD90u, {car, cut});
    u32 list = word(rt, self + 0x400u);
    for (u32 offset = 0x64u; offset <= 0x70u; offset += 4u) put(rt, frame.at(offset), 0u);
    for (u32 offset = 0x84u; offset <= 0xA0u; offset += 4u) put(rt, frame.at(offset), 0u);
    give(ctx, list);
    u32 shot = 0u;
    if (list != 0u) {
        const u32 timer = word(rt, self + 0x1FCu);
        if (timer == 0u) {
            if (signed_of(cut) < 0) {
                const u32 chase = word(rt, self + 0x204u);
                give(ctx, chase);
                put(rt, chase + 8u, car);
                put_float(rt, self + 0x208u, float_at(rt, self + 0x208u) + 0.2f);
                const float speed = call_float(rt, ctx, 0x088D2BC8u, {word(rt, car + 0x61Cu)}, {float_at(rt, self + 0x208u)});
                put_float(rt, self + 0x80u, 38.0f);
                put_float(rt, self + 0x208u, speed);
                call(rt, ctx, 0x0891A6A0u, {word(rt, self + 0x204u)}, {speed, 0.0f});
                call(rt, ctx, 0x0892632Cu, {word(rt, self + 0x204u), self + 0x10u});
                return;
            }
            list = 0u;  // no timer and no cut: handled as an empty shot list
        } else {
            const float now = float_at(rt, self + 0x40Cu) + float_at(rt, timer + 0x14u);
            put_float(rt, frame.at(0u), now);
            shot = call(rt, ctx, 0x08918C84u, {self, timer}, {now});
            put_float(rt, self + 0x40Cu, float_at(rt, self + 0x40Cu) + 0.5f);
            const u32 span = word(rt, self + 0x1FCu);
            list = word(rt, self + 0x400u);
            give(ctx, list);
            if (float_at(rt, span + 0x18u) - float_at(rt, span + 0x14u) < float_at(rt, self + 0x40Cu)) {
                put(rt, self + 0x40Cu, 0u);
            }
        }
    }
    if (list == 0u) {
        if (director == 0u) return;
        const u32 automatic = word(rt, self + 0x1F8u);
        give(ctx, automatic);
        if (automatic == 0u) return;
        shot = call(rt, ctx, 0x089190BCu, {self, car, cut, frame.at(0u)});
    }
    if (shot == 0u) {
        put8(rt, self + 0xCCu, 0u);
        return;
    }
    const u32 previous = word(rt, self + 0x200u);
    give(ctx, previous);
    put(rt, frame.at(0x104u), 0u);
    put(rt, frame.at(0x100u), 0u);
    if (shot != previous) {
        put(rt, self + 0x200u, shot);
        call(rt, ctx, 0x08918BB8u, {self});
        put8(rt, self + 0xC0u, 1u);
        give(ctx, 1u);
        const u32 generator = call(rt, ctx, 0x08B1ED60u, {0x08CF28A8u});
        put_float(rt, self + 0x3F8u, call_float(rt, ctx, 0x08B1EFF8u, {generator}));
        put(rt, frame.at(0x104u), 1u);
        put(rt, frame.at(0x100u), 1u);
    }
    if (u8_at(rt, self + 0x3FCu) == 1u) {
        put8(rt, self + 0x3FCu, 0u);
        put(rt, frame.at(0x104u), 1u);
    }
    float t;
    const u32 timing = word(rt, shot) & 0x30u;
    if (timing == 0u) {
        t = (float_at(rt, frame.at(0u)) - float_at(rt, shot + 4u)) / (float_at(rt, shot + 8u) - float_at(rt, shot + 4u));
    } else if (timing == 0x10u) {
        t = psp_mul(static_cast<float>(signed_of(word(rt, self + 0x1F4u))) / float_at(rt, shot + 8u), 60.0f);
    } else {
        t = 0.0f;
    }
    put8(rt, self + 0x408u, 0u);
    if (t < 0.0f) put8(rt, self + 0x408u, 1u);
    if (1.0f < t) put8(rt, self + 0x408u, 1u);
    if (t < 0.0f) {
        t = 0.0f;
    } else if (1.0f < t) {
        t = 1.0f;
    }
    if (word(rt, frame.at(0x100u)) != 0u && 0.5f < t) {
        put(rt, frame.at(0x100u), 0u);
    }
    give(ctx, 1u);
    const auto curve = [&](u32 offset) {
        return call_float(rt, ctx, 0x08907A44u, {word(rt, shot + offset), u8_at(rt, 0x08CF212Cu)}, {t});
    };
    const float px = curve(0x34u);
    const float py = curve(0x38u);
    const float pz = curve(0x3Cu);
    put_float(rt, frame.at(0x6Cu), pz);
    put_float(rt, frame.at(0x64u), px);
    put_float(rt, frame.at(0x68u), py);
    put(rt, frame.at(0x70u), 0u);
    call(rt, ctx, 0x08918CDCu, {frame.at(0x54u), self, shot + 0x64u, 2u}, {t});
    for (u32 k = 0u; k < 16u; k += 4u) put(rt, frame.at(0x84u) + k, word(rt, frame.at(0x54u) + k));
    call(rt, ctx, 0x08918CDCu, {frame.at(0x44u), self, shot + 0x50u, 2u}, {t});
    for (u32 k = 0u; k < 16u; k += 4u) put(rt, frame.at(0x94u) + k, word(rt, frame.at(0x44u) + k));
    if (float_at(rt, frame.at(0x84u)) < 0.0f) put_float(rt, frame.at(0x84u), 0.0f);
    if (float_at(rt, frame.at(0x88u)) < 0.0f) put_float(rt, frame.at(0x88u), 0.0f);
    const float fov = curve(0x4Cu);
    const float fov_low = float_at(rt, shot + 0x5Cu);
    const float fov_high = float_at(rt, shot + 0x60u);
    const u32 springs[4] = {self + 0x31Cu, self + 0x348u, self + 0x374u, self + 0x3A0u};
    const u32 spring_values[4] = {frame.at(0x84u), frame.at(0x88u), frame.at(0x94u), frame.at(0x98u)};
    const u32 reset_springs = word(rt, frame.at(0x104u));
    give(ctx, reset_springs);
    if (reset_springs != 0u) {
        for (int k = 0; k < 4; ++k) call(rt, ctx, 0x08926384u, {springs[k]}, {float_at(rt, spring_values[k])});
    }
    for (int k = 0; k < 4; ++k) put_float(rt, spring_values[k], call_float(rt, ctx, 0x0892690Cu, {springs[k]}, {float_at(rt, spring_values[k])}));
    put_float(rt, self + 0x50u, float_at(rt, frame.at(0x64u)));
    put_float(rt, self + 0x54u, float_at(rt, frame.at(0x68u)));
    put_float(rt, self + 0x58u, float_at(rt, frame.at(0x6Cu)));
    put_float(rt, self + 0x5Cu, float_at(rt, frame.at(0x70u)));
    const u32 target = frame.at(0xA4u);
    const u32 mode = word(rt, shot);
    if (((mode & 0x200u) != 0u && word(rt, frame.at(0x100u)) != 0u) || (mode & 0xCu) == 0u) {
        give(ctx, mode & 0xCu);
        const float tx = curve(0x40u);
        const float ty = curve(0x44u);
        const float tz = curve(0x48u);
        put_float(rt, target + 8u, tz);
        put_float(rt, target, tx);
        put_float(rt, target + 4u, ty);
        put(rt, target + 0xCu, 0u);
    } else {
        const u32 own = call_virtual(rt, ctx, director, 0x38u, {director});
        put_float(rt, target, float_at(rt, own));
        put_float(rt, target + 4u, float_at(rt, own + 4u) + float_at(rt, 0x08CDDBB4u));
        put_float(rt, target + 8u, float_at(rt, own + 8u));
        put_float(rt, target + 0xCu, float_at(rt, own + 0xCu));
    }
    if ((word(rt, shot) & 0x400u) != 0u) put_float(rt, self + 0x3F8u, 1.0f);
    const u32 view = self + 0x10u;
    give(ctx, word(rt, shot) & 0x400u);
    call(rt, ctx, 0x08918D88u, {self, view, shot});
    const u32 offset_vector = frame.at(4u);
    for (u32 k = 0u; k < 16u; k += 4u) put(rt, offset_vector + k, word(rt, frame.at(0x64u) + k));
    put(rt, frame.at(0x10Cu), self + 0x64u);
    put(rt, frame.at(0x108u), self + 0x68u);
    give(ctx, self + 0x64u);
    call(rt, ctx, 0x08B4A8D4u, {offset_vector, offset_vector, target});
    put_float(rt, self + 0xA8u, std::sqrt(call_float(rt, ctx, 0x08B4A744u, {offset_vector})));
    const u32 look = frame.at(0x34u);
    for (u32 k = 0u; k < 16u; k += 4u) put(rt, look + k, word(rt, target + k));
    call(rt, ctx, 0x08B4A8D4u, {look, look, frame.at(0x64u)});
    const u32 direction = frame.at(0x74u);
    for (u32 k = 0u; k < 16u; k += 4u) put(rt, direction + k, word(rt, look + k));
    const float distance = std::sqrt(call_float(rt, ctx, 0x08B4A744u, {direction}));
    const float length = std::sqrt(call_float(rt, ctx, 0x08B4A744u, {direction}));
    call(rt, ctx, 0x08B4A6A0u, {direction}, {1.0f / length});
    put_float(rt, self + 0x60u, call_float(rt, ctx, 0x08B66E88u, {}, {float_at(rt, direction + 4u)}));
    put_float(rt, self + 0x64u, call_float(rt, ctx, 0x08B66FBCu, {}, {float_at(rt, direction), float_at(rt, direction + 8u)}) - kPi);
    const float sway = float_at(rt, self + 0x3F8u);
    call(rt, ctx, 0x08918CDCu, {frame.at(0x24u), self, shot + 0x6Cu, 1u}, {t});
    put_float(rt, self + 0x68u, psp_mul(sway, psp_mul(float_at(rt, frame.at(0x24u)), kDegree)));
    const float yaw = float_at(rt, self + 0x64u);
    if (kPi < yaw) {
        put_float(rt, self + 0x64u, yaw - kTwoPi);
    } else if (yaw < -kPi) {
        put_float(rt, self + 0x64u, yaw + kTwoPi);
    }
    if ((word(rt, shot) & 0x100u) != 0u) {
        give(ctx, 0x100u);
        const float half = call_float(rt, ctx, 0x08B65F0Cu, {}, {1.0f / ((distance + distance) / fov)});
        const float degrees = psp_mul(half + half, std::bit_cast<float>(0x42652EE1u));
        put_float(rt, self + 0x80u, degrees);
        if (degrees < fov_low) put_float(rt, self + 0x80u, fov_low);
        float clamped = float_at(rt, self + 0x80u);
        if (fov_high < clamped) {
            clamped = fov_high;
            put_float(rt, self + 0x80u, fov_high);
        }
        put_float(rt, self + 0x80u, call_float(rt, ctx, 0x08926140u, {}, {clamped}));
    } else {
        put_float(rt, self + 0x80u, fov);
    }
    if ((word(rt, shot) & 0xCu) != 0u) {
        const u32 angles[4] = {self + 0x20Cu, self + 0x268u, self + 0x2C4u, self + 0x2F0u};
        const u32 pitch_field = self + 0x60u;
        const u32 reset_angles = word(rt, frame.at(0x104u));
        give(ctx, reset_angles);
        if (reset_angles != 0u) {
            call(rt, ctx, 0x08926384u, {angles[0]}, {float_at(rt, pitch_field)});
            call(rt, ctx, 0x08926384u, {angles[1]}, {float_at(rt, word(rt, frame.at(0x10Cu)))});
            const u32 roll_field = word(rt, frame.at(0x108u));
            give(ctx, roll_field);
            call(rt, ctx, 0x08926384u, {angles[2]}, {float_at(rt, roll_field)});
            call(rt, ctx, 0x08926384u, {angles[3]}, {float_at(rt, self + 0x80u)});
        }
        put_float(rt, pitch_field, call_float(rt, ctx, 0x08926EA0u, {angles[0]}, {float_at(rt, pitch_field), float_at(rt, frame.at(0x84u))}));
        const float yaw_next = call_float(rt, ctx, 0x08926EA0u, {angles[1]},
                                          {float_at(rt, word(rt, frame.at(0x10Cu))), float_at(rt, frame.at(0x88u))});
        const u32 yaw_field = word(rt, frame.at(0x10Cu));
        give(ctx, yaw_field);
        put_float(rt, yaw_field, yaw_next);
        const float roll_next = call_float(rt, ctx, 0x0892690Cu, {angles[2]}, {float_at(rt, word(rt, frame.at(0x108u)))});
        const u32 roll_field = word(rt, frame.at(0x108u));
        give(ctx, roll_field);
        put_float(rt, roll_field, roll_next);
        put_float(rt, self + 0x80u, call_float(rt, ctx, 0x0892690Cu, {angles[3]}, {float_at(rt, self + 0x80u)}));
    }
    if ((word(rt, shot) & 0xCu) == 4u) {
        const float pitch = float_at(rt, self + 0x60u);
        give(ctx, 0x08CE0000u);
        const float lead = call_float(rt, ctx, 0x089260FCu, {self}, {pitch, psp_mul(float_at(rt, self + 0x80u), kDegree), float_at(rt, 0x08CDDBB0u)});
        put_float(rt, self + 0x60u, pitch + lead);
    }
    const float scale = float_at(rt, 0x08C8A88Cu);
    const float fov_now = float_at(rt, self + 0x80u);
    const u32 heading = word(rt, frame.at(0x10Cu));
    put_float(rt, heading, float_at(rt, heading) + psp_mul(psp_mul(psp_mul(float_at(rt, frame.at(0x94u)), fov_now), 0.5f), kDegree));
    put_float(rt, self + 0x60u, float_at(rt, self + 0x60u) - psp_mul(psp_mul(psp_mul(float_at(rt, frame.at(0x98u)), fov_now), 0.5f), kDegree));
    const float near_limit = float_at(rt, self + 0x414u);
    const float angle = psp_mul(float_at(rt, self + 0x80u), kDegree);
    give(ctx, 0x08C90000u);
    const float far = psp_mul(near_limit, scale) / call_float(rt, ctx, 0x08B66604u, {}, {angle});
    put_float(rt, self + 0x84u, far);
    if (far < near_limit) put_float(rt, self + 0x84u, near_limit);
    if (1000.0f < float_at(rt, self + 0x84u)) put_float(rt, self + 0x84u, 1000.0f);
    const float tangent = call_float(rt, ctx, 0x08B66604u, {}, {psp_mul(angle, 0.5f)});
    const float lens = psp_mul(float_at(rt, 0x08C8A888u) / (tangent + tangent), float_at(rt, 0x08C8A880u));
    put(rt, self + 0x8Cu, ctx.fpu_float_to_word(lens, 1u));
    give(ctx, 0x08C90000u);
    call(rt, ctx, 0x08B4E648u, {view});
    const u32 matrix = frame.at(0xC0u);
    for (u32 k = 0u; k < 0x40u; k += 4u) put(rt, matrix + k, 0u);
    put_float(rt, matrix + 0x30u, float_at(rt, self + 0x50u));
    put_float(rt, matrix + 0x34u, float_at(rt, self + 0x54u));
    put_float(rt, matrix + 0x38u, float_at(rt, self + 0x58u));
    put_float(rt, matrix, 1.0f);
    put_float(rt, matrix + 0x14u, 1.0f);
    put_float(rt, matrix + 0x28u, 1.0f);
    put_float(rt, matrix + 0x3Cu, 1.0f);
    call(rt, ctx, 0x08B4E9D4u, {view, matrix});
    const u32 yaw_source = word(rt, frame.at(0x10Cu));
    give(ctx, yaw_source);
    call(rt, ctx, 0x08B4F3B0u, {view}, {float_at(rt, yaw_source)});
    call(rt, ctx, 0x08B4F2E4u, {view}, {float_at(rt, self + 0x60u)});
    call(rt, ctx, 0x08B4F47Cu, {view}, {-float_at(rt, word(rt, frame.at(0x108u)))});
    put_float(rt, frame.at(0x20u), 1.0f);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    call(rt, ctx, 0x08B4A774u, {self + 0x1E4u, view, frame.at(0x14u)});
    const u32 flags = word(rt, 0x08C8A87Cu);
    put(rt, self + 0x410u, flags);
    if ((word(rt, shot) & 0x1000u) != 0u) put(rt, self + 0x410u, flags | 0x80u);
    give(ctx, flags | 0x80u);
}

} // namespace st_089193B8_r2019
} // namespace gt::game

GT_DECOMP(0x089193B8u, gt::game::st_089193B8_r2019::func_089193B8, gt::ReturnKind::Word);
