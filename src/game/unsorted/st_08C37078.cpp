// Structured rewrites of functions from 08C37078 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C37078 {

using namespace gt::game::structured;

namespace {

// Calls 0x08AA2920/0x08AA29A8-style `first` on argument 4, then the member function (+0x14, +0x18) of the object on
// *argument 2, and tail calls the member function (+0x1C, +0x20) of what that returns, passing on the first result.
static void member_chain_tail_r519(Runtime &rt, AllegrexContext &ctx, u32 first) {
    const u32 object = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    u32 self = 0u;
    u32 target = 0u;
    u32 value = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        value = call(rt, ctx, first, {argument(ctx, 4), argument(ctx, 1), holder, argument(ctx, 3)});
        const u32 adjust = word(rt, object + 0x18u);
        const u32 base = word(rt, holder);
        const u32 function = word(rt, object + 0x14u);
        const u32 receiver = base + static_cast<u32>(signed_of(adjust) >> 1);
        u32 method = function;
        if ((adjust & 1u) != 0u) {
            const u32 entry = word(rt, receiver) + function;
            give(ctx, entry);
            method = word(rt, entry);
        }
        const u32 result = call(rt, ctx, method, {receiver, adjust, function, method});

        const u32 next_adjust = word(rt, object + 0x20u);
        self = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        if ((next_adjust & 1u) != 0u) {
            const u32 offset = word(rt, object + 0x1Cu);
            const u32 entry = word(rt, self) + offset;
            give(ctx, entry);
            target = word(rt, entry);
        } else {
            give(ctx, 0u);
            target = word(rt, object + 0x1Cu);
        }
    }
    tail_call(ctx, target, {self, value});
}

// One component of `vector * matrix` for a 3x3 float matrix with rows at +0, +0xC and +0x18.
static float transformed_axis_r519(Runtime &rt, u32 matrix, u32 axis, float x, float y, float z) {
    const u32 column = matrix + axis * 4u;
    float sum = psp_mul(x, float_at(rt, column)) + 0.0f;  // the + 0 turns -0 into +0
    sum = sum + psp_mul(y, float_at(rt, column + 0xCu));
    return sum + psp_mul(z, float_at(rt, column + 0x18u));
}

} // namespace

// Chains two member functions of the object (+0x14/+0x18 on *a2, then +0x1C/+0x20 on its result), builds a temporary
// from the value with 0x08BF3BD0, assigns it to a1 and destroys it. a0 = object, a1 = destination, a2 = holder.
void func_08C37078(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 adjust = word(rt, object + 0x18u);
    const u32 base = word(rt, holder);
    const u32 function = word(rt, object + 0x14u);
    const u32 receiver = base + static_cast<u32>(signed_of(adjust) >> 1);
    u32 method = function;
    if ((adjust & 1u) != 0u) method = word(rt, word(rt, receiver) + function);
    const u32 result = call_pointer(rt, ctx, method, {receiver, function, base, adjust});

    const u32 next_adjust = word(rt, object + 0x20u);
    const u32 self = result + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_method = 0u;
    if ((next_adjust & 1u) != 0u) {
        const u32 offset = word(rt, object + 0x1Cu);
        next_method = word(rt, word(rt, self) + offset);
    } else {
        next_method = word(rt, object + 0x1Cu);
    }
    const u32 value = call_pointer(rt, ctx, next_method, {self, result});

    const u32 temporary = frame.at(0u);
    call(rt, ctx, 0x08BF3BD0u, {temporary, value});
    if (destination != temporary) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, temporary)});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
}

// Member function chain of the object a0 on *a2, ending in a tail call that receives what 0x08AA2920(t0) returned.
void func_08C38290(Runtime &rt, AllegrexContext &ctx) {
    member_chain_tail_r519(rt, ctx, 0x08AA2920u);
}

// Member function chain of the object a0 on *a2, ending in a tail call that receives what 0x08AA29A8(t0) returned.
void func_08C38400(Runtime &rt, AllegrexContext &ctx) {
    member_chain_tail_r519(rt, ctx, 0x08AA29A8u);
}

// out (a0) = in (a2) * matrix (a1), 3x3 floats. In place it computes all three first and returns the bits of out.x.
void func_08C468E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 matrix = argument(ctx, 1);
    const u32 in = argument(ctx, 2);
    if (out == in) {
        const float x = float_at(rt, out);
        const float y = float_at(rt, out + 4u);
        const float z = float_at(rt, out + 8u);
        const float new_x = transformed_axis_r519(rt, matrix, 0u, x, y, z);
        const float new_y = transformed_axis_r519(rt, matrix, 1u, x, y, z);
        const float new_z = transformed_axis_r519(rt, matrix, 2u, x, y, z);
        put_float(rt, out, new_x);
        put_float(rt, out + 8u, new_z);
        put_float(rt, out + 4u, new_y);
        give(ctx, bits_of(new_x));
        return;
    }
    for (u32 axis = 0u; axis < 3u; ++axis) {
        const float x = float_at(rt, in);
        const float y = float_at(rt, in + 4u);
        const float z = float_at(rt, in + 8u);
        put_float(rt, out + axis * 4u, transformed_axis_r519(rt, matrix, axis, x, y, z));
    }
}

} // namespace st_08C37078
} // namespace gt::game

GT_DECOMP(0x08C37078u, gt::game::st_08C37078::func_08C37078, gt::ReturnKind::Word);
GT_DECOMP(0x08C38290u, gt::game::st_08C37078::func_08C38290, gt::ReturnKind::Word);
GT_DECOMP(0x08C38400u, gt::game::st_08C37078::func_08C38400, gt::ReturnKind::Word);
GT_DECOMP(0x08C468E4u, gt::game::st_08C37078::func_08C468E4, gt::ReturnKind::Word);
