// Structured rewrites of functions from 08B6518C on, in address order (each was a register-style body before; same address, same behaviour).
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

// (a0 = object, a1 = inherited value, a2 = pointer or null, a3 = flag byte, t0 = boolean): initializes the object in place:
// vtable 0x08CDC170 at +0, the t0 boolean (0/1) at +4, the flag byte at +0xC (only when the pointer is non-null), +0x10 and
// +0x14 zero, +0x18 = the pointer (or 0x08B64CC0() when it is null) and the two 0x100-byte buffers at +0x1D and +0x11D zeroed
// with guest::memset, with the bytes at +0x1C and +0x21D cleared. Returns the last memset's answer (v0).
void func_08B6518C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 inherited = argument(ctx, 1);
    const u32 pointer = argument(ctx, 2);
    const bool flagged = (argument(ctx, 3) & 0xFFu) != 0u;
    const bool word_at_four = argument(ctx, 4) != 0u;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CDC170u);
    put(rt, self + 4u, word_at_four ? 1u : 0u);
    if (pointer == 0u) {
        put8(rt, self + 0xCu, 0u);
        put(rt, self + 0x10u, 0u);
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0x18u, call(rt, ctx, 0x08B64CC0u, {self, inherited}));
    } else {
        put8(rt, self + 0xCu, flagged ? 1u : 0u);
        put(rt, self + 0x10u, 0u);
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0x18u, pointer);
    }
    call(rt, ctx, guest::memset, {self + 0x1Du, 0u, 0x100u});
    put8(rt, self + 0x1Cu, 0u);
    call(rt, ctx, guest::memset, {self + 0x11Du, 0u, 0x100u});
    put8(rt, self + 0x21Du, 0u);
}

// Verbose terminate handler: sets the one-byte guard at 0x08D72BA8 when it was clear; if no exception is active (0x08B65C84
// answers null) it prints "terminate called without an active exception" and aborts. Otherwise it demangles the thrown
// type's name (0x08804514) into a stack word, writes the "after throwing" text, the demangled name (0x08B78808) and the
// quoting (0x08B79618), rethrows through 0x08B6250C while the status word at sp+0 stays non-zero, frees the name
// (guest::free), rethrows once more and then prints "terminate called recursively" (0x08CB5D9C) and aborts (0x08B77B04).
// No epilogue on the abort path: the frame stays live and execution falls into the next function at 0x08B65BDC.
void func_08B65A7C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kTerminateCalled = 0x08D72BA8u;
    GuestFrame frame(ctx, 0x20u);
    const bool recursive = u8_at(rt, kTerminateCalled) != 0u;
    u32 thrown = 0u;
    if (!recursive) {
        put8(rt, kTerminateCalled, 1u);
        thrown = call(rt, ctx, 0x08B65C84u);
    }
    if (!recursive && thrown != 0u) {
        const u32 name = word(rt, thrown + 4u);
        put(rt, frame.at(0u), 0xFFFFFFFFu);
        give(ctx, 0xFFFFFFFFu);
        const u32 demangled = call(rt, ctx, 0x08804514u, {name, 0u, 0u, frame.at(0u)});
        write_text_647(rt, ctx, 0x08CB5DBCu, 0x30u);
        if (word(rt, frame.at(0u)) == 0u) {
            write_string_647(rt, ctx, demangled);
            write_text_647(rt, ctx, 0x08CB5DF0u, 2u);
            if (word(rt, frame.at(0u)) != 0u) call(rt, ctx, 0x08B6250Cu);
        }
        while (word(rt, frame.at(0u)) != 0u) {
            write_string_647(rt, ctx, name);
            write_text_647(rt, ctx, 0x08CB5DF0u, 2u);
            if (word(rt, frame.at(0u)) == 0u) break;
            call(rt, ctx, 0x08B6250Cu);
        }
        call(rt, ctx, guest::free, {demangled});
        call(rt, ctx, 0x08B6250Cu);
        write_text_647(rt, ctx, 0x08CB5D9Cu, 0x1Du);
        call(rt, ctx, 0x08B77B04u);
    }
    if (recursive) {
        write_text_647(rt, ctx, 0x08CB5D9Cu, 0x1Du);
        call(rt, ctx, 0x08B77B04u);
        write_text_647(rt, ctx, 0x08CB5E00u, 0x2Du);
        call(rt, ctx, 0x08B77B04u);
        frame.release();
        fall_through_647(ctx, 0x08B65BDCu);
        return;
    }
    write_text_647(rt, ctx, 0x08CB5E00u, 0x2Du);
    call(rt, ctx, 0x08B77B04u);
    frame.release();             // no epilogue on the abort path: the frame stays live and the resume point is 0x08B65BDC
    fall_through_647(ctx, 0x08B65BDCu);
}

