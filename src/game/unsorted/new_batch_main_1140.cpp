// Main-session batch 1140 (draft, unverified). Structured C from tools.disasm.
// Factory thunks of one shape: allocate(size, 4), construct the block in place with the holder word the caller passed,
// then hand the block to the holder's init through a one-word local; v0 is that init call's result.
// The 1122 drafts of these five were rejected because no input shape gave the construct a holder word whose object
// answers the vtable slot it calls (a fault, or a different object built); see shapes_main1140.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1140 {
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

} // namespace

} // namespace new_batch_main_1140
} // namespace gt::game

#define NEW1140(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1140::name, gt::ReturnKind::kind)
