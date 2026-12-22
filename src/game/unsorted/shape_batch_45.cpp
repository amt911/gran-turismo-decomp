// shape_batch_45: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_45 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// Stores the byte a0 at 0x08CF28B4.
void func_0892713C(Runtime &rt, AllegrexContext &ctx) {
    rt.memory().store8(0x08CF28B4u, static_cast<std::uint8_t>(ctx.gpr[4]));
    ctx.gpr[2] = 0x08CF0000u;
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD746C.
void func_08AD74F8(Runtime &rt, AllegrexContext &ctx) {
    const float scale = float_at(rt, ctx.gpr[4] + 0x14u);
    ctx.fpr[13] = psp_mul(scale, ctx.fpr[13]);
    gt::tail_call(ctx, 0x08AD746Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD7504.
void func_08AD759C(Runtime &rt, AllegrexContext &ctx) {
    const float scale = float_at(rt, ctx.gpr[4] + 0x14u);
    ctx.fpr[13] = psp_mul(scale, ctx.fpr[13]);
    gt::tail_call(ctx, 0x08AD7504u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD75A8.
void func_08AD7658(Runtime &rt, AllegrexContext &ctx) {
    const float scale = float_at(rt, ctx.gpr[4] + 0x14u);
    ctx.fpr[13] = psp_mul(scale, ctx.fpr[13]);
    gt::tail_call(ctx, 0x08AD75A8u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD7664.
void func_08AD7724(Runtime &rt, AllegrexContext &ctx) {
    const float scale = float_at(rt, ctx.gpr[4] + 0x14u);
    ctx.fpr[13] = psp_mul(scale, ctx.fpr[13]);
    gt::tail_call(ctx, 0x08AD7664u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD7730.
void func_08AD77E4(Runtime &rt, AllegrexContext &ctx) {
    const float scale = float_at(rt, ctx.gpr[4] + 0x14u);
    ctx.fpr[13] = psp_mul(scale, ctx.fpr[13]);
    gt::tail_call(ctx, 0x08AD7730u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD77F0.
void func_08AD792C(Runtime &rt, AllegrexContext &ctx) {
    const float scale = float_at(rt, ctx.gpr[4] + 0x14u);
    ctx.fpr[13] = psp_mul(scale, ctx.fpr[13]);
    gt::tail_call(ctx, 0x08AD77F0u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD7938.
void func_08AD79DC(Runtime &rt, AllegrexContext &ctx) {
    const float scale = float_at(rt, ctx.gpr[4] + 0x14u);
    ctx.fpr[13] = psp_mul(scale, ctx.fpr[13]);
    gt::tail_call(ctx, 0x08AD7938u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD79E8.
void func_08AD7A94(Runtime &rt, AllegrexContext &ctx) {
    const float scale = float_at(rt, ctx.gpr[4] + 0x14u);
    ctx.fpr[13] = psp_mul(scale, ctx.fpr[13]);
    gt::tail_call(ctx, 0x08AD79E8u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD7AA0.
void func_08AD7B84(Runtime &rt, AllegrexContext &ctx) {
    const float scale = float_at(rt, ctx.gpr[4] + 0x14u);
    ctx.fpr[13] = psp_mul(scale, ctx.fpr[13]);
    gt::tail_call(ctx, 0x08AD7AA0u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD7B90.
void func_08AD7C94(Runtime &rt, AllegrexContext &ctx) {
    const float scale = float_at(rt, ctx.gpr[4] + 0x14u);
    ctx.fpr[13] = psp_mul(scale, ctx.fpr[13]);
    gt::tail_call(ctx, 0x08AD7B90u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Stores the byte a0 at 0x08D47275.
void func_08AF7E94(Runtime &rt, AllegrexContext &ctx) {
    rt.memory().store8(0x08D47275u, static_cast<std::uint8_t>(ctx.gpr[4]));
    ctx.gpr[2] = 0x08D40000u;
}

// Stores the byte a0 at 0x08D47274.
void func_08AF7EA0(Runtime &rt, AllegrexContext &ctx) {
    rt.memory().store8(0x08D47274u, static_cast<std::uint8_t>(ctx.gpr[4]));
    ctx.gpr[2] = 0x08D40000u;
}

// Stores the byte a0 at 0x08D472B8.
void func_08AF7EF4(Runtime &rt, AllegrexContext &ctx) {
    rt.memory().store8(0x08D472B8u, static_cast<std::uint8_t>(ctx.gpr[4]));
    ctx.gpr[2] = 0x08D40000u;
}

// Stores the byte a0 at 0x08CE0A0C.
void func_08AF7F40(Runtime &rt, AllegrexContext &ctx) {
    rt.memory().store8(0x08CE0A0Cu, static_cast<std::uint8_t>(ctx.gpr[4]));
    ctx.gpr[2] = 0x08CE0000u;
}

// Stores the byte a0 at 0x08D47214.
void func_08AF7F4C(Runtime &rt, AllegrexContext &ctx) {
    rt.memory().store8(0x08D47214u, static_cast<std::uint8_t>(ctx.gpr[4]));
    ctx.gpr[2] = 0x08D40000u;
}

// Stores the byte a0 at 0x08D47213.
void func_08AF7F64(Runtime &rt, AllegrexContext &ctx) {
    rt.memory().store8(0x08D47213u, static_cast<std::uint8_t>(ctx.gpr[4]));
    ctx.gpr[2] = 0x08D40000u;
}

// Stores the byte a0 at 0x08D47212.
void func_08AF7F70(Runtime &rt, AllegrexContext &ctx) {
    rt.memory().store8(0x08D47212u, static_cast<std::uint8_t>(ctx.gpr[4]));
    ctx.gpr[2] = 0x08D40000u;
}

// Stores the byte a0 at 0x08D47211.
void func_08AF7F7C(Runtime &rt, AllegrexContext &ctx) {
    rt.memory().store8(0x08D47211u, static_cast<std::uint8_t>(ctx.gpr[4]));
    ctx.gpr[2] = 0x08D40000u;
}

// Stores the byte a0 at 0x08D47210.
void func_08AF7F88(Runtime &rt, AllegrexContext &ctx) {
    rt.memory().store8(0x08D47210u, static_cast<std::uint8_t>(ctx.gpr[4]));
    ctx.gpr[2] = 0x08D40000u;
}

// Stores the byte a0 at 0x08D47259.
void func_08AF7FA0(Runtime &rt, AllegrexContext &ctx) {
    rt.memory().store8(0x08D47259u, static_cast<std::uint8_t>(ctx.gpr[4]));
    ctx.gpr[2] = 0x08D40000u;
}

// Trap stub (break); never returns.
void func_08B35EC4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    (void)ctx;
    __builtin_trap();
}
// func_08B35EC4 with other constants:
void func_08B35530(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    (void)ctx;
    __builtin_trap();
}

// Tail-calls 0x0888A0F4 with the word at self as a0 and a2, and its address + 8 as a0.
void func_0888A23C(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = word(rt, ctx.gpr[4] + 0x0u);
    ctx.gpr[6] = node;
    gt::tail_call(ctx, 0x0888A0F4u, {node + 0x8u, ctx.gpr[5], node, ctx.gpr[7]});
}

// Tail-calls 0x08927B04 with the word at self + 8 + index*4 as a0.
void func_08917A58(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[4] + (ctx.gpr[5] << 2);
    ctx.gpr[5] = slot;
    const u32 value = word(rt, slot + 0x8u);
    gt::tail_call(ctx, 0x08927B04u, {value, slot, ctx.gpr[6], ctx.gpr[7]});
}

// Signed byte at *(self+0x10) + index; returns it in v0 and the address in v1.
void func_0892C7B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = word(rt, ctx.gpr[4] + 0x10u);
    const u32 address = base + ctx.gpr[5];
    ctx.gpr[3] = address;
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
}

// Sets the word at 0x08CF2F08 to 1.
void func_0894CC9C(Runtime &rt, AllegrexContext &ctx) {
    put(rt, 0x08CF2F08u, 1u);
    ctx.gpr[2] = 0x08CF0000u;
}

// Tail-calls 0x08956098 with f12 = 1.0.
void func_08956174(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    ctx.fpr[12] = std::bit_cast<float>(0x3F800000u);
    gt::tail_call(ctx, 0x08956098u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Tail-calls 0x08956184 with f12 = 1.0.
void func_089561F0(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    ctx.fpr[12] = std::bit_cast<float>(0x3F800000u);
    gt::tail_call(ctx, 0x08956184u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Stores the word at a0 into 0x08CDF7BC.
void func_08A5BBC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0x0u);
    put(rt, 0x08CDF7BCu, value);
    ctx.gpr[2] = 0x08CE0000u;
}

// Sets the word at 0x08D472B0 to 1.
void func_08AF7EB8(Runtime &rt, AllegrexContext &ctx) {
    put(rt, 0x08D472B0u, 1u);
    ctx.gpr[2] = 0x08D40000u;
}

// Stores type 4 and the float f12 into the object at a0.
void func_08B1D568(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put_float(rt, self + 0x8u, ctx.fpr[12]);
    put(rt, self + 0x0u, 4u);
    ctx.gpr[2] = 4u;
}

// Tail-calls 0x08C501D8 with a1 = a1 * 8 and a3 = 0x08B2A2B0.
void func_08B2A624(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    gt::tail_call(ctx, 0x08C501D8u, {ctx.gpr[4], ctx.gpr[5] << 3, ctx.gpr[6], 0x08B2A2B0u});
}

// Whether any of bits 0 and 2 of the word at self+0x14 is set.
void func_08C54DD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x14u) & 0x5u;
    ctx.gpr[2] = flags != 0u ? 1u : 0u;
}

// Adds a1 to the word at self+0x14; returns the sum.
void func_08C72E10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 sum = word(rt, self + 0x14u) + ctx.gpr[5];
    put(rt, self + 0x14u, sum);
    ctx.gpr[2] = sum;
}

// Returns *(word at self) + the word at that address - 0xC.
void func_08C737C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = word(rt, ctx.gpr[4] + 0x0u);
    ctx.gpr[2] = base + word(rt, base - 0xCu);
}

// Tail-calls 0x0886B548 with a0 = *(self+4) + 0x4238, a2 = a2 & 0xFFFF, a3 = a3 & 0xFF.
void func_08869F88(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 object = word(rt, ctx.gpr[4] + 0x4u) + 0x4238u;
    gt::tail_call(ctx, 0x0886B548u, {object, ctx.gpr[5], ctx.gpr[6] & 0xFFFFu, ctx.gpr[7] & 0xFFu});
}

// Stores a1 and a2 at +0 and +4, clears +8 and +0xC.
void func_08961010(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x0u, ctx.gpr[5]);
    put(rt, self + 0x4u, ctx.gpr[6]);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x8u, 0u);
}

// Pushes a1 onto the head at 0x08CDF7BC, returning the old head in v0 and writing it to a0.
void func_08A5BBA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 old_head = word(rt, 0x08CDF7BCu);
    put(rt, ctx.gpr[4] + 0x0u, old_head);
    ctx.gpr[2] = old_head;
    put(rt, 0x08CDF7BCu, ctx.gpr[5]);
}

// If *(self+0x14) is non-null, stores a1 there.
void func_08A70D9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = word(rt, ctx.gpr[4] + 0x14u);
    if (target != 0u) put(rt, target + 0x14u, ctx.gpr[5]);
    ctx.gpr[2] = target;
}

// Increments the word at *(self+0x60)+8 and returns it.
void func_08A8C160(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x60u);
    const u32 next = word(rt, object + 0x8u) + 1u;
    put(rt, object + 0x8u, next);
    ctx.gpr[2] = next;
}

} // namespace shape_batch_45
} // namespace gt::game

#define SHAPE45(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_45::name, gt::ReturnKind::kind)

SHAPE45(0x0892713Cu, func_0892713C, Word);
SHAPE45(0x08AD74F8u, func_08AD74F8, Word);
SHAPE45(0x08AD759Cu, func_08AD759C, Word);
SHAPE45(0x08AD7658u, func_08AD7658, Word);
SHAPE45(0x08AD7724u, func_08AD7724, Word);
SHAPE45(0x08AD77E4u, func_08AD77E4, Word);
SHAPE45(0x08AD792Cu, func_08AD792C, Word);
SHAPE45(0x08AD79DCu, func_08AD79DC, Word);
SHAPE45(0x08AD7A94u, func_08AD7A94, Word);
SHAPE45(0x08AD7B84u, func_08AD7B84, Word);
SHAPE45(0x08AD7C94u, func_08AD7C94, Word);
SHAPE45(0x08AF7E94u, func_08AF7E94, Word);
SHAPE45(0x08AF7EA0u, func_08AF7EA0, Word);
SHAPE45(0x08AF7EF4u, func_08AF7EF4, Word);
SHAPE45(0x08AF7F40u, func_08AF7F40, Word);
SHAPE45(0x08AF7F4Cu, func_08AF7F4C, Word);
SHAPE45(0x08AF7F64u, func_08AF7F64, Word);
SHAPE45(0x08AF7F70u, func_08AF7F70, Word);
SHAPE45(0x08AF7F7Cu, func_08AF7F7C, Word);
SHAPE45(0x08AF7F88u, func_08AF7F88, Word);
SHAPE45(0x08AF7FA0u, func_08AF7FA0, Word);
SHAPE45(0x08B35EC4u, func_08B35EC4, Word);
SHAPE45(0x08B35530u, func_08B35530, Word);
SHAPE45(0x0888A23Cu, func_0888A23C, Word);
SHAPE45(0x08917A58u, func_08917A58, Word);
SHAPE45(0x0892C7B8u, func_0892C7B8, Word);
SHAPE45(0x0894CC9Cu, func_0894CC9C, Word);
SHAPE45(0x08956174u, func_08956174, Word);
SHAPE45(0x089561F0u, func_089561F0, Word);
SHAPE45(0x08A5BBC4u, func_08A5BBC4, Word);
SHAPE45(0x08AF7EB8u, func_08AF7EB8, Word);
SHAPE45(0x08B1D568u, func_08B1D568, Word);
SHAPE45(0x08B2A624u, func_08B2A624, Word);
SHAPE45(0x08C54DD4u, func_08C54DD4, Word);
SHAPE45(0x08C72E10u, func_08C72E10, Word);
SHAPE45(0x08C737C0u, func_08C737C0, Word);
SHAPE45(0x08869F88u, func_08869F88, Word);
SHAPE45(0x08961010u, func_08961010, Word);
SHAPE45(0x08A5BBA0u, func_08A5BBA0, Word);
SHAPE45(0x08A70D9Cu, func_08A70D9C, Word);
SHAPE45(0x08A8C160u, func_08A8C160, Word);
