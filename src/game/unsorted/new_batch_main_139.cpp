// New batch (main session 139): two long float/state functions, written as structured C from `tools.disasm`. Both were emitted for
// the first time and no route is known to call them, so they are registered for the synthetic gate to compare (drafted, unverified).
//
// 0x08948324 is a per-frame update of one object's two-sided motion state: it reads a frame scale, a blend factor and a distance
// through the accessors 0x0895549C / 0x08949128 / 0x08947E60 / 0x08947BA4 / 0x08955300, derives the two per-side values at
// state + 0x5F4 / + 0x9C, and writes them back through 0x08955300. Its `a1` is never read (the caller passes 7).
// 0x08B456D0 is a script-handler table: a 26-way switch on the id at *(a1 + 0x10) + 0x14 picks one of the handler functions, each
// called with this / the object / a field of the object / the lookup's answer plus the object's word, halfword and +8 word, and the
// result is finished by a virtual call whose answer selects a tail call.
//
// The f20-f25 registers are the original's own (saved and restored in its frame), so they are plain locals here; the FPU registers
// the caller sees ($f0, the VFPU) are set by the calls as the original leaves them. Every argument register a callee gets is passed
// (a0-a3 through `call_set`'s list, t0 / t2 / t3 written to ctx like the original), and every branch reads its `jal` delay slot as
// "runs before the call" and its likely-branch delay slot as "runs only when taken".
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_139 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s16 = std::int16_t;
using u16 = std::uint16_t;
using u8 = std::uint8_t;

// A guest call with the argument registers the original sets before the `jal` (a0-a3, and f12-f15 for the float ones): the
// callee starts from this context, so a register this call does not pass keeps what the C++ side had, as in the original.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                     std::initializer_list<float> float_arguments = {}) {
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

inline u8 load8(Runtime &rt, u32 address) { return static_cast<u8>(rt.memory().load8(address)); }
inline u16 load16(Runtime &rt, u32 address) { return static_cast<u16>(rt.memory().load16(address)); }
inline void store32(Runtime &rt, u32 address, u32 value) { rt.memory().store32(address, value); }

// --- 0x08948324 ---

// The two per-side values the original keeps in its frame at sp + 0xC (side 0) and sp + 0x10 (side 1), and the two sums at sp + 4
// and sp + 8.
struct Sides {
    float value[2];
    float sum[2];
};

// The band mapping each arm of the update has: `blend * (half + 1)` and `blend * (1 - half)` into value[0] / value[1] (the order
// differs between the arm that runs with blend above zero and the one that runs with it at or below zero), then the correction that
// clamps the larger-magnitude side at the band's edge and shoves the excess into the other. Each of the four blocks has its own
// edge and its own side, so they are spelled out rather than parameterised.
enum class Band { AboveZeroNear, AboveZeroFar, BelowZeroNear, BelowZeroFar };

void apply_band(Sides &sides, float half, float blend, Band which) {
    const float plus = psp_mul(blend, half + 1.0f);
    const float minus = psp_mul(blend, 1.0f - half);
    switch (which) {
    case Band::AboveZeroNear:  // 0x089485D0: value0 = blend * (1 - half), clamp it at -1 after value1's edge.
        sides.value[0] = minus;
        sides.value[1] = plus;
        if (1.0f < sides.value[1]) {
            const float excess = sides.value[1] - 1.0f;
            sides.value[1] = 1.0f;
            sides.value[0] = sides.value[0] - excess;
        }
        if (sides.value[0] < -1.0f) sides.value[0] = -1.0f;
        break;
    case Band::AboveZeroFar:  // 0x08948664: the other way round.
        sides.value[0] = minus;
        sides.value[1] = plus;
        if (1.0f < sides.value[0]) {
            const float excess = sides.value[0] - 1.0f;
            sides.value[0] = 1.0f;
            sides.value[1] = sides.value[1] - excess;
        }
        if (sides.value[1] < -1.0f) sides.value[1] = -1.0f;
        break;
    case Band::BelowZeroNear:  // 0x08948904: value0 = blend * (half + 1), clamped at -1, then value1 at 0.
        sides.value[0] = plus;
        sides.value[1] = minus;
        if (sides.value[0] < -1.0f) {
            const float excess = sides.value[0] + 1.0f;
            sides.value[0] = -1.0f;
            sides.value[1] = sides.value[1] - excess;
        }
        if (0.0f < sides.value[1]) sides.value[1] = 0.0f;
        break;
    case Band::BelowZeroFar:  // 0x08948998: the other way round.
        sides.value[0] = plus;
        sides.value[1] = minus;
        if (sides.value[1] < -1.0f) {
            const float excess = sides.value[1] + 1.0f;
            sides.value[1] = -1.0f;
            sides.value[0] = sides.value[0] - excess;
        }
        if (0.0f < sides.value[0]) sides.value[0] = 0.0f;
        break;
    }
}

// --- 0x08B456D0 ---

} // namespace
} // namespace new_batch_main_139
} // namespace gt::game

#define MAIN139(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_139::name, gt::ReturnKind::kind)
