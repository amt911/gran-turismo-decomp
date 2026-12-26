// New batch main 990 (main-session batch). Structured C from tools.disasm for functions earlier drafts skipped or
// mismatched. Hand-written from the asm; registered for the differential gate by the main session.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_990 {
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
// A 64-bit result: v0 and v1 (the guest's return pair, e.g. a double in low:high order).
u32 call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, u32 *high, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    *high = result.v1;
    return result.v0;
}
// Allegrex `ext rd, rs, pos, size`: (rs >> pos) & ((1 << size) - 1).
u32 extract(u32 value, u32 position, u32 size) { return (value >> position) & ((1u << size) - 1u); }

// 0x089AFA10 (a0 = manager, a1 = peer list, a2 = list): takes a guard, inserts a new 12-byte record into the node the
// guard names, builds a temporary list from a2 and copies the unflagged entries of the manager's list into it, then
// releases the temporaries. v0 = the last release's result. Everything lives in the 0x70-byte frame.

} // namespace
} // namespace new_batch_main_990
} // namespace gt::game

#define NEW990(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_990::name, gt::ReturnKind::kind)
