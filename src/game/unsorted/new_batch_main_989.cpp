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
#include "gt/globals/08C96.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_989 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the asm issues it: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that leaves
// v0 alone hands the previous one on (call_guest starts it from the caller's context).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0` — v1 = the table and v0 = the slot before the call, as the compiler sets them.
GuestResult virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                         std::initializer_list<float> float_arguments = {}) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    return call_keep(rt, ctx, target, arguments, float_arguments);
}
// ---------------------------------------------------------------------------------------------------------------
// 0x088C6EB4 (a0 unused, a1 = object with a vtable, a2 = step state): advances one step. state[0] bits 0/1/2 select the
// bookkeeping; a1's slot 0x14 answers the step's period, state[+0x10] + state[+0x14] the elapsed time; the pair of
// 0x088C50C4 lookups (by the words at sp+4 / sp+0) select the branch, 0x088C66E4 interpolates and 0x088C64AC applies it.
// v0 = the word at sp+4 (or -1 for a step code that is not 1, 2 or 3).

// ---------------------------------------------------------------------------------------------------------------
// 0x08B6AB30 (f12 = x, f0 = result): a float kernel, no guest call. |x| is classified on its bit pattern: NaN doubles,
// +inf passes through, -inf and x < -103.97 give 0, x > 88.87 the constant at 0x08CB6384. 0.34657 < |x| <= 1.0397
// reduces through the tables at 0x08C96200 / 08 / 10, |x| > 1.0397 through trunc(x * 0x08CB6388 + table) with the halves
// at 0x08CB638C / 0x08CB6390; the reduced value goes through the polynomial 0x08CB639C..0x08CB63AC, then a rational
// correction around 0x08CB63B0 / 0x08CB6398 and an exponent fix-up (0x08CB63B4 when the exponent underflows -125).
float kernel_polynomial(Runtime &rt, s32 exponent, float r, float upper, float lower) {
    const float square = r * r;  // f2
    float value = square * float_at(rt, data_08CB639C);
    value = value - float_at(rt, data_08CB63A0);
    value = square * value;
    value = value + float_at(rt, data_08CB63A4);
    value = square * value;
    value = value - float_at(rt, data_08CB63A8);
    value = square * value;
    value = value + float_at(rt, data_08CB63AC);
    const float tail = square * value;  // f2
    const float reduced = r - tail;     // f3
    const float base = float_at(rt, data_08CB6398);  // c2
    if (exponent == 0) {
        const float numerator = r * reduced;
        const float denominator = reduced - float_at(rt, data_08CB63B0);
        return base - ((numerator / denominator) - r);
    }
    float numerator = r * reduced;
    const float denominator = float_at(rt, data_08CB63B0) - reduced;
    numerator = numerator / denominator;
    const float corrected = base - ((upper - numerator) - lower);
    if (exponent < -125) {
        const u32 bits = std::bit_cast<u32>(corrected) + (static_cast<u32>(exponent + 100) << 23);
        return std::bit_cast<float>(bits) * float_at(rt, data_08CB63B4);
    }
    return std::bit_cast<float>(std::bit_cast<u32>(corrected) + (static_cast<u32>(exponent) << 23));
}

void func_08B6AB30(Runtime &rt, AllegrexContext &ctx) {
    const float x = ctx.fpr[12];
    const u32 bits = std::bit_cast<u32>(x);
    const u32 magnitude = bits & 0x7FFFFFFFu;
    if (magnitude > 0x7F800000u) {  // NaN: x + x, the PSP's default quiet NaN
        ctx.fpr[12] = x + x;
        ctx.fpr[0] = ctx.fpr[12];
        return;
    }
    if (magnitude == 0x7F800000u) {  // infinity: +inf passes through, -inf is 0
        if ((bits >> 31) != 0u) ctx.fpr[12] = 0.0f;
        ctx.fpr[0] = ctx.fpr[12];
        return;
    }
    if (static_cast<s32>(0x42B17217u) < static_cast<s32>(bits)) {  // x > 88.87 (the raw bits, signed)
        ctx.fpr[12] = float_at(rt, data_08CB6384);
        ctx.fpr[0] = ctx.fpr[12];
        return;
    }
    if ((bits >> 31) != 0u && magnitude > 0x42CFF1B5u) {  // x < -103.97
        ctx.fpr[12] = 0.0f;
        ctx.fpr[0] = ctx.fpr[12];
        return;
    }
    if (magnitude > 0x3EB17218u) {  // |x| > 0.34657
        if (magnitude > 0x3F851591u) {  // |x| > 1.0397
            const u32 sign = bits >> 31;
            float scaled = x * float_at(rt, data_08CB6388);
            scaled = scaled + float_at(rt, data_08C96200 + sign * 4u);
            const s32 steps = gt::trunc_word(scaled);  // trunc.w.s
            const float count = static_cast<float>(steps);  // cvt.s.w
            const float upper = count * float_at(rt, data_08CB6390);
            const float lower = count * float_at(rt, data_08CB638C);
            const float rest = x - lower;
            ctx.fpr[12] = kernel_polynomial(rt, steps, rest - upper, upper, rest);
        } else {
            const u32 sign = bits >> 31;
            const float first = float_at(rt, data_08C96210 + sign * 4u);
            const float second = float_at(rt, data_08C96208 + sign * 4u);
            const float rest = x - first;
            ctx.fpr[12] = kernel_polynomial(rt, static_cast<s32>(1u - 2u * sign), rest - second, second, rest);
        }
        ctx.fpr[0] = ctx.fpr[12];
        return;
    }
    if (magnitude > 0x317FFFFFu) {  // 1.0e-9 < |x|: no reduction
        ctx.fpr[12] = kernel_polynomial(rt, 0, x, 0.0f, 0.0f);
        ctx.fpr[0] = ctx.fpr[12];
        return;
    }
    {
        const float shifted = x + float_at(rt, data_08CB6394);
        const float small = float_at(rt, data_08CB6398);
        if (small < shifted) {
            ctx.fpr[12] = x + small;
            ctx.fpr[0] = ctx.fpr[12];
            return;
        }
        ctx.fpr[12] = kernel_polynomial(rt, 0, x, 0.0f, 0.0f);
        ctx.fpr[0] = ctx.fpr[12];
    }
}

} // namespace
} // namespace new_batch_main_989
} // namespace gt::game

#define NEW989(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_989::name, gt::ReturnKind::kind)
NEW989(0x08B6AB30u, func_08B6AB30, Float);
