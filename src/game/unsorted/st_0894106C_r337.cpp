// Structured rewrites of functions from 0894106C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = n, a1 = halfword samples in[0..n], a2 = output A, a3 = output B. Smooths and bounds the polyline: ends scaled by
// 13/16 and 19/16, inner values blended by 3/5 and 2/5, then A lowered to and B raised to the samples in[1..n].
GT_FUNCTION(0x08949730u, compute_gear_ratio_tuning_range, Word, (Game &game, u32 n, Ptr<s16> in, Ptr<s16> a_out, Ptr<s16> b_out)) {
    const s32 first_sample = *in;
    const s32 second_sample = in[1u];
    b_out[1u] = static_cast<u32>((second_sample * 19) / 16);

    if (signed_of(n) >= 2) {
        Ptr<s16> sample_ptr = in;
        Ptr<s16> a_ptr = a_out;
        Ptr<s16> b_ptr = b_out;
        for (u32 k = 1u; k != n; ++k) {
            const s32 first = sample_ptr[1u];
            const s32 second = sample_ptr[2u];
            a_ptr[1u] = static_cast<u32>((first * 3 + second * 2) / 5);
            ++sample_ptr;
            b_ptr[2u] = static_cast<u32>((first * 2 + second * 3) / 5);
            ++a_ptr;
            ++b_ptr;
        }
    }

    a_out[n] = static_cast<u32>((in[n] * 13) / 16);

    if (signed_of(n) > 0) {
        Ptr<s16> sample_ptr = in;
        Ptr<s16> a_ptr = a_out;
        Ptr<s16> b_ptr = b_out;
        for (u32 k = 1u; k <= n; ++k) {
            const s32 sample = sample_ptr[1u];
            if (sample < a_ptr[1u]) a_ptr[1u] = static_cast<u32>(sample);
            if (b_ptr[1u] < sample) b_ptr[1u] = static_cast<u32>(sample);
            ++sample_ptr;
            ++a_ptr;
            ++b_ptr;
        }
    }

    *a_out = static_cast<u32>((first_sample * 13) / 16);
    *b_out = static_cast<u32>((first_sample * 19) / 16);
    return signed_of(first_sample * 19) < 0 ? 1u : 0u;  // the `slti $v0, $v0, 0` left in v0
}

} // namespace gt::game
