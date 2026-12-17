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



void func_089A4070(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    const u32 list = self + 0x13Cu;
    ctx.gpr[17] = list;
    ctx.gpr[16] = self;
    call(rt, ctx, 0x08BF5ADCu, {list});
    put(rt, list + 4u, list);
    const u32 vtable = word(rt, self);
    put(rt, frame.at(0u), 0x08CCE7C0u);
    put(rt, self + 0x13Cu, list);
    put(rt, frame.at(4u), self);
    const u32 method = word(rt, vtable + 0x134u);
    ctx.gpr[3] = vtable;
    call_indirect(rt, ctx, method, {self, frame.at(0u)});
    if (call(rt, ctx, 0x089A3130u, {self}) == 0u) {
        const GuestResult result = call_guest(rt, ctx, 0x089A3868u, {self, 1u}, {0.0f, 0.0f});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.fpr[0] = result.f0;
    }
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

void func_08B322CC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 started = start_service(rt, ctx);
    ctx.gpr[3] = started;
    ctx.gpr[2] = started;
}

void func_08B8A43C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 offset = ctx.gpr[5];
    const u32 range = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    const u32 size = ctx.gpr[8];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[19] = source;
    ctx.gpr[16] = size;
    ctx.gpr[18] = self;
    ctx.gpr[17] = offset;
    call(rt, ctx, 0x08B8634Cu, {self, offset, range, size, size});
    if (size != 0u) {
        const u32 destination = word(rt, self) + offset;
        if (size == 1u) {
            rt.memory().store8(destination, rt.memory().load8(source));
            ctx.gpr[3] = destination;
        } else {
            call(rt, ctx, 0x08B79A88u, {destination, source, size});
        }
    }
    ctx.gpr[2] = self;
}

void func_08B246F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 amount = ctx.gpr[5];
    u32 remaining;
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        const u32 lock = self + 0x1Cu;
        ctx.gpr[18] = lock;
        ctx.gpr[17] = self;
        ctx.gpr[16] = amount;
        call(rt, ctx, 0x08B344E0u, {lock});
        if (amount != 0u) call(rt, ctx, 0x08B24A60u, {self, amount});
        const u32 total = word(rt, self + 0x18u);
        remaining = total - word(rt, self + 0xCu);
        ctx.gpr[16] = remaining;
        call(rt, ctx, 0x08B3457Cu, {lock});
    }
    if (remaining != 0u) tail_call(ctx, 0x08B28C74u, {self + 0x70u});
}


void func_08B0F164(Runtime &rt, AllegrexContext &ctx) {
    const u32 name = ctx.gpr[4];
    const u32 first = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x120u);
    ctx.gpr[16] = name;
    ctx.gpr[19] = second;
    ctx.gpr[18] = first;
    call(rt, ctx, 0x08B0E0CCu, {frame.at(0u)});
    const u32 object = call(rt, ctx, 0x08B0EA48u, {frame.at(0u), name});
    u32 answer = 0x15u;
    ctx.gpr[16] = object;
    ctx.gpr[17] = answer;
    if (object != 0u) {
        put(rt, object + 0x7Cu, 5u);
        put(rt, object + 0xB8u, first);
        put(rt, object + 0xBCu, second);
        call(rt, ctx, 0x08B0DE3Cu, {object});
        answer = word(rt, object + 0xA8u);
        ctx.gpr[17] = answer;
        call(rt, ctx, 0x08B0EA58u, {object});
    }
    call(rt, ctx, 0x08B0DDF0u, {frame.at(0u)});
    ctx.gpr[2] = answer;
}


} // namespace
} // namespace new_batch_main_3566_p3
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3566_p3::name, gt::ReturnKind::Word)
NEWM(0x089A4070u, func_089A4070);
NEWM(0x08B322CCu, func_08B322CC);
NEWM(0x08B8A43Cu, func_08B8A43C);
NEWM(0x08B246F4u, func_08B246F4);
NEWM(0x08B0F164u, func_08B0F164);
