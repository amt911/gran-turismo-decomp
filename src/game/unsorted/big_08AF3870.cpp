// Big function 0x08AF3870 (draft from the equivalence fuzzer's pool, fixed against the asm; verified by synthetic cases).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AF3870 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call; afterwards v0 holds its answer (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The compiler's virtual call: the callee is the word at `offset` of the table at *object; v0 = its answer.
u32 vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    return call_indirect(rt, ctx, word(rt, word(rt, object) + offset), arguments);
}
float f32(Runtime &rt, u32 address) { return float_at(rt, address); }
// The FPU's square root: a negative argument answers the PSP's default NaN (0x7FC00000), not the host's.
float psp_sqrt(float value) {
    return value < 0.0f ? std::bit_cast<float>(0x7FC00000u) : std::sqrt(value);
}
void set_f32(Runtime &rt, u32 address, float value) { put_float(rt, address, value); }

// A guest call with float arguments and a float answer; v0 / v1 / f0 end as the callee left them.
float float_call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

// ---- 0x08AF3870 ----

} // namespace
} // namespace big_08AF3870
} // namespace gt::game

#define BIG08AF3870(address, name, kind) GT_DECOMP(address, gt::game::big_08AF3870::name, gt::ReturnKind::kind)
