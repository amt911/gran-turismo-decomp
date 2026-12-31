// Structured rewrites of functions from 08B6518C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/types/08B6.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6518C {

using namespace gt::game::structured;

namespace {

// Ends a body that falls out of its frame into the next function's code (no epilogue): the resume address is left pending.
static void fall_through_647(AllegrexContext &ctx, u32 resume) { ctx.pc = resume; }

// Writes the text at `text` (length `count`) to the stderr stream the terminate handler uses: fetches the per-thread block
// through 0x08B796C4, takes the stream word at +0xC and calls 0x08B79618(text, 1, count, stream).
static void write_text_647(Runtime &rt, AllegrexContext &ctx, u32 text, u32 count) {
    const u32 block = call(rt, ctx, 0x08B796C4u);
    call(rt, ctx, 0x08B79618u, {text, 1u, count, word(rt, block + 0xCu)});
}

// Writes the C string at `text` to the same stderr stream: the block through 0x08B796C4, the stream at +0xC, then
// 0x08B78808(text, stream).
static void write_string_647(Runtime &rt, AllegrexContext &ctx, u32 text) {
    const u32 block = call(rt, ctx, 0x08B796C4u);
    call(rt, ctx, 0x08B78808u, {text, word(rt, block + 0xCu)});
}

} // namespace

} // namespace st_08B6518C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B6518C;

// (a0 = object, a1 = inherited value, a2 = pointer or null, flag_byte = flag byte, t0 = boolean): initializes the object in place:
// vtable 0x08CDC170 at +0, the t0 boolean (0/1) at +4, the flag byte at +0xC (only when the pointer is non-null), +0x10 and
// +0x14 zero, +0x18 = the pointer (or 0x08B64CC0() when it is null) and the two 0x100-byte buffers at +0x1D and +0x11D zeroed
// with guest::memset, with the bytes at +0x1C and +0x21D cleared. Returns the last memset's answer (v0).
GT_FUNCTION(0x08B6518Cu, Ctype_construct_3, Word, (Game &game, Ptr<Object_08B64CD0> self, u32 inherited, u32 pointer, u32 flag_byte, u32 enable_flag)) {
    const bool flagged = (flag_byte & 0xFFu) != 0u;
    const bool word_at_four = enable_flag != 0u;
    GT_FRAME(0x10u);
    self->method_table = methods_08CDC170;
    self->enabled = word_at_four ? 1u : 0u;
    if (pointer == 0u) {
        self->fC = 0u;
        self->f10 = 0u;
        self->f14 = 0u;
        self->buffer = func_08B64CC0(game);
    } else {
        self->fC = flagged ? 1u : 0u;
        self->f10 = 0u;
        self->f14 = 0u;
        self->buffer = pointer;
    }
    gt_libc_memset(game, address_of(self->f1D), 0u, 0x100u);
    self->f1C = 0u;
    const u32 result = gt_libc_memset(game, address_of(self->f11D), 0u, 0x100u);
    self->f21D = 0u;
    return result;
}

// atan2(f12 = y, f13 = x) returning f0: NaN and infinities answer the IEEE results (y + x, +-pi/2, 0, pi, +-pi/4, +-3pi/4),
// x == 1 tail-calls atanf (0x08B65F0C); a zero y or x answers +-0 / pi / +-pi/2. Otherwise z = atanf(fabsf(y / x)) (0x08B663A4
// then 0x08B65F0C), +-pi/2 when |y|/|x| > 2^60 and 0 when a negative x has |y/x| < 2^-60, and the sign pair m picks the
// quadrant: z, -z, pi - (z - pi_lo) or (z - pi_lo) - pi.
GT_FUNCTION(0x08B6A844u, compute_arctangent2_2, Float, (Game &game, float y, float x)) {
    float result = 0.0f;
    constexpr u32 kPi = &g_arctangent2_pi;
    constexpr u32 kNegativePi = &g_arctangent2_negative_pi;
    constexpr u32 kNegativeHalfPi = &g_arctangent2_negative_half_pi;
    constexpr u32 kHalfPi = &g_arctangent2_half_pi;
    constexpr u32 kThreeQuarterPi = data_three_quarter_pi;
    constexpr u32 kNegativeThreeQuarterPi = data_negative_three_quarter_pi;
    constexpr u32 kQuarterPi = data_quarter_pi;
    constexpr u32 kNegativeQuarterPi = data_negative_quarter_pi;
    constexpr u32 kNegativeZero = data_negative_zero;
    constexpr u32 kHalfPiAlt = &g_arctangent2_half_pi_alt;
    constexpr u32 kPiLow = &g_arctangent2_pi_low;
    GT_FRAME(0x10u);
    const u32 y_bits = bits_of(y);
    const u32 x_bits = bits_of(x);
    const u32 ay = y_bits & ~0x80000000u;
    const u32 ax = x_bits & ~0x80000000u;
    if (signed_of(ax) > 0x7F800000) {
        return y + x;
    }
    if (signed_of(ay) > 0x7F800000) {
        return y + x;
    }
    if (x_bits == 0x3F800000u) {
        frame.close();
        return compute_arctangent_2(game, y);
    }
    const u32 m = (y_bits >> 31) | ((static_cast<u32>(signed_of(x_bits) >> 30)) & 2u);
    if (ay == 0u) {
        if (m == 2u) return float_at(game, kPi);
        else if (m < 3u) return y;
        else return float_at(game, kNegativePi);
    }
    if (ax == 0u) {
        return signed_of(y_bits) < 0 ? float_at(game, kNegativeHalfPi) : float_at(game, kHalfPi);
    }
    if (ax == 0x7F800000u) {
        if (ay == ax) {
            Ptr<float> constant = kQuarterPi;
            if (m == 1u) constant = kNegativeQuarterPi;
            else if (m == 2u) constant = kThreeQuarterPi;
            else if (m == 3u) constant = kNegativeThreeQuarterPi;
            return *constant;
        } else {
            Ptr<float> constant = 0u;
            if (m == 1u) constant = kNegativeZero;
            else if (m == 2u) constant = kPi;
            else if (m == 3u) constant = kNegativePi;
            return m == 0u ? 0.0f : float(*constant);
        }
    }
    if (ay == 0x7F800000u) {
        return signed_of(y_bits) < 0 ? float_at(game, kNegativeHalfPi) : float_at(game, kHalfPi);
    }
    const s32 k = (signed_of(ay) - signed_of(ax)) >> 23;
    float z;
    if (k >= 0x3D) {
        z = float_at(game, kHalfPiAlt);
    } else if (signed_of(x_bits) < 0 && k < -0x3C) {
        z = 0.0f;
    } else {
        const float ratio = y / x;
          // div.s sits in the delay slot of the fabsf call
        const float absolute = func_08B663A4(game, ratio);
        z = compute_arctangent_2(game, absolute);  // mov.s f12, f0 sits in the atanf call's delay slot
    }
    switch (m) {
    case 0u: result = z; break;
    case 1u: result = float_of(bits_of(z) ^ 0x80000000u); break;
    case 2u: result = float_at(game, kPi) - (z - float_at(game, kPiLow)); break;
    default: result = (z - float_at(game, kPiLow)) - float_at(game, kPi); break;
    }
    return result;
}

} // namespace gt::game
