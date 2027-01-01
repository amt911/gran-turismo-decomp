// Main session batch 989: functions from the 608/612/616-byte band of main23's list that were never drafted.
// Written from `tools.disasm` one function at a time. Role words in the comments describe access shapes; none is a game name.
//
// Written 6: Class_08CC2FC0_destroy_and_free (destructor of a six-member record), init_or_destroy_static_tables (global table init/deinit switch),
// step_entry_selection and sample_path_at_distance_2 (state-machine steps of one family), sort_grid_order (selection sort over an index list),
// func_08B6AB30 (a float kernel: range reduction + polynomial, no guest call at all).
//
// Left out on purpose, with the reason:
//  - func_08B758A4: a C++ exception landing pad. It hands its own frame (sp, ra and s0-s7) to 0x08B7470C, a setjmp-shaped
//    call, and its result depends on which landing pad runs; the harness cannot compare a saved continuation.
//  - submit_text_request: `subu sp, sp, v0` allocates a buffer whose size comes from a global and a caller field, and then indexes
//    a struct as `field + sp` (a stack-relative address this draft cannot reproduce faithfully); the six-argument indirect
//    calls read that frame.
//  - MSpecDB_getCarLabelListByTunerLabel: left for a later pass (twenty calls over four stack objects and a container erase; nothing here is
//    certain enough to sign).
//
// The delay slot of a `jal` / `jalr` runs BEFORE the call, a `bnel` / `beql` / `bgtzl` / `bc1fl` / `bc1tl` delay slot only
// when the branch is taken, and the delay slot of a non-likely branch on both paths. v0 (and f0 where the return is a float)
// is set as the original leaves it on every path; the callee-saved registers are never written here, so there is no SavedRegs.
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08C96.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/game/structured.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {

using namespace structured;

namespace {

// ---------------------------------------------------------------------------------------------------------------
// 0x08B6AB30 (x = input float, result = return value): a float kernel, no guest call. |x| is classified on its bit pattern: NaN doubles,
// +inf passes through, -inf and x < -103.97 give 0, x > 88.87 the constant at 0x08CB6384. 0.34657 < |x| <= 1.0397
// reduces through the tables at 0x08C96200 / 08 / 10, |x| > 1.0397 through trunc(x * 0x08CB6388 + table) with the halves
// at 0x08CB638C / 0x08CB6390; the reduced value goes through the polynomial 0x08CB639C..0x08CB63AC, then a rational
// correction around 0x08CB63B0 / 0x08CB6398 and an exponent fix-up (0x08CB63B4 when the exponent underflows -125).
float kernel_polynomial(Game &game, s32 exponent, float r, float upper, float lower) {
    const float square = r * r;
    float value = square * float_at(game, data_08CB639C);
    value = value - float_at(game, data_08CB63A0);
    value = square * value;
    value = value + float_at(game, data_08CB63A4);
    value = square * value;
    value = value - float_at(game, data_08CB63A8);
    value = square * value;
    value = value + float_at(game, data_08CB63AC);
    const float tail = square * value;
    const float reduced = r - tail;
    const float base = float_at(game, data_08CB6398);
    if (exponent == 0) {
        const float numerator = r * reduced;
        const float denominator = reduced - float_at(game, data_08CB63B0);
        return base - ((numerator / denominator) - r);
    }
    float numerator = r * reduced;
    const float denominator = float_at(game, data_08CB63B0) - reduced;
    numerator = numerator / denominator;
    const float corrected = base - ((upper - numerator) - lower);
    if (exponent < -125) {
        const u32 bits = std::bit_cast<u32>(corrected) + (static_cast<u32>(exponent + 100) << 23);
        return std::bit_cast<float>(bits) * float_at(game, data_08CB63B4);
    }
    return std::bit_cast<float>(std::bit_cast<u32>(corrected) + (static_cast<u32>(exponent) << 23));
}

} // namespace

GT_FUNCTION(0x08B6AB30u, func_08B6AB30, Float, (Game &game, float x)) {
    const u32 bits = std::bit_cast<u32>(x);
    const u32 magnitude = bits & 0x7FFFFFFFu;
    if (magnitude > 0x7F800000u) {  // NaN: x + x, the PSP's default quiet NaN
        return x + x;
    }
    if (magnitude == 0x7F800000u) {  // infinity: +inf passes through, -inf is 0
        if ((bits >> 31) != 0u) return 0.0f;
        return x;
    }
    if (static_cast<s32>(0x42B17217u) < static_cast<s32>(bits)) {  // x > 88.87 (the raw bits, signed)
        return float_at(game, data_08CB6384);
    }
    if ((bits >> 31) != 0u && magnitude > 0x42CFF1B5u) {  // x < -103.97
        return 0.0f;
    }
    if (magnitude > 0x3EB17218u) {  // |x| > 0.34657
        if (magnitude > 0x3F851591u) {  // |x| > 1.0397
            const u32 sign = bits >> 31;
            float scaled = x * float_at(game, data_08CB6388);
            scaled = scaled + float_at(game, data_08C96200 + sign * 4u);
            const s32 steps = gt::trunc_word(scaled);  // trunc.w.s
            const float count = static_cast<float>(steps);  // cvt.s.w
            const float upper = count * float_at(game, data_08CB6390);
            const float lower = count * float_at(game, data_08CB638C);
            const float rest = x - lower;
            return kernel_polynomial(game, steps, rest - upper, upper, rest);
        } else {
            const u32 sign = bits >> 31;
            const float first = float_at(game, data_08C96210 + sign * 4u);
            const float second = float_at(game, data_08C96208 + sign * 4u);
            const float rest = x - first;
            return kernel_polynomial(game, static_cast<s32>(1u - 2u * sign), rest - second, second, rest);
        }
    }
    if (magnitude > 0x317FFFFFu) {  // 1.0e-9 < |x|: no reduction
        return kernel_polynomial(game, 0, x, 0.0f, 0.0f);
    }
    {
        const float shifted = x + float_at(game, data_08CB6394);
        const float small = float_at(game, data_08CB6398);
        if (small < shifted) {
            return x + small;
        }
        return kernel_polynomial(game, 0, x, 0.0f, 0.0f);
    }
}

} // namespace gt::game
