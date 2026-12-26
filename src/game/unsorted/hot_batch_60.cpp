// Hot batch 60: functions with branches or loops that the four pad routes reach (call probe as in batches 57-59). Because
// they branch, the gate only proves the paths the compared cases take: each function's comment lists the branches, and a
// path no route takes is marked "not exercised" and was compared against the asm by hand. Their classes aren't known yet,
// so they keep their addresses as names. Written from the asm; the generated code was only a reading aid.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <string>

namespace gt::game {
namespace hot_batch_60 {
namespace {

using namespace gt::game::hot;

constexpr std::uint32_t kEmptyStringRep = 0x08D74FD0u; // the shared empty string's representation

// The flags byte (+0x2F) of the object func_088A9A0C(this) answers (0 without one); `object` receives that object.
std::uint32_t object_flags_byte(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t &object) {
    GuestFrame frame(ctx, 0x10u);
    object = call_guest(rt, ctx, 0x088A9A0Cu, {ctx.gpr[4]});
    return object != 0u ? rt.memory().load8(object + 47u) : 0u;
}

} // namespace

// --- Flag tests on the object func_088A9A0C(this) answers (byte +0x2F = flags, +0x2C = a flag byte); a null object answers 0 ---

// func_088A9AF0 / 088A9CBC / 088A9CFC(this) -> 1 with an object whose flags bits 3-4 equal 3 / 1 / 2, else 0.
void flags_field_equals(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t expected) {
    std::uint32_t object;
    const std::uint32_t flags = object_flags_byte(rt, ctx, object);
    const bool answer = object != 0u && (flags & 24u) == expected;
    ctx.gpr[2] = answer ? 1u : 0u;
}
// --- Others ---------------------------------------------------------------------------------------------------------

// func_08B796C4() -> the current thread record: k0's word +4, else the global at 0x08CE0E60 (when k0 is 0 or its word is 0).
// Branches the routes do not take (checked against the asm by hand): k0 == 0, and k0's word +4 being 0 (both answer the global at 0x08CE0E60).
void func_08B796C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t k0 = ctx.gpr[26];
    std::uint32_t thread = 0u;
    if (k0 != 0u) thread = word(rt, k0 + 4u);
    ctx.gpr[2] = thread != 0u ? thread : word(rt, 0x08CE0E60u);
}

// func_088A988C(this) -> (g(1.0) - g(0.0)) * 60 with g(x) = func_08955CC8(this[2][3], this[1]) taking x in f12; 0.0 without the object this[2].
// (The null object branch is not exercised by the routes; checked against the asm by hand: f0 = f12 = 0.0 is returned.)
float span_of_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, bool &present) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t object = word(rt, self + 8u);
    present = object != 0u;
    if (!present) return 0.0f;
    GuestFrame frame(ctx, 0x20u);
    const float from = call_guest(rt, ctx, 0x08955CC8u, {word(rt, object + 12u), word(rt, self + 4u)}, {0.0f}).f0;
    const float to = call_guest(rt, ctx, 0x08955CC8u, {word(rt, word(rt, self + 8u) + 12u), word(rt, self + 4u)}, {1.0f}).f0;
    return psp_mul(to - from, std::bit_cast<float>(0x42700000u));
}
} // namespace hot_batch_60
} // namespace gt::game

#define HOT60(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_60::name, gt::ReturnKind::kind)
HOT60(0x08B796C4u, func_08B796C4, Word);
#undef HOT60
