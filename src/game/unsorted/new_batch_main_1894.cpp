// New batch (main session 1894): functions whose earlier drafts mismatched the original in the gate, rewritten from
// tools.disasm as structured C. Each one carries the gate's finding next to it. Draft batch: not yet verified by the
// differential gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1894 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The batch files' convention: a guest call whose result becomes v0.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call with the float arguments in $f12.. like the original's; v0 is the answer (the float results are not read back).
u32 call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
           std::initializer_list<float> float_arguments) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments, float_arguments).v0;
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// 0x0881A708 (a0 = self, a1 = argument): block = allocate(0x1C, 4); 0x0881A5B4(block, argument); local = block;
// 0x08A76AB4(self, &local). The delay slot of the constructor's jal captures the allocator's answer in s0, so the local
// and the sink get the block, never the constructor's v0 (the earlier draft stored the constructor's v0, which is the
// object's vtable: the gate saw a vtable at self+0 and the sink's counters inside .data).
void func_0881A708(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x1Cu, 4u});
    call(rt, ctx, 0x0881A5B4u, {block, argument});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(0u)});
}

// 0x08A3346C (a0 = self): 0x08A76ACC(self, a1, a2, a3); vtable 0x08CD1900; clears +0x17, +0x19..+0x1B, +0x18, the
// halves +0x14 / +0x16 / +0x18 / +0x1A and the word +0x1C, in the asm's order. v0 = the vtable (the earlier draft left
// the base constructor's 0x08CD3C58).
void func_08A3346C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {self, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    // The asm keeps self+0x14 in a0 and self+0x18 in v1 and addresses the bytes / halves off those two.
    const u32 low = self + 0x14u;
    const u32 high = self + 0x18u;
    put(rt, self, 0x08CD1900u);
    put_byte(rt, low + 3u, 0u);
    put_byte(rt, high + 3u, 0u);
    put_byte(rt, high + 1u, 0u);
    put_byte(rt, high + 2u, 0u);
    put_byte(rt, self + 0x18u, 0u);
    put_half(rt, self + 0x14u, 0u);
    put(rt, self + 0x1Cu, 0u);
    put_half(rt, low + 6u, 0u);
    put_half(rt, low + 2u, 0u);
    put_half(rt, low + 4u, 0u);
    ctx.gpr[2] = 0x08CD1900u;
}

// 0x08A4449C (a0 = self, a1 / a2 = words, a3 = a byte): 0x08A76ACC(self, a1, a2, a3); self+0x1C = a3 & 0xFF,
// self+0 = vtable 0x08CBE340, +0x14 = a1, +0x18 = a2. v0 = the vtable (the earlier draft left the base's 0x08CD3C58).
void func_08A4449C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A76ACCu, {self, a1, a2, a3});
    put_byte(rt, self + 0x1Cu, a3 & 0xFFu);
    put(rt, self, 0x08CBE340u);
    put(rt, self + 0x14u, a1);
    put(rt, self + 0x18u, a2);
    ctx.gpr[2] = 0x08CBE340u;
}

// 0x08A87E8C (a0 = self, f12 = float): block = allocate(0x18, 4); 0x08A87708(block, f12); local = block;
// 0x08A76AB4(self, &local). As in 0x0881A708 the delay slot of the constructor's jal captures the allocator's answer in
// s0, so the local is the block, not the constructor's v0 (0x08CBBF20, the new object's vtable: the gate saw that vtable
// at self+0 and a counter bumped inside .rodata).
void func_08A87E8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float value = ctx.fpr[12];
    GuestFrame frame(ctx, 0x30u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call_f(rt, ctx, 0x08A87708u, {block}, {value});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(0u)});
}

} // namespace
} // namespace new_batch_main_1894
} // namespace gt::game

// Registration: one line per drafted address.
#define NEW1894(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1894::name, gt::ReturnKind::kind)
NEW1894(0x0881A708u, func_0881A708, Word);
NEW1894(0x08A3346Cu, func_08A3346C, Word);
NEW1894(0x08A4449Cu, func_08A4449C, Word);
NEW1894(0x08A87E8Cu, func_08A87E8C, Word);
