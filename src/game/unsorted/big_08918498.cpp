// 0x08918498: from the equivalence fuzzer's draft, re-read against the asm and verified with synthetic cases (see the commit).
//
// a0 = a table of cameras (the pointer for index a1 is the word at a0 + 8 + 4 * a1), a2 = a world position (three floats),
// a3 = the output (two floats). The position goes through the camera's view matrix (0x08927A88 + 0x08B4A774) and its
// projection (0x08928D74 + 0x08B4A774) and, in front of the camera (clip z >= 0), lands in the 0..1 screen square at
// a3; behind it a3 gets zeros and v0 is 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08918498 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call that sets the argument registers on the caller too, as the original's `addu $aN` do, and keeps v0.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

void func_08918498(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 position = ctx.gpr[6];
    const u32 out = ctx.gpr[7];
    // s0-s3 and f20-f23 are callee-saved: the body uses them and the caller's values come back.
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    const u32 saved_s3 = ctx.gpr[19];
    const float saved_f20 = ctx.fpr[20];
    const float saved_f21 = ctx.fpr[21];
    const float saved_f22 = ctx.fpr[22];
    const float saved_f23 = ctx.fpr[23];
    {
        GuestFrame frame(ctx, 0xD0u);
        const u32 clip = frame.at(0u);
        const u32 view = frame.at(0x10u);
        const u32 projection = frame.at(0x20u);
        const u32 matrix = frame.at(0x60u);
        put_float(rt, frame.at(0xCCu), saved_f23);
        put_float(rt, frame.at(0xC8u), saved_f22);
        put_float(rt, frame.at(0xC4u), saved_f21);
        put_float(rt, frame.at(0xC0u), saved_f20);
        put(rt, frame.at(0xA0u), saved_s0);
        put(rt, frame.at(0xA4u), saved_s1);
        put(rt, frame.at(0xA8u), saved_s2);
        put(rt, frame.at(0xACu), saved_s3);
        put(rt, frame.at(0xB0u), ctx.gpr[31]);

        const u32 camera = word(rt, self + (index << 2) + 8u);
        ctx.gpr[19] = out;
        ctx.gpr[17] = camera;
        ctx.gpr[16] = matrix;
        ctx.gpr[18] = view;
        const float z = float_at(rt, position + 8u);
        const float x = float_at(rt, position);
        const float y = float_at(rt, position + 4u);
        ctx.fpr[22] = z;
        ctx.fpr[20] = x;
        ctx.fpr[21] = y;
        call_set(rt, ctx, 0x08927A88u, {matrix, camera});
        put_float(rt, clip + 0x0Cu, 1.0f);
        put_float(rt, clip, x);
        put_float(rt, clip + 4u, y);
        put_float(rt, clip + 8u, z);
        ctx.fpr[0] = 1.0f;
        call_set(rt, ctx, 0x08B4A774u, {view, matrix, clip});

        ctx.fpr[20] = float_at(rt, view);
        ctx.fpr[21] = float_at(rt, view + 4u);
        ctx.fpr[22] = float_at(rt, view + 8u);
        ctx.fpr[23] = float_at(rt, view + 0x0Cu);
        ctx.gpr[16] = projection;
        call_set(rt, ctx, 0x08928D74u, {projection, camera});
        put_float(rt, view, ctx.fpr[20]);
        put_float(rt, view + 4u, ctx.fpr[21]);
        put_float(rt, view + 8u, ctx.fpr[22]);
        put_float(rt, view + 0x0Cu, ctx.fpr[23]);
        call_set(rt, ctx, 0x08B4A774u, {clip, projection, view});

        const float depth = float_at(rt, clip + 8u);
        const float w = float_at(rt, clip + 0x0Cu);
        float screen_x = float_at(rt, clip);
        float screen_y = float_at(rt, clip + 4u);
        u32 visible = 0u;
        if (depth < 0.0f) {
            put_float(rt, out + 4u, 0.0f);
            put_float(rt, out, 0.0f);
        } else {
            screen_x = psp_mul(screen_x / w, 0.5f) + 0.5f;
            screen_y = 0.5f - psp_mul(screen_y / w, 0.5f);
            visible = 1u;
            put_float(rt, out, screen_x);
            put_float(rt, out + 4u, screen_y);
        }
        ctx.fpr[0] = screen_x;
        ctx.gpr[2] = visible;
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[18] = saved_s2;
    ctx.gpr[19] = saved_s3;
    ctx.fpr[20] = saved_f20;
    ctx.fpr[21] = saved_f21;
    ctx.fpr[22] = saved_f22;
    ctx.fpr[23] = saved_f23;
}

} // namespace
} // namespace big_08918498
} // namespace gt::game

GT_DECOMP(0x08918498u, gt::game::big_08918498::func_08918498, gt::ReturnKind::Word);
