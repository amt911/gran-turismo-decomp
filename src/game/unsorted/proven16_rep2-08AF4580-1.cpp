// Main-session batch 3566: functions no game route reaches; verified by formal proof (tools.equiv), not by the gate yet.
// Structured C from tools.disasm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3566_p16 {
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




void func_08AF4580(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const float amount = ctx.fpr[12];
    float reloaded_f20;  // $f20 comes back from the frame slot, which a callee can write
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0xA0u);
        put_float(rt, frame.at(0x90u), ctx.fpr[20]);
        const u32 first = frame.at(0x40u);
        ctx.gpr[18] = self;
        ctx.gpr[17] = first;
        ctx.gpr[16] = source;
        ctx.fpr[20] = amount;
        const u32 vtable = word(rt, source);
        const u32 method = word(rt, vtable + 0xCu);
        ctx.gpr[2] = vtable;
        ctx.gpr[3] = method;
        {
            const GuestResult result = call_guest(rt, ctx, method, {first, source}, {amount});
            ctx.gpr[2] = result.v0;
            ctx.gpr[3] = result.v1;
            ctx.fpr[0] = result.f0;
        }
        {
            const GuestResult result = call_guest(rt, ctx, 0x08AF4478u, {self, first}, {amount});
            ctx.gpr[2] = result.v0;
            ctx.gpr[3] = result.v1;
            ctx.fpr[0] = result.f0;
        }
        const u32 table = word(rt, source);
        const u32 second_method = word(rt, table + 8u);
        ctx.gpr[3] = table;
        call_indirect(rt, ctx, second_method, {frame.at(0u), source});
        call(rt, ctx, 0x08AF4504u, {self, frame.at(0u)});
        reloaded_f20 = float_at(rt, frame.at(0x90u));
    }
    ctx.fpr[20] = reloaded_f20;
}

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







} // namespace
} // namespace new_batch_main_3566_p16
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3566_p16::name, gt::ReturnKind::Word)
NEWM(0x08AF4580u, func_08AF4580);
