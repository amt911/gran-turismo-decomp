// Structured rewrites of functions from 08B644BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B644BC {

using namespace gt::game::structured;

// Allocates size (a0) bytes through guest::malloc, at least 1; while the allocation fails it calls the new-handler word at
// 0x08D721B4 when set (otherwise returns 0) and retries.
void func_08B644BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 size = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 count = size != 0u ? size : 1u;
    u32 block = call(rt, ctx, guest::malloc, {count});
    while (block == 0u) {
        const u32 handler = word(rt, 0x08D721B4u);
        if (handler == 0u) {
            give(ctx, 0u);
            return;
        }
        give(ctx, handler);
        call_pointer(rt, ctx, handler);
        block = call(rt, ctx, guest::malloc, {count});
    }
}

// log2 of the float x = f12: the exponent is split out of the bit pattern (a denormal is scaled by 0x08CB63FC and the
// exponent offset by -25) and 0x08B6AF7C gives the mantissa part; zero, negative and inf/NaN take the special paths.
void func_08B6B238(Runtime &rt, AllegrexContext &ctx) {
    const float x = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    u32 bits = bits_of(x);
    if ((bits & 0x7FFFFFFFu) == 0u) {
        give_float(ctx, float_at(rt, 0x08CB63F8u) / 0.0f);
        return;
    }
    if (static_cast<s32>(bits) < 0) {
        give_float(ctx, (x - x) / 0.0f);
        return;
    }
    if (static_cast<s32>(0x7F7FFFFFu) < static_cast<s32>(bits)) {
        give_float(ctx, x + x);
        return;
    }
    u32 adjust = 0u;
    if (static_cast<s32>(0x007FFFFFu) < static_cast<s32>(bits)) {
        const float scaled = x * float_at(rt, 0x08CB63FCu);
        bits = bits_of(scaled);
        adjust = 0xFFFFFFE7u;
    }
    u32 exponent = adjust + static_cast<u32>(static_cast<s32>(bits) >> 23);
    exponent -= 0x7Fu;
    const u32 underflow = exponent >> 31;
    const u32 mantissa_bits = (bits & 0x7FFFFFu) | ((0x7Fu - underflow) << 23);
    exponent += underflow;
    const float exponent_float = static_cast<float>(static_cast<s32>(exponent));
    give_float(ctx, float_of(exponent));
    const float mantissa = call_float(rt, ctx, 0x08B6AF7Cu, {}, {float_of(mantissa_bits), exponent_float});
    const float result = exponent_float * float_at(rt, 0x08CB6400u) + mantissa * float_at(rt, 0x08CB6404u) +
                         exponent_float * float_at(rt, 0x08CB6408u);
    give_float(ctx, result);
}

} // namespace st_08B644BC
} // namespace gt::game

GT_DECOMP(0x08B644BCu, gt::game::st_08B644BC::func_08B644BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B6B238u, gt::game::st_08B644BC::func_08B6B238, gt::ReturnKind::Float);
