// Functions that share the helpers of this file.
#include "gt/functions/088F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// The PSP multiply keeping the first NaN operand's bits, as the original's inlined mul.s does.
inline float multiply_psp(float a, float b) {
    if (std::isnan(a)) return std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u);
    if (std::isnan(b)) return std::bit_cast<float>(std::bit_cast<u32>(b) | 0x00400000u);
    return psp_mul(a, b);
}

} // namespace

// Three coefficients computed in double precision from a ratio of two squares and three scale constants.
GT_FUNCTION(0x088F6878u, func_088F6878, Void, (Game &game, u32 out, float numerator, float denominator, float scale)) {
    Frame frame(game, 0x30u);
    float first_constant = std::bit_cast<float>(0x46D8299Au);
    float third_constant = std::bit_cast<float>(0x46B54C33u);
    float second_constant = std::bit_cast<float>(0x46F45B66u);
    if (!(scale < 1.0f)) {
        second_constant = std::bit_cast<float>(0x46F45B66u) / scale;
        third_constant = std::bit_cast<float>(0x46B54C33u) / scale;
        first_constant = std::bit_cast<float>(0x46D8299Au) / scale;
    }
    const float divisor = multiply_psp(denominator, denominator);
    const float ratio = multiply_psp(multiply_psp(numerator, numerator) / divisor, 500.0f);

    float value = func_08B67100(game, first_constant);
    const u64 offset_first = func_08B70F28(game, value - 1.0f);
    const u64 target_first = func_08B71720(game, 0x0FBB6800u, 0x43417B63u,
                                            static_cast<u32>(offset_first), static_cast<u32>(offset_first >> 32));
    const float first = func_08B71EC8(game, static_cast<u32>(target_first), static_cast<u32>(target_first >> 32));

    value = func_08B67100(game, second_constant);
    const u64 offset_second = func_08B70F28(game, value - 1.0f);
    const u64 target_second = func_08B71720(game, 0x37A41000u, 0x435022BEu,
                                             static_cast<u32>(offset_second), static_cast<u32>(offset_second >> 32));
    const float second = func_08B71EC8(game, static_cast<u32>(target_second), static_cast<u32>(target_second >> 32));

    value = func_08B67100(game, third_constant);
    const float scaled_second = multiply_psp(ratio, second);
    const u64 offset_third = func_08B70F28(game, value - 1.0f);
    const u64 target_third = func_08B71720(game, 0x0D67B800u, 0x432D0551u,
                                            static_cast<u32>(offset_third), static_cast<u32>(offset_third >> 32));
    const float third = func_08B71EC8(game, static_cast<u32>(target_third), static_cast<u32>(target_third >> 32));

    const float scaled_third = multiply_psp(ratio, third);
    const float scaled_first = multiply_psp(ratio, first);
    put_float(game, out + 8u, scaled_second);
    put_float(game, out, scaled_third);
    put_float(game, out + 4u, scaled_first);
}

// With one argument, calls its virtual +0xD4, builds the target (0x08A94DA0) and applies it (virtual +0xE0) with the
// argument's +0xDC(0) and +0xD8 values; with two arguments, stores the first's +0x3C at target + 0x20 and calls
// 0x08A948A8(target, second's +0x3C). Missing objects report 0x08CB211C / 0x08CB2180.
GT_FUNCTION(0x08A94DE0u, func_08A94DE0, Word, (Game &game, u32, u32 source, u32 count, u32 arguments)) {
    Frame frame(game, 0x30u);
    auto ask = [&](u32 object, u32 offset, bool with_zero) -> u32 {
        if (object == 0u) gt_core_null_object_check(game);
        return with_zero ? call_virtual(game, object, offset, {object, 0u}).v0
                         : call_virtual(game, object, offset, {object}).v0;
    };
    auto target_of = [&](u32 slot) -> u32 {
        const u32 target = word(game, slot);
        if (target == 0u) gt_core_null_object_check(game);
        return target;
    };
    if (count == 1u) {
        if (ask(word(game, arguments), 0xD4u, false) == 0u) return 0u;
        func_08A94DA0(game, frame.at(0u), source);
        const u32 target = target_of(frame.at(0u));
        const u32 apply = word(game, word(game, target) + 0xE0u);
        const u32 a = ask(word(game, arguments), 0xDCu, true);
        const u32 b = ask(word(game, arguments), 0xD8u, false);
        call_pointer(game, apply, {target, 0u, a, b});
        return gt_core_holder_destroy(game, frame.at(0u));
    }
    if (count != 2u) return 2u;
    const u32 slot = frame.at(0x4u);
    func_08A94DA0(game, slot, source);
    u32 target = target_of(slot);
    put(game, target + 0x20u, ask(word(game, arguments + 0x0u), 0x3Cu, false));
    target = target_of(slot);
    const u32 second = ask(word(game, arguments + 0x4u), 0x3Cu, false);
    func_08A948A8(game, target, second);
    return gt_core_holder_destroy(game, slot);
}

} // namespace gt::game
