// New batch main 3920 (draft, for the formal proof). Structured C from tools.disasm.
// Drafted: 0x08A14D6C. Skipped (not drafted): 0x08B758A4 (large frame, FP saves, indirect calls and struct copies),
// 0x08C64D48 and 0x08C67154 (dynamic stack allocation `subu sp, sp, v0`, branches into shared tails).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3920_p22 {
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

// A call whose result is ignored, then a tail call with the original this/a0. s0 holds it for the call and is restored
// before the jump, as the asm does (sp is popped by the frame before the tail call; v0 is the first call's result).
struct Saved {
    AllegrexContext &ctx;
    u32 s0;
    explicit Saved(AllegrexContext &c) : ctx(c), s0(c.gpr[16]) {}
    ~Saved() { ctx.gpr[16] = s0; }
};

} // namespace
} // namespace new_batch_main_3920_p22
} // namespace gt::game

#define NEW3920(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3920_p22::name, gt::ReturnKind::kind)
