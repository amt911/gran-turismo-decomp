// Main-session batch 1009: functions earlier batches left unverified (no comparable synthetic case) or drafted with a
// mismatch. Written by hand from `tools/disasm`; each function's comment ends with the input shape a synthetic case
// needs (`ADDRESS reg:aN=struct:SIZE [field:+OFF=ptr|int:LO..HI]`, config/synth_shapes.txt syntax; this batch's lines
// travel with the PR rather than in that file).
// No names: none has evidence (the addresses are the names).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace new_batch_main_1009 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline s32 signed_of(u32 value) { return static_cast<s32>(value); }

// v0 / v1 / f0 of a callee stay in the context, as after the original's `jal`.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A call with no argument register set by hand (the callee only takes what the caller already has).
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A call with the argument registers set as the original sets them before the `jal` (a0-a3, t0-t3 in order): what the
// callee does not take keeps the caller's value.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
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
// The compiler's multiply for an element count divided by 12 (the code takes the low half: `mult` then `mflo`):
// `lui 0xAAAA; ori 0xAAAB`.
constexpr u32 kElementEstimate = 0xAAAAAAABu;
// MIPS `ins rt, rs, pos, size` with rs = $zero: clears `size` bits at `pos`.
constexpr u32 insert_zero(u32 value, unsigned position, unsigned size) {
    return value & ~(((1u << size) - 1u) << position);
}
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// func_08B6A500(x = f12) -> f0: the library arc sine (fdlibm's asinf; the coefficients at 0x08CB6320..0x08CB6344 are its
// pS5..pS0 and qS4..qS1). |x| > 1 answers the PSP's default NaN (the asm's (x - x) / (x - x)); |x| == 1 answers
// x * pi/2 + x * -4.37e-8 (the split constant at 0x08CB6310 / 0x08CB6314). |x| <= 0x31FFFFFF answers huge + x > 1 -> x.
// |x| < 0.5 answers x + x * (p/q) over t = x*x. Otherwise z = (1 - |x|)/2, p and q over z, s = sqrtf(z): |x| > 0.975
// answers pi/2 - (2*(s + s*w) + 4.37e-8) with w = p/q, else pi/4 - (2*s*w - (-2*c - 4.37e-8) - (pi/4 - 2*s12)) with
// c = (z - s12*s12)/(s + s12) and s12 = s with its low 12 bits cleared; the bit pattern of x (s2 > 0) keeps or negates it.
// f12 and f0 end equal on every exit. The operands are bounded, so the PSP's inf * 0 NaN cannot arise here. The NaN of
// the |x| > 1 answer is the default one (0x7FC00000, from 0/0); a NaN *argument* comes back quieted by the original, and
// quiet_NaN() is the same bit pattern for every payload of the synthetic and captured inputs.


// 0x08AEE144(owner = a0, index = a1): creates the indexed sub-manager of the global audio state at 0x08D41AD0.
// 0x08AD8960(owner, 0x08C92378, 0x08D41FB0, 0x10) and 0x08AD8960(owner, 0x08C9238C, 0x08D41FB4, 0x4000) register it,
// the fields +0x4E8..+0x530 are reset, then handle = 0x08AD84B4(index << 5, 1) goes to +0x500. With a handle, five
// sub-objects are created in order (+0x4F0, +0x4F4, +0x4F8, +0x4FC, +0x4EC, then 0x08C7A9D0 on +0x4EC); the first four
// failures log line 0xB37, the fifth 0xB3F, the last 0xB45 (only when word(0x08CDFB3C) bit 0 is set) and fall to the
// cleanup, which releases every non-negative handle (+0x4EC, +0x4FC, +0x4F8, +0x4F4, +0x4F0 with -1) and destroys
// +0x500. Success sets word(0x08D41AD0 + 0x4DC) = 1 and returns 1, every other path returns 0.
// The compared cases need a0 = a live string/struct 0x08AD8960 can read (shapes: a0 struct 64); a1 is an index.

// 0x08C0E874(container = a0, position = a1, count = a2, elements = a3): inserts `count` copies of the 12-byte element
// range at a3 into the container's block at `position`. The container is {block at +0, position field at +4, end at +8}
// of 12-byte elements. The count estimate is `((end - pos) >> 2) * 0xAAAAAAAB` (the compiler's multiply, the low half
// as the code takes it). Not below `count` grows the block: bytes = (est + max(est, count)) * 12 through
// 0x08A5BC20, then 0x08C0E0F8(block, position, new_block, &flag), 0x08C0E1AC(new_block, count, a3, &flag),
// 0x08C0E0F8(position, pos, count * 12 + temp, &flag), 0x08C0DC90(block, pos, &flag), the old block freed with
// 0x08A5BC54, and the three fields replaced. Otherwise a temporary 12-byte guard object is set on the frame (its block
// from 0x08B35840(0x10, size), size = ((a3+4 - *a3) & ~0x1F), filled by 0x08C0D7F8), the tail moved when the distance
// to `position` is below `count` (0x08C0E054 then a backward 0x08C0E654 loop) or the head filled (0x08C0E30C,
// 0x08C0E258), 0x08C0E814 closes it, 0x08BE5888 destroys the guard and 0x08B35254 frees it. v0 is the entry v0 with
// count == 0, else the last call's.
// The compared cases need a0 = a container whose +0 is a live block (shapes: a0 struct 16, +0 ptr) and a3 = a live
// 12-byte range (shapes: a3 struct 16).

} // namespace
} // namespace new_batch_main_1009
} // namespace gt::game

#define NEW1009(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1009::name, gt::ReturnKind::kind)
