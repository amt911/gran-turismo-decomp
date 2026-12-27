// Functions from 08B84000 on, in address order.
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

#include <bit>

namespace gt::game {

using namespace structured;

// func_08B83FF4 with other constants:
GT_FUNCTION(0x08B84050u, func_08B84050, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    constexpr u32 kFlag = 0x08D740F8u;
    constexpr u32 kBlock = 0x08D74100u;
    const u32 flag = word(game, kFlag);
    if (flag == 0u) return 0x80420100u;
    Frame frame(game, 0x10u);
    return call_address(game, 0x08C7B0E0u, {kBlock, a0, a1, a2, a3, 0x08D70000u, 0x80420000u, 0x80420100u}).v0;
}

// 0x08B840AC (a0, a1; v0 =): when the handler stored at 0x08D740F8 is set, 0x08C7B0B0(0x08D74100, a0, a1, 0x80420100) gives
// the result; otherwise 0x80420100 is the result (and v1 stays 0x80420000).
GT_FUNCTION(0x08B840ACu, func_08B840AC, Void, (Game &game, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    constexpr u32 kBase = 0x80420000u;
    constexpr u32 kArgument = kBase | 0x100u;
    u32 result = kArgument;
    if (word(game, 0x08D740F8u) != 0u) result = call_address(game, 0x08C7B0B0u, {0x08D74100u, first, second, kArgument}).v0;
}

GT_FUNCTION(0x08B841D0u, func_08B841D0, Word, (Game &game, u32 first, u32 second)) {
    constexpr u32 kLastArgument = 0x80420100u;
    constexpr u32 kGateWord = 0x08D740F8u;
    constexpr u32 kTable = 0x08D74100u;
    Frame frame(game, 0x10u);
    u32 result = kLastArgument;
    if (word(game, kGateWord) != 0u) result = call_address(game, 0x08C7B060u, {kTable, first, second, result}).v0;
    return result;
}

// func_08B8421C(a, b, c): 0x80420100 while the ready word is 0, else func_08C7B0C0(block, a, b, c).
GT_FUNCTION(0x08B8421Cu, func_08B8421C, Void, (Game &game, u32 a, u32 b, u32 c)) {
    constexpr u32 kFileStateReady = 0x08D740F8u;
    constexpr u32 kFileState = 0x08D74100u;
    if (word(game, kFileStateReady) == 0u) {
        return;
    }
    Frame frame(game, 0x10u);
    call_address(game, 0x08C7B0C0u, {kFileState, a, b, c});
}

// func_08B84270(): 0 while the word at 0x08D740F8 is 0, else func_08C7B068(0x08D74100, that word) (an import).
GT_FUNCTION(0x08B84270u, func_08B84270, Word, (Game &game)) {
    const Frame original_frame(game, 0x10u);
    const u32 handle = word(game, 0x08D740F8u);
    if (handle == 0u) {
        return 0u;
    }
    return call_address(game, 0x08C7B068u, {0x08D74100u, handle}).v0;
}

// func_08B83DE8 with other constants:
GT_FUNCTION(0x08B842E8u, func_08B842E8, Word, (Game &game, u32 a0)) {
    constexpr u32 kFlag = 0x08D740F8u;
    constexpr u32 kBlock = 0x08D74100u;
    const u32 flag = word(game, kFlag);
    if (flag == 0u) return 0x80420100u;
    Frame frame(game, 0x10u);
    return call_address(game, 0x08C7B028u, {kBlock, a0, flag}).v0;
}

// ---- 0x08B84324: when the global word 0x08D740F8 is 1, v0 = 0x08C7B0C8(0x08D74100, a0, 0x80420100, 1); otherwise
// v0 = 0x80420100 (lui 0x8042 | 0x100, a literal: no relocation). ----
GT_FUNCTION(0x08B84324u, func_08B84324, Word, (Game &game, u32 argument_value)) {
    Frame frame(game, 0x10u);
    u32 result = 0x80420100u;
    if (word(game, 0x08D740F8u) == 1u)
        result = call_address(game, 0x08C7B0C8u, {0x08D74100u, argument_value, 0x80420100u, 1u}).v0;
    return result;
}

// ---- 0x08B8436C: a1 = 0x80420100 (lui 0x8042 + ori 0x100, in the bne delay slot); when the global word 0x08D740F8 is
// 1, v0 = 0x08C7B0B8(0x08D74100, a1, 1) and a1 = v0; v0 = a1 in both cases. ----
GT_FUNCTION(0x08B8436Cu, func_08B8436C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    u32 result = 0x80420100u;
    if (word(game, 0x08D740F8u) == 1u) result = call_address(game, 0x08C7B0B8u, {0x08D74100u, 0x80420100u, 1u, 1u}).v0;
    return result;
}

// ---- 0x08B843B0: as 0x08B84324 with 0x08C7B0E8. ----
GT_FUNCTION(0x08B843B0u, func_08B843B0, Word, (Game &game, u32 argument_value)) {
    Frame frame(game, 0x10u);
    u32 result = 0x80420100u;
    if (word(game, 0x08D740F8u) == 1u)
        result = call_address(game, 0x08C7B0E8u, {0x08D74100u, argument_value, 0x80420100u, 1u}).v0;
    return result;
}

GT_FUNCTION(0x08B843F8u, func_08B843F8, Word, (Game &game)) {
    constexpr u32 kLastArgument = 0x80420100u;
    constexpr u32 kGateWord = 0x08D740F8u;
    constexpr u32 kTable = 0x08D74100u;
    Frame frame(game, 0x10u);
    u32 result = kLastArgument;
    if (word(game, kGateWord) == 1u) result = call_address(game, 0x08C7B0D8u, {kTable, result}).v0;
    return result;
}

// func_08AD96BC with other constants:
GT_FUNCTION(0x08B8467Cu, func_08B8467C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B83CE8(game, 256u);
}

GT_FUNCTION(0x08B846C0u, func_08B846C0, Float, (Game &game, float f0)) {
    const u32 bits = std::bit_cast<u32>(f0);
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
    const float scaled = hot::psp_mul(coefficient, float_at(game, 0x08CB6210u));
    const float cubic = hot::psp_mul(hot::psp_mul(hot::psp_mul(square, float_at(game, 0x08CB6214u)) + float_at(game, 0x08CB6218u), square) + float_at(game, 0x08CB621Cu), ratio);
    return scaled + cubic;
}

// func_08B847A8(x): the natural logarithm of a float, from the integer bit pattern: x <= 0 answers -inf for +-0 and the NaN 0xFF80FFFF for the negatives; otherwise the mantissa m and exponent e of x are
// split around the constant 0x3504F3 (m above it: the fraction (m - 2^23) / (m + 3 * 2^23)... both as integer-converted floats) and the result is e' + d * (c3 + d^2 * (c2 + d^2 * c1)) with d the
// quotient and e' the converted exponent; the three constants are read from 0x08CB6220..0x08CB6228. Result in f0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): x < 0 with x != 0 (the NaN 0xFF80FFFF: `bnez t0` takes the `ori` of its delay slot); the compared cases see only +-0 (-inf).
GT_FUNCTION(0x08B847A8u, func_08B847A8, Float, (Game &game, float f0)) {
    const u32 x = bits_of(f0);
    const u32 mantissa = x & 0x007FFFFFu;
    const bool high = static_cast<s32>(0x003504F3u) < static_cast<s32>(mantissa);
    if (static_cast<s32>(x) <= 0) {
        return float_of((x & 0x7FFFFFFFu) != 0u ? 0xFF80FFFFu : 0xFF800000u);
    }
    u32 numerator = mantissa + 0xFF800000u;
    u32 exponent_word = x;
    u32 base = mantissa;
    if (!high) {
        numerator = mantissa;
        exponent_word = x + 0xFF800000u;
        base = mantissa + 0xFF800000u;
    }
    const u32 denominator = base + 0x01800000u;
    const float f13 = static_cast<float>(static_cast<s32>(numerator)), f12 = static_cast<float>(static_cast<s32>(denominator));
    const float f11 = float_at(game, 0x08CB6220u);
    const u32 exponent = static_cast<u32>(static_cast<s32>(exponent_word) >> 23);
    const float f4 = f13 / f12;
    const float f10 = float_at(game, 0x08CB6224u);
    const float f6 = float_at(game, 0x08CB6228u);
    const float f5 = static_cast<float>(static_cast<s32>((exponent - 0x7Eu)));
    const float f8 = hot::psp_mul(f4, f4);
    const float f9 = hot::psp_mul(f8, f11);
    const float f7 = f9 + f10;
    const float f3 = hot::psp_mul(f7, f8);
    const float f2 = f3 + f6;
    const float f1 = hot::psp_mul(f4, f2);
    return f5 + f1;
}

// A base-2 logarithm of a float; -inf for a zero, NaN for a negative number.
GT_FUNCTION(0x08B8486Cu, func_08B8486C, Float, (Game &game, float f0)) {
    const u32 bits = std::bit_cast<u32>(f0);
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
    const float scaled = hot::psp_mul(whole, float_at(game, 0x08CB622Cu));
    float series = hot::psp_mul(square, float_at(game, 0x08CB6230u)) + float_at(game, 0x08CB6234u);
    series = hot::psp_mul(series, square) + float_at(game, 0x08CB6238u);
    return scaled + hot::psp_mul(ratio, series);
}

// func_08B84954(x): the exponential of a float. |x| above 0x42B00F33 (bit pattern) answers x for a NaN, 0 for a negative x and +inf otherwise. Otherwise n = round(|x| * c1) (the constant at
// 0x08CB623C), r = |x| * c1 - n (both negated for a negative x), the result is 2^n * ((c2 + r * c3 + (r * c4) * r) / (c5 - r * c6))^4 with the constants at 0x08CB6240..0x08CB624C and 2^n built
// from the exponent field ((n + 127) << 23). Result in f0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a NaN argument (the big-range arm's `bc1f` lands on the epilogue with f0 = f12 from its delay slot).
GT_FUNCTION(0x08B84954u, func_08B84954, Float, (Game &game, float x)) {
    const u32 magnitude = bits_of(x) & 0x7FFFFFFFu;
    if (static_cast<s32>(0x42B00F33u) < static_cast<s32>(magnitude)) {
        if (!(x == x)) return x;
        else if (x < 0.0f) return 0.0f;
        else return float_of(0x7F800000u);
    }
    const float f7 = float_of(magnitude);
    const float f6 = float_at(game, 0x08CB623Cu);
    const float f2 = hot::psp_mul(f7, f6);
    const float f4 = float_at(game, 0x08CB6244u);
    const u32 rounded = nearest_word(f2);
    const float f5 = static_cast<float>(static_cast<s32>(rounded));
    u32 n = truncated_word(f5);
    float f3 = f2 - f5;
    if (x < 0.0f) {
        f3 = -f3;
        n = 0u - n;
    }
    const float f2b = float_at(game, 0x08CB6240u);
    const float f19 = float_at(game, 0x08CB6248u);
    const float f17 = hot::psp_mul(f3, f2b);
    const float f15 = hot::psp_mul(f3, f19);
    const float f18 = float_at(game, 0x08CB624Cu);
    const float f13 = f17 + f4;
    const float f16 = hot::psp_mul(f3, f18);
    const float f14 = hot::psp_mul(f15, f3);
    const float f8 = float_of((n + 0x7Fu) << 23);
    const float f11 = f4 - f16;
    const float f12 = f13 + f14;
    const float f10 = f12 / f11;
    const float f9 = hot::psp_mul(f10, f10);
    const float f4b = hot::psp_mul(f9, f9);
    return hot::psp_mul(f4b, f8);
}

// func_08B84A2C(x = f12, y = f13): pow(x, y). y == 0 answers the constant at 0x08CB6250 (1.0); x == 0 answers 0; r = |x|, and unless that is the constant, r = func_08B84954(y * func_08B846C0(r)) (exp of y log r);
// a non-negative x answers r. A negative x needs an integral y (ceil(y) == floor(y), as integers): then the result is -r for an odd trunc(y) and r otherwise; any other y answers the NaN 0xFF80FFFF. Result in f0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): y == 0 (answers the constant), a non-negative x (answers r), and a negative x (the NaN for a non-integral y; for an integral y the sign comes from the parity of trunc(y)).
GT_FUNCTION(0x08B84A2Cu, func_08B84A2C, Float, (Game &game, float x, float y)) {
    Frame frame(game, 0x20u);
    if (y == 0.0f) {
        return float_at(game, 0x08CB6250u);
    }
    if (x == 0.0f) {
        return 0.0f;
    }
    float r = std::bit_cast<float>(std::bit_cast<u32>(x) & 0x7FFFFFFFu);
    if (!(r == float_at(game, 0x08CB6250u))) {
        const float logarithm = func_08B846C0(game, r);
        r = func_08B84954(game, hot::psp_mul(y, logarithm));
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
GT_FUNCTION(0x08B84B0Cu, func_08B84B0C, Float, (Game &game, float input)) {
    const float constant = float_at(game, 0x08CB6254u);
    Frame frame(game, 0x10u);
    const float result = func_08B84A2C(game, constant, input);
    return result;
}

// func_08B84B0C with other constants:
GT_FUNCTION(0x08B84B34u, func_08B84B34, Float, (Game &game, float input)) {
    const float constant = float_at(game, 0x08CB6258u);
    Frame frame(game, 0x10u);
    const float result = func_08B84A2C(game, constant, input);
    return result;
}

// func_08B84B5C(sub = a0, handler = a1, argument = a2): the sub-interrupt 0x1E hook: with a handler, sceKernelRegisterSubIntrHandler(0x1E, sub, handler, argument) (0x08C7A7F8) and, when that did not fail (v0 >= 0), sceKernelEnableSubIntr(0x1E, sub) (0x08C7A808); without one sceKernelReleaseSubIntrHandler(0x1E, sub) (0x08C7A800). v0 is the last import's.
// Branches the routes do not take (checked against the asm by hand): the release arm (no handler: sceKernelReleaseSubIntrHandler) and a failing register call (v0 < 0: no sceKernelEnableSubIntr).
GT_FUNCTION(0x08B84B5Cu, func_08B84B5C, Word, (Game &game, u32 sub, u32 handler, Ptr<Object_08B84B5C_2> argument)) {
    u32 returned = 0u;
    Frame frame(game, 0x10u);
    if (handler == 0u) {
        return call_address(game, 0x08C7A800u, {0x1Eu, sub}).v0;
    }
    const u32 result = call_address(game, 0x08C7A7F8u, {0x1Eu, sub, handler, argument}).v0; returned = result;
    if (signed_of(result) >= 0) (void)(returned = call_address(game, 0x08C7A808u, {0x1Eu, sub}).v0);
    return returned;
}

GT_FUNCTION(0x08B84BC4u, func_08B84BC4, Void, (Game &game, Ptr<u32> self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B1E364(game, pointer_cast<Object_08B1E0C0>(self), a1);
    *self = 0x08CB6AE0u;
}

GT_FUNCTION(0x08B84BF4u, func_08B84BF4, Void, (Game &game, Ptr<u32> self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B1E364(game, pointer_cast<Object_08B1E0C0>(self), a1);
    *self = 0x08CB6B10u;
}

GT_FUNCTION(0x08B84C24u, func_08B84C24, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CB6AE0u;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

// func_XXXXXXXX (base constructor, then two stores): see base_then_stores.
GT_FUNCTION(0x08B84C34u, func_08B84C34, Void, (Game &game, Ptr<Object_08B84C34> self, u32 a1, u32 b)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B84BC4(game, address_of(self->f0), a1);
    }
    self->f10 = b;
    self->f0 = 0x08CB6AC8u;
}

GT_FUNCTION(0x08B84C74u, func_08B84C74, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CB6B10u;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08B84CC4u, func_08B84CC4, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CB6AE0u;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08B84CD4u, func_08B84CD4, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CB6AE0u;
    {
        Frame frame(game, 0x10u);
        func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B84D08u, func_08B84D08, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CB6B10u;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08B84D18u, func_08B84D18, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CB6B10u;
    {
        Frame frame(game, 0x10u);
        func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B84D4Cu, func_08B84D4C, Word, (Game &game, Ptr<Object_08B84D4C> self)) {
    self->f0 = 0x08CB6AF8u;
    return func_08B84C74(game, address_of(self->f0));
}

GT_FUNCTION(0x08B84D5Cu, func_08B84D5C, Word, (Game &game, Ptr<Object_08B84C34> self)) {
    self->f0 = 0x08CB6AC8u;
    return func_08B84C24(game, address_of(self->f0));
}

GT_FUNCTION(0x08B84D6Cu, func_08B84D6C, Void, (Game &game, Ptr<Object_08B84D4C> self)) {
    self->f0 = 0x08CB6AF8u;
    {
        Frame frame(game, 0x10u);
        func_08B84C74(game, address_of(self->f0));
    }
    func_08B64654(game, self);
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

GT_FUNCTION(0x08B84DC0u, func_08B84DC0, Void, (Game &game, Ptr<Object_08B84C34> self)) {
    self->f0 = 0x08CB6AC8u;
    {
        Frame frame(game, 0x10u);
        func_08B84C24(game, address_of(self->f0));
    }
    func_08B64654(game, self);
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

GT_FUNCTION(0x08B84E14u, func_08B84E14, Void, (Game &game, Ptr<u32> self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B1E364(game, pointer_cast<Object_08B1E0C0>(self), a1);
    *self = 0x08CB6B40u;
}

GT_FUNCTION(0x08B84E44u, func_08B84E44, Void, (Game &game, Ptr<u32> self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B1E364(game, pointer_cast<Object_08B1E0C0>(self), a1);
    *self = 0x08CB6B70u;
}

GT_FUNCTION(0x08B84E74u, func_08B84E74, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CB6B40u;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08B84EC4u, func_08B84EC4, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CB6B70u;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08B84F14u, func_08B84F14, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CB6B40u;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08B84F24u, func_08B84F24, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CB6B40u;
    {
        Frame frame(game, 0x10u);
        func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B84F58u, func_08B84F58, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CB6B70u;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08B84F68u, func_08B84F68, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CB6B70u;
    {
        Frame frame(game, 0x10u);
        func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B84F9Cu, func_08B84F9C, Word, (Game &game, Ptr<Object_08B84F9C> self)) {
    self->f0 = 0x08CB6B58u;
    return func_08B84EC4(game, address_of(self->f0));
}

GT_FUNCTION(0x08B84FACu, func_08B84FAC, Word, (Game &game, Ptr<Object_08B84FAC> self)) {
    self->f0 = 0x08CB6B28u;
    return func_08B84E74(game, address_of(self->f0));
}

GT_FUNCTION(0x08B84FBCu, func_08B84FBC, Void, (Game &game, Ptr<Object_08B84F9C> self)) {
    self->f0 = 0x08CB6B58u;
    {
        Frame frame(game, 0x10u);
        func_08B84EC4(game, address_of(self->f0));
    }
    func_08B64654(game, self);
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

GT_FUNCTION(0x08B85010u, func_08B85010, Void, (Game &game, Ptr<Object_08B84FAC> self)) {
    self->f0 = 0x08CB6B28u;
    {
        Frame frame(game, 0x10u);
        func_08B84E74(game, address_of(self->f0));
    }
    func_08B64654(game, self);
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

GT_FUNCTION(0x08B8506Cu, func_08B8506C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B85074u, func_08B85074, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08B8507Cu, func_08B8507C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B85084u, func_08B85084, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B8508Cu, func_08B8508C, Word, (Game &)) {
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

GT_FUNCTION(0x08B85118u, func_08B85118, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B85120u, func_08B85120, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B85128u, func_08B85128, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B85130u, func_08B85130, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B85138u, func_08B85138, Word, (Game &)) {
    return 0x08C87CD8u;
}

GT_FUNCTION(0x08B85144u, func_08B85144, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B8514Cu, func_08B8514C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B85154u, func_08B85154, Word, (Game &game)) {
    return word(game, 0x08CDF7D0u);
}

// Returns the field at +0xC, building it when it is still empty.
GT_FUNCTION(0x08B85160u, func_08B85160, Word, (Game &game, Ptr<Object_08A695FC> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A69514(game);
    return value;
}

GT_FUNCTION(0x08B8517Cu, func_08B8517C, Word, (Game &)) {
    return 0x08C87CD8u;
}

GT_FUNCTION(0x08B85188u, func_08B85188, Word, (Game &)) {
    return 52u;
}

// func_08B85160 with other constants:
GT_FUNCTION(0x08B85190u, func_08B85190, Word, (Game &game, Ptr<Object_08A907CC> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A9035C(game);
    return value;
}

GT_FUNCTION(0x08B851ACu, func_08B851AC, Word, (Game &)) {
    return 0x08C87CD8u;
}

GT_FUNCTION(0x08B851B8u, func_08B851B8, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B851C0u, func_08B851C0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B851C8u, func_08B851C8, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B85210u, func_08B85210, Word, (Game &game, Ptr<Object_08A7D4E4> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A7BC7C(game);
    return value;
}

GT_FUNCTION(0x08B8522Cu, func_08B8522C, Word, (Game &)) {
    return 0x08C87CD8u;
}

GT_FUNCTION(0x08B85238u, func_08B85238, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B85240u, func_08B85240, Word, (Game &game, Ptr<Object_08B8522C> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A9B750(game);
    return value;
}

GT_FUNCTION(0x08B8525Cu, func_08B8525C, Word, (Game &)) {
    return 0x08C87CD8u;
}

GT_FUNCTION(0x08B85268u, func_08B85268, Word, (Game &)) {
    return 164u;
}

GT_FUNCTION(0x08B85270u, func_08B85270, Word, (Game &game, Ptr<Object_089675A0> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A9219C(game);
    return value;
}

GT_FUNCTION(0x08B8528Cu, func_08B8528C, Word, (Game &)) {
    return 0x08C87CD8u;
}

GT_FUNCTION(0x08B85298u, func_08B85298, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08B852A0u, func_08B852A0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B852A8u, func_08B852A8, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B852B0u, func_08B852B0, Word, (Game &game)) {
    return word(game, 0x08CDF7CCu);
}

GT_FUNCTION(0x08B852BCu, func_08B852BC, Word, (Game &game, Ptr<Object_08A987EC> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A98330(game);
    return value;
}

GT_FUNCTION(0x08B852D8u, func_08B852D8, Word, (Game &)) {
    return 0x08C87CD8u;
}

GT_FUNCTION(0x08B852E4u, func_08B852E4, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B852ECu, func_08B852EC, Word, (Game &game, Ptr<Object_08A89B20> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A898C8(game);
    return value;
}

GT_FUNCTION(0x08B85308u, func_08B85308, Word, (Game &)) {
    return 0x08C87CD8u;
}

GT_FUNCTION(0x08B85314u, func_08B85314, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B8531Cu, func_08B8531C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B85324u, func_08B85324, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8532Cu, func_08B8532C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B85334u, func_08B85334, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8533Cu, func_08B8533C, Word, (Game &game)) {
    return word(game, 0x08CDF7D0u);
}

GT_FUNCTION(0x08B85348u, func_08B85348, Word, (Game &game, Ptr<Object_08A6BF88> self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08B85378u, func_08B85378, Word, (Game &game, Ptr<Object_08A6BF88> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A6BF34(game);
    return value;
}

// The word 12 bytes before the table the object at +0x14 points to.
GT_FUNCTION(0x08B85420u, func_08B85420, Word, (Game &game, Ptr<Object_08A6BF88> a0)) {
    const Ptr<Object_08838DA8_1> table = a0->f14.f0[0u];
    return word(game, table - 0xCu);
}

// func_08B8542C(this): func_08A5BC54(this, this[1] + 13, 4).
GT_FUNCTION(0x08B8542Cu, func_08B8542C, Void, (Game &game, u32 a0)) {
    func_08A5BC54(game, a0);
}

GT_FUNCTION(0x08B85580u, func_08B85580, Word, (Game &game, Ptr<Object_08A695FC> self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08B855B0u, func_08B855B0, Word, (Game &game, Ptr<Object_08A987EC> self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

// func_08B856B0(first, last): func_08A5B9EC(p) for each word p in [first, last) (nothing when first == last).
GT_FUNCTION(0x08B856B0u, func_08B856B0, Void, (Game &game, Ptr<Object_08808608> first, u32 last, u32)) {
    if (first == last) return;
    Frame frame(game, 0x10u);
    u32 p = first;
    do {
        gt_core_holder_destroy(game, p);
        p += 4u;
    } while (last != p);
}

GT_FUNCTION(0x08B85754u, func_08B85754, Void, (Game &game, u32 at, u32 last, u32)) {
    if (last == at) return;
    Frame frame(game, 0x10u);
    do {
        gt_core_holder_destroy(game, at);
        at += 4u;
    } while (last != at);
}

GT_FUNCTION(0x08B85A90u, func_08B85A90, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        u32 source = a0;
        const u32 last = a1;
        u32 dest = a2;
        if (source != last) {
            do {
                const u32 element = source;
                source += 4u;
                if (dest != 0u) func_08A76ABC(game, dest, element);
                dest += 4u;
            } while (source != last);
        }
    }
}

// func_08B85AF4(dest, count, value): the same with func_08A76ABC.
GT_FUNCTION(0x08B85AF4u, func_08B85AF4, Void, (Game &game, u32 p, u32 count, Ptr<Object_08808608> value)) {
    Frame frame(game, 0x20u);
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (p != 0u) func_08A76ABC(game, p, value);
        p += 4u;
    } while (count != done);
}

GT_FUNCTION(0x08B85BB8u, func_08B85BB8, Word, (Game &game, Ptr<Object_08A695FC> self)) {
    self->f0 = 0x08CB6B88u;
    {
        Frame frame(game, 0x10u);
        func_08A69D68(game, address_of(self->f14));
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

// func_08B85BF0(this): vtable 0x08CB6B88, func_08A69D68(this + 20), func_08A780B0(this), then the free of 24 bytes (align 4).
GT_FUNCTION(0x08B85BF0u, func_08B85BF0, Void, (Game &game, Ptr<Object_08A695FC> self)) {
    self->f0 = 0x08CB6B88u;
    {
        Frame frame(game, 0x10u);
        (void)func_08A69D68(game, address_of(self->f14));
        (void)func_08A780B0(game, pointer_cast<Object_0881C378>(self));
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08B85C38u, func_08B85C38, Word, (Game &game, Ptr<Object_08B8522C> self)) {
    self->f0 = 0x08CB6ED0u;
    {
        Frame frame(game, 0x10u);
        gt_core_holder_destroy(game, address_of(self->f14));
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08B85C70u, func_08B85C70, Void, (Game &game, Ptr<Object_08B8522C> self)) {
    {
        Frame frame(game, 0x10u);
        {
            self->f0 = 0x08CB6ED0u;
            gt_core_holder_destroy(game, address_of(self->f14));
            func_08A780B0(game, pointer_cast<Object_0881C378>(self));
        }
    }
    func_08A5BC54(game, self);
}

// 0x08B85CB8 (a0 = object): store the vtable, release the 26 pointers at +0x3C..+0xA0 and the one at
// +0x38 through 0x08A5B930, then tail-call 0x08A7D4E4.
GT_FUNCTION(0x08B85CB8u, func_08B85CB8, Word, (Game &game, Ptr<Object_089675A0> self)) {
    Frame frame(game, 0x10u);
    self->f0 = 0x08CB6FE0u;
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
    return func_08A7D4E4(game, pointer_cast<Object_08A7D4E4>(self));
}

// func_08B85EB8(out, s, n): out = func_08B85E00(s, end, n, s), end = s + func_08B35F60(s, -1) for a non-null s else -1.
// Branches the routes do not take (checked against the asm by hand): a null string (end = -1).
GT_FUNCTION(0x08B85EB8u, func_08B85EB8, Void, (Game &game, Ptr<Object_08B85EB8> out, Ptr<u8> s, u32 n)) {
    Ptr<Object_0880D054_2> answer = 0u;
    Frame frame(game, 0x10u);
    u32 end = 0xFFFFFFFFu;
    if (s != 0u) {
        end = s + gt_libc_strlen(game, s);
    }
    answer = func_08B85E00(game, s, end);
    out->f0 = answer;
}

// func_08A40BF8 with other constants:
GT_FUNCTION(0x08B85F1Cu, func_08B85F1C, Word, (Game &game, Ptr<Object_08A987EC> a0)) {
    Ptr<u32> kept_v1 = 0u;
    kept_v1 = a0->f14.f0[0u];
    return static_cast<u32>(static_cast<s32>(a0->f14.f0[1u] - kept_v1) >> 2);
}

// func_08B864EC(this, wanted): basic_string::reserve for the 1-byte-character string (the data pointer at this[0] has its representation {length, capacity, refcount} at
// data - 0xC). When the capacity already is `wanted` and the string is not shared (refcount <= 0) nothing happens (v0 = the refcount, v1 = the representation). Otherwise the wanted size
// is raised to the length, func_08B854DC(rep, &frame, wanted - length) makes a private copy of that capacity, the old representation loses a reference (func_08B60804(data - 4, -1)
// unless it is the shared empty one, freed with func_08B8542C(rep, &frame) when the count is not positive) and this[0] = the new data.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the capacity already being `wanted` (the `bne` falls through: with a count
// of 0 or less the `blez` ends the function with v0 = the count and v1 = the representation) and a wanted size below the current length (`movn` raises it to the length).
GT_FUNCTION(0x08B864ECu, func_08B864EC, Void, (Game &game, Ptr<Object_08808608> self, u32 wanted)) {
    constexpr u32 kStringEmpty = 0x08D74FD0u;
    Frame frame(game, 0x20u);
    const Ptr<Object_08A8220C> chars = self->f0[0u];
    const Ptr<Object_08B854DC> rep = chars - 0xCu;
    const u32 capacity = rep->f4;
    if (capacity == wanted) {
        const u32 count = rep->f8;
        if (static_cast<s32>(count) <= 0) return;
    }
    const u32 length = word(game, chars - 0xCu);
    if (wanted < length) wanted = length;
    const Ptr<Object_08A8220C> fresh = func_08B854DC(game, rep, frame.at(0u), wanted - length);
    const Ptr<Object_08A8220C> old_chars = self->f0[0u];
    const u32 old_rep = old_chars - 0xCu;
    if (old_rep != kStringEmpty) {
        const u32 count = func_08B60804(game, old_chars - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) (void)func_08B8542C(game, old_rep);
    }
    self->f0[0u] = fresh;
}

// func_08A7004C with other constants:
GT_FUNCTION(0x08B86708u, func_08B86708, Void, (Game &game, Ptr<Object_08A6BF88> self, Ptr<Object_08B86708_1> a1)) {
    constexpr u32 kEmptyStringRep = 0x08D74FD0u;
    const Ptr<Object_08B86708_held> held = a1->f0;
    Frame frame(game, 0x20u);
    if (held == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, held->f0->fC, {frame.at(4u), held});
    (void)func_08B855E0(game, address_of(self->f14), frame.at(4u));
    const u32 data = word(game, frame.at(4u));
    if (data - 12u == kEmptyStringRep) return;
    if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0)
        (void)func_08B8542C(game, data - 12u);  // the sink lies in this frame
}

GT_FUNCTION(0x08B867ACu, func_08B867AC, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B867B4u, func_08B867B4, Word, (Game &)) {
    return 0x08C87D00u;
}

GT_FUNCTION(0x08B867C0u, func_08B867C0, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B867C8u, func_08B867C8, Word, (Game &game, Ptr<Object_08B867C8> a0)) {
    const Ptr<Object_08B867C8_vtable> vtable = a0->f0;
    const u32 method = vtable->f120;
    low_word_before(game, method);
    return call_pointer(game, method, {a0}).v0;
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

GT_FUNCTION(0x08B86804u, func_08B86804, Word, (Game &game, Ptr<Object_08A52660> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A5261C(game);
    return value;
}

GT_FUNCTION(0x08B86820u, func_08B86820, Word, (Game &)) {
    return 0x08C87D00u;
}

GT_FUNCTION(0x08B8682Cu, func_08B8682C, Word, (Game &)) {
    return 92u;
}

GT_FUNCTION(0x08B86834u, func_08B86834, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8683Cu, func_08B8683C, Word, (Game &game, Ptr<Object_08A530B8> self)) {
    return self->f38.f4.f14;
}

GT_FUNCTION(0x08B86844u, func_08B86844, Word, (Game &game, Ptr<Object_08A530B8> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A53074(game);
    return value;
}

GT_FUNCTION(0x08B86860u, func_08B86860, Word, (Game &)) {
    return 0x08C87D00u;
}

GT_FUNCTION(0x08B8686Cu, func_08B8686C, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08B86874u, func_08B86874, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8687Cu, func_08B8687C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B86884u, func_08B86884, Word, (Game &game, Ptr<Object_08A54104_1> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A55FEC(game);
    return value;
}

GT_FUNCTION(0x08B868A0u, func_08B868A0, Word, (Game &)) {
    return 0x08C87D00u;
}

GT_FUNCTION(0x08B868ACu, func_08B868AC, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B868B4u, func_08B868B4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B868BCu, func_08B868BC, Word, (Game &game)) {
    return word(game, 0x08CDF7FCu);
}

GT_FUNCTION(0x08B868C8u, func_08B868C8, Word, (Game &game, Ptr<Object_08A5A214> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A59FBC(game);
    return value;
}

GT_FUNCTION(0x08B868E4u, func_08B868E4, Word, (Game &)) {
    return 0x08C87D00u;
}

GT_FUNCTION(0x08B868F0u, func_08B868F0, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B868F8u, func_08B868F8, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B86900u, func_08B86900, Word, (Game &game)) {
    return word(game, 0x08CDF7F4u);
}

GT_FUNCTION(0x08B8690Cu, func_08B8690C, Word, (Game &game, Ptr<Object_08A59888> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A59630(game);
    return value;
}

GT_FUNCTION(0x08B86928u, func_08B86928, Word, (Game &)) {
    return 0x08C87D00u;
}

GT_FUNCTION(0x08B86934u, func_08B86934, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B8693Cu, func_08B8693C, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B86944u, func_08B86944, Word, (Game &game)) {
    return word(game, 0x08CDF7E4u);
}

GT_FUNCTION(0x08B86950u, func_08B86950, Word, (Game &game, Ptr<Object_08A523B0> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A52158(game);
    return value;
}

GT_FUNCTION(0x08B8696Cu, func_08B8696C, Word, (Game &)) {
    return 0x08C87D00u;
}

GT_FUNCTION(0x08B86978u, func_08B86978, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B86980u, func_08B86980, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08B86988u, func_08B86988, Word, (Game &game)) {
    return word(game, 0x08CDF7F0u);
}

GT_FUNCTION(0x08B86994u, func_08B86994, Word, (Game &game, Ptr<Object_08A593B8> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A59160(game);
    return value;
}

GT_FUNCTION(0x08B869B0u, func_08B869B0, Word, (Game &)) {
    return 0x08C87D00u;
}

GT_FUNCTION(0x08B869BCu, func_08B869BC, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B869C4u, func_08B869C4, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08B869CCu, func_08B869CC, Word, (Game &game)) {
    return word(game, 0x08CDF7E0u);
}

GT_FUNCTION(0x08B869D8u, func_08B869D8, Word, (Game &game, Ptr<Object_08A51EE0> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A51C88(game);
    return value;
}

GT_FUNCTION(0x08B869F4u, func_08B869F4, Word, (Game &)) {
    return 0x08C87D00u;
}

GT_FUNCTION(0x08B86A00u, func_08B86A00, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B86A08u, func_08B86A08, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B86A10u, func_08B86A10, Word, (Game &game)) {
    return word(game, 0x08CDF7F8u);
}

GT_FUNCTION(0x08B86A1Cu, func_08B86A1C, Word, (Game &game, Ptr<Object_08A55AD0> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A55878(game);
    return value;
}

GT_FUNCTION(0x08B86A38u, func_08B86A38, Word, (Game &)) {
    return 0x08C87D00u;
}

GT_FUNCTION(0x08B86A44u, func_08B86A44, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B86A4Cu, func_08B86A4C, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B86A54u, func_08B86A54, Word, (Game &game)) {
    return word(game, 0x08CDF7DCu);
}

GT_FUNCTION(0x08B86A60u, func_08B86A60, Word, (Game &game, Ptr<Object_08A59D4C> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A59AF4(game);
    return value;
}

GT_FUNCTION(0x08B86A7Cu, func_08B86A7C, Word, (Game &)) {
    return 0x08C87D00u;
}

GT_FUNCTION(0x08B86A88u, func_08B86A88, Word, (Game &)) {
    return 60u;
}

GT_FUNCTION(0x08B86A90u, func_08B86A90, Word, (Game &game, Ptr<Object_08A55420> self)) {
    return self->f38;
}

GT_FUNCTION(0x08B86A98u, func_08B86A98, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B86AA0u, func_08B86AA0, Word, (Game &game)) {
    return word(game, 0x08CDF7D4u);
}

GT_FUNCTION(0x08B86AACu, func_08B86AAC, Word, (Game &game, Ptr<Object_08A55420> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A55140(game);
    return value;
}

GT_FUNCTION(0x08B86AC8u, func_08B86AC8, Word, (Game &)) {
    return 0x08C87D00u;
}

GT_FUNCTION(0x08B86AD4u, func_08B86AD4, Word, (Game &)) {
    return 68u;
}

GT_FUNCTION(0x08B86ADCu, func_08B86ADC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B86AE4u, func_08B86AE4, Word, (Game &game, Ptr<Object_08A56884> self)) {
    return self->f38.f0[1u];
}

GT_FUNCTION(0x08B86AECu, func_08B86AEC, Word, (Game &game, Ptr<Object_08A56884> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A5A484(game);
    return value;
}

GT_FUNCTION(0x08B86B08u, func_08B86B08, Word, (Game &)) {
    return 0x08C87D00u;
}

GT_FUNCTION(0x08B86B14u, func_08B86B14, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B86B1Cu, func_08B86B1C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B86B24u, func_08B86B24, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B86B2Cu, func_08B86B2C, Word, (Game &game)) {
    return word(game, 0x08CDF7F4u);
}

GT_FUNCTION(0x08B86B38u, func_08B86B38, Word, (Game &game, Ptr<Object_08A8548C> self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08B86BBCu, func_08B86BBC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B86BC4u, func_08B86BC4, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B86BCCu, func_08B86BCC, Word, (Game &game, Ptr<Object_08A8548C> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A85448(game);
    return value;
}

GT_FUNCTION(0x08B86C54u, func_08B86C54, Word, (Game &game, Ptr<Object_08A530B8> self)) {
    return self->f38.f4.f10;
}

// func_08A564C0 with other constants:
GT_FUNCTION(0x08B86DB8u, func_08B86DB8, Void, (Game &game, Ptr<Object_08A54104_1> a0)) {
    const Ptr<Object_08A56358_result> object = a0->f14.f0[0u];
    if (object == 0u) {
        Frame frame(game, 0x10u);
        (void)gt_core_null_object_check(game);
    }
    call_pointer(game, object->f0->fEC, {object});
}

// The count at +0x3C times the virtual size of the object at +0x38.
GT_FUNCTION(0x08B86DFCu, func_08B86DFC, Word, (Game &game, Ptr<Object_08A56884> self)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08A56884> object = self->f38.f0[0u];
    const u32 count = self->f38.f0[1u];
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08B86DFC_table> table = object->f0;
    const u32 size = call_pointer(game, table->f120, {object}).v0;
    return count * size;
}

GT_FUNCTION(0x08B86E58u, func_08B86E58, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_08A85834(game, frame.at(0u), a1);
    (void)func_08A76ABC(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_XXXXXXXX (holder_pair): see holder_pair.
GT_FUNCTION(0x08B86E98u, func_08B86E98, Void, (Game &game, Ptr<Object_08808D54> target, Ptr<u8> a1, Ptr<Object_08808608> argument)) {
    Frame frame(game, 0x30u);
    (void)func_08A69B3C(game, frame.at(8u), a1);
    (void)func_08A85834(game, frame.at(0u), argument);
    (void)func_08B86E58(game, frame.at(4u), frame.at(0u));
    (void)func_08A744F0(game, frame.at(0xCu), frame.at(8u), frame.at(4u));
    (void)func_08A7C5C8(game, target, frame.at(0xCu));
    (void)gt_core_holder_destroy(game, frame.at(0xCu));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    func_08A69D68(game, frame.at(8u));
}

// func_08B86F3C(target, a1, a2): a holder on the frame is filled (func_08A69B3C(&holder)), a 0x5C-byte object from func_08A5BC20(0x5C, 4) is built by func_08A54F3C(object, &holder, a2), its
// address is stored in a second frame word and func_08A52AB0(target, &that) takes it; func_08A69D68(&holder) destroys the holder.
GT_FUNCTION(0x08B86F3Cu, func_08B86F3C, Void, (Game &game, u32 target, Ptr<u8> a1, u32 third)) {
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(0u);
    const u32 slot = frame.at(4u);
    func_08A69B3C(game, holder, a1);
    const Ptr<Object_08A530B8> object = func_08A5BC20(game, 0x5Cu, 4u);
    func_08A54F3C(game, object, holder, third);
    put(game, slot, object);
    func_08A52AB0(game, target, slot);
    func_08A69D68(game, holder);
}

// func_XXXXXXXX (new_holder_temp_a2): see new_holder_temp (constructor, vtable); the extra argument is a2.
GT_FUNCTION(0x08B86FB0u, func_08B86FB0, Word, (Game &game, Ptr<Object_08808D54> target, Ptr<u8> a1, u32 extra)) {
    Frame frame(game, 0x30u);
    func_08A69B3C(game, frame.at(8u), a1);
    const Ptr<Object_089382B0_1> object = func_08A5BC20(game, 24u, 4u);
    func_08A86BDC(game, address_of(object->f0), frame.at(8u));
    object->f0 = 0x08CD4658u;
    object->f14 = extra;
    func_08A69D68(game, frame.at(8u));
    put(game, frame.at(0u), object);
    func_08A5D414(game, frame.at(4u), frame.at(0u));
    func_08A7C5C8(game, target, frame.at(4u));
    return gt_core_holder_destroy(game, frame.at(4u));
}

// func_08B8705C (new_holder_temp_a3): the same body with the extra argument taken from a3, a shape of its own (the word that moves the argument differs).
GT_FUNCTION(0x08B8705Cu, func_08B8705C, Word, (Game &game, Ptr<Object_08808D54> target, Ptr<u8> a1, u32, u32 extra)) {
    Frame frame(game, 0x30u);
    func_08A69B3C(game, frame.at(8u), a1);
    const Ptr<Object_08A9718C> object = func_08A5BC20(game, 24u, 4u);
    func_08A80214(game, address_of(object->f0), frame.at(8u));
    object->f0 = 0x08CD45C8u;
    object->f14 = extra;
    func_08A69D68(game, frame.at(8u));
    put(game, frame.at(0u), object);
    func_08A5D414(game, frame.at(4u), frame.at(0u));
    func_08A7C5C8(game, target, frame.at(4u));
    return gt_core_holder_destroy(game, frame.at(4u));
}

// func_XXXXXXXX (pair_call_e): see pair_call_e (pair, callee).
GT_FUNCTION(0x08B87108u, func_08B87108, Word, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, u32 a2)) {
    const u32 second = word(game, 0x08C87D04u + 4u);
    const u32 first = word(game, 0x08C87D04u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), first);
    put(game, frame.at(4u), second);
    return func_08B8705C(game, a0, a1, frame.at(0u), a2);
}

GT_FUNCTION(0x08B87140u, func_08B87140, Word, (Game &game, Ptr<Object_08A52660> self)) {
    self->f0 = 0x08CB7440u;
    return func_08A7D4E4(game, pointer_cast<Object_08A7D4E4>(self));
}

GT_FUNCTION(0x08B87150u, func_08B87150, Void, (Game &game, Ptr<Object_08A52660> self)) {
    self->f0 = 0x08CB7440u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08B8718Cu, func_08B8718C, Void, (Game &game, Ptr<Object_08A56884> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CB8400u;
        gt_core_holder_destroy(game, address_of(self->f38));
        self->f0 = 0x08CB7440u;
        func_08A7D4E4(game, pointer_cast<Object_08A7D4E4>(self));
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08B871E0u, func_08B871E0, Word, (Game &game, Ptr<Object_08A5A214> self)) {
    self->f0 = 0x08CB7440u;
    return func_08A7D4E4(game, pointer_cast<Object_08A7D4E4>(self));
}

GT_FUNCTION(0x08B871F0u, func_08B871F0, Void, (Game &game, Ptr<Object_08A5A214> self)) {
    self->f0 = 0x08CB7440u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08B8722Cu, func_08B8722C, Word, (Game &game, Ptr<Object_08A59888> self)) {
    self->f0 = 0x08CB7440u;
    return func_08A7D4E4(game, pointer_cast<Object_08A7D4E4>(self));
}

GT_FUNCTION(0x08B8723Cu, func_08B8723C, Void, (Game &game, Ptr<Object_08A59888> self)) {
    self->f0 = 0x08CB7440u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08B87278u, func_08B87278, Word, (Game &game, Ptr<Object_08A523B0> self)) {
    self->f0 = 0x08CB7440u;
    return func_08A7D4E4(game, pointer_cast<Object_08A7D4E4>(self));
}

GT_FUNCTION(0x08B87288u, func_08B87288, Void, (Game &game, Ptr<Object_08A523B0> self)) {
    self->f0 = 0x08CB7440u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08B872C4u, func_08B872C4, Word, (Game &game, Ptr<Object_08A593B8> self)) {
    self->f0 = 0x08CB7440u;
    return func_08A7D4E4(game, pointer_cast<Object_08A7D4E4>(self));
}

GT_FUNCTION(0x08B872D4u, func_08B872D4, Void, (Game &game, Ptr<Object_08A593B8> self)) {
    self->f0 = 0x08CB7440u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08B87310u, func_08B87310, Word, (Game &game, Ptr<Object_08A51EE0> self)) {
    self->f0 = 0x08CB7440u;
    return func_08A7D4E4(game, pointer_cast<Object_08A7D4E4>(self));
}

GT_FUNCTION(0x08B87320u, func_08B87320, Void, (Game &game, Ptr<Object_08A51EE0> self)) {
    self->f0 = 0x08CB7440u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08B8735Cu, func_08B8735C, Word, (Game &game, Ptr<Object_08A55AD0> self)) {
    self->f0 = 0x08CB7440u;
    return func_08A7D4E4(game, pointer_cast<Object_08A7D4E4>(self));
}

GT_FUNCTION(0x08B8736Cu, func_08B8736C, Void, (Game &game, Ptr<Object_08A55AD0> self)) {
    self->f0 = 0x08CB7440u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08B873A8u, func_08B873A8, Word, (Game &game, Ptr<Object_08A59D4C> self)) {
    self->f0 = 0x08CB7440u;
    return func_08A7D4E4(game, pointer_cast<Object_08A7D4E4>(self));
}

GT_FUNCTION(0x08B873B8u, func_08B873B8, Void, (Game &game, Ptr<Object_08A59D4C> self)) {
    self->f0 = 0x08CB7440u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08B873F4u, func_08B873F4, Word, (Game &game, Ptr<Object_08A55420> self)) {
    self->f0 = 0x08CB7440u;
    return func_08A7D4E4(game, pointer_cast<Object_08A7D4E4>(self));
}

GT_FUNCTION(0x08B87404u, func_08B87404, Void, (Game &game, Ptr<Object_08A55420> self)) {
    self->f0 = 0x08CB7440u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08B87484u, func_08B87484, Word, (Game &)) {
    return 0x08C87D0Cu;
}

GT_FUNCTION(0x08B87490u, func_08B87490, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08B87498u, func_08B87498, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B874A0u, func_08B874A0, Word, (Game &)) {
    return 7u;
}

GT_FUNCTION(0x08B874A8u, func_08B874A8, Word, (Game &game)) {
    return word(game, 0x08CDF7E0u);
}

GT_FUNCTION(0x08B874B4u, func_08B874B4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B874BCu, func_08B874BC, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08B874C4u, func_08B874C4, Word, (Game &game, Ptr<Object_08A5D750> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A5D70C(game);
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

GT_FUNCTION(0x08B874F8u, func_08B874F8, Word, (Game &)) {
    return 0x08C87D0Cu;
}

GT_FUNCTION(0x08B87504u, func_08B87504, Word, (Game &)) {
    return 52u;
}

GT_FUNCTION(0x08B8750Cu, func_08B8750C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B87554u, func_08B87554, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8755Cu, func_08B8755C, Word, (Game &game)) {
    return word(game, 0x08CDF7C8u);
}

GT_FUNCTION(0x08B87568u, func_08B87568, Word, (Game &game, Ptr<Object_08A80F84> self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08B87598u, func_08B87598, Word, (Game &game, Ptr<Object_08A80F84> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A80ED0(game);
    return value;
}

GT_FUNCTION(0x08B875B4u, func_08B875B4, Word, (Game &)) {
    return 0x08C87D0Cu;
}

GT_FUNCTION(0x08B875C0u, func_08B875C0, Word, (Game &)) {
    return 72u;
}

GT_FUNCTION(0x08B875C8u, func_08B875C8, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B875D0u, func_08B875D0, Word, (Game &game, Ptr<Object_08A418CC> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A40AD0(game);
    return value;
}

GT_FUNCTION(0x08B875ECu, func_08B875EC, Word, (Game &)) {
    return 0x08C87D0Cu;
}

GT_FUNCTION(0x08B875F8u, func_08B875F8, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08B87600u, func_08B87600, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B87608u, func_08B87608, Word, (Game &game, Ptr<Object_08A41088> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A40ADC(game);
    return value;
}

GT_FUNCTION(0x08B87624u, func_08B87624, Word, (Game &)) {
    return 0x08C87D0Cu;
}

GT_FUNCTION(0x08B87630u, func_08B87630, Word, (Game &)) {
    return 1072u;
}

GT_FUNCTION(0x08B87638u, func_08B87638, Word, (Game &game, Ptr<Object_08A32824> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A32264(game);
    return value;
}

GT_FUNCTION(0x08B87654u, func_08B87654, Word, (Game &)) {
    return 0x08C87D0Cu;
}

GT_FUNCTION(0x08B87660u, func_08B87660, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B87668u, func_08B87668, Word, (Game &game, Ptr<Object_08B87654> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08808518(game);
    return value;
}

GT_FUNCTION(0x08B87684u, func_08B87684, Word, (Game &)) {
    return 0x08C87D0Cu;
}

GT_FUNCTION(0x08B87690u, func_08B87690, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B87698u, func_08B87698, Word, (Game &game, Ptr<Object_08A5D750> self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

// Calls the callback at +0x14 with the two arguments moved down and zeros after them.
GT_FUNCTION(0x08B876C8u, func_08B876C8, Word, (Game &game, Ptr<Object_08B87684> a0, u32 a1, u32 a2)) {
    const u32 target = a0->f14;
    return call_address(game, target, {a1, a2, 0u, 0u}).v0;
}

GT_FUNCTION(0x08B876E0u, func_08B876E0, Void, (Game &game, Ptr<Object_08808608> first, u32 last, u32)) {
    if (first == last) return;
    Frame frame(game, 0x10u);
    u32 p = first;
    do {
        gt_core_holder_destroy(game, p);
        p += 4u;
    } while (last != p);
}

// Destroy an object with two holders (20 instructions): this[0] = vtable; the holders at this + 0x18 and this + 0x14 are released (func_08A5B9EC), then
// func_08A780B0(this) and the free tail call (this, 0x1C, 4). v0 / v1 / f0 are func_08A780B0's.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08B87724u, func_08B87724, Void, (Game &game, Ptr<Object_08B87654> self)) {
    self->f0 = 0x08CB8BD8u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        gt_core_holder_destroy(game, self + 0x18u);
        gt_core_holder_destroy(game, address_of(self->f14));
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

// func_08B87774(this, a, b): a local holder (func_08A76AA0) is passed to this->vtable[6](holder, a, 1, b), then destroyed; v0 = the destroy's result.
GT_FUNCTION(0x08B87774u, func_08B87774, Word, (Game &game, Ptr<Object_08B87684> self, u32 a, u32 b)) {
    Frame frame(game, 0x20u);
    (void)func_08A76AA0(game, frame.at(0u));
    (void)call_pointer(game, self->f18, {frame.at(0u), a, 1u, b});
    return gt_core_holder_destroy(game, frame.at(0u));
}

// func_XXXXXXXX (pair_call): see pair_call.
GT_FUNCTION(0x08B878E8u, func_08B878E8, Word, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x20u);
    const u32 second = word(game, 0x08C87D10u + 4u);
    const u32 first = word(game, 0x08C87D10u);
    put(game, frame.at(0u), first);
    put(game, frame.at(4u), second);
    return func_08B8782C(game, a0, a1, frame.at(0u), a2, a3);
}

GT_FUNCTION(0x08B87924u, func_08B87924, Word, (Game &game, Ptr<Object_08B87684> self)) {
    self->f0 = 0x08CB8CE8u;
    return func_08A982D4(game, address_of(self->f0));
}

GT_FUNCTION(0x08B87934u, func_08B87934, Void, (Game &game, Ptr<Object_08B87684> self)) {
    self->f0 = 0x08CB8CE8u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08B87970u, func_08B87970, Word, (Game &game, Ptr<Object_08A41088> self)) {
    Frame frame(game, 0x20u);
    self->f0 = 0x08CB89B8u;
    func_08B876E0(game, self->f14.f0, self->f14.f4, frame.at(0u));
    const u32 begin = self->f14.f0;
    if (begin != 0u) func_08A5BC54(game, begin);
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

// func_08B879E8(this) (34 instructions): this[0] = vtable; func_08B876E0(this[0x14], this[0x18], &frame) runs (a0 = this[0x14] is loaded in the delay slot),
// then, when this[0x14] (reloaded) is not null, func_08A5BC54(this[0x14], ((this[0x1C] - this[0x14]) >> 2) << 2, 4) frees the storage; func_08A780B0(this) and the
// block free func_08A5BC54(this, 0x20, 4) follow (their result is v0).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null storage pointer (the `beqz` lands on `jal func_08A780B0`; the
// delay slot only computes the size).
GT_FUNCTION(0x08B879E8u, func_08B879E8, Void, (Game &game, Ptr<Object_08A41088> self)) {
    Frame frame(game, 0x20u);
    self->f0 = 0x08CB89B8u;
    const u32 second = self->f14.f4;
    (void)func_08B876E0(game, self->f14.f0, second, frame.at(0u));
    const u32 storage = self->f14.f0;
    if (storage != 0u) (void)func_08A5BC54(game, storage);
    (void)func_08A780B0(game, pointer_cast<Object_0881C378>(self));
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08B87A70u, func_08B87A70, Word, (Game &game, Ptr<Object_08B87654> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CB8BD8u;
        gt_core_holder_destroy(game, self + 0x18u);
        gt_core_holder_destroy(game, address_of(self->f14));
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08B87AB0u, func_08B87AB0, Void, (Game &game, Ptr<Object_0896BF44> context, Ptr<Object_08B5F174> node)) {
    Frame frame(game, 0x30u);
    if (node != 0u) {
        do {
            func_08B87AB0(game, context, node->fC.f0);
            const Ptr<Object_08B5F174> next = node->f8.f0;
            gt_core_holder_destroy(game, node + 0x14u);
            {
                Ptr<Object_08838DA8_1> data = node->f10.f0;
                const u32 representation = data - 0xCu;
                if (representation != 0x08D74FD0u) {
                    const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
                    if (remaining <= 0) func_08B8542C(game, representation);
                }
            }
            func_08A5BC54(game, node);
            node = next;
        } while (node != 0u);
    }
}

GT_FUNCTION(0x08B87B60u, func_08B87B60, Void, (Game &game, Ptr<Object_08B87B60> context, Ptr<Object_08B87B60_1> node)) {
    Frame frame(game, 0x30u);
    if (node != 0u) {
        do {
            func_08B87B60(game, context, node->fC);
            const Ptr<Object_08B87B60_1> next = node->f8;
            gt_core_holder_destroy(game, address_of(node->f14));
            {
                u32 data = node->f10;
                const u32 representation = data - 0xCu;
                if (representation != 0x08D74FD0u) {
                    const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
                    if (remaining <= 0) func_08B8542C(game, representation);
                }
            }
            func_08A5BC54(game, node);
            node = next;
        } while (node != 0u);
    }
}

// func_08B87C10(this): this[0] = vtable; the string at this[0x11] is released (a representation other than the shared empty one 0x08D74FD0 loses a reference,
// func_08B60804(string - 4, -1), and is freed with func_08B8542C(rep, &frame) when the count is not positive); func_08B87B60(this + 0x2C, ...[2]),
// func_08B87AB0(this + 0x14, ...[2]) destroy two members, func_08A780B0(this) and the free (this, 0x48, 4). v0 / v1 / f0 are the free's.
// Branches: both outcomes of every test occur in the compared cases.
GT_FUNCTION(0x08B87C10u, func_08B87C10, Void, (Game &game, Ptr<Object_08A418CC> self)) {
    Frame frame(game, 0x20u);
    const u32 string = word(game, self + 0x44u);
    const u32 rep = string - 0xCu;
    self->f0 = 0x08CB88A8u;
    if (rep != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, string - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) (void)func_08B8542C(game, rep);
    }
    func_08B87B60(game, self + 0x2Cu, self->f14.f4.f10.fC);
    func_08B87AB0(game, address_of(self->f14), pointer_cast<Object_08B5F174>(self->f14.f4.f4.f0));
    func_08A780B0(game, pointer_cast<Object_0881C378>(self));
    func_08A5BC54(game, self);
}

// 0x08B87CAC (a0 = the object, a destructor): the vtable 0x08CB88A8 is stored at *this, the block at +0x44 (its -0xC
// not being 0x08D74FD0) released through func_08B60804(block - 4, -1) and, unless that answered positive,
// func_08B8542C(block - 0xC, sp); then func_08B87B60(this + 0x2C, word +0x34), func_08B87AB0(this + 0x14, word +0x1C) and
// func_08A780B0(this), whose answer is v0.
GT_FUNCTION(0x08B87CACu, func_08B87CAC, Word, (Game &game, Ptr<Object_08A418CC> self)) {
    Frame frame(game, 0x20u);
    const u32 block = word(game, self + 0x44u);
    self->f0 = 0x08CB88A8u;
    const u32 inner = block - 0xCu;
    if (inner != 0x08D74FD0u) {
        const u32 reference = func_08B60804(game, block - 4u, 0xFFFFFFFFu);
        if (signed_of(reference) <= 0) func_08B8542C(game, inner);
    }
    const Ptr<Object_08B87B60> first_member = self + 0x2Cu;
    const Ptr<Object_0896BF44> second_member = address_of(self->f14);
    func_08B87B60(game, first_member, first_member->f8);
    func_08B87AB0(game, second_member, pointer_cast<Object_08B5F174>(second_member->f4.f4.f0));
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08B87D38u, func_08B87D38, Word, (Game &)) {
    return 0x08C87D18u;
}

GT_FUNCTION(0x08B87D44u, func_08B87D44, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B87D4Cu, func_08B87D4C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B87D54u, func_08B87D54, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B87D5Cu, func_08B87D5C, Word, (Game &game, Ptr<Object_089FDE00> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_089FD934(game);
    return value;
}

GT_FUNCTION(0x08B87D78u, func_08B87D78, Word, (Game &)) {
    return 0x08C87D18u;
}

GT_FUNCTION(0x08B87D84u, func_08B87D84, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B87D8Cu, func_08B87D8C, Word, (Game &game, Ptr<Object_0897D76C> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_0897D6C0(game);
    return value;
}

GT_FUNCTION(0x08B87DA8u, func_08B87DA8, Word, (Game &)) {
    return 0x08C87D18u;
}

GT_FUNCTION(0x08B87DB4u, func_08B87DB4, Word, (Game &)) {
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

GT_FUNCTION(0x08B87DFCu, func_08B87DFC, Word, (Game &game, Ptr<Object_0896BA38> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_089BA3DC(game);
    return value;
}

GT_FUNCTION(0x08B87E18u, func_08B87E18, Word, (Game &)) {
    return 0x08C87D18u;
}

GT_FUNCTION(0x08B87E24u, func_08B87E24, Word, (Game &)) {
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

GT_FUNCTION(0x08B87E44u, func_08B87E44, Word, (Game &game, Ptr<Object_089FF574> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A0F03C(game);
    return value;
}

GT_FUNCTION(0x08B87E60u, func_08B87E60, Word, (Game &)) {
    return 0x08C87D18u;
}

GT_FUNCTION(0x08B87E6Cu, func_08B87E6C, Word, (Game &)) {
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

GT_FUNCTION(0x08B87E9Cu, func_08B87E9C, Word, (Game &game, Ptr<Object_08B87E9C> a0, Ptr<Object_08809BB0_1> a1, Ptr<Object_08808D54> a2, Ptr<Object_08808D54> a3)) {
    return func_089B8DA0(game, address_of(a0->f84), a1, a2, a3);
}

GT_FUNCTION(0x08B87EA4u, func_08B87EA4, Word, (Game &game, Ptr<Object_08B87EA4> a0, Ptr<Object_08809BB0_1> a1, Ptr<Object_08808D54> a2)) {
    return func_089B8BB4(game, address_of(a0->f84), a1, a2);
}

GT_FUNCTION(0x08B87EACu, func_08B87EAC, Word, (Game &game, Ptr<Object_08B87EAC> a0, Ptr<Object_08809BB0_1> a1, Ptr<Object_08808D54> a2)) {
    return func_089B8EDC(game, address_of(a0->f84), a1, a2);
}

GT_FUNCTION(0x08B87EB4u, func_08B87EB4, Word, (Game &game, Ptr<Object_08B87EB4> a0, Ptr<Object_08809BB0_1> a1, Ptr<Object_08808D54> a2, Ptr<Object_08808D54> a3)) {
    return func_089B8E5C(game, address_of(a0->f84), a1, a2, a3);
}

GT_FUNCTION(0x08B87EBCu, func_08B87EBC, Void, (Game &game, Ptr<Object_08B87EBC> a0, Ptr<Object_08809BB0_1> a1)) {
    func_089B8C18(game, address_of(a0->f84), a1);
}

GT_FUNCTION(0x08B87EC4u, func_08B87EC4, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B87ECCu, func_08B87ECC, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B87ED4u, func_08B87ED4, Word, (Game &game, Ptr<Object_0896BABC> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08965B18(game);
    return value;
}

GT_FUNCTION(0x08B87EF0u, func_08B87EF0, Word, (Game &)) {
    return 0x08C87D18u;
}

GT_FUNCTION(0x08B87EFCu, func_08B87EFC, Word, (Game &)) {
    return 240u;
}

GT_FUNCTION(0x08B87F04u, func_08B87F04, Word, (Game &game, Ptr<Object_0880D670> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_0880D62C(game);
    return value;
}

GT_FUNCTION(0x08B87F20u, func_08B87F20, Word, (Game &)) {
    return 0x08C87D18u;
}

GT_FUNCTION(0x08B87F2Cu, func_08B87F2C, Word, (Game &)) {
    return 240u;
}

GT_FUNCTION(0x08B87F34u, func_08B87F34, Word, (Game &game, Ptr<Object_0880F55C> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_0880DB48(game);
    return value;
}

GT_FUNCTION(0x08B87F50u, func_08B87F50, Word, (Game &)) {
    return 0x08C87D18u;
}

GT_FUNCTION(0x08B87F5Cu, func_08B87F5C, Word, (Game &)) {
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

GT_FUNCTION(0x08B87F7Cu, func_08B87F7C, Word, (Game &game, Ptr<Object_08B87F7C> a0)) {
    return a0->f110 & 1u;
}

GT_FUNCTION(0x08B87F88u, func_08B87F88, Word, (Game &game, Ptr<Object_08B87F88> a0, Ptr<Object_08809BB0_1> a1, Ptr<Object_08808D54> a2, Ptr<Object_08808D54> a3)) {
    return func_089B8DA0(game, address_of(a0->fE8), a1, a2, a3);
}

GT_FUNCTION(0x08B87F90u, func_08B87F90, Word, (Game &game, Ptr<Object_08B87F90> a0, Ptr<Object_08809BB0_1> a1, Ptr<Object_08808D54> a2)) {
    return func_089B8BB4(game, address_of(a0->fE8), a1, a2);
}

GT_FUNCTION(0x08B87F98u, func_08B87F98, Word, (Game &game, Ptr<Object_08B87F98> a0, Ptr<Object_08809BB0_1> a1, Ptr<Object_08808D54> a2)) {
    return func_089B8EDC(game, address_of(a0->fE8), a1, a2);
}

GT_FUNCTION(0x08B87FA0u, func_08B87FA0, Word, (Game &game, Ptr<Object_08B87FA0> a0, Ptr<Object_08809BB0_1> a1, Ptr<Object_08808D54> a2, Ptr<Object_08808D54> a3)) {
    return func_089B8E5C(game, address_of(a0->fE8), a1, a2, a3);
}

GT_FUNCTION(0x08B87FA8u, func_08B87FA8, Void, (Game &game, Ptr<Object_08B87FA8> a0, Ptr<Object_08809BB0_1> a1)) {
    func_089B8C18(game, address_of(a0->fE8), a1);
}

GT_FUNCTION(0x08B87FB0u, func_08B87FB0, Word, (Game &game, Ptr<Object_08970758> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08A003B4(game);
    return value;
}

GT_FUNCTION(0x08B87FCCu, func_08B87FCC, Word, (Game &)) {
    return 0x08C87D18u;
}

GT_FUNCTION(0x08B87FD8u, func_08B87FD8, Word, (Game &)) {
    return 288u;
}

GT_FUNCTION(0x08B87FE0u, func_08B87FE0, Word, (Game &game, Ptr<Object_08809BB0> a0)) {
    const u32 value = a0->fC;
    if (value == 0u) return func_08809AEC(game);
    return value;
}

GT_FUNCTION(0x08B87FFCu, func_08B87FFC, Word, (Game &)) {
    return 0x08C87D18u;
}

} // namespace gt::game
