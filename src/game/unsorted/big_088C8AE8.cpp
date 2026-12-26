// Big function 0x088C8AE8 (draft from the equivalence fuzzer's pool, fixed against the asm; verified by synthetic cases).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088C8AE8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// Same for a callee that takes (or returns) floats: f0 is the callee's afterwards, like after the `jal`.
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A guest 3-float copy (`lwc1` / `swc1` pairs, 12 bytes).
void copy3(Runtime &rt, u32 to, u32 from) {
    put_float(rt, to, float_at(rt, from));
    put_float(rt, to + 4u, float_at(rt, from + 4u));
    put_float(rt, to + 8u, float_at(rt, from + 8u));
}

// One 12-byte vertex into the object's table at +0x250, indexed by the word at +0xACC, while that index is < 0x8C
// (signed, `slti`): the table entry is {next pointer?, x, y, z}, the three floats at +4 / +8 / +0xC.
bool push_vertex(Runtime &rt, u32 self, u32 from) {
    const s32 index = static_cast<s32>(word(rt, self + 0xACCu));
    if (index >= 0x8C) return false;
    const u32 entry = self + 0x250u + static_cast<u32>(index) * 12u;
    put(rt, self + 0xACCu, static_cast<u32>(index + 1));
    put_float(rt, entry + 4u, float_at(rt, from));
    put_float(rt, entry + 8u, float_at(rt, from + 4u));
    put_float(rt, entry + 12u, float_at(rt, from + 8u));
    return true;
}
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

} // namespace
} // namespace big_088C8AE8
} // namespace gt::game

#define BIG088C8AE8(address, name, kind) GT_DECOMP(address, gt::game::big_088C8AE8::name, gt::ReturnKind::kind)
