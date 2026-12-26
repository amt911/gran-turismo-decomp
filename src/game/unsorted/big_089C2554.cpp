// 0x089C2554: from the equivalence fuzzer's draft, re-read against the asm and verified with synthetic cases (see the commit).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089C2554 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose result stays in the registers like the original's: v0 / v1 / f0 of the callee are what the next
// instruction sees.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what
// the callee does not take stays as the caller had it.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The same with float arguments in f12-f15.
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original
// sets them.
inline u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
inline float as_float(u32 bits) { return std::bit_cast<float>(bits); }
// The low 32 bits of a 32 x 32 product (`mult` / `mflo`), the same modulo 2^32 for signed and unsigned operands.
inline u32 low_product(u32 a, u32 b) { return a * b; }
// `sra`: the arithmetic right shift the asm uses for pointer differences (gcc and clang shift a signed value so).
inline u32 sra32(u32 value, unsigned shift) { return static_cast<u32>(signed_of(value) >> shift); }

// The FPU's add / subtract / divide: the results that are NaN only because an infinity met one (inf - inf, inf / inf,
// 0 / 0) are the PSP's default NaN (0x7FC00000), not the host's (0xFFC00000, as in `psp_mul`).
inline float psp_add(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a + b;
}
inline float psp_sub(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return std::bit_cast<float>(0x7FC00000u);
    return a - b;
}
inline float psp_div(float a, float b) {
    if ((a == 0.0f && b == 0.0f) || (std::isinf(a) && std::isinf(b))) return std::bit_cast<float>(0x7FC00000u);
    return a / b;
}

// A guest function called with a float argument in f12 (and f13) and a float result.
inline float call_float(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                        std::initializer_list<float> float_arguments) {
    return call_setf(rt, ctx, address, arguments, float_arguments).f0;
}

// 0x089C1FDC (a0 = value, a1 = target, f12 * f13 = the step): its first instruction after the compare is
// `mul.s $f12, $f12, $f13` (in the branch delay slot), so the caller's f12 afterwards is the product and f13 stays; the
// next call that reads a stale f12 (0x089C2024, 0x089C1F00 of the following step) sees it.
inline GuestResult call_1fdc(Runtime &rt, AllegrexContext &ctx, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const float step = *floats.begin();
    const float rate = *(floats.begin() + 1);
    const GuestResult result = call_setf(rt, ctx, 0x089C1FDCu, arguments, floats);
    ctx.fpr[12] = psp_mul(step, rate);
    ctx.fpr[13] = rate;
    return result;
}

} // namespace
} // namespace big_089C2554
} // namespace gt::game

