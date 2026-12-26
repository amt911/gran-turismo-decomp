// New batch main-891 (base-constructor thunks and two vtable-store constructors). Structured C from tools.disasm.
// Every function here is 16 instructions: save the frame, run the base-class constructor with the class name at
// 0x08CF6ED8, pop the frame, and either tail-call the derived constructor body with the caller's own name argument
// or write the two vtable words and return. Draft only: nothing here is verified until the gate covers it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_891 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using gt::GuestResult;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result;
}

// The base-ctor trampoline: `jal base_ctor` with a1 = the class name, s1 = this and s0 = the caller's a1 in the
// call's delay slot; after the call this frame is popped and the derived body runs as a tail call with the
// caller's own name argument. `class_name` is 0x08CF6ED8 everywhere except func_089D8B78, which passes a1 on.
void base_ctor_then_tail(Runtime &rt, AllegrexContext &ctx, u32 base_ctor, u32 tail, u32 class_name) {
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call(rt, ctx, base_ctor, {self, class_name});
    }
    ctx.gpr[2] = result;
    tail_call(ctx, tail, {self, name});
}

} // namespace
} // namespace new_batch_main_891
} // namespace gt::game

#define NEW891(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_891::name, gt::ReturnKind::kind)
