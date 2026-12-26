// Main-session batch 1121 (functions the earlier seeds left unverified). Structured C from tools.disasm.
// Shapes for the synthetic generator: gt-ops/shapes/shapes_main1121.txt (one line per dereferenced argument).
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1121 {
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

// 0x08AA60FC (a0 = output object, a1-a3 = the 64-bit value): 0x08AA5E24 writes it, then v0 = a0.

// 0x08B1BCFC (a0 = object): four member calls (0x98, 0x78, 0x28) and the float at +0x90 incremented by 1.0, then the
// tail call 0x08B3457C(this). f0 carries the incremented value into the tail.

} // namespace
} // namespace new_batch_main_1121
} // namespace gt::game

#define NEW1121(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1121::name, gt::ReturnKind::kind)
