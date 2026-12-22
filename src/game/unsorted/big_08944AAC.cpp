// big functions batch 7: 0x08944AAC (2,868 bytes, 717 instructions; a0 = the object, a1/a2/a3/t0/t1 = five float output pointers),
// written by hand from `tools.disasm`. Delay slots are read as "before the branch / call": a value computed in a `jal` delay slot is
// computed from what the registers held *before* the call. Float arguments go in $f12..$f15. No names: none has evidence beyond the
// access shapes in the comments.
//
// The float physics of one suspension corner: it builds two per-side records (a lookup plus a scaled sample), counts the object's
// entries at +0x170 and, per entry, deepens a distance over three substeps (min with a threshold), keeps the largest, then runs a
// second three-step pass over the two sides' lateral values and writes five clamped outputs.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08944AAC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose v0 / v1 / f0 become the caller's registers, as after the `jal`: a callee that never writes v0
// hands the previous one on to the code after it.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, target, arguments, {}).v0;
}
// The integer argument registers set like the original sets them before the `jal`, and the float ones from $f12.
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 19u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments, float_arguments);
}
// `c.lt.s` chains the compiler emits for a clamp to [0, 1]: a NaN answer stays NaN, as the PSP's compares leave it.
// neg.s: flips the sign bit, NaN included. Kept out of line so the compiler cannot fold the negation into the
// multiplication before it (that keeps a NaN's sign, which the original's bit flip does not).
[[gnu::noinline]] float neg_s(float value) { return std::bit_cast<float>(std::bit_cast<u32>(value) ^ 0x80000000u); }

float clamp_unit(float value) {
    if (1.0f < value) return 1.0f;
    if (value < 0.0f) return 0.0f;
    return value;
}

