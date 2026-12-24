// Main-session batch 3564: functions no route reaches, drafted from tools.disasm to be verified by proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3564_p3 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A nested call that leaves v0, v1, a1 and f0 as the callee left them.
void invoke(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
}

// s0 and s1 as the caller had them, restored on the way out.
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

// first(a0, 0x08CF6ED8), then a tail call of `tail` with the original a0 and a1.
void check_then_tail(Runtime &rt, AllegrexContext &ctx, u32 first, u32 tail) {
    u32 object;
    u32 argument;
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = ctx.gpr[5];
        ctx.gpr[17] = ctx.gpr[4];
        ctx.gpr[5] = 0x08CF6ED8u;
        invoke(rt, ctx, first, {ctx.gpr[4], 0x08CF6ED8u});
        object = ctx.gpr[17];
        argument = ctx.gpr[16];
    }
    ctx.gpr[4] = object;
    ctx.gpr[5] = argument;
    tail_call(ctx, tail, {object, argument});
}

// The virtual at `slot` of the vtable of `object`, with a0 = object.
void call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    ctx.gpr[4] = object;
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    invoke(rt, ctx, ctx.gpr[2], {object});
}

// Walks nodes {object at +0, next at +link} from the head already in s0; v1 ends as the null link.
void walk_array_list(Runtime &rt, AllegrexContext &ctx, u32 link, u32 slot) {
    while (ctx.gpr[16] != 0u) {
        call_virtual(rt, ctx, word(rt, ctx.gpr[16]), slot);
        ctx.gpr[3] = word(rt, ctx.gpr[16] + link);
        ctx.gpr[16] = ctx.gpr[3];
    }
}

void for_each_by_link(Runtime &rt, AllegrexContext &ctx, u32 head, u32 high, u32 link, u32 slot) {
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = high;  // the lui of the head's address
    ctx.gpr[16] = word(rt, head);
    walk_array_list(rt, ctx, link, slot);
}

// Walks nodes {next at +0, object at +4}.
void for_each_node(Runtime &rt, AllegrexContext &ctx, u32 head, u32 high, u32 slot) {
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = high;
    u32 node = word(rt, head);
    ctx.gpr[16] = node;  // the callees see s0
    while (node != 0u) {
        call_virtual(rt, ctx, word(rt, node + 4u), slot);
        node = word(rt, node);
        ctx.gpr[16] = node;
    }
}

void func_08A8AEB0(Runtime &rt, AllegrexContext &ctx) { check_then_tail(rt, ctx, 0x08A76AB4u, 0x08A8ADC0u); }
void func_08AB2DC0(Runtime &rt, AllegrexContext &ctx) { check_then_tail(rt, ctx, 0x08A70EC8u, 0x08AB2CD4u); }
void func_08AB9FC0(Runtime &rt, AllegrexContext &ctx) { for_each_by_link(rt, ctx, 0x08CFFA28u, 0x08D00000u, 4u, 0x14u); }
void func_08ABA1B4(Runtime &rt, AllegrexContext &ctx) { for_each_by_link(rt, ctx, 0x08CFFA24u, 0x08D00000u, 8u, 0x10u); }
void func_08ABB16C(Runtime &rt, AllegrexContext &ctx) { for_each_node(rt, ctx, 0x08D77184u, 0x08D70000u, 0x68u); }
void func_08ABB1B8(Runtime &rt, AllegrexContext &ctx) { for_each_node(rt, ctx, 0x08D77184u, 0x08D70000u, 0x64u); }
void func_08B0D178(Runtime &rt, AllegrexContext &ctx) { for_each_node(rt, ctx, 0x08D7734Cu, 0x08D70000u, 0x8u); }
void func_08B0D1C4(Runtime &rt, AllegrexContext &ctx) { for_each_node(rt, ctx, 0x08D7734Cu, 0x08D70000u, 0xCu); }

// Tail call of 0x08ACC8F0 with the word a0 points to.

// 0x08ABA314 first, then the same walk as 0x08AB9FC0 over the list at 0x08CFFA18.
void func_08AB9588(Runtime &rt, AllegrexContext &ctx) {
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    invoke(rt, ctx, 0x08ABA314u, {});
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[16] = word(rt, 0x08CFFA18u);
    walk_array_list(rt, ctx, 4u, 0x14u);
}

}  // namespace
}  // namespace new_batch_main_3564_p3
}  // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3564_p3::name, gt::ReturnKind::Word)
NEWM(0x08A8AEB0u, func_08A8AEB0);
NEWM(0x08AB2DC0u, func_08AB2DC0);
NEWM(0x08AB9FC0u, func_08AB9FC0);
NEWM(0x08ABA1B4u, func_08ABA1B4);
NEWM(0x08ABB16Cu, func_08ABB16C);
NEWM(0x08ABB1B8u, func_08ABB1B8);
NEWM(0x08B0D178u, func_08B0D178);
NEWM(0x08B0D1C4u, func_08B0D1C4);
NEWM(0x08AB9588u, func_08AB9588);
