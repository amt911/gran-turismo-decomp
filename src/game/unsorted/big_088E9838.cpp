// 0x088E9838 (a0 = state object, a1 = from, a2 = to): the progress ratio the object stores for the pair (from, to).
// The two records are fetched through 0x088DA788(a0, entry): sp[8] = word at record + 0x14 and sp[0xC] = the float at
// record + 0 for `from`, sp[0x10] / sp[0x14] the same for `to`; when 0x088D4C9C(a0 + 4) is not 0 the words at +0x18 replace
// sp[8] / sp[0x10]. 0x088D0F98(sp + 8, sp + 0x10; f12 = 0x088FB028(0x088DB5C4(a0))) answers (v0, v1) = a whole count and a
// float in v1, stored at sp[0] / sp[0x20] / sp[0x24] and sp[4]. The magnitude is |float(sp[4])|, the sign flag is 1 when the
// count is negative or that float is below 0 (count negated then): when the count is positive, or when
// 0x088D4F64(a0 + 4, sign) <= the magnitude, the value is 0x088D4E84(a0 + 4, sign) + 1.0f; when the magnitude is not above
// 0x088D4F00(a0 + 4, sign) it is 1.0f; otherwise (magnitude - A) / (B - C) * D + 1.0f with A / C = 0x088D4F00, B = 0x088D4F64
// and D = 0x088D4E84, all called with (a0 + 4, sign). From == to gives 1.0f. The value is stored at float(a0, to) + 0x50
// and handed to the virtual at slot 0x74 of the word at a0 + 0x148 (a1 = to, f12 = the value); v0 = its result.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088E9838 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;


// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments (f12-f15).
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments, float_arguments);
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (hot_common's rule).
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments,
                         std::initializer_list<float> float_arguments) {
    return call_indirect(rt, ctx, word(rt, word(rt, object) + offset), arguments, float_arguments);
}

inline s32 signed_of(u32 value) { return static_cast<s32>(value); }

} // namespace

} // namespace big_088E9838
} // namespace gt::game

#define BIG1(address, name, kind) GT_DECOMP(address, gt::game::big_088E9838::name, gt::ReturnKind::kind)
