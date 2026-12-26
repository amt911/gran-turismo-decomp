// Structured rewrites of functions from 0894106C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = n, a1 = halfword samples in[0..n], a2 = output A, a3 = output B. Smooths and bounds the polyline: ends scaled by
// 13/16 and 19/16, inner values blended by 3/5 and 2/5, then A lowered to and B raised to the samples in[1..n].
GT_FUNCTION(0x08949730u, func_08949730, Word, (Game &game, u32 n, u32 in, u32 a_out, u32 b_out)) {
    const s32 first_sample = s16_at(game, in);
    const s32 second_sample = s16_at(game, in + 2u);
    put16(game, b_out + 2u, static_cast<u32>((second_sample * 19) / 16));

    if (signed_of(n) >= 2) {
        u32 sample_ptr = in;
        u32 a_ptr = a_out;
        u32 b_ptr = b_out;
        for (u32 k = 1u; k != n; ++k) {
            const s32 first = s16_at(game, sample_ptr + 2u);
            const s32 second = s16_at(game, sample_ptr + 4u);
            put16(game, a_ptr + 2u, static_cast<u32>((first * 3 + second * 2) / 5));
            sample_ptr += 2u;
            put16(game, b_ptr + 4u, static_cast<u32>((first * 2 + second * 3) / 5));
            a_ptr += 2u;
            b_ptr += 2u;
        }
    }

    put16(game, a_out + n * 2u, static_cast<u32>((s16_at(game, in + n * 2u) * 13) / 16));

    if (signed_of(n) > 0) {
        u32 sample_ptr = in;
        u32 a_ptr = a_out;
        u32 b_ptr = b_out;
        for (u32 k = 1u; k <= n; ++k) {
            const s32 sample = s16_at(game, sample_ptr + 2u);
            if (sample < s16_at(game, a_ptr + 2u)) put16(game, a_ptr + 2u, static_cast<u32>(sample));
            if (s16_at(game, b_ptr + 2u) < sample) put16(game, b_ptr + 2u, static_cast<u32>(sample));
            sample_ptr += 2u;
            a_ptr += 2u;
            b_ptr += 2u;
        }
    }

    put16(game, a_out, static_cast<u32>((first_sample * 13) / 16));
    put16(game, b_out, static_cast<u32>((first_sample * 19) / 16));
    return signed_of(first_sample * 19) < 0 ? 1u : 0u;  // the `slti $v0, $v0, 0` left in v0
}

} // namespace gt::game
