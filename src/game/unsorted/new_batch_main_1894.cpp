// New batch (main session 1894): functions whose earlier drafts mismatched the original in the gate, rewritten from
// tools.disasm as structured C. Each one carries the gate's finding next to it. Draft batch: not yet verified by the
// differential gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1894 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The batch files' convention: a guest call whose result becomes v0.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call with the float arguments in $f12.. like the original's; v0 is the answer (the float results are not read back).
u32 call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
           std::initializer_list<float> float_arguments) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments, float_arguments).v0;
    return ctx.gpr[2];
}
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

} // namespace
} // namespace new_batch_main_1894
} // namespace gt::game

// Registration: one line per drafted address.
#define NEW1894(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1894::name, gt::ReturnKind::kind)
