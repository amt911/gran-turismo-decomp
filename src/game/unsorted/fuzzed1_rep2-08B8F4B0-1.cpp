// New batch main-3479 (draft, for formal proof with tools.equiv). Structured C from tools.disasm.
// Skipped (not drafted): 0892FDA0 (jump table), 08B57F2C (VFPU), 088809E8 (ll/sc atomics),
// 08A09DD0 and 08A09648 (container loops with movz), 08B46AA0 (long call sequence with stack buffers).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3479_f1 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// 08873634: constructor. Sets the vtables, builds a 0x170-byte object, installs it at self+0x5C,
// runs the once-only init of the shared table at 0x08D75398, then tail-calls 08872548(object, self+0xC).

}  // namespace
}  // namespace new_batch_main_3479_f1
}  // namespace gt::game

#define NEW3(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3479_f1::name, gt::ReturnKind::kind)
