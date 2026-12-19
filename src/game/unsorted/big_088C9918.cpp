// 0x088C9918 (a0 ignored, a1 = four vertices, a2 = flag): a screen-space sprite quad, written from tools.disasm. The
// vertices (a1, 0x10 bytes each, w forced to 1.0) go through 0x08B5A668 twice into the frame (the second result's word
// +0x18 is the alpha source), 0x60 bytes of display-list space come from 0x08B550E0, 0x08B5A7F0 projects the four
// points into the frame at +0x20, and four 0x18-byte vertices (u, v, colour, x, y, z) are written there before the list
// is submitted through 0x08B569A0, 0x08B56510, 0x08B555F8, 0x08B556A0, 0x08B55588 and 0x08B56940.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088C9918 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// The vertex colour: alpha from the frame's raw value (raw / 12 clamped to 0..1, times 255; a raw value at or over 12,
// or NaN, gives 255), in the top byte of 0x00FFFFFF; a value that does not fit a byte gives 0xFFFFFFFF.
u32 sprite_colour(float raw, float limit) {
    float value = 255.0f;
    if (raw < limit) {
        const float unit = raw / limit;
        if (unit < 0.0f) {
            value = 0.0f;
        } else if (!(1.0f < unit)) {
            value = psp_mul(unit, 255.0f);
        }
    }
    u32 bits;
    if (value >= 2147483648.0f) {
        bits = static_cast<u32>(trunc_w_s(value - 2147483648.0f)) | 0x80000000u;
    } else {
        bits = static_cast<u32>(trunc_w_s(value));
    }
    return bits < 0x100u ? (bits << 24) | 0x00FFFFFFu : 0xFFFFFFFFu;
}

// 0x088C9918 (a0 ignored, a1 = four vertices, a2 = flag): the same with alpha from raw / 12 and the second variant when a2 is zero.
// Written out apart from sprite_quad: the original stores the vertex colour of the first vertex once and in its own order.
void func_088C9918(Runtime &rt, AllegrexContext &ctx) {
    const u32 vertices = ctx.gpr[5];
    const u32 flag = ctx.gpr[6];
    GuestFrame frame(ctx, 0x90u);
    const u32 base = frame.at(0u);
    const u32 projected = frame.at(0x20u);
    put_float(rt, vertices + 0xCu, 1.0f);
    call(rt, ctx, 0x08B5A668u, {0u, base, vertices, 0u, 0u});
    call(rt, ctx, 0x08B5A668u, {1u, frame.at(0x10u), base, 0u, 0u});
    const u32 colour = sprite_colour(float_at(rt, frame.at(0x18u)), 12.0f);
    const u32 out = call(rt, ctx, 0x08B550E0u, {0x60u});
    call(rt, ctx, 0x08B56A00u, {0u});
    ctx.gpr[2] = 0xFFFFFFFFu;  // what the original's short delay loop leaves
    for (u32 index = 0u; index != 4u; ++index) {
        put_float(rt, vertices + index * 0x10u + 0xCu, 1.0f);
        call(rt, ctx, 0x08B5A7F0u, {projected + index * 0x10u, vertices + index * 0x10u});
    }

    // Four 0x18-byte vertices (u, v, colour, x, y, z). Loads and stores keep the original's order: `out` may alias them.
    const u32 second = out + 0x18u;
    const u32 third = out + 0x30u;
    const u32 fourth = out + 0x48u;
    const auto point = [&](u32 offset) { return word(rt, frame.at(offset)); };
    // x, y, z of one vertex; `between` is the store the original places between the z load and the z store.
    const auto position = [&](u32 vertex, u32 source, auto between) {
        put(rt, vertex + 0xCu, point(source));
        put(rt, vertex + 0x10u, point(source + 4u));
        const u32 z = point(source + 8u);
        between();
        put(rt, vertex + 0x14u, z);
    };
    put(rt, out + 8u, colour);
    if (flag != 0u) {
        put_float(rt, out, 1.0f);
        put_float(rt, out + 4u, 1.0f);
        position(out, 0x20u, [&] { put(rt, out + 0x18u, 0u); });
        put_float(rt, second + 4u, 1.0f);
        put(rt, second + 8u, colour);
        position(second, 0x30u, [&] { put_float(rt, out + 0x30u, 1.0f); });
        put(rt, third + 4u, 0u);
        put(rt, third + 8u, colour);
        position(third, 0x50u, [&] { put(rt, fourth + 8u, colour); });
        put(rt, out + 0x48u, 0u);
    } else {
        put(rt, out, 0u);
        put_float(rt, out + 4u, 1.0f);
        position(out, 0x20u, [&] { put_float(rt, out + 0x18u, 1.0f); });
        put_float(rt, second + 4u, 1.0f);
        put(rt, second + 8u, colour);
        position(second, 0x30u, [&] { put(rt, out + 0x30u, 0u); });
        put(rt, third + 4u, 0u);
        put(rt, third + 8u, colour);
        position(third, 0x50u, [&] { put_float(rt, out + 0x48u, 1.0f); });
        put(rt, fourth + 8u, colour);
    }
    put(rt, fourth + 4u, 0u);
    position(fourth, 0x40u, [] {});

    // 0x08B56510 (9B9C) and 0x08B56940 (9BD4) have a `nop` delay slot and the original never sets a0 for either: the
    // callee starts with the a0 the previous one left, so the draft passes no a0 and leaves the register alone.
    call(rt, ctx, 0x08B569A0u, {fourth});
    call(rt, ctx, 0x08B56510u);
    call(rt, ctx, 0x08B555F8u, {out});
    call(rt, ctx, 0x08B556A0u, {0u, 0u, 0x103u, 0u, 3u, 0x103u});
    call(rt, ctx, 0x08B55588u, {4u, 4u});
    // The last call is the function's exit: its v1 and f0 are the function's v1 and f0 too (the original's `jal` leaves them).
    call_floats(rt, ctx, 0x08B56940u, {}, {});
}

} // namespace
} // namespace big_088C9918
} // namespace gt::game

GT_DECOMP(0x088C9918u, gt::game::big_088C9918::func_088C9918, gt::ReturnKind::Word);
