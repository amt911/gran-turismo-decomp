// New batch main-1627 (draft, unverified). Structured C from tools.disasm. Drafted: 0x089B1124, 0x08A8D308.
// Not drafted (asm not read through, too large for this pass): 0x08B758A4 (0x1420 frame, FP save/restore), 0x08C64D48,
// 0x08C67154, 0x08AFF7E0, 0x08C67404, 0x089B14F0, 0x08C67BD8. No old draft commit was named.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1627 {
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
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// 0x08A8D308 (a0 = this, a1 = list, a2 = pointer to a pointer, a3 = arg, t0 = arg): picks or allocates a node and links it.
// Returns this (v0 = a0 on every exit).

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1627::name, gt::ReturnKind::kind)

} // namespace
} // namespace new_batch_main_1627
} // namespace gt::game
