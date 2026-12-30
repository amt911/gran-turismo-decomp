// Functions from 08B84000 on, in address order.
#include "gt/globals/08C87.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"
#include "gt/platform/threads.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// Sets a PCM SAS voice with the four arguments; returns 0x80420100 while the flag word is zero.
GT_FUNCTION(0x08B84050u, set_voice_pcm_data, Word, (Game &game, u32 first, u32 second, u32 third, u32 fourth)) {
    constexpr u32 kFlag = &g_08D740F8;
    constexpr u32 kBlock = data_08D74100;
    const u32 flag = word(game, kFlag);
    if (flag == 0u) return 0x80420100u;
    GT_FRAME(0x10u);
    return platform::sas_set_voice_pcm(game, kBlock, first, second, third, fourth);
}

// 0x08B840AC (a0, a1; v0 =): when the handler stored at 0x08D740F8 is set, platform::sas_set_noise(0x08D74100, a0, a1, 0x80420100) gives
// the result; otherwise 0x80420100 is the result (and v1 stays 0x80420000).
GT_FUNCTION(0x08B840ACu, set_voice_noise, Void, (Game &game, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    constexpr u32 kBase = 0x80420000u;
    constexpr u32 kArgument = kBase | 0x100u;
    u32 result = kArgument;
    if (g_08D740F8 != 0u) result = platform::sas_set_noise(game, data_08D74100, first, second);
}

GT_FUNCTION(0x08B841D0u, set_voice_sustain_level, Word, (Game &game, u32 first, u32 second)) {
    constexpr u32 kLastArgument = 0x80420100u;
    constexpr u32 kGateWord = &g_08D740F8;
    constexpr u32 kTable = data_08D74100;
    GT_FRAME(0x10u);
    u32 result = kLastArgument;
    if (word(game, kGateWord) != 0u) result = platform::sas_set_sl(game, kTable, first, second);
    return result;
}

// set_voice_simple_adsr(a, b, c): 0x80420100 while the ready word is 0, else func_08C7B0C0(block, a, b, c).
GT_FUNCTION(0x08B8421Cu, set_voice_simple_adsr, Void, (Game &game, u32 a, u32 b, u32 c)) {
    constexpr u32 kFileStateReady = &g_08D740F8;
    constexpr u32 kFileState = data_08D74100;
    if (word(game, kFileStateReady) == 0u) {
        return;
    }
    GT_FRAME(0x10u);
    platform::sas_set_simple_adsr(game, kFileState, a, b, c);
}

// get_voice_end_flags(): 0 while the word at 0x08D740F8 is 0, else func_08C7B068(0x08D74100, that word) (an import).
GT_FUNCTION(0x08B84270u, get_voice_end_flags, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 handle = g_08D740F8;
    if (handle == 0u) {
        return 0u;
    }
    return platform::sas_get_end_flag(game, data_08D74100);
}

// set_voice_key_on with other constants:
GT_FUNCTION(0x08B842E8u, get_all_envelope_heights, Word, (Game &game, u32 heights_destination)) {
    constexpr u32 kFlag = &g_08D740F8;
    constexpr u32 kBlock = data_08D74100;
    const u32 flag = word(game, kFlag);
    if (flag == 0u) return 0x80420100u;
    GT_FRAME(0x10u);
    return platform::sas_get_all_envelope_heights(game, kBlock, heights_destination);
}

// ---- 0x08B84324: when the global word 0x08D740F8 is 1, v0 = platform::sas_set_grain(0x08D74100, a0, 0x80420100, 1); otherwise
// v0 = 0x80420100 (lui 0x8042 | 0x100, a literal: no relocation). ----
GT_FUNCTION(0x08B84324u, set_grain, Word, (Game &game, u32 argument_value)) {
    GT_FRAME(0x10u);
    u32 result = 0x80420100u;
    if (g_08D740F8 == 1u)
        result = platform::sas_set_grain(game, data_08D74100, argument_value);
    return result;
}

// ---- 0x08B8436C: a1 = 0x80420100 (lui 0x8042 + ori 0x100, in the bne delay slot); when the global word 0x08D740F8 is
// 1, v0 = platform::sas_get_grain(0x08D74100, a1, 1) and a1 = v0; v0 = a1 in both cases. ----
GT_FUNCTION(0x08B8436Cu, get_grain, Word, (Game &game)) {
    GT_FRAME(0x10u);
    u32 result = 0x80420100u;
    if (g_08D740F8 == 1u) result = platform::sas_get_grain(game, data_08D74100);
    return result;
}

// ---- 0x08B843B0: as 0x08B84324 with platform::sas_set_outputmode. ----
GT_FUNCTION(0x08B843B0u, set_output_mode, Word, (Game &game, u32 argument_value)) {
    GT_FRAME(0x10u);
    u32 result = 0x80420100u;
    if (g_08D740F8 == 1u)
        result = platform::sas_set_outputmode(game, data_08D74100, argument_value);
    return result;
}

GT_FUNCTION(0x08B843F8u, get_output_mode, Word, (Game &game)) {
    constexpr u32 kLastArgument = 0x80420100u;
    constexpr u32 kGateWord = &g_08D740F8;
    constexpr u32 kTable = data_08D74100;
    GT_FRAME(0x10u);
    u32 result = kLastArgument;
    if (word(game, kGateWord) == 1u) result = platform::sas_get_outputmode(game, kTable);
    return result;
}

// update_submodules_3 with other constants:
GT_FUNCTION(0x08B8467Cu, initialize_default_sas, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return initialize_sas(game, 256u);
}

GT_FUNCTION(0x08B846C0u, compute_natural_log_2, Float, (Game &game, float value)) {
    const u32 bits = std::bit_cast<u32>(value);
    const u32 fraction = bits & ~(((1u << 9u) - 1u) << 23u);
    const u32 biased = fraction + 0xFF800000u;
    const u32 magnitude = ((bits & ~(1u << 31u)) | ((0u & 1u) << 31u));
    if (static_cast<s32>(bits) <= 0) {
        return std::bit_cast<float>(magnitude != 0u ? (0xFF800000u | 0xFFFFu) : 0xFF800000u);
    }
    u32 low = biased;
    u32 exponent_word = bits;
    u32 high = fraction;
    if (!(static_cast<s32>((0x00350000u | 0x4F3u)) < static_cast<s32>(fraction))) {
        low = fraction;
        exponent_word = bits + 0xFF800000u;
        high = biased;
    }
    const u32 upper = high + 0x01800000u;
    const float numerator = static_cast<float>(static_cast<s32>(low));
    const float denominator = static_cast<float>(static_cast<s32>(upper));
    const s32 step = static_cast<s32>(exponent_word) >> 23;
    const float ratio = numerator / denominator;
    const u32 product = static_cast<u32>(static_cast<s64>(step) * static_cast<s64>(static_cast<s32>((0x00B10000u | 0x7218u))));
    const float coefficient = static_cast<float>(static_cast<s32>(product + (0xA8A90000u | 0xD830u)));
    const float square = hot::psp_mul(ratio, ratio);
    const float scaled = hot::psp_mul(coefficient, g_08CB6210);
    const float cubic = hot::psp_mul(hot::psp_mul(hot::psp_mul(square, g_08CB6214) + g_08CB6218, square) + g_08CB621C, ratio);
    return scaled + cubic;
}

// The natural logarithm of a float, from the integer bit pattern: x <= 0 answers -inf for +-0 and the NaN 0xFF80FFFF for the negatives; otherwise the
// mantissa and exponent of x are split around the
// constant 0x3504F3 and the result is e' + d * (c3 + d^2 * (c2 + d^2 * c1)) with d the quotient of two integer-converted floats and e' the converted
// exponent; the three constants are read from
// 0x08CB6220..0x08CB6228.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): x < 0 with x != 0 (the NaN 0xFF80FFFF); the compared
// cases see only +-0 (-inf).
GT_FUNCTION(0x08B847A8u, compute_log2, Float, (Game &game, float x)) {
    const u32 bits = bits_of(x);
    const u32 mantissa = bits & 0x007FFFFFu;
    const bool high = static_cast<s32>(0x003504F3u) < static_cast<s32>(mantissa);
    if (static_cast<s32>(bits) <= 0) {
        return float_of((bits & 0x7FFFFFFFu) != 0u ? 0xFF80FFFFu : 0xFF800000u);
    }
    u32 numerator = mantissa + 0xFF800000u;
    u32 exponent_word = bits;
    u32 base = mantissa;
    if (!high) {
        numerator = mantissa;
        exponent_word = bits + 0xFF800000u;
        base = mantissa + 0xFF800000u;
    }
    const u32 denominator = base + 0x01800000u;
    const float quotient = static_cast<float>(static_cast<s32>(numerator)) / static_cast<float>(static_cast<s32>(denominator));
    const u32 biased_exponent = static_cast<u32>(static_cast<s32>(exponent_word) >> 23);
    const float exponent = static_cast<float>(static_cast<s32>((biased_exponent - 0x7Eu)));
    const float squared = hot::psp_mul(quotient, quotient);
    const float inner = hot::psp_mul(squared, g_08CB6220) + g_08CB6224;
    const float polynomial = hot::psp_mul(inner, squared) + g_08CB6228;
    return exponent + hot::psp_mul(quotient, polynomial);
}

// A base-2 logarithm of a float; -inf for a zero, NaN for a negative number.
GT_FUNCTION(0x08B8486Cu, compute_log10, Float, (Game &game, float value)) {
    const u32 bits = std::bit_cast<u32>(value);
    const u32 mantissa = bits & 0x007FFFFFu;
    const bool large = 0x003504F3 < static_cast<s32>(mantissa);
    if (static_cast<s32>(bits) <= 0) {
        return std::bit_cast<float>((bits & 0x7FFFFFFFu) != 0u ? 0xFF80FFFFu : 0xFF800000u);
    }
    u32 numerator = mantissa;
    u32 denominator = mantissa + 0xFF800000u;
    u32 exponent_bits = bits + 0xFF800000u;
    if (large) {
        numerator = mantissa + 0xFF800000u;
        denominator = mantissa;
        exponent_bits = bits;
    }
    const float top = static_cast<float>(static_cast<s32>(numerator));
    const float bottom = static_cast<float>(static_cast<s32>(denominator + 0x01800000u));
    const u32 exponent = static_cast<u32>(static_cast<s32>(exponent_bits) >> 23);
    const float ratio = top / bottom;
    const float whole = static_cast<float>(static_cast<s32>(exponent * 0x004D104Du + 0xDA11FA1Au));
    const float square = hot::psp_mul(ratio, ratio);
    const float scaled = hot::psp_mul(whole, g_08CB622C);
    float series = hot::psp_mul(square, g_08CB6230) + g_08CB6234;
    series = hot::psp_mul(series, square) + g_08CB6238;
    return scaled + hot::psp_mul(ratio, series);
}

// The exponential of a float. |x| above 0x42B00F33 (bit pattern) answers x for a NaN, 0 for a negative x and +inf otherwise. Otherwise n = round(|x| * c1)
// (the constant at 0x08CB623C),
// r = |x| * c1 - n (both negated for a negative x), the result is 2^n * ((c2 + r * c3 + (r * c4) * r) / (c5 - r * c6))^4 with the constants at
// 0x08CB6240..0x08CB624C and 2^n built from the exponent
// field ((n + 127) << 23).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a NaN argument.
GT_FUNCTION(0x08B84954u, compute_exponential, Float, (Game &game, float x)) {
    const u32 magnitude = bits_of(x) & 0x7FFFFFFFu;
    if (static_cast<s32>(0x42B00F33u) < static_cast<s32>(magnitude)) {
        if (!(x == x)) return x;
        else if (x < 0.0f) return 0.0f;
        else return float_of(0x7F800000u);
    }
    const float per_ln2 = g_08CB623C;
    const float scaled = hot::psp_mul(float_of(magnitude), per_ln2);
    const float one = g_08CB6244;
    const float whole = static_cast<float>(static_cast<s32>(nearest_word(scaled)));
    u32 power = truncated_word(whole);
    float rest = scaled - whole;
    if (x < 0.0f) {
        rest = -rest;
        power = 0u - power;
    }
    const float over_1 = g_08CB6240, over_2 = g_08CB6248, under_1 = g_08CB624C;
    const float over = hot::psp_mul(rest, over_1) + one + hot::psp_mul(hot::psp_mul(rest, over_2), rest);
    const float under = one - hot::psp_mul(rest, under_1);
    const float fourth_root = over / under;
    const float squared = hot::psp_mul(fourth_root, fourth_root);
    return hot::psp_mul(hot::psp_mul(squared, squared), float_of((power + 0x7Fu) << 23));
}

// compute_power(x = f12, y = f13): pow(x, y). y == 0 answers the constant at 0x08CB6250 (1.0); x == 0 answers 0; r = |x|, and unless that is the constant, r = compute_exponential(y * compute_natural_log_2(r)) (exp of y log r);
// a non-negative x answers r. A negative x needs an integral y (ceil(y) == floor(y), as integers): then the result is -r for an odd trunc(y) and r otherwise; any other y answers the NaN 0xFF80FFFF. Result in f0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): y == 0 (answers the constant), a non-negative x (answers r), and a negative x (the NaN for a non-integral y; for an integral y the sign comes from the parity of trunc(y)).
GT_FUNCTION(0x08B84A2Cu, compute_power, Float, (Game &game, float x, float y)) {
    GT_FRAME(0x20u);
    if (y == 0.0f) {
        return g_08CB6250;
    }
    if (x == 0.0f) {
        return 0.0f;
    }
    float r = std::bit_cast<float>(std::bit_cast<u32>(x) & 0x7FFFFFFFu);
    if (!(r == g_08CB6250)) {
        const float logarithm = compute_natural_log_2(game, r);
        r = compute_exponential(game, hot::psp_mul(y, logarithm));
    }
    if (!(x < 0.0f)) {
        return r;
    }
    if (ceiling_word(y) != floor_word(y)) {
        return float_of(0xFF80FFFFu);
    }
    if ((truncated_word(y) & 1u) != 0u) r = -r;
    return r;
}

// Calls the two-float routine with a global constant first and f12 second.
GT_FUNCTION(0x08B84B0Cu, raise_constant_to_power, Float, (Game &game, float input)) {
    const float constant = g_08CB6254;
    GT_FRAME(0x10u);
    const float result = compute_power(game, constant, input);
    return result;
}

// raise_constant_to_power with other constants:
GT_FUNCTION(0x08B84B34u, raise_other_constant_to_power, Float, (Game &game, float input)) {
    const float constant = g_08CB6258;
    GT_FRAME(0x10u);
    const float result = compute_power(game, constant, input);
    return result;
}

// set_sub_interrupt_handler(sub = a0, handler = a1, argument = a2): the sub-interrupt 0x1E hook: with a handler, sceKernelRegisterSubIntrHandler(0x1E, sub, handler, argument) (platform::register_sub_intr_handler) and, when that did not fail (v0 >= 0), sceKernelEnableSubIntr(0x1E, sub) (platform::enable_sub_intr); without one sceKernelReleaseSubIntrHandler(0x1E, sub) (platform::release_sub_intr_handler). v0 is the last import's.
// Branches the routes do not take (checked against the asm by hand): the release arm (no handler: sceKernelReleaseSubIntrHandler) and a failing register call (v0 < 0: no sceKernelEnableSubIntr).
GT_FUNCTION(0x08B84B5Cu, set_sub_interrupt_handler, Word, (Game &game, u32 sub, u32 handler, u32 argument)) {
    GT_FRAME(0x10u);
    if (handler == 0u) {
        return platform::release_sub_intr_handler(game, 0x1Eu, sub);
    }
    const s32 result = platform::register_sub_intr_handler(game, 0x1Eu, sub, handler, argument);
    u32 returned = result;
    if (result >= 0) (void)(returned = platform::enable_sub_intr(game, 0x1Eu, sub));
    return returned;
}

GT_FUNCTION(0x08B84BC4u, Class_08CB6AE0_construct, Void, (Game &game, Ptr<u32> self, u32 value)) {
    GT_FRAME(0x10u);
    Class_08CD9360_construct_2(game, pointer_cast<Object_08B1E0C0>(self), value);
    *self = methods_08CB6AE0;
}

GT_FUNCTION(0x08B84BF4u, Class_08CB6B10_construct, Void, (Game &game, Ptr<u32> self, u32 value)) {
    GT_FRAME(0x10u);
    Class_08CD9360_construct_2(game, pointer_cast<Object_08B1E0C0>(self), value);
    *self = methods_08CB6B10;
}

GT_FUNCTION(0x08B84C24u, func_08B84C24, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CB6AE0;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

// func_XXXXXXXX (base constructor, then two stores): see base_then_stores.
GT_FUNCTION(0x08B84C34u, Class_08CB6AC8_construct, Void, (Game &game, Ptr<Object_08B84C34> self, u32 value, u32 b)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CB6AE0_construct(game, address_of(self->f0), value);
    }
    self->f10 = b;
    self->f0 = methods_08CB6AC8;
}

GT_FUNCTION(0x08B84C74u, func_08B84C74, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CB6B10;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08B84CC4u, Class_08CB6AE0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CB6AE0;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08B84CD4u, Class_08CB6AE0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CB6AE0;
    {
        GT_FRAME(0x10u);
        func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B84D08u, Class_08CB6B10_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CB6B10;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08B84D18u, Class_08CB6B10_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CB6B10;
    {
        GT_FRAME(0x10u);
        func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B84D4Cu, Class_08CB6AF8_destroy, Word, (Game &game, Ptr<Object_08B84D4C> self)) {
    self->f0 = methods_08CB6AF8;
    return func_08B84C74(game, address_of(self->f0));
}

GT_FUNCTION(0x08B84D5Cu, Class_08CB6AC8_destroy, Word, (Game &game, Ptr<Object_08B84C34> self)) {
    self->f0 = methods_08CB6AC8;
    return func_08B84C24(game, address_of(self->f0));
}

GT_FUNCTION(0x08B84D6Cu, Class_08CB6AF8_destroy_and_free, Void, (Game &game, Ptr<Object_08B84D4C> self)) {
    self->f0 = methods_08CB6AF8;
    {
        GT_FRAME(0x10u);
        func_08B84C74(game, address_of(self->f0));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B84DA0u, func_08B84DA0, Word, (Game &game, Ptr<Object_08B84D4C> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B84DA8u, func_08B84DA8, Void, (Game &game, Ptr<Object_08B84D4C> self, u32 value)) {
    self->f10 = value;
}

GT_FUNCTION(0x08B84DB0u, func_08B84DB0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B84DB8u, func_08B84DB8, Void, (Game &)) {
}

GT_FUNCTION(0x08B84DC0u, Class_08CB6AC8_destroy_and_free, Void, (Game &game, Ptr<Object_08B84C34> self)) {
    self->f0 = methods_08CB6AC8;
    {
        GT_FRAME(0x10u);
        func_08B84C24(game, address_of(self->f0));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B84DF4u, func_08B84DF4, Word, (Game &game, Ptr<Object_08B84C34> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B84DFCu, func_08B84DFC, Void, (Game &game, Ptr<Object_08B84C34> self, u32 value)) {
    self->f10 = value;
}

GT_FUNCTION(0x08B84E04u, func_08B84E04, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B84E0Cu, func_08B84E0C, Void, (Game &)) {
}

GT_FUNCTION(0x08B84E14u, Class_08CB6B40_construct, Void, (Game &game, Ptr<u32> self, u32 value)) {
    GT_FRAME(0x10u);
    Class_08CD9360_construct_2(game, pointer_cast<Object_08B1E0C0>(self), value);
    *self = methods_08CB6B40;
}

GT_FUNCTION(0x08B84E44u, Class_08CB6B70_construct, Void, (Game &game, Ptr<u32> self, u32 value)) {
    GT_FRAME(0x10u);
    Class_08CD9360_construct_2(game, pointer_cast<Object_08B1E0C0>(self), value);
    *self = methods_08CB6B70;
}

GT_FUNCTION(0x08B84E74u, func_08B84E74, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CB6B40;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08B84EC4u, func_08B84EC4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CB6B70;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08B84F14u, Class_08CB6B40_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CB6B40;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08B84F24u, Class_08CB6B40_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CB6B40;
    {
        GT_FRAME(0x10u);
        func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B84F58u, Class_08CB6B70_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CB6B70;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08B84F68u, Class_08CB6B70_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CB6B70;
    {
        GT_FRAME(0x10u);
        func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B84F9Cu, Class_08CB6B58_destroy, Word, (Game &game, Ptr<Object_08B84F9C> self)) {
    self->f0 = methods_08CB6B58;
    return func_08B84EC4(game, address_of(self->f0));
}

GT_FUNCTION(0x08B84FACu, Class_08CB6B28_destroy, Word, (Game &game, Ptr<Object_08B84FAC> self)) {
    self->f0 = methods_08CB6B28;
    return func_08B84E74(game, address_of(self->f0));
}

GT_FUNCTION(0x08B84FBCu, Class_08CB6B58_destroy_and_free, Void, (Game &game, Ptr<Object_08B84F9C> self)) {
    self->f0 = methods_08CB6B58;
    {
        GT_FRAME(0x10u);
        func_08B84EC4(game, address_of(self->f0));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B84FF0u, func_08B84FF0, Word, (Game &game, Ptr<Object_08B84F9C> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B84FF8u, func_08B84FF8, Void, (Game &game, Ptr<Object_08B84F9C> self, u32 value)) {
    self->f10 = value;
}

GT_FUNCTION(0x08B85000u, func_08B85000, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B85008u, func_08B85008, Void, (Game &)) {
}

GT_FUNCTION(0x08B85010u, Class_08CB6B28_destroy_and_free, Void, (Game &game, Ptr<Object_08B84FAC> self)) {
    self->f0 = methods_08CB6B28;
    {
        GT_FRAME(0x10u);
        func_08B84E74(game, address_of(self->f0));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B85044u, func_08B85044, Word, (Game &game, Ptr<Object_08B84FAC> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B8504Cu, func_08B8504C, Void, (Game &game, Ptr<Object_08B84FAC> self, u32 value)) {
    self->f10 = value;
}

GT_FUNCTION(0x08B85054u, func_08B85054, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B8505Cu, func_08B8505C, Void, (Game &)) {
}

GT_FUNCTION(0x08B85064u, func_08B85064, Void, (Game &)) {
}

GT_FUNCTION(0x08B8506Cu, hObject_is_simple_value, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B85074u, hObject_number_rank, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08B8507Cu, hObject_has_items, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B85084u, hObject_has_elements, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B8508Cu, hObject_has_keys, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B85094u, func_08B85094, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B85108u, func_08B85108, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B85110u, func_08B85110, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B85118u, hObject_has_bytes, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B85120u, hObject_byte_count, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B85128u, func_08B85128, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B85130u, func_08B85130, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B85138u, hSymbol_empty_text, Word, (Game &)) {
    return data_08C87CD8;
}

GT_FUNCTION(0x08B85144u, hSymbol_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B8514Cu, hSymbol_is_simple_value, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B85154u, func_08B85154, Word, (Game &game)) {
    return g_08CDF7D0;
}

// Returns the field at +0xC, building it when it is still empty.
GT_FUNCTION(0x08B85160u, hSymbol_get_class, Word, (Game &game, Ptr<hSymbol> self)) {
    const u32 value = self->fC;
    if (value == 0u) return hSymbol_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8517Cu, hCode_empty_text, Word, (Game &)) {
    return data_08C87CD8;
}

GT_FUNCTION(0x08B85188u, hCode_object_size, Word, (Game &)) {
    return 52u;
}

// hSymbol_get_class with other constants:
GT_FUNCTION(0x08B85190u, hCode_get_class, Word, (Game &game, Ptr<hCode> self)) {
    const u32 value = self->fC;
    if (value == 0u) return hCode_the_class(game);
    return value;
}

GT_FUNCTION(0x08B851ACu, hModule_empty_text, Word, (Game &)) {
    return data_08C87CD8;
}

GT_FUNCTION(0x08B851B8u, hModule_object_size, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B851C0u, hModule_has_keys, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B851C8u, hModule_has_items, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B85210u, hModule_get_class, Word, (Game &game, Ptr<hModule> self)) {
    const u32 value = self->fC;
    if (value == 0u) return hModule_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8522Cu, hAny_empty_text, Word, (Game &)) {
    return data_08C87CD8;
}

GT_FUNCTION(0x08B85238u, hAny_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B85240u, hAny_get_class, Word, (Game &game, Ptr<hAny> self)) {
    const u32 value = self->fC;
    if (value == 0u) return hAny_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8525Cu, hClass_empty_text, Word, (Game &)) {
    return data_08C87CD8;
}

GT_FUNCTION(0x08B85268u, hClass_object_size, Word, (Game &)) {
    return 164u;
}

GT_FUNCTION(0x08B85270u, hClass_get_class, Word, (Game &game, Ptr<Object_089675A0> self)) {
    const u32 value = self->fC;
    if (value == 0u) return hClass_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8528Cu, hArray_empty_text, Word, (Game &)) {
    return data_08C87CD8;
}

GT_FUNCTION(0x08B85298u, hArray_object_size, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08B852A0u, hArray_has_elements, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B852A8u, hArray_has_items, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B852B0u, func_08B852B0, Word, (Game &game)) {
    return g_08CDF7CC;
}

GT_FUNCTION(0x08B852BCu, hArray_get_class, Word, (Game &game, Ptr<hArray> self)) {
    const u32 value = self->fC;
    if (value == 0u) return hArray_the_class(game);
    return value;
}

GT_FUNCTION(0x08B852D8u, hException_empty_text, Word, (Game &)) {
    return data_08C87CD8;
}

GT_FUNCTION(0x08B852E4u, hException_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B852ECu, hException_get_class, Word, (Game &game, Ptr<hException> self)) {
    const u32 value = self->fC;
    if (value == 0u) return hException_the_class(game);
    return value;
}

GT_FUNCTION(0x08B85308u, hString_empty_text, Word, (Game &)) {
    return data_08C87CD8;
}

GT_FUNCTION(0x08B85314u, hString_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B8531Cu, hString_is_simple_value, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B85324u, hString_has_items, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8532Cu, hString_has_elements, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B85334u, hString_has_bytes, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8533Cu, func_08B8533C, Word, (Game &game)) {
    return g_08CDF7D0;
}

GT_FUNCTION(0x08B85348u, hString_assign_object, Word, (Game &game, Ptr<hString> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08B85378u, hString_get_class, Word, (Game &game, Ptr<hString> self)) {
    const u32 value = self->fC;
    if (value == 0u) return hString_the_class(game);
    return value;
}

// The word 12 bytes before the table the object at +0x14 points to.
GT_FUNCTION(0x08B85420u, hString_length, Word, (Game &game, Ptr<hString> self)) {
    const Ptr<Object_08838DA8_1> table = self->f14;
    return word(game, table - 0xCu);
}

// String_free_block(this): free_memory(this, this[1] + 13, 4).
GT_FUNCTION(0x08B8542Cu, String_free_block, Void, (Game &game, u32 ptr)) {
    free_memory(game, ptr);
}

GT_FUNCTION(0x08B85580u, hSymbol_construct, Word, (Game &game, Ptr<hSymbol> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08B855B0u, hArray_construct_4, Word, (Game &game, Ptr<hArray> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

// destroy_holder_range(first, last): gt_core_holder_destroy(p) for each word p in [first, last) (nothing when first == last).
GT_FUNCTION(0x08B856B0u, destroy_holder_range, Void, (Game &game, Ptr<u32> first, u32 last, u32)) {
    if (first == last) return;
    GT_FRAME(0x10u);
    u32 p = first;
    do {
        gt_core_holder_destroy(game, p);
        p += 4u;
    } while (last != p);
}

GT_FUNCTION(0x08B85754u, destroy_vector_holder_range, Void, (Game &game, u32 at, u32 last, u32)) {
    if (last == at) return;
    GT_FRAME(0x10u);
    do {
        gt_core_holder_destroy(game, at);
        at += 4u;
    } while (last != at);
}

GT_FUNCTION(0x08B85A90u, copy_construct_holder_range, Void, (Game &game, u32 begin, u32 end, u32 destination)) {
    GT_FRAME(0x10u);
    {
        u32 source = begin;
        u32 target = destination;
        if (source != end) {
            do {
                const u32 element = source;
                source += 4u;
                if (target != 0u) Holder_copy_3(game, target, element);
                target += 4u;
            } while (source != end);
        }
    }
}

// fill_with_holder_copies(dest, count, value): the same with Holder_copy_3.
GT_FUNCTION(0x08B85AF4u, fill_with_holder_copies, Void, (Game &game, u32 p, u32 count, Ptr<u32> value)) {
    GT_FRAME(0x20u);
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (p != 0u) Holder_copy_3(game, p, value);
        p += 4u;
    } while (count != done);
}

GT_FUNCTION(0x08B85BB8u, hSymbol_destroy, Word, (Game &game, Ptr<hSymbol> self)) {
    self->f0 = pointer_cast<u8>(methods_08CB6B88);
    {
        GT_FRAME(0x10u);
        Symbol_release(game, address_of(self->f14));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// hSymbol_destroy_and_free(this): vtable 0x08CB6B88, Symbol_release(this + 20), SlotObject_destroy(this), then the free of 24 bytes (align 4).
GT_FUNCTION(0x08B85BF0u, hSymbol_destroy_and_free, Void, (Game &game, Ptr<hSymbol> self)) {
    self->f0 = pointer_cast<u8>(methods_08CB6B88);
    {
        GT_FRAME(0x10u);
        (void)Symbol_release(game, address_of(self->f14));
        (void)SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08B85C38u, hAny_destroy, Word, (Game &game, Ptr<hAny> self)) {
    self->f0 = methods_08CB6ED0;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, address_of(self->f14));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08B85C70u, hAny_destroy_and_free, Void, (Game &game, Ptr<hAny> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->f0 = methods_08CB6ED0;
            gt_core_holder_destroy(game, address_of(self->f14));
            SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
        }
    }
    free_memory(game, self);
}

// 0x08B85CB8 (a0 = object): store the vtable, release the 26 pointers at +0x3C..+0xA0 and the one at
// +0x38 through 0x08A5B930, then tail-call 0x08A7D4E4.
GT_FUNCTION(0x08B85CB8u, hClass_destroy, Word, (Game &game, Ptr<Object_089675A0> self)) {
    GT_FRAME(0x10u);
    self->f0 = methods_08CB6FE0;
    if (self + 0x3Cu != 0u && self + 0x3Cu != self + 0xA4u) {
        u32 slot = self + 0xA0u;
        for (u32 count = 0x1Au; count != 0u; --count) {
            const u32 value = Ptr<Object_08A9223C_slot>(slot)->f0[0u];
            if (value != 0u) gt_core_object_release_weak(game, value);
            slot -= 4u;
        }
    }
    const Ptr<Object_08808D54> holder = word(game, self + 0x38u);
    if (holder != 0u) gt_core_object_release_weak(game, holder);
    frame.close();
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

// String_from_text(out, s, n): out = create_chars_from_range(s, end, n, s), end = s + gt_libc_strlen(s, -1) for a non-null s else -1.
// Branches the routes do not take (checked against the asm by hand): a null string (end = -1).
GT_FUNCTION(0x08B85EB8u, String_from_text, Void, (Game &game, Ptr<Object_08B85EB8> out, Ptr<u8> s, u32 n)) {
    GT_FRAME(0x10u);
    u32 end = 0xFFFFFFFFu;
    if (s != 0u) {
        end = s + gt_libc_strlen(game, s);
    }
    const Ptr<Object_0880D054_2> answer = create_chars_from_range(game, s, end);
    out->f0 = answer;
}

// func_08A40BF8 with other constants:
GT_FUNCTION(0x08B85F1Cu, hArray_length, Word, (Game &game, Ptr<hArray> self)) {
    const Ptr<u32> inner = self->f14.f0[0u];
    return static_cast<u32>(static_cast<s32>(self->f14.f0[1u] - inner) >> 2);
}

// reserve_byte_string_capacity(this, wanted): basic_string::reserve for the 1-byte-character string (the data pointer at this[0] has its representation {length, capacity, refcount} at
// data - 0xC). When the capacity already is `wanted` and the string is not shared (refcount <= 0) nothing happens (v0 = the refcount, v1 = the representation). Otherwise the wanted size
// is raised to the length, assign_substring(rep, &frame, wanted - length) makes a private copy of that capacity, the old representation loses a reference (exchange_and_add(data - 4, -1)
// unless it is the shared empty one, freed with String_free_block(rep, &frame) when the count is not positive) and this[0] = the new data.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the capacity already being `wanted` (the `bne` falls through: with a count
// of 0 or less the `blez` ends the function with v0 = the count and v1 = the representation) and a wanted size below the current length (`movn` raises it to the length).
GT_FUNCTION(0x08B864ECu, reserve_byte_string_capacity, Void, (Game &game, Ptr<u32> self, u32 wanted)) {
    constexpr u32 kStringEmpty = &g_08D74FD0;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A8220C> chars = *self;
    const Ptr<Object_08B854DC> rep = chars - 0xCu;
    const u32 capacity = rep->f4;
    if (capacity == wanted) {
        const u32 count = rep->f8;
        if (static_cast<s32>(count) <= 0) return;
    }
    const u32 length = word(game, chars - 0xCu);
    if (wanted < length) wanted = length;
    const Ptr<Object_08A8220C> fresh = assign_substring(game, rep, address_of(local_0), wanted - length);
    const Ptr<Object_08A8220C> old_chars = *self;
    const u32 old_rep = old_chars - 0xCu;
    if (old_rep != kStringEmpty) {
        const u32 count = exchange_and_add(game, old_chars - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) (void)String_free_block(game, old_rep);
    }
    *self = fresh;
}

// hString_assign_value with other constants:
GT_FUNCTION(0x08B86708u, hString_assign_value_2, Void, (Game &game, Ptr<hString> self, Ptr<Object_08B86708_1> object)) {
    constexpr u32 kEmptyStringRep = &g_08D74FD0;
    const Ptr<Object_08B86708_held> held = object->f0;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    if (held == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, held->f0->fC, {address_of(local_4), held});
    (void)String_assign(game, address_of(self->f14), &local_4);
    const u32 data = local_4;
    if (data - 12u == kEmptyStringRep) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0)
        (void)String_free_block(game, data - 12u);  // the sink lies in this frame
}

GT_FUNCTION(0x08B867ACu, func_08B867AC, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B867B4u, stType_empty_text, Word, (Game &)) {
    return data_08C87D00;
}

GT_FUNCTION(0x08B867C0u, stType_object_size, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B867C8u, func_08B867C8, Word, (Game &game, Ptr<Object_08B867C8> self)) {
    const Ptr<Object_08B867C8_vtable> vtable = self->f0;
    const u32 method = vtable->f120;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

GT_FUNCTION(0x08B867DCu, func_08B867DC, Void, (Game &)) {
}

GT_FUNCTION(0x08B867E4u, func_08B867E4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B867ECu, func_08B867EC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B867F4u, func_08B867F4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B867FCu, func_08B867FC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B86804u, stType_get_class, Word, (Game &game, Ptr<Object_08A52660> self)) {
    const u32 value = self->fC;
    if (value == 0u) return stType_the_class(game);
    return value;
}

GT_FUNCTION(0x08B86820u, stStructure_empty_text, Word, (Game &)) {
    return data_08C87D00;
}

GT_FUNCTION(0x08B8682Cu, stStructure_object_size, Word, (Game &)) {
    return 92u;
}

GT_FUNCTION(0x08B86834u, func_08B86834, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8683Cu, stStructure_value_size, Word, (Game &game, Ptr<stStructure> self)) {
    return self->f38.f4.f14;
}

GT_FUNCTION(0x08B86844u, stStructure_get_class, Word, (Game &game, Ptr<stStructure> self)) {
    const u32 value = self->fC;
    if (value == 0u) return stStructure_the_class(game);
    return value;
}

GT_FUNCTION(0x08B86860u, stRecord_empty_text, Word, (Game &)) {
    return data_08C87D00;
}

GT_FUNCTION(0x08B8686Cu, stRecord_object_size, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08B86874u, stRecord_has_bytes, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8687Cu, stRecord_has_items, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B86884u, stRecord_get_class, Word, (Game &game, Ptr<Object_08A54104_1> self)) {
    const u32 value = self->fC;
    if (value == 0u) return stRecord_the_class(game);
    return value;
}

GT_FUNCTION(0x08B868A0u, stByte_empty_text, Word, (Game &)) {
    return data_08C87D00;
}

GT_FUNCTION(0x08B868ACu, stByte_object_size, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B868B4u, stByte_value_size, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B868BCu, func_08B868BC, Word, (Game &game)) {
    return g_08CDF7FC;
}

GT_FUNCTION(0x08B868C8u, stByte_get_class, Word, (Game &game, Ptr<stByte> self)) {
    const u32 value = self->fC;
    if (value == 0u) return stByte_the_class(game);
    return value;
}

GT_FUNCTION(0x08B868E4u, stInt_empty_text, Word, (Game &)) {
    return data_08C87D00;
}

GT_FUNCTION(0x08B868F0u, stInt_object_size, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B868F8u, stInt_value_size, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B86900u, func_08B86900, Word, (Game &game)) {
    return g_08CDF7F4;
}

GT_FUNCTION(0x08B8690Cu, stInt_get_class, Word, (Game &game, Ptr<stInt> self)) {
    const u32 value = self->fC;
    if (value == 0u) return stInt_the_class(game);
    return value;
}

GT_FUNCTION(0x08B86928u, stUInt_empty_text, Word, (Game &)) {
    return data_08C87D00;
}

GT_FUNCTION(0x08B86934u, stUInt_object_size, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B8693Cu, stUInt_value_size, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B86944u, func_08B86944, Word, (Game &game)) {
    return g_08CDF7E4;
}

GT_FUNCTION(0x08B86950u, stUInt_get_class, Word, (Game &game, Ptr<stUInt> self)) {
    const u32 value = self->fC;
    if (value == 0u) return stUInt_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8696Cu, stLong_empty_text, Word, (Game &)) {
    return data_08C87D00;
}

GT_FUNCTION(0x08B86978u, stLong_object_size, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B86980u, stLong_value_size, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08B86988u, func_08B86988, Word, (Game &game)) {
    return g_08CDF7F0;
}

GT_FUNCTION(0x08B86994u, stLong_get_class, Word, (Game &game, Ptr<stLong> self)) {
    const u32 value = self->fC;
    if (value == 0u) return stLong_the_class(game);
    return value;
}

GT_FUNCTION(0x08B869B0u, stULong_empty_text, Word, (Game &)) {
    return data_08C87D00;
}

GT_FUNCTION(0x08B869BCu, stULong_object_size, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B869C4u, stULong_value_size, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08B869CCu, func_08B869CC, Word, (Game &game)) {
    return g_08CDF7E0;
}

GT_FUNCTION(0x08B869D8u, stULong_get_class, Word, (Game &game, Ptr<stULong> self)) {
    const u32 value = self->fC;
    if (value == 0u) return stULong_the_class(game);
    return value;
}

GT_FUNCTION(0x08B869F4u, stShort_empty_text, Word, (Game &)) {
    return data_08C87D00;
}

GT_FUNCTION(0x08B86A00u, stShort_object_size, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B86A08u, stShort_value_size, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B86A10u, func_08B86A10, Word, (Game &game)) {
    return g_08CDF7F8;
}

GT_FUNCTION(0x08B86A1Cu, stShort_get_class, Word, (Game &game, Ptr<stShort> self)) {
    const u32 value = self->fC;
    if (value == 0u) return stShort_the_class(game);
    return value;
}

GT_FUNCTION(0x08B86A38u, stFloat_empty_text, Word, (Game &)) {
    return data_08C87D00;
}

GT_FUNCTION(0x08B86A44u, stFloat_object_size, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B86A4Cu, stFloat_value_size, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B86A54u, func_08B86A54, Word, (Game &game)) {
    return g_08CDF7DC;
}

GT_FUNCTION(0x08B86A60u, stFloat_get_class, Word, (Game &game, Ptr<stFloat> self)) {
    const u32 value = self->fC;
    if (value == 0u) return stFloat_the_class(game);
    return value;
}

GT_FUNCTION(0x08B86A7Cu, stString_empty_text, Word, (Game &)) {
    return data_08C87D00;
}

GT_FUNCTION(0x08B86A88u, stString_object_size, Word, (Game &)) {
    return 60u;
}

GT_FUNCTION(0x08B86A90u, stString_value_size, Word, (Game &game, Ptr<stString> self)) {
    return self->f38;
}

GT_FUNCTION(0x08B86A98u, func_08B86A98, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B86AA0u, func_08B86AA0, Word, (Game &game)) {
    return g_08CDF7D4;
}

GT_FUNCTION(0x08B86AACu, stString_get_class, Word, (Game &game, Ptr<stString> self)) {
    const u32 value = self->fC;
    if (value == 0u) return stString_the_class(game);
    return value;
}

GT_FUNCTION(0x08B86AC8u, stArray_empty_text, Word, (Game &)) {
    return data_08C87D00;
}

GT_FUNCTION(0x08B86AD4u, stArray_object_size, Word, (Game &)) {
    return 68u;
}

GT_FUNCTION(0x08B86ADCu, func_08B86ADC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B86AE4u, func_08B86AE4, Word, (Game &game, Ptr<stArray> self)) {
    return self->f3C;
}

GT_FUNCTION(0x08B86AECu, stArray_get_class, Word, (Game &game, Ptr<stArray> self)) {
    const u32 value = self->fC;
    if (value == 0u) return stArray_the_class(game);
    return value;
}

GT_FUNCTION(0x08B86B08u, hInt_empty_text, Word, (Game &)) {
    return data_08C87D00;
}

GT_FUNCTION(0x08B86B14u, hInt_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B86B1Cu, hInt_is_simple_value, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B86B24u, hInt_number_rank, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B86B2Cu, func_08B86B2C, Word, (Game &game)) {
    return g_08CDF7F4;
}

GT_FUNCTION(0x08B86B38u, hInt_assign_object, Word, (Game &game, Ptr<hInt> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08B86BBCu, hInt_has_bytes, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B86BC4u, hInt_byte_count, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B86BCCu, hInt_get_class, Word, (Game &game, Ptr<hInt> self)) {
    const u32 value = self->fC;
    if (value == 0u) return hInt_the_class(game);
    return value;
}

GT_FUNCTION(0x08B86C54u, func_08B86C54, Word, (Game &game, Ptr<stStructure> self)) {
    return self->f38.f4.f10;
}

// stRecord_key_count with other constants:
GT_FUNCTION(0x08B86DB8u, stRecord_forward_to_held_object, Void, (Game &game, Ptr<Object_08A54104_1> self)) {
    const Ptr<Object_08A56358_result> object = self->f14;
    if (object == 0u) {
        GT_FRAME(0x10u);
        (void)gt_core_null_object_check(game);
    }
    call_pointer(game, object->f0->fEC, {object});
}

// The count at +0x3C times the virtual size of the object at +0x38.
GT_FUNCTION(0x08B86DFCu, stArray_value_size, Word, (Game &game, Ptr<stArray> self)) {
    GT_FRAME(0x10u);
    const Ptr<stArray> object = self->f38;
    const u32 count = self->f3C;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08B86DFC_table> table = object->f0;
    const u32 size = call_pointer(game, table->f120, {object}).v0;
    return count * size;
}

GT_FUNCTION(0x08B86E58u, construct_holder_from_source, Void, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_08A85834(game, address_of(local_0), source);
    (void)Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

// func_XXXXXXXX (holder_pair): see holder_pair.
GT_FUNCTION(0x08B86E98u, call_named_method_with_argument, Void, (Game &game, Ptr<Object_08808D54> target, u32 text, Ptr<u32> argument)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A69B3C, local_8, 8u);
    GT_LOCAL(Object_08A7C5C8_1, local_C, 0xCu);
    (void)Symbol_from_text(game, &local_8, text);
    (void)func_08A85834(game, address_of(local_0), argument);
    (void)construct_holder_from_source(game, address_of(local_4), address_of(local_0));
    (void)build_defined_value_pair(game, address_of(local_C), address_of(local_8), address_of(local_4));
    (void)call_method_with_resolved_value(game, target, &local_C);
    (void)gt_core_holder_destroy(game, &local_C.f0);
    (void)gt_core_holder_destroy(game, &local_4);
    (void)gt_core_holder_destroy(game, &local_0);
    Symbol_release(game, &local_8.f0);
}

// create_named_structure_2(target, text, a2): a holder on the frame is filled (Symbol_from_text(&holder)), a 0x5C-byte object from allocate_memory(0x5C, 4) is built by stStructure_construct(object, &holder, a2), its
// address is stored in a second frame word and Holder_copy_6(target, &that) takes it; Symbol_release(&holder) destroys the holder.
GT_FUNCTION(0x08B86F3Cu, create_named_structure_2, Void, (Game &game, u32 target, u32 text, u32 third)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, holder, 0u);
    const u32 slot = frame.at(4u);
    Symbol_from_text(game, &holder, text);
    const Ptr<stStructure> object = allocate_memory(game, 0x5Cu, 4u);
    stStructure_construct(game, object, address_of(holder), third);
    put(game, slot, object);
    Holder_copy_6(game, target, slot);
    Symbol_release(game, &holder.f0);
}

// func_XXXXXXXX (new_holder_temp_a2): see new_holder_temp (constructor, vtable); the extra argument is a2.
GT_FUNCTION(0x08B86FB0u, register_named_method, Word, (Game &game, Ptr<Object_08808D54> target, u32 text, u32 extra)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    GT_LOCAL(Object_08A69B3C, local_8, 8u);
    Symbol_from_text(game, &local_8, text);
    const Ptr<Object_089382B0_1> object = allocate_memory(game, 24u, 4u);
    Class_08CD42B8_construct(game, address_of(object->f0), address_of(local_8));
    object->f0 = methods_08CD4658;
    object->f14 = extra;
    Symbol_release(game, &local_8.f0);
    local_0 = object;
    func_08A5D414(game, &local_4.f0, address_of(local_0));
    call_method_with_resolved_value(game, target, &local_4);
    return gt_core_holder_destroy(game, &local_4.f0);
}

// register_named_member (new_holder_temp_a3): the same body with the extra argument taken from a3, a shape of its own (the word that moves the argument differs).
GT_FUNCTION(0x08B8705Cu, register_named_member, Word, (Game &game, Ptr<Object_08808D54> target, u32 text, u32, u32 extra)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    GT_LOCAL(Object_08A69B3C, local_8, 8u);
    Symbol_from_text(game, &local_8, text);
    const Ptr<Object_08A9718C> object = allocate_memory(game, 24u, 4u);
    Class_08CD4120_construct(game, address_of(object->f0), address_of(local_8));
    object->f0 = methods_08CD45C8;
    object->f14 = extra;
    Symbol_release(game, &local_8.f0);
    local_0 = object;
    func_08A5D414(game, &local_4.f0, address_of(local_0));
    call_method_with_resolved_value(game, target, &local_4);
    return gt_core_holder_destroy(game, &local_4.f0);
}

// func_XXXXXXXX (pair_call_e): see pair_call_e (pair, callee).
GT_FUNCTION(0x08B87108u, register_native_method, Word, (Game &game, Ptr<Object_08808D54> target, u32 text, u32 address)) {
    const u32 pair_second = g_08C87D08;
    const u32 pair_first = method_08C87D04[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0u), pair_first);
    put(game, frame.at(4u), pair_second);
    return register_named_member(game, target, text, frame.at(0u), address);
}

GT_FUNCTION(0x08B87140u, stType_destroy, Word, (Game &game, Ptr<Object_08A52660> self)) {
    self->f0 = methods_08CB7440;
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

GT_FUNCTION(0x08B87150u, stType_destroy_and_free, Void, (Game &game, Ptr<Object_08A52660> self)) {
    self->f0 = methods_08CB7440;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08B8718Cu, stArray_destroy_and_free, Void, (Game &game, Ptr<stArray> self)) {
    {
        GT_FRAME(0x10u);
        self->f0 = pointer_cast<Object_08B86DFC_table>(methods_08CB8400);
        gt_core_holder_destroy(game, address_of(self->f38));
        self->f0 = pointer_cast<Object_08B86DFC_table>(methods_08CB7440);
        hModule_destroy_2(game, pointer_cast<hModule>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08B871E0u, stByte_destroy, Word, (Game &game, Ptr<stByte> self)) {
    self->f0 = methods_08CB7440;
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

GT_FUNCTION(0x08B871F0u, stByte_destroy_and_free, Void, (Game &game, Ptr<stByte> self)) {
    self->f0 = methods_08CB7440;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08B8722Cu, stInt_destroy, Word, (Game &game, Ptr<stInt> self)) {
    self->f0 = methods_08CB7440;
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

GT_FUNCTION(0x08B8723Cu, stInt_destroy_and_free, Void, (Game &game, Ptr<stInt> self)) {
    self->f0 = methods_08CB7440;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08B87278u, stUInt_destroy, Word, (Game &game, Ptr<stUInt> self)) {
    self->f0 = methods_08CB7440;
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

GT_FUNCTION(0x08B87288u, stUInt_destroy_and_free, Void, (Game &game, Ptr<stUInt> self)) {
    self->f0 = methods_08CB7440;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08B872C4u, stLong_destroy, Word, (Game &game, Ptr<stLong> self)) {
    self->f0 = methods_08CB7440;
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

GT_FUNCTION(0x08B872D4u, stLong_destroy_and_free, Void, (Game &game, Ptr<stLong> self)) {
    self->f0 = methods_08CB7440;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08B87310u, stULong_destroy, Word, (Game &game, Ptr<stULong> self)) {
    self->f0 = methods_08CB7440;
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

GT_FUNCTION(0x08B87320u, stULong_destroy_and_free, Void, (Game &game, Ptr<stULong> self)) {
    self->f0 = methods_08CB7440;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08B8735Cu, stShort_destroy, Word, (Game &game, Ptr<stShort> self)) {
    self->f0 = methods_08CB7440;
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

GT_FUNCTION(0x08B8736Cu, stShort_destroy_and_free, Void, (Game &game, Ptr<stShort> self)) {
    self->f0 = methods_08CB7440;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08B873A8u, stFloat_destroy, Word, (Game &game, Ptr<stFloat> self)) {
    self->f0 = methods_08CB7440;
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

GT_FUNCTION(0x08B873B8u, stFloat_destroy_and_free, Void, (Game &game, Ptr<stFloat> self)) {
    self->f0 = methods_08CB7440;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08B873F4u, stString_destroy, Word, (Game &game, Ptr<stString> self)) {
    self->f0 = methods_08CB7440;
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

GT_FUNCTION(0x08B87404u, stString_destroy_and_free, Void, (Game &game, Ptr<stString> self)) {
    self->f0 = methods_08CB7440;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08B87484u, hULong_empty_text, Word, (Game &)) {
    return data_08C87D0C;
}

GT_FUNCTION(0x08B87490u, hULong_object_size, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08B87498u, hULong_is_simple_value, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B874A0u, hULong_number_rank, Word, (Game &)) {
    return 7u;
}

GT_FUNCTION(0x08B874A8u, func_08B874A8, Word, (Game &game)) {
    return g_08CDF7E0;
}

GT_FUNCTION(0x08B874B4u, hULong_has_bytes, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B874BCu, hULong_byte_count, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08B874C4u, hULong_get_class, Word, (Game &game, Ptr<hULong> self)) {
    const u32 value = self->fC;
    if (value == 0u) return hULong_the_class(game);
    return value;
}

GT_FUNCTION(0x08B874E0u, func_08B874E0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B874E8u, func_08B874E8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B874F0u, func_08B874F0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B874F8u, hMap_empty_text, Word, (Game &)) {
    return data_08C87D0C;
}

GT_FUNCTION(0x08B87504u, hMap_object_size, Word, (Game &)) {
    return 52u;
}

GT_FUNCTION(0x08B8750Cu, hMap_has_items, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B87554u, hMap_has_keys, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8755Cu, func_08B8755C, Word, (Game &game)) {
    return g_08CDF7C8;
}

GT_FUNCTION(0x08B87568u, hMap_assign_object, Word, (Game &game, Ptr<Object_08A80F84> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08B87598u, hMap_get_class, Word, (Game &game, Ptr<Object_08A80F84> self)) {
    const u32 value = self->fC;
    if (value == 0u) return hMap_the_class(game);
    return value;
}

GT_FUNCTION(0x08B875B4u, mDomNode_empty_text, Word, (Game &)) {
    return data_08C87D0C;
}

GT_FUNCTION(0x08B875C0u, mDomNode_object_size, Word, (Game &)) {
    return 72u;
}

GT_FUNCTION(0x08B875C8u, mDomNode_has_items, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B875D0u, mDomNode_get_class, Word, (Game &game, Ptr<mDomNode> self)) {
    const u32 value = self->fC;
    if (value == 0u) return mDomNode_the_class(game);
    return value;
}

GT_FUNCTION(0x08B875ECu, mDomNodeList_empty_text, Word, (Game &)) {
    return data_08C87D0C;
}

GT_FUNCTION(0x08B875F8u, mDomNodeList_object_size, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08B87600u, mDomNodeList_has_items, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B87608u, mDomNodeList_get_class, Word, (Game &game, Ptr<mDomNodeList> self)) {
    const u32 value = self->fC;
    if (value == 0u) return mDomNodeList_the_class(game);
    return value;
}

GT_FUNCTION(0x08B87624u, mXml_empty_text, Word, (Game &)) {
    return data_08C87D0C;
}

GT_FUNCTION(0x08B87630u, mXml_object_size, Word, (Game &)) {
    return 1072u;
}

GT_FUNCTION(0x08B87638u, mXml_get_class, Word, (Game &game, Ptr<mXml> self)) {
    const u32 value = self->fC;
    if (value == 0u) return mXml_the_class(game);
    return value;
}

GT_FUNCTION(0x08B87654u, hMapArray_empty_text, Word, (Game &)) {
    return data_08C87D0C;
}

GT_FUNCTION(0x08B87660u, hMapArray_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B87668u, hMapArray_get_class, Word, (Game &game, Ptr<hMapArray> self)) {
    const u32 value = self->fC;
    if (value == 0u) return hMapArray_the_class(game);
    return value;
}

GT_FUNCTION(0x08B87684u, func_08B87684, Word, (Game &)) {
    return data_08C87D0C;
}

GT_FUNCTION(0x08B87690u, func_08B87690, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B87698u, hULong_assign_object, Word, (Game &game, Ptr<hULong> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

// Calls the callback at +0x14 with the two arguments moved down and zeros after them.
GT_FUNCTION(0x08B876C8u, func_08B876C8, Word, (Game &game, Ptr<Object_08B87684> self, u32 first, u32 second)) {
    const u32 callback = self->f14;
    return call_address(game, callback, {first, second, 0u, 0u}).v0;
}

GT_FUNCTION(0x08B876E0u, destroy_dom_holder_range, Void, (Game &game, Ptr<u32> first, u32 last, u32)) {
    if (first == last) return;
    GT_FRAME(0x10u);
    u32 p = first;
    do {
        gt_core_holder_destroy(game, p);
        p += 4u;
    } while (last != p);
}

// Destroy an object with two holders (20 instructions): this[0] = vtable; the holders at this + 0x18 and this + 0x14 are released (gt_core_holder_destroy), then
// SlotObject_destroy(this) and the free tail call (this, 0x1C, 4). v0 / v1 / f0 are SlotObject_destroy's.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08B87724u, hMapArray_destroy_and_free, Void, (Game &game, Ptr<hMapArray> self)) {
    self->f0 = methods_08CB8BD8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, self + 0x18u);
        gt_core_holder_destroy(game, address_of(self->f14));
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

// Class_08CB8CE8_call_with_empty_holder(this, a, b): a local holder (Holder_make_empty) is passed to this->vtable[6](holder, a, 1, b), then destroyed; v0 = the destroy's result.
GT_FUNCTION(0x08B87774u, Class_08CB8CE8_call_with_empty_holder, Word, (Game &game, Ptr<Object_08B87684> self, u32 a, u32 b)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)Holder_make_empty(game, address_of(local_0));
    (void)call_pointer(game, self->f18, {address_of(local_0), a, 1u, b});
    return gt_core_holder_destroy(game, &local_0);
}

// func_XXXXXXXX (pair_call): see pair_call.
GT_FUNCTION(0x08B878E8u, register_attribute, Word, (Game &game, Ptr<Object_08808D54> owner, u32 text, u32 first_address, u32 second_address)) {
    GT_FRAME(0x20u);
    const u32 pair_second = g_08C87D14;
    const u32 pair_first = method_08C87D10[0u];
    put(game, frame.at(0u), pair_first);
    put(game, frame.at(4u), pair_second);
    return register_two_value_member(game, owner, text, frame.at(0u), first_address, second_address);
}

GT_FUNCTION(0x08B87924u, Class_08CB8CE8_destroy, Word, (Game &game, Ptr<Object_08B87684> self)) {
    self->f0 = methods_08CB8CE8;
    return func_08A982D4(game, address_of(self->f0));
}

GT_FUNCTION(0x08B87934u, Class_08CB8CE8_destroy_and_free, Void, (Game &game, Ptr<Object_08B87684> self)) {
    self->f0 = methods_08CB8CE8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08B87970u, mDomNodeList_destroy, Word, (Game &game, Ptr<mDomNodeList> self)) {
    GT_FRAME(0x20u);
    self->f0 = methods_08CB89B8;
    destroy_dom_holder_range(game, self->f14.f0, self->f14.f4, frame.at(0u));
    const u32 begin = self->f14.f0;
    if (begin != 0u) free_memory(game, begin);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// mDomNodeList_destroy_and_free(this) (34 instructions): this[0] = vtable; destroy_dom_holder_range(this[0x14], this[0x18], &frame) runs (a0 = this[0x14] is loaded in the delay slot),
// then, when this[0x14] (reloaded) is not null, free_memory(this[0x14], ((this[0x1C] - this[0x14]) >> 2) << 2, 4) frees the storage; SlotObject_destroy(this) and the
// block free free_memory(this, 0x20, 4) follow (their result is v0).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null storage pointer (the `beqz` lands on `jal SlotObject_destroy`; the
// delay slot only computes the size).
GT_FUNCTION(0x08B879E8u, mDomNodeList_destroy_and_free, Void, (Game &game, Ptr<mDomNodeList> self)) {
    GT_FRAME(0x20u);
    self->f0 = methods_08CB89B8;
    const u32 second = self->f14.f4;
    (void)destroy_dom_holder_range(game, self->f14.f0, second, frame.at(0u));
    const u32 storage = self->f14.f0;
    if (storage != 0u) (void)free_memory(game, storage);
    (void)SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    free_memory(game, self);
}

GT_FUNCTION(0x08B87A70u, hMapArray_destroy, Word, (Game &game, Ptr<hMapArray> self)) {
    {
        GT_FRAME(0x10u);
        self->f0 = methods_08CB8BD8;
        gt_core_holder_destroy(game, self + 0x18u);
        gt_core_holder_destroy(game, address_of(self->f14));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08B87AB0u, destroy_dom_second_member_subtree, Void, (Game &game, Ptr<Object_0896BF44> context, Ptr<Object_08B5F174> node)) {
    GT_FRAME(0x30u);
    if (node != 0u) {
        do {
            destroy_dom_second_member_subtree(game, context, node->fC.f0);
            const Ptr<Object_08B5F174> next = node->f8.f0;
            gt_core_holder_destroy(game, node + 0x14u);
            {
                Ptr<Object_08838DA8_1> data = node->f10.f0;
                const u32 representation = data - 0xCu;
                if (representation != &g_08D74FD0) {
                    const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                    if (remaining <= 0) String_free_block(game, representation);
                }
            }
            free_memory(game, node);
            node = next;
        } while (node != 0u);
    }
}

GT_FUNCTION(0x08B87B60u, destroy_dom_first_member_subtree, Void, (Game &game, Ptr<Object_08B87B60> context, Ptr<Object_08B87B60_1> node)) {
    GT_FRAME(0x30u);
    if (node != 0u) {
        do {
            destroy_dom_first_member_subtree(game, context, node->fC);
            const Ptr<Object_08B87B60_1> next = node->f8;
            gt_core_holder_destroy(game, address_of(node->f14));
            {
                u32 data = node->f10;
                const u32 representation = data - 0xCu;
                if (representation != &g_08D74FD0) {
                    const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                    if (remaining <= 0) String_free_block(game, representation);
                }
            }
            free_memory(game, node);
            node = next;
        } while (node != 0u);
    }
}

// mDomNode_destroy_and_free(this): this[0] = vtable; the string at this[0x11] is released (a representation other than the shared empty one 0x08D74FD0 loses a reference,
// exchange_and_add(string - 4, -1), and is freed with String_free_block(rep, &frame) when the count is not positive); destroy_dom_first_member_subtree(this + 0x2C, ...[2]),
// destroy_dom_second_member_subtree(this + 0x14, ...[2]) destroy two members, SlotObject_destroy(this) and the free (this, 0x48, 4). v0 / v1 / f0 are the free's.
// Branches: both outcomes of every test occur in the compared cases.
GT_FUNCTION(0x08B87C10u, mDomNode_destroy_and_free, Void, (Game &game, Ptr<mDomNode> self)) {
    GT_FRAME(0x20u);
    const u32 string = word(game, self + 0x44u);
    const u32 rep = string - 0xCu;
    self->f0 = methods_08CB88A8;
    if (rep != &g_08D74FD0) {
        const u32 count = exchange_and_add(game, string - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) (void)String_free_block(game, rep);
    }
    destroy_dom_first_member_subtree(game, self + 0x2Cu, self->f14.f4.f10.fC);
    destroy_dom_second_member_subtree(game, address_of(self->f14), pointer_cast<Object_08B5F174>(self->f14.f4.f4.f0));
    SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    free_memory(game, self);
}

// 0x08B87CAC (a0 = the object, a destructor): the vtable 0x08CB88A8 is stored at *this, the block at +0x44 (its -0xC
// not being 0x08D74FD0) released through exchange_and_add(block - 4, -1) and, unless that answered positive,
// String_free_block(block - 0xC, sp); then destroy_dom_first_member_subtree(this + 0x2C, word +0x34), destroy_dom_second_member_subtree(this + 0x14, word +0x1C) and
// SlotObject_destroy(this), whose answer is v0.
GT_FUNCTION(0x08B87CACu, mDomNode_destroy, Word, (Game &game, Ptr<mDomNode> self)) {
    GT_FRAME(0x20u);
    const u32 block = word(game, self + 0x44u);
    self->f0 = methods_08CB88A8;
    const u32 inner = block - 0xCu;
    if (inner != &g_08D74FD0) {
        const u32 reference = exchange_and_add(game, block - 4u, 0xFFFFFFFFu);
        if (signed_of(reference) <= 0) String_free_block(game, inner);
    }
    const Ptr<Object_08B87B60> first_member = self + 0x2Cu;
    const Ptr<Object_0896BF44> second_member = address_of(self->f14);
    destroy_dom_first_member_subtree(game, first_member, first_member->f8);
    destroy_dom_second_member_subtree(game, second_member, pointer_cast<Object_08B5F174>(second_member->f4.f4.f0));
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08B87D38u, mEvent_empty_text, Word, (Game &)) {
    return data_08C87D18;
}

GT_FUNCTION(0x08B87D44u, mEvent_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B87D4Cu, func_08B87D4C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B87D54u, func_08B87D54, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B87D5Cu, mEvent_get_class, Word, (Game &game, Ptr<mEvent> self)) {
    const u32 value = self->fC;
    if (value == 0u) return mEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08B87D78u, mTransform_empty_text, Word, (Game &)) {
    return data_08C87D18;
}

GT_FUNCTION(0x08B87D84u, mTransform_object_size, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B87D8Cu, mTransform_get_class, Word, (Game &game, Ptr<mTransform> self)) {
    const u32 value = self->fC;
    if (value == 0u) return mTransform_the_class(game);
    return value;
}

GT_FUNCTION(0x08B87DA8u, mNode_empty_text, Word, (Game &)) {
    return data_08C87D18;
}

GT_FUNCTION(0x08B87DB4u, mNode_object_size, Word, (Game &)) {
    return 100u;
}

GT_FUNCTION(0x08B87DBCu, func_08B87DBC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B87DC4u, func_08B87DC4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B87DCCu, func_08B87DCC, Void, (Game &)) {
}

GT_FUNCTION(0x08B87DD4u, func_08B87DD4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B87DDCu, func_08B87DDC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B87DE4u, func_08B87DE4, Void, (Game &)) {
}

GT_FUNCTION(0x08B87DECu, func_08B87DEC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B87DF4u, func_08B87DF4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B87DFCu, mNode_get_class, Word, (Game &game, Ptr<mNode> self)) {
    const u32 value = self->fC;
    if (value == 0u) return mNode_the_class(game);
    return value;
}

GT_FUNCTION(0x08B87E18u, mActor_empty_text, Word, (Game &)) {
    return data_08C87D18;
}

GT_FUNCTION(0x08B87E24u, mActor_object_size, Word, (Game &)) {
    return 120u;
}

GT_FUNCTION(0x08B87E2Cu, func_08B87E2C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B87E34u, func_08B87E34, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B87E3Cu, func_08B87E3C, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B87E44u, mActor_get_class, Word, (Game &game, Ptr<mActor> self)) {
    const u32 value = self->fC;
    if (value == 0u) return mActor_the_class(game);
    return value;
}

GT_FUNCTION(0x08B87E60u, mWidget_empty_text, Word, (Game &)) {
    return data_08C87D18;
}

GT_FUNCTION(0x08B87E6Cu, mWidget_object_size, Word, (Game &)) {
    return 240u;
}

GT_FUNCTION(0x08B87E74u, func_08B87E74, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B87E7Cu, func_08B87E7C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B87E84u, func_08B87E84, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B87E8Cu, func_08B87E8C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B87E94u, func_08B87E94, Word, (Game &)) {
    return 0u;
}

// attach_child_before on the member at +0x84
GT_FUNCTION(0x08B87E9Cu, func_08B87E9C, Word, (Game &game, Ptr<mWidget> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object, Ptr<Object_08808D54> extra)) {
    return attach_child_before(game, address_of(self->f84), flag, object, extra);
}

// retain_handle_object_and_grandparent on the member at +0x84
GT_FUNCTION(0x08B87EA4u, func_08B87EA4, Word, (Game &game, Ptr<mWidget> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object)) {
    return retain_handle_object_and_grandparent(game, address_of(self->f84), flag, object);
}

// func_089B8EDC on the member at +0x84
GT_FUNCTION(0x08B87EACu, func_08B87EAC, Word, (Game &game, Ptr<mWidget> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object)) {
    return func_089B8EDC(game, address_of(self->f84), flag, object);
}

// replace_child on the member at +0x84
GT_FUNCTION(0x08B87EB4u, func_08B87EB4, Word, (Game &game, Ptr<mWidget> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object, Ptr<Object_08808D54> other)) {
    return replace_child(game, address_of(self->f84), flag, object, other);
}

GT_FUNCTION(0x08B87EBCu, func_08B87EBC, Void, (Game &game, Ptr<mWidget> self, Ptr<Object_08809BB0_1> a1)) {
    process_list_nodes(game, address_of(self->f84), a1);
}

GT_FUNCTION(0x08B87EC4u, func_08B87EC4, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B87ECCu, func_08B87ECC, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B87ED4u, mWidget_get_class, Word, (Game &game, Ptr<mWidget> self)) {
    const u32 value = self->fC;
    if (value == 0u) return mWidget_the_class(game);
    return value;
}

GT_FUNCTION(0x08B87EF0u, mPaintingBooth_empty_text, Word, (Game &)) {
    return data_08C87D18;
}

GT_FUNCTION(0x08B87EFCu, mPaintingBooth_object_size, Word, (Game &)) {
    return 240u;
}

GT_FUNCTION(0x08B87F04u, mPaintingBooth_get_class, Word, (Game &game, Ptr<mPaintingBooth> self)) {
    const u32 value = self->fC;
    if (value == 0u) return mPaintingBooth_the_class(game);
    return value;
}

GT_FUNCTION(0x08B87F20u, mRaceDisplayFace_empty_text, Word, (Game &)) {
    return data_08C87D18;
}

GT_FUNCTION(0x08B87F2Cu, mRaceDisplayFace_object_size, Word, (Game &)) {
    return 240u;
}

GT_FUNCTION(0x08B87F34u, mRaceDisplayFace_get_class, Word, (Game &game, Ptr<mRaceDisplayFace> self)) {
    const u32 value = self->fC;
    if (value == 0u) return mRaceDisplayFace_the_class(game);
    return value;
}

GT_FUNCTION(0x08B87F50u, mComposite_empty_text, Word, (Game &)) {
    return data_08C87D18;
}

GT_FUNCTION(0x08B87F5Cu, mComposite_object_size, Word, (Game &)) {
    return 288u;
}

GT_FUNCTION(0x08B87F64u, func_08B87F64, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B87F6Cu, func_08B87F6C, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B87F74u, func_08B87F74, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B87F7Cu, func_08B87F7C, Word, (Game &game, Ptr<Object_08B87F7C> self)) {
    return self->f110 & 1u;
}

// attach_child_before on the member at +0xE8
GT_FUNCTION(0x08B87F88u, func_08B87F88, Word, (Game &game, Ptr<Object_08B87F88> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object, Ptr<Object_08808D54> extra)) {
    return attach_child_before(game, address_of(self->fE8), flag, object, extra);
}

// retain_handle_object_and_grandparent on the member at +0xE8
GT_FUNCTION(0x08B87F90u, func_08B87F90, Word, (Game &game, Ptr<Object_08B87F90> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object)) {
    return retain_handle_object_and_grandparent(game, address_of(self->fE8), flag, object);
}

// func_089B8EDC on the member at +0xE8
GT_FUNCTION(0x08B87F98u, func_08B87F98, Word, (Game &game, Ptr<Object_08B87F98> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object)) {
    return func_089B8EDC(game, address_of(self->fE8), flag, object);
}

// replace_child on the member at +0xE8
GT_FUNCTION(0x08B87FA0u, func_08B87FA0, Word, (Game &game, Ptr<Object_08B87FA0> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object, Ptr<Object_08808D54> other)) {
    return replace_child(game, address_of(self->fE8), flag, object, other);
}

GT_FUNCTION(0x08B87FA8u, func_08B87FA8, Void, (Game &game, Ptr<Object_08B87FA8> self, Ptr<Object_08809BB0_1> a1)) {
    process_list_nodes(game, address_of(self->fE8), a1);
}

GT_FUNCTION(0x08B87FB0u, mComposite_get_class, Word, (Game &game, Ptr<mComposite> self)) {
    const u32 value = self->fC;
    if (value == 0u) return mComposite_the_class(game);
    return value;
}

GT_FUNCTION(0x08B87FCCu, mRenderControl_empty_text, Word, (Game &)) {
    return data_08C87D18;
}

GT_FUNCTION(0x08B87FD8u, mRenderControl_object_size, Word, (Game &)) {
    return 288u;
}

GT_FUNCTION(0x08B87FE0u, mRenderControl_get_class, Word, (Game &game, Ptr<mRenderControl> self)) {
    const u32 value = self->fC;
    if (value == 0u) return mRenderControl_the_class(game);
    return value;
}

GT_FUNCTION(0x08B87FFCu, mRenderControlFace_empty_text, Word, (Game &)) {
    return data_08C87D18;
}

} // namespace gt::game