// atan2(f12 = y, f13 = x) returning f0: NaN and infinities answer the IEEE results (y + x, +-pi/2, 0, pi, +-pi/4, +-3pi/4),
// x == 1 tail-calls atanf (0x08B65F0C); a zero y or x answers +-0 / pi / +-pi/2. Otherwise z = atanf(fabsf(y / x)) (0x08B663A4
// then 0x08B65F0C), +-pi/2 when |y|/|x| > 2^60 and 0 when a negative x has |y/x| < 2^-60, and the sign pair m picks the
// quadrant: z, -z, pi - (z - pi_lo) or (z - pi_lo) - pi.
void func_08B6A844(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kPi = 0x08CB6358u;
    constexpr u32 kNegativePi = 0x08CB635Cu;
    constexpr u32 kNegativeHalfPi = 0x08CB6360u;
    constexpr u32 kHalfPi = 0x08CB6364u;
    constexpr u32 kThreeQuarterPi = 0x08CB6368u;
    constexpr u32 kNegativeThreeQuarterPi = 0x08CB636Cu;
    constexpr u32 kQuarterPi = 0x08CB6370u;
    constexpr u32 kNegativeQuarterPi = 0x08CB6374u;
    constexpr u32 kNegativeZero = 0x08CB6378u;
    constexpr u32 kHalfPiAlt = 0x08CB637Cu;
    constexpr u32 kPiLow = 0x08CB6380u;
    GuestFrame frame(ctx, 0x10u);
    const float y = float_argument(ctx, 0);
    const float x = float_argument(ctx, 1);
    const u32 y_bits = bits_of(y);
    const u32 x_bits = bits_of(x);
    const u32 ay = y_bits & ~0x80000000u;
    const u32 ax = x_bits & ~0x80000000u;
    give_float(ctx, y);
    if (signed_of(ax) > 0x7F800000) {
        give_float(ctx, y + x);
        return;
    }
    if (signed_of(ay) > 0x7F800000) {
        give_float(ctx, y + x);
        return;
    }
    if (x_bits == 0x3F800000u) {
        tail_call(ctx, 0x08B65F0Cu, {});
        return;
    }
    const u32 m = (y_bits >> 31) | ((static_cast<u32>(signed_of(x_bits) >> 30)) & 2u);
    if (ay == 0u) {
        if (m == 2u) give_float(ctx, float_at(rt, kPi));
        else if (m < 3u) give_float(ctx, y);
        else give_float(ctx, float_at(rt, kNegativePi));
        return;
    }
    if (ax == 0u) {
        give_float(ctx, signed_of(y_bits) < 0 ? float_at(rt, kNegativeHalfPi) : float_at(rt, kHalfPi));
        return;
    }
    if (ax == 0x7F800000u) {
        if (ay == ax) {
            u32 constant = kQuarterPi;
            if (m == 1u) constant = kNegativeQuarterPi;
            else if (m == 2u) constant = kThreeQuarterPi;
            else if (m == 3u) constant = kNegativeThreeQuarterPi;
            give_float(ctx, float_at(rt, constant));
        } else {
            u32 constant = 0u;
            if (m == 1u) constant = kNegativeZero;
            else if (m == 2u) constant = kPi;
            else if (m == 3u) constant = kNegativePi;
            give_float(ctx, m == 0u ? 0.0f : float_at(rt, constant));
        }
        return;
    }
    if (ay == 0x7F800000u) {
        give_float(ctx, signed_of(y_bits) < 0 ? float_at(rt, kNegativeHalfPi) : float_at(rt, kHalfPi));
        return;
    }
    const s32 k = (signed_of(ay) - signed_of(ax)) >> 23;
    float z;
    if (k >= 0x3D) {
        z = float_at(rt, kHalfPiAlt);
    } else if (signed_of(x_bits) < 0 && k < -0x3C) {
        z = 0.0f;
    } else {
        const float ratio = y / x;
        give_float(ctx, ratio);  // div.s sits in the delay slot of the fabsf call
        const float absolute = call_float(rt, ctx, 0x08B663A4u, {}, {ratio});
        z = call_float(rt, ctx, 0x08B65F0Cu, {}, {absolute});  // mov.s f12, f0 sits in the atanf call's delay slot
    }
    switch (m) {
    case 0u: give_float(ctx, z); break;
    case 1u: give_float(ctx, float_of(bits_of(z) ^ 0x80000000u)); break;
    case 2u: give_float(ctx, float_at(rt, kPi) - (z - float_at(rt, kPiLow))); break;
    default: give_float(ctx, (z - float_at(rt, kPiLow)) - float_at(rt, kPi)); break;
    }
}

} // namespace st_08B6518C
} // namespace gt::game

GT_DECOMP(0x08B6518Cu, gt::game::st_08B6518C::func_08B6518C, gt::ReturnKind::Word);
GT_DECOMP(0x08B65A7Cu, gt::game::st_08B6518C::func_08B65A7C, gt::ReturnKind::Word);
GT_DECOMP(0x08B6A844u, gt::game::st_08B6518C::func_08B6A844, gt::ReturnKind::Float);
