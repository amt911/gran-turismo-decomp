// New batch main 2085 (functions the main session drafted by hand from tools.disasm). Structured C: named locals,
// G[n] only at the call boundary. Delays that matter (a member loaded after the branch is decided, a store in the
// jal's delay slot) are written in the order the asm performs them; branch-likely delays run only when taken.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/game/hot_v2.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2085 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    return call_set(rt, ctx, address, arguments).v0;
}
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// 0x0887D5F4 (a0 = this): 0x0887D3BC(this) runs, the holder at +0x5C is released (ll/sc count at +4, virtual +8, weak
// count at +8, virtual +0xC) and the holder at +0x54 is released the same way, its last virtual left as the tail call
// (`jr $t9`).
void func_0887D5F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 second = 0u;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0887D3BCu, {self});
        const u32 first = word(rt, self + 0x5Cu);
        if (first != 0u) hot_v2::release_holder(rt, ctx, first, false);
        second = word(rt, self + 0x54u);
        if (second != 0u) target = hot_v2::release_holder(rt, ctx, second, true);
    }
    if (target != 0u) tail_call(ctx, target, {second});
}

// 0x0896167C (a0 = this, a1 = source holder): 0x08B344E0(this + 0x18) locks, +0xC takes the source's first word, the
// source's control block (+4) gains a use when it is not the one already stored at +0x10; the old block is released
// (virtual +8 / +0xC on its last use and weak count) and the new one stored. The virtual at +0xC of *this runs, and
// 0x08B3457C(this + 0x18) unlocks in the tail.

// 0x0885BA8C (a0 = this): *this is an owner whose four members +0x7C / +0x80 / +0x84 / +0x88 are destroyed (0x088D5CF0,
// 0x08894028, 0x08893CC0, 0x088D435C) and freed (0x08B64654), each one only when nonzero. The list at *(owner) is
// popped from its end (count at list - 4, entries 0x188 bytes) with 0x0885D3A0 until the owner's head equals the entry
// just destroyed; 0x08B61FC0 frees the block before the last entry (entry - 8). The owner is freed and 0x08B28DC4 runs on
// this + 8 in the tail.

// 0x089C8A00 (a0 = result holder, a1 = text, a2 = argument): 0x08B85EB8(text at +4, 0x08CA6654, flag at +1) builds a
// temporary and 0x089C7234(+8, a1, &temporary) a name; the temporary is released (not the shared empty 0x08D74FD0:
// 0x08B60804(&temporary - 4, -1) then, when that is not positive, 0x08B8542C(temporary - 0xC, scratch)). The object at
// +8 is asserted (0x08A5BB7C at 0x08CA665C) and asked through +0x108 with a2; the member at a1 + 0x3C is asserted (line
// 0x08CA6384), 0x08A7CE50(member, &name), 0x089B3840(a0, &name) and 0x08A5B9EC(&name) run; v0 = a0.

// 0x08B0ED20 (a0 = self, a1 = array of pointers, a2 = output byte, a3 = value): answers 0 when the array is empty.
// Each entry goes through a stack descriptor {a2, a3, 0} (0x08B23928(descriptor), 0x08B23A70(descriptor, self)) and
// 0x08B0EC60(stack + 0x50, descriptor's first word); the 15 words it produced are copied down to stack + 0x10 and, when
// the first one is zero, v0 = a2. Otherwise the next pointer is taken, repeating while nonzero; a null ends with v0 = 0.

// 0x08869A10 (a0 = this): 0x08869D70(this + 0x1B0), 0x0887B1EC(this + 0x74), 0x0886A2EC(this + 0x1B0), vtable
// 0x08CD70F8 at +0x1A0 and 0x08B8E4D0(+0x1A4, +0x1A8, stack); the +0x1A4 owner is freed (0x08B35254) and vtable
// 0x08CD7118 stored. 0x0890B62C(+0x90) runs, the holder at +0x84 is destroyed through its first vtable entry (a1 =
// +0x80) and both words cleared, then 0x0887AD7C(+0x74), 0x08B28BE0(+0x48) and 0x08B9355C(+0x30, *(+0x38)) run; the
// object at +0x2C loses its weak count (ll/sc at +8) and its +0xC virtual runs on zero, and 0x08B28DC4(this) ends it.

// 0x08909EB0 (a0 = this): the object at +8 is passed to 0x08AF8AB0(object, 0) when nonzero, the holder at +0xC is
// released and the holder at +4 released with its last virtual left as the tail call.
void func_08909EB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 second = 0u;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 extra = word(rt, self + 8u);
        if (extra != 0u) call(rt, ctx, 0x08AF8AB0u, {extra, 0u});
        const u32 first = word(rt, self + 0xCu);
        if (first != 0u) hot_v2::release_holder(rt, ctx, first, false);
        second = word(rt, self + 4u);
        if (second != 0u) target = hot_v2::release_holder(rt, ctx, second, true);
    }
    if (target != 0u) tail_call(ctx, target, {second});
}

// Bound-call node constructor (0x08BF3848 / 0x08BEA858 / 0x08C06C3C, the family of hot batch 161): a0 = out,
// a1 = text, a2 / a3 / t0 = three two-word pairs. 0x08A69B3C(stack + 8, text) builds a temporary, 0x08A5BC20(0x2C, 4)
// allocates the node and 0x08A98220(node, temporary) initialises it; the vtable goes in word 0 and the pairs at
// +0x14/+0x18, +0x1C/+0x20, +0x24/+0x28. The original tests the first pair against 0x08B867AC / 0 and stores the same
// words on every path. 0x08A69D68(temporary, pair[0]), the node into the stack word, 0x08A5D414(&slot, &node),
// 0x08A7C5C8(out, &slot) and 0x08A5B9EC(&slot) finish it.
void bound_node(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    const u32 pair = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    const u32 fourth = ctx.gpr[8];
    GuestFrame frame(ctx, 0x50u);
    const u32 first_word = word(rt, pair);
    const u32 second_word = word(rt, pair + 4u);
    const u32 third_first = word(rt, third);
    const u32 fourth_first = word(rt, fourth);
    const u32 third_second = word(rt, third + 4u);
    const u32 fourth_second = word(rt, fourth + 4u);
    call(rt, ctx, 0x08A69B3Cu, {frame.at(8u)});
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x2Cu, 4u});
    call(rt, ctx, 0x08A98220u, {node, frame.at(8u)});
    put(rt, node, vtable);
    put(rt, node + 0x18u, second_word);
    put(rt, node + 0x14u, first_word);
    put(rt, node + 0x20u, third_second);
    put(rt, node + 0x1Cu, third_first);
    put(rt, node + 0x28u, fourth_second);
    put(rt, node + 0x24u, fourth_first);
    call(rt, ctx, 0x08A69D68u, {frame.at(8u), first_word});
    put(rt, frame.at(0u), node);
    call(rt, ctx, 0x08A5D414u, {frame.at(4u), frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {self, frame.at(4u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}

} // namespace
} // namespace new_batch_main_2085
} // namespace gt::game

#define NEW2085(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2085::name, gt::ReturnKind::kind)

NEW2085(0x0887D5F4u, func_0887D5F4, Word);
NEW2085(0x08909EB0u, func_08909EB0, Word);
