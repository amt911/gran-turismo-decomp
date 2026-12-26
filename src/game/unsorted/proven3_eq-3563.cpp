// Main-session batch 3563 (for formal proof): ten copies of one shape, written from tools.disasm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3563_p3 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// s0 and s1 are put back before the tail call.
struct Saved {
    AllegrexContext &ctx;
    u32 s0;
    u32 s1;
    explicit Saved(AllegrexContext &c) : ctx(c), s0(c.gpr[16]), s1(c.gpr[17]) {}
    ~Saved() {
        ctx.gpr[16] = s0;
        ctx.gpr[17] = s1;
    }
};

// first(object, 0x08CF6ED8), then a tail call of second(object, argument).
void call_then_tail(Runtime &rt, AllegrexContext &ctx, u32 first, u32 second) {
    const u32 object = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = argument;
        ctx.gpr[17] = object;
        ctx.gpr[2] = call_guest(rt, ctx, first, {object, 0x08CF6ED8u});
    }
    tail_call(ctx, second, {object, argument});
}

} // namespace
} // namespace new_batch_main_3563_p3
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3563_p3::name, gt::ReturnKind::kind)
