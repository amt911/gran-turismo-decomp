// Main-session batch 3566: functions no game route reaches; verified by formal proof (tools.equiv), not by the gate yet.
// Structured C from tools.disasm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3566_p3 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A direct call: v0, v1 and f0 are left as the callee returns them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The callee-saved registers these functions use, restored on the way out.
struct Saved {
    AllegrexContext &ctx;
    u32 s[5];
    float f20;
    explicit Saved(AllegrexContext &c) : ctx(c), s{c.gpr[16], c.gpr[17], c.gpr[18], c.gpr[19], c.gpr[20]}, f20(c.fpr[20]) {}
    ~Saved() {
        for (unsigned i = 0u; i < 5u; ++i) ctx.gpr[16u + i] = s[i];
        ctx.fpr[20] = f20;
    }
};




u32 start_service(Runtime &rt, AllegrexContext &ctx) {
    if (call(rt, ctx, 0x08B321C8u) == 0u) return 0u;
    call(rt, ctx, 0x08B2EEB8u, {0x08D690FCu});
    if (static_cast<s32>(call(rt, ctx, 0x08C7AF50u)) < 0) return 0u;
    if (static_cast<s32>(call(rt, ctx, 0x08C7AF48u, {0x8000u, 0x11u})) < 0) return 0u;
    const u32 id = call(rt, ctx, 0x08C7AF38u, {0x08B322C4u, 0u});
    if (static_cast<s32>(id) < 0) return 0u;
    put(rt, 0x08CE0C88u, id);
    return 1u;
}

void func_08B322CC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 started = start_service(rt, ctx);
    ctx.gpr[3] = started;
    ctx.gpr[2] = started;
}



} // namespace
} // namespace new_batch_main_3566_p3
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3566_p3::name, gt::ReturnKind::Word)
NEWM(0x08B322CCu, func_08B322CC);
