// Structured rewrites of functions from 08AF3870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF3870 {

using namespace gt::game::structured;

namespace {

static void copy_vector_r301(Runtime &rt, u32 to, u32 from) {
    put(rt, to, word(rt, from));
    put(rt, to + 4u, word(rt, from + 4u));
    put(rt, to + 8u, word(rt, from + 8u));
}

static void copy_column_r301(Runtime &rt, u32 to, u32 from) {
    put_float(rt, to, float_at(rt, from));
    put_float(rt, to + 4u, float_at(rt, from + 0x10u));
    put_float(rt, to + 8u, float_at(rt, from + 0x20u));
}

static void look_at_r301(Runtime &rt, AllegrexContext &ctx, u32 view, u32 eye, u32 centre, u32 up, u32 stack) {
    const float up_z = float_at(rt, up + 8u);
    const float eye_x = float_at(rt, eye);
    const float eye_y = float_at(rt, eye + 4u);
    const float eye_z = float_at(rt, eye + 8u);
    const float centre_x = float_at(rt, centre);
    const float centre_y = float_at(rt, centre + 4u);
    const float centre_z = float_at(rt, centre + 8u);
    const float up_x = float_at(rt, up);
    const float up_y = float_at(rt, up + 4u);
    call(rt, ctx, 0x08B509ECu, {view}, {centre_x, centre_y, centre_z, eye_x, eye_y, eye_z, up_x, up_y, up_z});
    put_float(rt, stack, up_z);
}

} // namespace

// Fills the result (a0): 0x08AF56D8(sp, source + 0x40, offsets + 0xC, source[+0xC]) gives four floats copied to
// +0..+0xC; the three floats at offsets go to +0x10..+0x18 and the byte at +0x1C is cleared.
void func_08AF5CE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 offsets = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08AF56D8u, {frame.at(0u), source + 0x40u, offsets + 0xCu, u8_at(rt, source + 0xCu)});
    const float w = float_at(rt, frame.at(0u));
    const float x = float_at(rt, frame.at(4u));
    const float y = float_at(rt, frame.at(8u));
    const float z = float_at(rt, frame.at(0xCu));
    put_float(rt, result, w);
    put_float(rt, result + 4u, x);
    put_float(rt, result + 8u, y);
    put_float(rt, result + 0xCu, z);
    const float first = float_at(rt, offsets);
    put_float(rt, result + 0x10u, first);
    const float second = float_at(rt, offsets + 4u);
    put_float(rt, result + 0x14u, second);
    const float third = float_at(rt, offsets + 8u);
    put8(rt, result + 0x1Cu, 0u);
    put_float(rt, result + 0x18u, third);
}

// (self, mode, a2, a3): object = 0x08B0A5F0(self, mode ^ 2); when non-null, answers its virtual +0xF0(object, mode == 2 ? a2 : -1, a3)
// (also left in v1), else 0.
void func_08B0A6E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 1) ^ 2u;
    const u32 third = argument(ctx, 3);
    const u32 middle = mode == 0u ? argument(ctx, 2) : 0xFFFFFFFFu;
    u32 answer = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B0A5F0u, {argument(ctx, 0), mode});
        if (object != 0u) answer = call_virtual(rt, ctx, object, 0xF0u, {object, middle, third});
    }
    give_pair(ctx, answer, answer);
}

} // namespace st_08AF3870
} // namespace gt::game

GT_DECOMP(0x08AF5CE4u, gt::game::st_08AF3870::func_08AF5CE4, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A6E0u, gt::game::st_08AF3870::func_08B0A6E0, gt::ReturnKind::Word);
