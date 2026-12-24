// Structured rewrites of functions from 0894106C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0894106C_r337 {

using namespace gt::game::structured;

// a0 = n, a1 = halfword samples in[0..n], a2 = output A, a3 = output B. Smooths and bounds the polyline: ends scaled by
// 13/16 and 19/16, inner values blended by 3/5 and 2/5, then A lowered to and B raised to the samples in[1..n].
void func_08949730(Runtime &rt, AllegrexContext &ctx) {
    const u32 n = argument(ctx, 0);
    const u32 in = argument(ctx, 1);
    const u32 a_out = argument(ctx, 2);
    const u32 b_out = argument(ctx, 3);
    const s32 first_sample = s16_at(rt, in);
    const s32 second_sample = s16_at(rt, in + 2u);
    put16(rt, b_out + 2u, static_cast<u32>((second_sample * 19) / 16));

    if (signed_of(n) >= 2) {
        u32 sample_ptr = in;
        u32 a_ptr = a_out;
        u32 b_ptr = b_out;
        for (u32 k = 1u; k != n; ++k) {
            const s32 first = s16_at(rt, sample_ptr + 2u);
            const s32 second = s16_at(rt, sample_ptr + 4u);
            put16(rt, a_ptr + 2u, static_cast<u32>((first * 3 + second * 2) / 5));
            sample_ptr += 2u;
            put16(rt, b_ptr + 4u, static_cast<u32>((first * 2 + second * 3) / 5));
            a_ptr += 2u;
            b_ptr += 2u;
        }
    }

    put16(rt, a_out + n * 2u, static_cast<u32>((s16_at(rt, in + n * 2u) * 13) / 16));

    if (signed_of(n) > 0) {
        u32 sample_ptr = in;
        u32 a_ptr = a_out;
        u32 b_ptr = b_out;
        for (u32 k = 1u; k <= n; ++k) {
            const s32 sample = s16_at(rt, sample_ptr + 2u);
            if (sample < s16_at(rt, a_ptr + 2u)) put16(rt, a_ptr + 2u, static_cast<u32>(sample));
            if (s16_at(rt, b_ptr + 2u) < sample) put16(rt, b_ptr + 2u, static_cast<u32>(sample));
            sample_ptr += 2u;
            a_ptr += 2u;
            b_ptr += 2u;
        }
    }

    put16(rt, a_out, static_cast<u32>((first_sample * 13) / 16));
    put16(rt, b_out, static_cast<u32>((first_sample * 19) / 16));
    give(ctx, signed_of(first_sample * 19) < 0 ? 1u : 0u);  // the `slti $v0, $v0, 0` left in v0
}

} // namespace st_0894106C_r337
} // namespace gt::game

GT_DECOMP(0x08949730u, gt::game::st_0894106C_r337::func_08949730, gt::ReturnKind::Word);
