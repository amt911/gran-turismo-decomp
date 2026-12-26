// New batch main-3446 (draft, for the formal proof tools.equiv). Structured C from tools.disasm of each address.
// Skipped: 0x08B2E030 (reads v1 after the call: the callee's v1 is not returned by call()), 0x0890F838 (sets f12).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3446 {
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

// 0x08B1A890: loop: while (0x08B1A844() == 0) 0x08B2E064(); v0 = the last 0x08B1A844 answer.

// 0x08AC1130 (a0..a2, a3, a4 = byte): 0x08AC1060(a0, a1, a2, &block, a4 & 0xFF) with block = {0, 0, 0, 0} (16 bytes at sp).

} // namespace
} // namespace new_batch_main_3446
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3446::name, gt::ReturnKind::kind)