// 0x08944AAC (a0 = object, a1..t1 = five float outputs): see the file header. Outputs: at +0 the object+0x1360 ratio
// against 100/3 and 200/3, then four drops clamped to [0, 1]; v0 returns the last output pointer.
void func_08944AAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x130u);
    const u32 sp = frame.at(0u);
    const u32 object = ctx.gpr[4];
    const u32 out_slope = ctx.gpr[5];
    const u32 out_second = ctx.gpr[6];
    const u32 out_third = ctx.gpr[7];
    const u32 out_fourth = ctx.gpr[8];
    const u32 out_fifth = ctx.gpr[9];

    // One object-wide context from func_08944A70, initialised by func_089466A0(context, -1, 0).
    const u32 context = call_keep(rt, ctx, 0x08944A70u, {}, {}).v0;
    call_set(rt, ctx, 0x089466A0u, {context, 0xFFFFFFFFu, 0u});
    const u32 record = context + 4u;

    // Per side (i = 0, 1) a stack record: [0x08] = 2 i, [0x10] = the lookup's answer, [0x18] = 2, [0x20] = 2.0,
    // [0x28] = object[0x13D0 + 4 i], [0x30] = answer[8] * object[0x1350 + 4 i], [0x38] = the sample of
    // object[0x1398 + 4 i] through the float helper at 0x08B499B8 (which reads only $f12).
    for (u32 side = 0u; side < 2u; ++side) {
        const u32 slot = sp + 4u * side;
        put(rt, slot + 0x08u, side * 2u);
        const u32 answer = call_set(rt, ctx, 0x0894268Cu, {object, side * 2u, 0u});
        put(rt, slot + 0x10u, answer);
        put(rt, slot + 0x18u, 2u);
        put_float(rt, slot + 0x20u, 2.0f);
        put_float(rt, slot + 0x28u, float_at(rt, object + 0x13D0u + 4u * side));
        put_float(rt, slot + 0x30u, float_at(rt, answer + 8u) * float_at(rt, object + 0x1350u + 4u * side));
        put_float(rt, slot + 0x38u,
                  call_setf(rt, ctx, 0x08B499B8u, {}, {float_at(rt, object + 0x1398u + 4u * side)}).f0);
    }

    // The slope: (object[0x1360] - 100/3) / (200/3), clamped; the shared distance scale is object[0x5C] +
    // object[0x13F8].
    put_float(rt, out_slope, clamp_unit((float_at(rt, object + 0x1360u) - std::bit_cast<float>(0x42055556u)) /
                                        std::bit_cast<float>(0x42855556u)));
    put_float(rt, sp + 0x94u, float_at(rt, object + 0x5Cu) + float_at(rt, object + 0x13F8u));

    const u32 shared = object + 0x270u;      // the side state byte the substeps below branch on
    const u32 entry_base = object + 0x170u;  // signed halfword entry count, then one record per entry
    put_float(rt, sp + 0x80u, float_at(rt, shared + 0x84u));
    put_float(rt, sp + 0x90u, 0.0f);
    // $f30 / $f29 of the two-side loops come from the per-side records' +0x20 words (2.0 each).
    const float two_first = float_at(rt, sp + 0x20u);
    const float two_second = float_at(rt, sp + 0x24u);
    const s32 entries = static_cast<std::int16_t>(rt.memory().load16(entry_base));
    if (entries > 0) {
        const float side28_first = float_at(rt, sp + 0x28u);
        const float side28_second = float_at(rt, sp + 0x2Cu);
        const float product_first = float_at(rt, sp + 0x30u);
        const float product_second = float_at(rt, sp + 0x34u);
        const float sample_first = float_at(rt, sp + 0x38u);
        const float sample_second = float_at(rt, sp + 0x3Cu);
        const u32 answer_first = word(rt, sp + 0x10u) + 0x224u;
        const u32 answer_second = word(rt, sp + 0x14u) + 0x224u;
        float best = 0.0f;
        for (s32 entry = 0;;) {
            const u32 record_at = entry_base + 4u * static_cast<u32>(entry);
            // func_0895BBD8(shared, &value, &ratio) fills the two stack floats from entry + 0xC.
            put_float(rt, sp + 0u, float_at(rt, record_at + 0x0Cu));
            put_float(rt, sp + 4u, 1.0f);
            call_set(rt, ctx, 0x0895BBD8u, {shared, sp + 0u, sp + 4u});
            const float value = float_at(rt, sp + 0u);
            const float first = call_setf(rt, ctx, 0x0894BF60u, {entry_base, 0u}, {value}).f0;
            const float second = call_setf(rt, ctx, 0x0894BFF4u, {entry_base}, {first, value}).f0;
            const float scale = float_at(rt, sp + 0x80u);
            const float ratio = value / scale;
            float distance_scale = scale * second;
            const float square = ratio * ratio;
            const float square_first = square * float_at(rt, object + 0x1400u);
            const float square_second = square * float_at(rt, object + 0x1404u);
            const float square_third = square * float_at(rt, object + 0x1408u);
            const float interpolated = call_setf(rt, ctx, 0x089467ACu, {record}, {ratio}).f0;
            const float threshold = interpolated * float_at(rt, record + 0x148u);
            // func_0895BBD8 writes the clamped ratio back through the second pointer; the 0x1.0 initial is overwritten.
            if (call_set(rt, ctx, 0x0895BBA4u, {shared}) != 0u) distance_scale = distance_scale * float_at(rt, sp + 4u);
            const float upper = square_second + side28_first;
            const float lower = square_third + side28_second;
            float carried = 0.0f;
            for (int substep = 0; substep < 3; ++substep) {
                const float drop = (float_at(rt, sp + 0x94u) * carried) / float_at(rt, object + 0x18u);
                const float near = upper - drop;
                const float far = drop + lower;
                const float limited = (near < 0.0f) ? 0.0f : near;
                const float side_second = far / two_second + float_at(rt, object + 0x418u);
                const float side_first = limited / two_first + float_at(rt, object + 0x3A4u);
                const float first_curve =
                    call_setf(rt, ctx, 0x08946C58u, {object, word(rt, sp + 0x08u)}, {side_first}).f0;
                const float second_curve =
                    call_setf(rt, ctx, 0x08946C58u, {object, word(rt, sp + 0x0Cu)}, {side_second}).f0;
                const float first_weight = call_setf(rt, ctx, 0x089467ACu, {answer_first}, {first_curve}).f0;
                const float second_weight = call_setf(rt, ctx, 0x089467ACu, {answer_second}, {second_curve}).f0;
                float first_term = product_first * first_weight;
                first_term = first_term * float_at(rt, object + 0x137Cu);
                first_term = side_first * first_term;
                first_term = two_first * first_term;
                first_term = first_term * sample_first;
                float second_term = product_second * second_weight;
                second_term = second_term * float_at(rt, object + 0x1380u);
                second_term = side_second * second_term;
                second_term = two_second * second_term;
                second_term = second_term * sample_second;
                const u32 state = rt.memory().load8(shared);
                float candidate;
                if (state == 0u) candidate = second_term;
                else if (state == 1u) candidate = first_term;
                else candidate = first_term + second_term;
                const float limit = distance_scale - (square_first + threshold * (side_first + side_second));
                carried = (candidate < limit) ? candidate : limit;
            }
            if (best < carried) best = carried;
            // The count is the signed halfword at +0x170, re-read each iteration as the asm does.
            ++entry;
            const s32 remaining = static_cast<std::int16_t>(rt.memory().load16(entry_base));
            if (entry >= remaining) break;
        }
        put_float(rt, sp + 0x90u, best);
    }

    // The second output: half of the best over object[0x13CC], clamped.
    put_float(rt, out_second, clamp_unit((float_at(rt, sp + 0x90u) / float_at(rt, object + 0x13CCu)) * 0.5f));

    // The second pass's setup (0x08944EF8-0x08944F9C): the object's two scaled constants, the marks and answers spilled for the substeps.
    const float scaled_first = float_at(rt, object + 0x1404u) * std::bit_cast<float>(0x451C4002u);
    const float scaled_second = float_at(rt, object + 0x1408u) * std::bit_cast<float>(0x451C4002u);
    put_float(rt, sp + 0x8Cu, scaled_first);
    put(rt, sp + 0x64u, word(rt, sp + 0x08u));
    put(rt, sp + 0x60u, word(rt, sp + 0x0Cu));
    put_float(rt, sp + 0x9Cu, scaled_first + float_at(rt, sp + 0x28u));
    put_float(rt, sp + 0x98u, scaled_second + float_at(rt, sp + 0x2Cu));
    put_float(rt, sp + 0x5Cu, float_at(rt, sp + 0x30u));
    put_float(rt, sp + 0xA4u, float_at(rt, sp + 0x34u));
    put(rt, sp + 0xA8u, word(rt, sp + 0x10u) + 0x224u);
    put(rt, sp + 0xA0u, word(rt, sp + 0x14u) + 0x224u);

    // The second pass: three substeps over the second side pair, min'd with 16 * object[0x13CC]; its ratio over
    // object[0x13CC] (offset by half and scaled by 3.5) is the third output.
    const float step_scale = float_at(rt, sp + 0x94u);
    const float step_far = float_at(rt, sp + 0x9Cu);
    const float step_near = float_at(rt, sp + 0x98u);
    const float step_product_first = float_at(rt, sp + 0x5Cu);
    const float step_product_second = float_at(rt, sp + 0xA4u);
    const float step_sample_first = float_at(rt, sp + 0x38u);
    const float step_sample_second = float_at(rt, sp + 0x3Cu);
    const u32 step_answer_first = word(rt, sp + 0xA8u);
    const u32 step_answer_second = word(rt, sp + 0xA0u);
    const u32 mark_first = word(rt, sp + 0x64u);   // 0
    const u32 mark_second = word(rt, sp + 0x60u);  // 2
    const float square_limit = float_at(rt, object + 0x13CCu) * std::bit_cast<float>(0x41800000u);
    float carried = 0.0f;
    for (int substep = 0; substep < 3; ++substep) {
        const float drop = (step_scale * carried) / float_at(rt, object + 0x18u);
        const float far = step_near - drop;
        const float near = drop + step_far;
        const float limited = (far < 0.0f) ? 0.0f : far;
        const float first_arg = near / two_first + float_at(rt, object + 0x3A4u);
        const float second_arg = limited / two_second + float_at(rt, object + 0x418u);
        const float first_curve = call_setf(rt, ctx, 0x08946C58u, {object, mark_first}, {first_arg}).f0;
        const float second_curve = call_setf(rt, ctx, 0x08946C58u, {object, mark_second}, {second_arg}).f0;
        const float first_weight = call_setf(rt, ctx, 0x089467ACu, {step_answer_first}, {first_curve}).f0;
        const float second_weight = call_setf(rt, ctx, 0x089467ACu, {step_answer_second}, {second_curve}).f0;
        float first_term = step_product_first * first_weight;
        first_term = first_term * float_at(rt, object + 0x137Cu);
        first_term = first_term * step_sample_first;
        first_term = first_arg * first_term;
        first_term = two_first * first_term;
        float second_term = step_product_second * second_weight;
        second_term = second_term * float_at(rt, object + 0x1380u);
        second_term = second_term * step_sample_second;
        second_term = second_arg * second_term;
        second_term = two_second * second_term;
        carried = first_term + second_term;
        if (!(carried < square_limit)) carried = square_limit;  // `bc1fl` + delay-slot mov: a NaN also takes the limit
    }
    put_float(rt, out_third,
              clamp_unit((carried / float_at(rt, object + 0x13CCu) - 0.5f) / std::bit_cast<float>(0x40600000u)));

    // The gain: only when both side kinds are 2 does a rate exist, else 0; it divides the shared scale in degrees.
    const u32 kind_first = word(rt, sp + 0x18u);
    const u32 kind_second = word(rt, sp + 0x1Cu);
    float gain = 0.0f;
    u32 have_first = 0u;
    if (kind_first == 2u) {
        have_first = 1u;
        gain = gain + float_at(rt, object + 0x28u) * float_at(rt, object + 0x374u) * two_first;
    }
    float rate = 0.0f;
    const bool has_rate = kind_second == 2u || have_first != 0u;
    if (kind_second == 2u) gain = gain + float_at(rt, object + 0x2Cu) * float_at(rt, object + 0x3E8u) * two_second;
    if (has_rate) {
        const float sine = call_setf(rt, ctx, 0x08B49CC8u, {}, {std::bit_cast<float>(0x3C8EFA35u)}).f0;
        rate = (float_at(rt, sp + 0x94u) * std::bit_cast<float>(0x3C8EFA35u)) /
               (sine * gain * float_at(rt, object + 0x1Cu));
    }
    put_float(rt, sp + 0x88u, rate);

    // Three passes over both sides (0x08945190-0x08945430): each pass carries the sum of the two values the previous pass stored at
    // sp+0x40 / sp+0x44 (the table's two floats before the first pass), and the lateral offset is (shared scale * carried) / object[0x1C].
    const u32 table = 0x08C8B3B0u;
    put(rt, sp + 0x40u, word(rt, table));
    put(rt, sp + 0x44u, word(rt, table + 4u));
    float carried_rate = 0.0f;
    for (int pass = 0; pass < 3; ++pass) {
        const float object_1c = float_at(rt, object + 0x1Cu);
        float lateral = 0.0f;
        if (0.0f < object_1c) lateral = (float_at(rt, sp + 0x94u) * carried_rate) / object_1c;
        const float spread = rate * carried_rate;  // $f28 at 0x089451BC
        for (u32 side = 0u; side < 2u; ++side) {
            const float value_a = float_at(rt, sp + 0x28u + 4u * side);
            const float value_b = float_at(rt, sp + 0x20u + 4u * side);
            const float object_side = float_at(rt, object + (side == 0u ? 0x24u : 0x20u));
            const float object_curve = float_at(rt, object + 0x3A4u + 0x74u * side);
            const u32 kind = word(rt, sp + 0x18u + 4u * side);
            const u32 mark = word(rt, sp + 0x08u + 4u * side);
            const u32 answer = word(rt, sp + 0x10u + 4u * side) + 0x224u;
            const float product = float_at(rt, sp + 0x30u + 4u * side);
            // `lwc1 f1, 0x8C(sp)` at 0x0894523C starts the first side; `mov.s f1, f31` at 0x08945414 the second
            // (f31 still holds scaled_second from 0x08944F28).
            const float center_carry = (side == 0u) ? float_at(rt, sp + 0x8Cu) : scaled_second;
            const float center = (center_carry + value_a) / value_b + object_curve;
            const float offset = lateral * object_side;
            if (kind == 2u) {
                float low = center - offset;
                const float high = center + offset;
                if (low < 0.0f) low = 0.0f;
                const float low_arg = call_setf(rt, ctx, 0x08946C58u, {object, mark}, {low}).f0;
                const float high_arg = call_setf(rt, ctx, 0x08946C58u, {object, mark}, {high}).f0;
                const float low_weight = call_setf(rt, ctx, 0x089467ACu, {answer}, {low_arg}).f0;
                const u32 curve_ptr = object + 0x448u + 12u * side;
                const float side_value = float_at(rt, object + 0x136Cu + 4u * side);
                const float low_curve = call_setf(rt, ctx, 0x089468C0u, {curve_ptr}, {side_value - spread}).f0;
                const float high_weight = call_setf(rt, ctx, 0x089467ACu, {answer}, {high_arg}).f0;
                const float high_curve = call_setf(rt, ctx, 0x089468C0u, {curve_ptr}, {spread + side_value}).f0;
                float low_term = product * low_weight;
                float high_term = product * high_weight;
                high_term = high_term * high_curve;
                low_term = low_term * low_curve;
                high_term = high * high_term;
                low_term = low * low_term;
                put_float(rt, sp + 0x40u + 4u * side, low_term + high_term);
            } else {
                const float curve = call_setf(rt, ctx, 0x08946C58u, {object, mark}, {center}).f0;
                const float weight = call_setf(rt, ctx, 0x089467ACu, {answer}, {curve}).f0;
                float term = product * weight;
                term = term * float_at(rt, object + 0x136Cu + 4u * side + 0x10u);
                term = center * term;
                term = value_b * term;
                put_float(rt, sp + 0x40u + 4u * side, term);
            }
        }
        carried_rate = float_at(rt, sp + 0x40u) + float_at(rt, sp + 0x44u);
    }

    // The fourth output: the carried rate over object[0x13CC], offset by half, over 3.5 and clamped.
    put_float(rt, out_fourth,
              clamp_unit((carried_rate / float_at(rt, object + 0x13CCu) - 0.5f) / std::bit_cast<float>(0x40600000u)));

    // The fifth output: both sides' (half of the step limits plus the object's curves) weighted by the two answers'
    // samples, summed, over object[0x13CC] plus half, and clamped.
    const float fifth_first = step_far / two_first + float_at(rt, object + 0x3A4u);
    const float fifth_second = step_near / two_second + float_at(rt, object + 0x418u);
    const float first_curve = call_setf(rt, ctx, 0x08946C58u, {object, mark_first}, {fifth_first}).f0;
    const float second_curve = call_setf(rt, ctx, 0x08946C58u, {object, mark_second}, {fifth_second}).f0;
    const float first_weight = call_setf(rt, ctx, 0x089467ACu, {step_answer_first}, {first_curve}).f0;
    const float second_weight = call_setf(rt, ctx, 0x089467ACu, {step_answer_second}, {second_curve}).f0;
    float first_term = first_weight * step_product_first;
    first_term = first_term * float_at(rt, object + 0x137Cu);
    first_term = neg_s(first_term);
    float second_term = step_product_second * second_weight;
    second_term = second_term * float_at(rt, object + 0x1380u);
    float weighted_first = fifth_first * first_term;
    weighted_first = weighted_first * float_at(rt, object + 0x24u);
    float weighted_second = fifth_second * second_term;
    weighted_second = weighted_second * float_at(rt, object + 0x20u);
    weighted_first = weighted_first * two_first;
    weighted_second = weighted_second * two_second;
    put_float(rt, out_fifth,
              clamp_unit((weighted_first + weighted_second) / float_at(rt, object + 0x13CCu) + 0.5f));
    ctx.gpr[3] = 0u;
    ctx.gpr[2] = out_fifth;
}

} // namespace
} // namespace big_08944AAC
} // namespace gt::game

#define BIG08944AAC(address, name, kind) GT_DECOMP(address, gt::game::big_08944AAC::name, gt::ReturnKind::kind)
BIG08944AAC(0x08944AACu, func_08944AAC, Word);
