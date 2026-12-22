// shape_batch_6: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_6 {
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

// Field 0x18 of the object in a global, or 0 without one.
void func_08AD3BF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, 0x08D404CCu);
    ctx.gpr[3] = object;
    ctx.gpr[2] = object != 0u ? word(rt, object + 0x18u) : 0u;
}
// func_08AD3BF8 with other constants:
void func_08AD3B40(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, 0x08D404CCu);
    ctx.gpr[3] = object;
    ctx.gpr[2] = object != 0u ? word(rt, object + 0x10u) : 0u;
}

// Stores f12 into slot `index` (below 2) of the float array at +0x104.
void func_08AD5990(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    const u32 entry = index * 4u + ctx.gpr[4];
    if (static_cast<s32>(index) < 2) put_float(rt, entry + 0x104u, ctx.fpr[12]);
    ctx.gpr[2] = entry;
}

// Raises the flag at +0x20 when +0x21 is set, then hands the object at +0x28 on.
void func_08AD6080(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const bool pending = rt.memory().load8(self + 0x21u) != 0u;
    ctx.gpr[2] = pending ? 1u : 0u;
    if (pending) rt.memory().store8(self + 0x20u, 1u);
    gt::tail_call(ctx, 0x08ABBEF8u, {word(rt, self + 0x28u), 1u});
}

// Virtual call through slot 0x88 with a2 = 1, t0 = t1 = 0.
void func_08B104C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, ctx.gpr[4]);
    const u32 target = word(rt, table + 0x88u);
    ctx.gpr[2] = target;
    ctx.gpr[3] = table;
    ctx.gpr[6] = 1u;
    ctx.gpr[8] = 0u;
    ctx.gpr[9] = 0u;
    gt::tail_call(ctx, target, {});
}

// Forwards the object at a1+0x50 when there is one.
void func_08B17AC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[5] + 0x50u);
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object != 0u) gt::tail_call(ctx, 0x08B17AB8u, {});
}

// Swaps the bytes at base+a1 and base+a2.
void func_08B2A3D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4] + ctx.gpr[5];
    const u32 second = ctx.gpr[4] + ctx.gpr[6];
    const u32 first_value = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(first))));
    const u32 second_value = rt.memory().load8(second);
    rt.memory().store8(first, static_cast<std::uint8_t>(second_value));
    rt.memory().store8(second, static_cast<std::uint8_t>(first_value));
    ctx.gpr[2] = second_value;
    ctx.gpr[3] = first_value;
}

// Three-way unsigned compare of the words at a1 and a0: -1, 0 or 1.
void func_08B2B8D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 left = word(rt, ctx.gpr[4]);
    const u32 right = word(rt, ctx.gpr[5]);
    const bool greater = left < right;
    ctx.gpr[3] = greater ? 1u : 0u;
    ctx.gpr[2] = left > right ? 0xFFFFFFFFu : (greater ? 1u : 0u);
}
// func_08B2B8D0 with other constants:
void func_08B2B8EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 left = word(rt, ctx.gpr[4]);
    const u32 right = word(rt, ctx.gpr[5]);
    const bool greater = left < right;
    ctx.gpr[3] = greater ? 1u : 4u;
    ctx.gpr[2] = left > right ? 0xFFFFFFFFu : (greater ? 1u : 4u);
}

// Calls the optional callback at a1+0x12E0 with a2 as its second argument.
void func_08B5A2F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 callback = word(rt, ctx.gpr[5] + 0x12E0u);
    ctx.gpr[5] = ctx.gpr[6];
    if (callback != 0u) gt::tail_call(ctx, callback, {});
}
// func_08B5A2F8 with other constants:
void func_08B5A314(Runtime &rt, AllegrexContext &ctx) {
    const u32 callback = word(rt, ctx.gpr[5] + 0x12E4u);
    ctx.gpr[5] = ctx.gpr[6];
    if (callback != 0u) gt::tail_call(ctx, callback, {});
}

// Returns the field at +0xC, building it when it is still empty.
void func_08B85160(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A69514u, {});
}
// func_08B85160 with other constants:
void func_08B85190(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A9035Cu, {});
}
void func_08B85210(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A7BC7Cu, {});
}
void func_08B85240(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A9B750u, {});
}
void func_08B85270(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A9219Cu, {});
}
void func_08B852BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A98330u, {});
}
void func_08B852EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A898C8u, {});
}
void func_08B85378(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A6BF34u, {});
}
void func_08B86804(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A5261Cu, {});
}
void func_08B86844(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A53074u, {});
}
void func_08B86884(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A55FECu, {});
}
void func_08B868C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A59FBCu, {});
}
void func_08B8690C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A59630u, {});
}
void func_08B86950(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A52158u, {});
}
void func_08B86994(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A59160u, {});
}
void func_08B869D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A51C88u, {});
}
void func_08B86A1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A55878u, {});
}
void func_08B86A60(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A59AF4u, {});
}
void func_08B86AAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A55140u, {});
}
void func_08B86AEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A5A484u, {});
}
void func_08B86BCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A85448u, {});
}
void func_08B874C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A5D70Cu, {});
}
void func_08B87598(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A80ED0u, {});
}
void func_08B875D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A40AD0u, {});
}
void func_08B87608(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A40ADCu, {});
}
void func_08B87638(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A32264u, {});
}
void func_08B87668(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08808518u, {});
}
void func_08B87D5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089FD934u, {});
}
void func_08B87D8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x0897D6C0u, {});
}
void func_08B87DFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089BA3DCu, {});
}
void func_08B87E44(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A0F03Cu, {});
}
void func_08B87ED4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08965B18u, {});
}
void func_08B87F04(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x0880D62Cu, {});
}
void func_08B87F34(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x0880DB48u, {});
}
void func_08B87FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A003B4u, {});
}
void func_08B87FE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08809AECu, {});
}
void func_08B88010(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x0880A4F4u, {});
}
void func_08B88040(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x0880B5CCu, {});
}
void func_08B88070(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x0880AA10u, {});
}
void func_08B880A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089F0BF0u, {});
}
void func_08B880D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08973B48u, {});
}
void func_08B88108(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A0CF80u, {});
}
void func_08B88138(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089A24E4u, {});
}
void func_08B88170(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089A2B50u, {});
}
void func_08B881A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089A6920u, {});
}
void func_08B881D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A0355Cu, {});
}
void func_08B88208(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089B3404u, {});
}
void func_08B88240(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089A88B8u, {});
}
void func_08B88278(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x0897721Cu, {});
}
void func_08B882B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089C40A0u, {});
}
void func_08B882E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A3A2CCu, {});
}
void func_08B883F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A2A110u, {});
}
void func_08B88420(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x088292D0u, {});
}
void func_08B885F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A82A5Cu, {});
}
void func_08B88638(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A03A78u, {});
}
void func_08B88694(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A87684u, {});
}
void func_08B88724(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08988ED8u, {});
}
void func_08B88754(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A06E14u, {});
}
void func_08B88784(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089DF9E4u, {});
}
void func_08B887B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089DA8B0u, {});
}
void func_08B8880C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089B9E60u, {});
}
void func_08B8883C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x0899C210u, {});
}
void func_08B88B18(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A97338u, {});
}
void func_08B89190(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089D8374u, {});
}
void func_08B897B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x0884D394u, {});
}
void func_08B897E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x088586B4u, {});
}
void func_08B89818(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08854634u, {});
}
void func_08B89848(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x0884C458u, {});
}
void func_08B89878(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x0882462Cu, {});
}
void func_08B898A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08846E0Cu, {});
}
void func_08B898D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08845754u, {});
}
void func_08B89908(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x088445F0u, {});
}
void func_08B89938(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x088433C0u, {});
}
void func_08B89968(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08841738u, {});
}
void func_08B89998(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08838D64u, {});
}
void func_08B899C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x088373F4u, {});
}
void func_08B899F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08835934u, {});
}
void func_08B89A28(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x088350A0u, {});
}
void func_08B89B78(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A5F374u, {});
}
void func_08B89C88(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A94454u, {});
}
void func_08B89CB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08817918u, {});
}
void func_08B8A254(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A443E0u, {});
}
void func_08B8A284(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x0881A768u, {});
}
void func_08B8A3F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A2DDA0u, {});
}
void func_08B8A420(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A2D108u, {});
}
void func_08B8C2E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A21E28u, {});
}
void func_08B8CF7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A84C8Cu, {});
}
void func_08B8DFF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A588CCu, {});
}
void func_08B8E034(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A86D80u, {});
}
void func_08B8E064(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089ED9E4u, {});
}
void func_08BE4C28(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08965418u, {});
}
void func_08BE4C58(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A1170Cu, {});
}
void func_08BE4CCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A0E844u, {});
}
void func_08BE4CFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A0C918u, {});
}
void func_08BE4D2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A0C4BCu, {});
}
void func_08BE4D5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A0C060u, {});
}
void func_08BE4D8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A0B9B8u, {});
}
void func_08BE4DBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A04BD0u, {});
}
void func_08BE4E24(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089FF128u, {});
}
void func_08BE4E54(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089FEDFCu, {});
}
void func_08BE4E84(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089FDF80u, {});
}
void func_08BE4EB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089FC8BCu, {});
}
void func_08BE4EE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089FB8D4u, {});
}
void func_08BE4F14(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089F7860u, {});
}
void func_08BE4F50(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089F60E4u, {});
}
void func_08BE4F80(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089F5A90u, {});
}
void func_08BE4FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089F543Cu, {});
}
void func_08BE4FE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089F16E8u, {});
}
void func_08BE5010(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089FE414u, {});
}
void func_08BE5040(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089ED4C0u, {});
}
void func_08BE5070(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08993234u, {});
}
void func_08BE50A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089ECF9Cu, {});
}
void func_08BE50D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08994488u, {});
}
void func_08BE5100(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x0899A8ECu, {});
}
void func_08BE5138(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089E4D18u, {});
}
void func_08BE5168(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089D5B30u, {});
}
void func_08BE5198(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089D5458u, {});
}
void func_08BE51C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089D4FF8u, {});
}
void func_08BE51F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089D4CA0u, {});
}
void func_08BE5228(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08994F90u, {});
}
void func_08BE5260(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089CC898u, {});
}
void func_08BE5290(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089CA6C0u, {});
}
void func_08BE52C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089C35F0u, {});
}
void func_08BE52FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089C16E8u, {});
}
void func_08BE532C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089BE7F0u, {});
}
void func_08BE5384(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089B92A4u, {});
}
void func_08BE53B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08976CD0u, {});
}
void func_08BE53E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089B57E4u, {});
}
void func_08BE5414(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089B4FC4u, {});
}
void func_08BE5444(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A38A2Cu, {});
}
void func_08BE5474(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089B47F4u, {});
}
void func_08BE54A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089A06CCu, {});
}
void func_08BE54D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x0899D000u, {});
}
void func_08BE550C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A5CF74u, {});
}
void func_08BE553C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A61578u, {});
}
void func_08BE556C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x0899B8ACu, {});
}
void func_08BE559C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08999674u, {});
}
void func_08BE55CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08995C6Cu, {});
}
void func_08BE55FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089922DCu, {});
}
void func_08BE562C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08991ACCu, {});
}
void func_08BE565C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A11E30u, {});
}
void func_08BE568C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089915F0u, {});
}
void func_08BE56BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A398B0u, {});
}
void func_08BE56EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x0898D810u, {});
}
void func_08BE577C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x0897E284u, {});
}
void func_08BE57AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089767ACu, {});
}
void func_08BE57DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089742A4u, {});
}
void func_08BE580C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089C40F4u, {});
}
void func_08BE583C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x089C4100u, {});
}
void func_08BE586C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A8BF84u, {});
}
void func_08BE8D6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A719ACu, {});
}
void func_08BE8D9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A70C44u, {});
}
void func_08BE8DCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A701B8u, {});
}
void func_08BEDC8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A68CD4u, {});
}
void func_08BF4080(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A34D34u, {});
}
void func_08C007F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A88C04u, {});
}
void func_08C0B40C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A803C8u, {});
}
void func_08C15E14(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A141ACu, {});
}
void func_08C18F74(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A2379Cu, {});
}
void func_08C18FA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A214C8u, {});
}
void func_08C18FD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A20814u, {});
}
void func_08C19004(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A1CAD0u, {});
}
void func_08C19034(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A1C0B0u, {});
}
void func_08C19064(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A1B2DCu, {});
}
void func_08C19E28(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A43C90u, {});
}
void func_08C19E60(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A3E980u, {});
}
void func_08C19E98(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A3E98Cu, {});
}
void func_08C19EC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A3E998u, {});
}
void func_08C19EF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A3E9A4u, {});
}
void func_08C19F28(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A3D6CCu, {});
}
void func_08C19F58(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A315F0u, {});
}
void func_08C19F88(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A31CBCu, {});
}
void func_08C19FB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A37D0Cu, {});
}
void func_08C19FE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A375F0u, {});
}
void func_08C1A018(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A3309Cu, {});
}
void func_08C1A048(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A3CB38u, {});
}
void func_08C1A078(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A34088u, {});
}
void func_08C1A0A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A36D2Cu, {});
}
void func_08C1E0B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A72CB4u, {});
}
void func_08C1E4BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A95A28u, {});
}
void func_08C1EC14(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A6ACA8u, {});
}
void func_08C1EC44(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A60BB0u, {});
}
void func_08C1F58C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A844C4u, {});
}
void func_08C1F5CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A7AD8Cu, {});
}
void func_08C1F984(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08AAF4B0u, {});
}
void func_08C1FA40(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A8A7F4u, {});
}
void func_08C1FA90(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A8A16Cu, {});
}
void func_08C244A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08AB12F8u, {});
}
void func_08C24500(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08AAFB74u, {});
}
void func_08C258F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A76A94u, {});
}
void func_08C25930(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08A93654u, {});
}
void func_08C3043C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08AB4A44u, {});
}
void func_08C30474(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08AB3D48u, {});
}
void func_08C304B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08AAC464u, {});
}
void func_08C304FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08AABF9Cu, {});
}
void func_08C30540(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08AABAD4u, {});
}
void func_08C30CC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08AB2AA4u, {});
}
void func_08C30CF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08AB5E50u, {});
}
void func_08C30D28(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = value;
    if (value == 0u) gt::tail_call(ctx, 0x08AB5454u, {});
}

// Copies three words from a2 to a1.
void func_08B9B594(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 third = word(rt, source + 0x8u);
    const u32 first = word(rt, source + 0x0u);
    const u32 second = word(rt, source + 0x4u);
    put(rt, destination + 0x8u, third);
    put(rt, destination + 0x0u, first);
    put(rt, destination + 0x4u, second);
    ctx.gpr[2] = third;
    ctx.gpr[3] = first;
}

// Virtual call through slot 0x38 with the arguments reshuffled.
void func_08BE8C18(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, ctx.gpr[4]);
    const u32 count = ctx.gpr[6] - 1u;
    const u32 data = ctx.gpr[7];
    const u32 target = word(rt, table + 0x38u);
    ctx.gpr[2] = table;
    ctx.gpr[3] = count;
    ctx.gpr[6] = data;
    ctx.gpr[7] = count;
    ctx.gpr[8] = data + 0x4u;
    gt::tail_call(ctx, target, {});
}

// Stores a2 into slot `index` (below 4) of the word array at +0xC.
void func_08C3C584(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    const u32 entry = index * 4u + ctx.gpr[4];
    if (index < 4u) put(rt, entry + 0xCu, ctx.gpr[6]);
    ctx.gpr[2] = entry;
}

// Writes the inverted flag at +0x14 to a1 and passes a2 and self+8 on.
void func_08C4F94C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 inverted = rt.memory().load8(self + 0x14u) ^ 1u;
    rt.memory().store8(ctx.gpr[5], static_cast<std::uint8_t>(inverted));
    ctx.gpr[2] = inverted;
    ctx.gpr[3] = self;
    gt::tail_call(ctx, 0x08C4F79Cu, {ctx.gpr[6], self + 0x8u});
}

// Looks up the object for the key at a0 and passes it on.
void func_08876B8C(Runtime &rt, AllegrexContext &ctx) {
    u32 object = 0u;
    {
        const gt::GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x0886AFA8u, {word(rt, ctx.gpr[4])});
    }
    gt::tail_call(ctx, 0x0887CFC0u, {object});
}

// Passes element `a1` (56 bytes each, from +0x2C) on with a2 and a3.
void func_0887B740(Runtime &rt, AllegrexContext &ctx) {
    const u32 element = ctx.gpr[5] * 56u + ctx.gpr[4];
    ctx.gpr[2] = element;
    gt::tail_call(ctx, 0x0887B40Cu, {element + 0x2Cu, ctx.gpr[6], ctx.gpr[7]});
}

// In state 2, forwards to the object at +0x14.
void func_0888B960(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 state = word(rt, self + 0x1Cu);
    ctx.gpr[2] = 2u;
    ctx.gpr[3] = state;
    if (state == 2u) gt::tail_call(ctx, 0x08892988u, {word(rt, self + 0x14u)});
}

// Clears the three words at +4.
void func_08896C88(Runtime &rt, AllegrexContext &ctx) {
    u32 entry = ctx.gpr[4];
    for (u32 index = 0u; index != 3u; ++index, entry += 0x4u) put(rt, entry + 0x4u, 0u);
    ctx.gpr[2] = 3u;
    ctx.gpr[3] = 3u;
}

// Forwards to the object at +0x18 with a zero float argument, if there is one.
void func_088A3EF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x18u);
    ctx.fpr[12] = 0.0f;
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object != 0u) gt::tail_call(ctx, 0x08955AD0u, {});
}

// Asks the object at +0x18, or answers 0.0 without one.
void func_088A3F70(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x18u);
    ctx.fpr[0] = 0.0f;
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object != 0u) gt::tail_call(ctx, 0x0893BE10u, {});
}
// func_088A3F70 with other constants:
void func_088A8F70(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.fpr[0] = 0.0f;
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object != 0u) gt::tail_call(ctx, 0x0895596Cu, {});
}
void func_088A8F90(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.fpr[0] = 0.0f;
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object != 0u) gt::tail_call(ctx, 0x08955960u, {});
}
void func_088A8FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.fpr[0] = 0.0f;
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object != 0u) gt::tail_call(ctx, 0x08955978u, {});
}
void func_088A902C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.fpr[0] = 0.0f;
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object != 0u) gt::tail_call(ctx, 0x08955334u, {});
}
void func_088A93B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.fpr[0] = 0.0f;
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object != 0u) gt::tail_call(ctx, 0x089564FCu, {});
}
void func_088A93D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.fpr[0] = 0.0f;
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object != 0u) gt::tail_call(ctx, 0x08955984u, {});
}
void func_088A93F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.fpr[0] = 0.0f;
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object != 0u) gt::tail_call(ctx, 0x08946688u, {});
}

// Virtual call through slot 0x20 of the object at +0x38.
void func_088B43A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0x38u);
    const u32 argument = ctx.gpr[5];
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x20u);
    ctx.gpr[2] = target;
    ctx.gpr[3] = table;
    ctx.gpr[7] = self;
    gt::tail_call(ctx, target, {object, self + 0x4u, argument});
}
// func_088B43A8 with other constants:
void func_088B43C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0x38u);
    const u32 argument = ctx.gpr[5];
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x1Cu);
    ctx.gpr[2] = target;
    ctx.gpr[3] = table;
    ctx.gpr[7] = self;
    gt::tail_call(ctx, target, {object, self + 0x4u, argument});
}

// Element `a1` of the table at +4 (field 0x1C), or 0 without a table.
void func_088CE088(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, ctx.gpr[4] + 0x4u);
    const u32 entry = ctx.gpr[5] * 4u + table;
    const u32 value = table != 0u ? word(rt, entry + 0x1Cu) : 0u;
    ctx.gpr[3] = value;
    ctx.gpr[2] = value;
}
// func_088CE088 with other constants:
void func_088CE0A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, ctx.gpr[4] + 0x4u);
    const u32 entry = ctx.gpr[5] * 4u + table;
    const u32 value = table != 0u ? word(rt, entry + 0x5Cu) : 0u;
    ctx.gpr[3] = value;
    ctx.gpr[2] = value;
}

// The 64-bit value behind the pointer at +4, or 0.
void func_088CE2A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 pointer = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = 0u;
    if (pointer != 0u) {
        ctx.gpr[2] = word(rt, pointer);
        ctx.gpr[3] = word(rt, pointer + 0x4u);
    }
}

// Assigns the word at a1 to a0 unless a2 is set or both are the same.
void func_08979154(Runtime &rt, AllegrexContext &ctx) {
    if (ctx.gpr[6] == 0u && ctx.gpr[4] != ctx.gpr[5]) gt::tail_call(ctx, 0x08A5BAD8u, {ctx.gpr[4], word(rt, ctx.gpr[5])});
}

// Runs the same routine for 0x8002 and then for 0x6F.
void func_089C48B4(Runtime &rt, AllegrexContext &ctx) {
    {
        const gt::GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B54FB8u, {0x8002u});
    }
    gt::tail_call(ctx, 0x08B54FB8u, {0x6Fu});
}

// -f14 * f12 * (f12 - 2) + f13: a quadratic ease.
void func_089D6EAC(Runtime &rt, AllegrexContext &ctx) {
    const float t = ctx.fpr[12];
    const float base = ctx.fpr[13];
    const float change = -ctx.fpr[14];
    const float rest = t - 2.0f;
    ctx.fpr[1] = rest;
    ctx.fpr[0] = psp_mul(psp_mul(change, t), rest) + base;
}

// Assigns the word at +0x14 to a1 unless a1 is that very member.
void func_08A18E28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    ctx.gpr[2] = self + 0x14u;
    ctx.gpr[3] = self;
    ctx.gpr[4] = destination;
    if (self + 0x14u != destination) gt::tail_call(ctx, 0x08A5BAD8u, {destination, word(rt, self + 0x14u)});
}
// func_08A18E28 with other constants:
void func_08A7B42C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    ctx.gpr[2] = self + 0x14u;
    ctx.gpr[3] = self;
    ctx.gpr[4] = destination;
    if (self + 0x14u != destination) gt::tail_call(ctx, 0x08A5BAD8u, {destination, word(rt, self + 0x14u)});
}
void func_08A84990(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    ctx.gpr[2] = self + 0x18u;
    ctx.gpr[3] = self;
    ctx.gpr[4] = destination;
    if (self + 0x18u != destination) gt::tail_call(ctx, 0x08A5BAD8u, {destination, word(rt, self + 0x18u)});
}
void func_08A91914(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    ctx.gpr[2] = self + 0x14u;
    ctx.gpr[3] = self;
    ctx.gpr[4] = destination;
    if (self + 0x14u != destination) gt::tail_call(ctx, 0x08A5BAD8u, {destination, word(rt, self + 0x14u)});
}

// Inserts selector 0x8u in front of the four arguments.
void func_08A1E03C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    ctx.gpr[2] = second;
    ctx.gpr[3] = third;
    gt::tail_call(ctx, 0x08A1D910u, {0x8u, first, second, third, fourth});
}
// func_08A1E03C with other constants:
void func_08A1E05C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    ctx.gpr[2] = second;
    ctx.gpr[3] = third;
    gt::tail_call(ctx, 0x08A1D910u, {0x3u, first, second, third, fourth});
}
void func_08A1E07C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    ctx.gpr[2] = second;
    ctx.gpr[3] = third;
    gt::tail_call(ctx, 0x08A1D910u, {0x5u, first, second, third, fourth});
}
void func_08A1E09C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    ctx.gpr[2] = second;
    ctx.gpr[3] = third;
    gt::tail_call(ctx, 0x08A1D910u, {0x1u, first, second, third, fourth});
}
void func_08A1E3D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    ctx.gpr[2] = second;
    ctx.gpr[3] = third;
    gt::tail_call(ctx, 0x08A1E0BCu, {0xAu, first, second, third, fourth});
}
void func_08A1E3F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    ctx.gpr[2] = second;
    ctx.gpr[3] = third;
    gt::tail_call(ctx, 0x08A1E0BCu, {0x7u, first, second, third, fourth});
}
void func_08A1E410(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    ctx.gpr[2] = second;
    ctx.gpr[3] = third;
    gt::tail_call(ctx, 0x08A1E0BCu, {0x6u, first, second, third, fourth});
}
void func_08A1E93C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    ctx.gpr[2] = second;
    ctx.gpr[3] = third;
    gt::tail_call(ctx, 0x08A1E4B4u, {0x2u, first, second, third, fourth});
}
void func_08A1E95C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    ctx.gpr[2] = second;
    ctx.gpr[3] = third;
    gt::tail_call(ctx, 0x08A1E4B4u, {0x4u, first, second, third, fourth});
}

// Inserts selector 0x0u in front of the four arguments.
void func_08A1E97C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    ctx.gpr[2] = second;
    ctx.gpr[3] = third;
    gt::tail_call(ctx, 0x08A1E4B4u, {0x0u, first, second, third, fourth});
}

// Forwards to a1 with the word at +0x38 when the flag at +0x41 is set.
void func_08A24A2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = ctx.gpr[4] + 0x34u;
    const u32 target_object = ctx.gpr[5];
    const u32 flag = rt.memory().load8(member + 0xDu);
    ctx.gpr[2] = flag;
    ctx.gpr[3] = member;
    ctx.gpr[4] = target_object;
    if (flag != 0u) gt::tail_call(ctx, 0x08A24584u, {target_object, word(rt, member + 0x4u)});
}
// func_08A24A2C with other constants:
void func_08A24AE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = ctx.gpr[4] + 0x10u;
    const u32 target_object = ctx.gpr[5];
    const u32 flag = rt.memory().load8(member + 0xDu);
    ctx.gpr[2] = flag;
    ctx.gpr[3] = member;
    ctx.gpr[4] = target_object;
    if (flag != 0u) gt::tail_call(ctx, 0x08A24584u, {target_object, word(rt, member + 0x4u)});
}

// Address of byte `a1` of the buffer at +0x14, or 0 past its size at +0x18.
void func_08A445F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    u32 address = 0u;
    if (index < word(rt, self + 0x18u)) address = word(rt, self + 0x14u) + index;
    ctx.gpr[3] = address;
    ctx.gpr[2] = address;
}
// func_08A445F4 with other constants:
void func_08A94928(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    u32 address = 0u;
    if (index < word(rt, self + 0x1Cu)) address = word(rt, self + 0x14u) + index;
    ctx.gpr[3] = address;
    ctx.gpr[2] = address;
}

// Consumes the flag at +0x5D and forwards to the member at +0x30.
void func_08A50F50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = rt.memory().load8(self + 0x5Du);
    ctx.gpr[2] = flag;
    ctx.gpr[3] = self;
    ctx.gpr[4] = self + 0x30u;
    if (flag != 0u) {
        rt.memory().store8(self + 0x5Du, 0u);
        gt::tail_call(ctx, 0x08B28C74u, {});
    }
}

// One of two global words, chosen by the flag at +0x58.
void func_08A530B8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[4] + 0x58u) != 0u ? word(rt, 0x08CDF7C4u) : word(rt, 0x08CDF7C8u);
}

// Clears a global when called with (1, 0xFFFF).
void func_08A5B8C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFu;
    if (first == 1u) {
        ctx.gpr[2] = 0x08CF0000u;
        if (second == 0xFFFFu) put(rt, 0x08CF6ED8u, 0u);
    }
}

// va_arg of a 64-bit value: aligns the cursor at +0x24 to 8 and reads it.
void func_08A9E190(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 cursor = (word(rt, self + 0x24u) + 7u) & ~7u;
    put(rt, self + 0x24u, cursor + 8u);
    ctx.gpr[2] = word(rt, cursor);
    ctx.gpr[3] = word(rt, cursor + 0x4u);
}
// func_08A9E190 with other constants:
void func_08A9E1E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 cursor = (word(rt, self + 0x24u) + 7u) & ~7u;
    put(rt, self + 0x24u, cursor + 8u);
    ctx.gpr[2] = word(rt, cursor);
    ctx.gpr[3] = word(rt, cursor + 0x4u);
}

// Returns the callee's integer result reinterpreted as a float.
void func_08AB5FAC(Runtime &rt, AllegrexContext &ctx) {
    const gt::GuestFrame frame(ctx, 0x10u);
    const u32 bits = call(rt, ctx, 0x08C39D94u);
    ctx.fpr[0] = std::bit_cast<float>(bits);
}

// Passes element `a1` (44 bytes each) of the array at +0x38 on.
void func_08AC1434(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    const u32 offset = index * 44u;
    ctx.gpr[2] = offset;
    ctx.gpr[3] = index * 4u;
    gt::tail_call(ctx, 0x08AC242Cu, {word(rt, ctx.gpr[4] + 0x38u) + offset});
}
// func_08AC1434 with other constants:
void func_08AC1454(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    const u32 offset = index * 44u;
    ctx.gpr[2] = offset;
    ctx.gpr[3] = index * 4u;
    gt::tail_call(ctx, 0x08AC2434u, {word(rt, ctx.gpr[4] + 0x38u) + offset});
}

// Virtual call through slot 0x1C with a2 = f12 in 16.16 fixed point.
void func_08AC2520(Runtime &rt, AllegrexContext &ctx) {
    const float scaled = psp_mul(ctx.fpr[12], 65536.0f);
    const u32 table = word(rt, ctx.gpr[4]);
    const u32 fixed = static_cast<u32>(ctx.fpu_float_to_word(scaled, 1u));  // trunc.w.s
    const u32 target = word(rt, table + 0x1Cu);
    ctx.fpr[0] = 65536.0f;
    ctx.fpr[12] = std::bit_cast<float>(fixed);
    ctx.gpr[2] = table;
    ctx.gpr[6] = fixed;
    gt::tail_call(ctx, target, {});
}

// Forwards (a1, low byte of a2) when a1 is not null.
void func_08AC4FF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    ctx.gpr[5] = ctx.gpr[6] & 0xFFu;
    if (object != 0u) gt::tail_call(ctx, 0x08AC4F98u, {});
}
// func_08AC4FF4 with other constants:
void func_08AC76C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    ctx.gpr[5] = ctx.gpr[6] & 0xFFu;
    if (object != 0u) gt::tail_call(ctx, 0x08AC766Cu, {});
}

// Calls the handler at +0x80 of a global object with the two arguments.
void func_08AC8928(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 target = word(rt, 0x08CFFE40u + 0x80u);
    ctx.gpr[2] = 0x08CFFE40u;
    ctx.gpr[3] = first;
    gt::tail_call(ctx, target, {0x08CFFE40u, first, second});
}

// Virtual call on the member at +8 of the object at a1+4.
void func_08AC90D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[5] + 0x4u);
    const u32 argument = ctx.gpr[6];
    const u32 table = word(rt, object + 0x8u);
    const u32 target = word(rt, table + 0x8u);
    ctx.gpr[2] = table;
    gt::tail_call(ctx, target, {object + 0x8u, argument, 0u, 0u});
}

// Stores f12 into slot `a2` (below 2) of the float pair at +0x20 of the object held by a1.
void func_08AC9500(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[6];
    u32 entry = word(rt, ctx.gpr[5] + 0x4u);
    ctx.gpr[3] = index * 4u;
    if (static_cast<s32>(index) < 2) {
        entry += index * 4u;
        put_float(rt, entry + 0x20u, ctx.fpr[12]);
    }
    ctx.gpr[2] = entry;
}

// Sets bit 0 of +0x58, clears bit 0 of +0x59 and zeroes +0x5A.
void func_08AD1BE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 set = rt.memory().load8(self + 0x58u) | 1u;
    const u32 cleared = rt.memory().load8(self + 0x59u) & ~1u;
    rt.memory().store8(self + 0x5Au, 0u);
    rt.memory().store8(self + 0x59u, static_cast<std::uint8_t>(cleared));
    rt.memory().store8(self + 0x58u, static_cast<std::uint8_t>(set));
    ctx.gpr[2] = cleared;
    ctx.gpr[3] = set;
}

// Copies the vector at a1 into the member at +0x38.
void func_08AD20A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 member = self + 0x38u;
    const u32 x = word(rt, source);
    put(rt, self + 0x38u, x);
    const u32 y = word(rt, source + 0x4u);
    put(rt, member + 0x4u, y);
    const u32 z = word(rt, source + 0x8u);
    put(rt, member + 0x8u, z);
    ctx.fpr[0] = std::bit_cast<float>(y);
    ctx.fpr[1] = std::bit_cast<float>(z);
    ctx.gpr[2] = member;
}
// func_08AD20A8 with other constants:
void func_08AD20C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 member = self + 0x20u;
    const u32 x = word(rt, source);
    put(rt, self + 0x20u, x);
    const u32 y = word(rt, source + 0x4u);
    put(rt, member + 0x4u, y);
    const u32 z = word(rt, source + 0x8u);
    put(rt, member + 0x8u, z);
    ctx.fpr[0] = std::bit_cast<float>(y);
    ctx.fpr[1] = std::bit_cast<float>(z);
    ctx.gpr[2] = member;
}
void func_08AD20E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 member = self + 0x2Cu;
    const u32 x = word(rt, source);
    put(rt, self + 0x2Cu, x);
    const u32 y = word(rt, source + 0x4u);
    put(rt, member + 0x4u, y);
    const u32 z = word(rt, source + 0x8u);
    put(rt, member + 0x8u, z);
    ctx.fpr[0] = std::bit_cast<float>(y);
    ctx.fpr[1] = std::bit_cast<float>(z);
    ctx.gpr[2] = member;
}

// Writes to *a1 the word the signed slot table at +0x64 selects for a2.
void func_08AD59E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 slot = static_cast<std::int8_t>(rt.memory().load8(ctx.gpr[6] + self + 0x64u));
    const u32 destination = word(rt, ctx.gpr[5]);
    const u32 entry = static_cast<u32>(slot) * 4u + self;
    const u32 value = word(rt, entry + 0x84u);
    put(rt, destination, value);
    ctx.gpr[2] = entry;
    ctx.gpr[3] = value;
}

// Calls the delegate at +0x74 (its function, then its object) if it is set.
void func_08B0DF18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 callback = word(rt, self + 0x74u);
    ctx.gpr[4] = self + 0x74u;
    ctx.gpr[5] = self;
    if (callback != 0u) {
        ctx.gpr[4] = word(rt, self + 0x74u + 0x4u);
        gt::tail_call(ctx, callback, {});
    }
}
// func_08B0DF18 with other constants:
void func_08B0E498(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 callback = word(rt, self + 0x6Cu);
    ctx.gpr[4] = self + 0x6Cu;
    ctx.gpr[5] = self;
    if (callback != 0u) {
        ctx.gpr[4] = word(rt, self + 0x6Cu + 0x4u);
        gt::tail_call(ctx, callback, {});
    }
}

// Forwards the object at a1+0x54, or marks a1 with state 2.
void func_08B108C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[5];
    const u32 object = word(rt, owner + 0x54u);
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object != 0u) {
        gt::tail_call(ctx, 0x08B0C3DCu, {});
    } else {
        ctx.gpr[2] = 2u;
        put(rt, owner + 0xA8u, 2u);
    }
}

// Skips a leading slash of the path and passes it on with a global object.
void func_08B1DFC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 path = ctx.gpr[4];
    const u32 slash = rt.memory().load8(path) == 0x2Fu ? 1u : 0u;
    ctx.gpr[2] = slash;
    gt::tail_call(ctx, 0x08B1DEB4u, {0x08D68AC4u, path + slash});
}

// Calls the first routine with (0, 1) and ends in the second.
void func_08B2E230(Runtime &rt, AllegrexContext &ctx) {
    {
        const gt::GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08C7AA50u, {0u, 1u});
    }
    gt::tail_call(ctx, 0x08C7AA70u, {});
}

// Appends one display-list word (0x50000000 | bit 0 of +0x4C) at the cursor +0x5C.
void func_08B59394(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 cursor = word(rt, self + 0x5Cu);
    const u32 flags = word(rt, self + 0x4Cu);
    const u32 command = 0x50000000u | (flags & 1u);
    put(rt, cursor, command);
    put(rt, self + 0x5Cu, cursor + 0x4u);
    ctx.gpr[2] = command;
    ctx.gpr[3] = flags;
}

// Address of the member at +4, building it unless bit 1 of +0x14 is set.
void func_08BA5E9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 ready = (word(rt, self + 0x14u) >> 1) & 1u;
    ctx.gpr[2] = self + 0x4u;
    ctx.gpr[3] = ready;
    if (ready == 0u) gt::tail_call(ctx, 0x08AF8738u, {});
}

// The word at +0x10, computed on demand unless bit 0 of +0x14 is set.
void func_08BA5EBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 ready = word(rt, self + 0x14u) & 1u;
    ctx.gpr[2] = ready;
    if (ready == 0u) {
        gt::tail_call(ctx, 0x08AF8740u, {});
    } else {
        ctx.gpr[2] = word(rt, self + 0x10u);
    }
}

// True when the flag at +0xA8 is set and the one at +0xA9 is not.
void func_08896204(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 result = rt.memory().load8(self + 0xA8u) != 0u && rt.memory().load8(self + 0xA9u) == 0u ? 1u : 0u;
    ctx.gpr[3] = result;
    ctx.gpr[2] = result;
}

// True when the object at +0x1E4 exists and its flag at +0x439 is set.
void func_088A365C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x1E4u);
    const u32 result = object != 0u && rt.memory().load8(object + 0x439u) != 0u ? 1u : 0u;
    ctx.gpr[3] = result;
    ctx.gpr[2] = result;
}
// func_088A365C with other constants:
void func_088A3680(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x1E4u);
    const u32 result = object != 0u && rt.memory().load8(object + 0x43Au) != 0u ? 1u : 0u;
    ctx.gpr[3] = result;
    ctx.gpr[2] = result;
}

// Asks the object at +0x18, or answers -1.0 without one.
void func_088A3B60(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x18u);
    ctx.fpr[0] = -1.0f;
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object != 0u) gt::tail_call(ctx, 0x08945F2Cu, {});
}

// Asks the object at +0x10, or answers -1 (64-bit) without one.
void func_088A8EC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x10u);
    ctx.gpr[2] = 0xFFFFFFFFu;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    ctx.gpr[5] = object;
    if (object != 0u) gt::tail_call(ctx, 0x088A5EE0u, {});
}

// Asks the object at +0xC (a1 = 0), or answers 0.0 without one.
void func_088A8EE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[5] = 0u;
    ctx.fpr[0] = 0.0f;
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object != 0u) gt::tail_call(ctx, 0x089558C8u, {});
}

// Asks the object at +0xC with a zero float argument, or answers 0.0 without one.
void func_088A8F08(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.fpr[12] = 0.0f;
    ctx.fpr[0] = 0.0f;
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object != 0u) gt::tail_call(ctx, 0x089559D0u, {});
}

// Passes the float at +0x34 to the object at +0xC, or answers 0.0 without one.
void func_088A9060(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0xCu);
    ctx.gpr[2] = object;
    ctx.gpr[3] = self;
    ctx.gpr[4] = object;
    ctx.fpr[0] = 0.0f;
    if (object != 0u) {
        ctx.fpr[12] = float_at(rt, self + 0x34u);
        gt::tail_call(ctx, 0x08957930u, {});
    }
}

// Asks the object at +0x10, or answers a constant string without one.
void func_088A9464(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x10u);
    ctx.gpr[2] = 0x08C89CDCu;
    ctx.gpr[3] = object;
    ctx.gpr[4] = object;
    if (object != 0u) gt::tail_call(ctx, 0x088A6088u, {});
}

// Forwards to the object held by +8 with the word at +4, or answers 0.0.
void func_088A96D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 holder = word(rt, self + 0x8u);
    ctx.gpr[2] = holder;
    ctx.gpr[3] = self;
    ctx.fpr[0] = 0.0f;
    if (holder != 0u) gt::tail_call(ctx, 0x08956740u, {word(rt, holder + 0xCu), word(rt, self + 0x4u)});
}

} // namespace shape_batch_6
} // namespace gt::game

#define SHAPE6(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_6::name, gt::ReturnKind::kind)

SHAPE6(0x08AD3BF8u, func_08AD3BF8, Word);
SHAPE6(0x08AD3B40u, func_08AD3B40, Word);
SHAPE6(0x08AD5990u, func_08AD5990, Word);
SHAPE6(0x08AD6080u, func_08AD6080, Word);
SHAPE6(0x08B104C4u, func_08B104C4, Word);
SHAPE6(0x08B17AC8u, func_08B17AC8, Word);
SHAPE6(0x08B2A3D0u, func_08B2A3D0, Word);
SHAPE6(0x08B2B8D0u, func_08B2B8D0, Word);
SHAPE6(0x08B2B8ECu, func_08B2B8EC, Word);
SHAPE6(0x08B5A2F8u, func_08B5A2F8, Word);
SHAPE6(0x08B5A314u, func_08B5A314, Word);
SHAPE6(0x08B85160u, func_08B85160, Word);
SHAPE6(0x08B85190u, func_08B85190, Word);
SHAPE6(0x08B85210u, func_08B85210, Word);
SHAPE6(0x08B85240u, func_08B85240, Word);
SHAPE6(0x08B85270u, func_08B85270, Word);
SHAPE6(0x08B852BCu, func_08B852BC, Word);
SHAPE6(0x08B852ECu, func_08B852EC, Word);
SHAPE6(0x08B85378u, func_08B85378, Word);
SHAPE6(0x08B86804u, func_08B86804, Word);
SHAPE6(0x08B86844u, func_08B86844, Word);
SHAPE6(0x08B86884u, func_08B86884, Word);
SHAPE6(0x08B868C8u, func_08B868C8, Word);
SHAPE6(0x08B8690Cu, func_08B8690C, Word);
SHAPE6(0x08B86950u, func_08B86950, Word);
SHAPE6(0x08B86994u, func_08B86994, Word);
SHAPE6(0x08B869D8u, func_08B869D8, Word);
SHAPE6(0x08B86A1Cu, func_08B86A1C, Word);
SHAPE6(0x08B86A60u, func_08B86A60, Word);
SHAPE6(0x08B86AACu, func_08B86AAC, Word);
SHAPE6(0x08B86AECu, func_08B86AEC, Word);
SHAPE6(0x08B86BCCu, func_08B86BCC, Word);
SHAPE6(0x08B874C4u, func_08B874C4, Word);
SHAPE6(0x08B87598u, func_08B87598, Word);
SHAPE6(0x08B875D0u, func_08B875D0, Word);
SHAPE6(0x08B87608u, func_08B87608, Word);
SHAPE6(0x08B87638u, func_08B87638, Word);
SHAPE6(0x08B87668u, func_08B87668, Word);
SHAPE6(0x08B87D5Cu, func_08B87D5C, Word);
SHAPE6(0x08B87D8Cu, func_08B87D8C, Word);
SHAPE6(0x08B87DFCu, func_08B87DFC, Word);
SHAPE6(0x08B87E44u, func_08B87E44, Word);
SHAPE6(0x08B87ED4u, func_08B87ED4, Word);
SHAPE6(0x08B87F04u, func_08B87F04, Word);
SHAPE6(0x08B87F34u, func_08B87F34, Word);
SHAPE6(0x08B87FB0u, func_08B87FB0, Word);
SHAPE6(0x08B87FE0u, func_08B87FE0, Word);
SHAPE6(0x08B88010u, func_08B88010, Word);
SHAPE6(0x08B88040u, func_08B88040, Word);
SHAPE6(0x08B88070u, func_08B88070, Word);
SHAPE6(0x08B880A0u, func_08B880A0, Word);
SHAPE6(0x08B880D0u, func_08B880D0, Word);
SHAPE6(0x08B88108u, func_08B88108, Word);
SHAPE6(0x08B88138u, func_08B88138, Word);
SHAPE6(0x08B88170u, func_08B88170, Word);
SHAPE6(0x08B881A0u, func_08B881A0, Word);
SHAPE6(0x08B881D0u, func_08B881D0, Word);
SHAPE6(0x08B88208u, func_08B88208, Word);
SHAPE6(0x08B88240u, func_08B88240, Word);
SHAPE6(0x08B88278u, func_08B88278, Word);
SHAPE6(0x08B882B0u, func_08B882B0, Word);
SHAPE6(0x08B882E0u, func_08B882E0, Word);
SHAPE6(0x08B883F0u, func_08B883F0, Word);
SHAPE6(0x08B88420u, func_08B88420, Word);
SHAPE6(0x08B885F0u, func_08B885F0, Word);
SHAPE6(0x08B88638u, func_08B88638, Word);
SHAPE6(0x08B88694u, func_08B88694, Word);
SHAPE6(0x08B88724u, func_08B88724, Word);
SHAPE6(0x08B88754u, func_08B88754, Word);
SHAPE6(0x08B88784u, func_08B88784, Word);
SHAPE6(0x08B887B4u, func_08B887B4, Word);
SHAPE6(0x08B8880Cu, func_08B8880C, Word);
SHAPE6(0x08B8883Cu, func_08B8883C, Word);
SHAPE6(0x08B88B18u, func_08B88B18, Word);
SHAPE6(0x08B89190u, func_08B89190, Word);
SHAPE6(0x08B897B8u, func_08B897B8, Word);
SHAPE6(0x08B897E8u, func_08B897E8, Word);
SHAPE6(0x08B89818u, func_08B89818, Word);
SHAPE6(0x08B89848u, func_08B89848, Word);
SHAPE6(0x08B89878u, func_08B89878, Word);
SHAPE6(0x08B898A8u, func_08B898A8, Word);
SHAPE6(0x08B898D8u, func_08B898D8, Word);
SHAPE6(0x08B89908u, func_08B89908, Word);
SHAPE6(0x08B89938u, func_08B89938, Word);
SHAPE6(0x08B89968u, func_08B89968, Word);
SHAPE6(0x08B89998u, func_08B89998, Word);
SHAPE6(0x08B899C8u, func_08B899C8, Word);
SHAPE6(0x08B899F8u, func_08B899F8, Word);
SHAPE6(0x08B89A28u, func_08B89A28, Word);
SHAPE6(0x08B89B78u, func_08B89B78, Word);
SHAPE6(0x08B89C88u, func_08B89C88, Word);
SHAPE6(0x08B89CB8u, func_08B89CB8, Word);
SHAPE6(0x08B8A254u, func_08B8A254, Word);
SHAPE6(0x08B8A284u, func_08B8A284, Word);
SHAPE6(0x08B8A3F0u, func_08B8A3F0, Word);
SHAPE6(0x08B8A420u, func_08B8A420, Word);
SHAPE6(0x08B8C2E8u, func_08B8C2E8, Word);
SHAPE6(0x08B8CF7Cu, func_08B8CF7C, Word);
SHAPE6(0x08B8DFF4u, func_08B8DFF4, Word);
SHAPE6(0x08B8E034u, func_08B8E034, Word);
SHAPE6(0x08B8E064u, func_08B8E064, Word);
SHAPE6(0x08BE4C28u, func_08BE4C28, Word);
SHAPE6(0x08BE4C58u, func_08BE4C58, Word);
SHAPE6(0x08BE4CCCu, func_08BE4CCC, Word);
SHAPE6(0x08BE4CFCu, func_08BE4CFC, Word);
SHAPE6(0x08BE4D2Cu, func_08BE4D2C, Word);
SHAPE6(0x08BE4D5Cu, func_08BE4D5C, Word);
SHAPE6(0x08BE4D8Cu, func_08BE4D8C, Word);
SHAPE6(0x08BE4DBCu, func_08BE4DBC, Word);
SHAPE6(0x08BE4E24u, func_08BE4E24, Word);
SHAPE6(0x08BE4E54u, func_08BE4E54, Word);
SHAPE6(0x08BE4E84u, func_08BE4E84, Word);
SHAPE6(0x08BE4EB4u, func_08BE4EB4, Word);
SHAPE6(0x08BE4EE4u, func_08BE4EE4, Word);
SHAPE6(0x08BE4F14u, func_08BE4F14, Word);
SHAPE6(0x08BE4F50u, func_08BE4F50, Word);
SHAPE6(0x08BE4F80u, func_08BE4F80, Word);
SHAPE6(0x08BE4FB0u, func_08BE4FB0, Word);
SHAPE6(0x08BE4FE0u, func_08BE4FE0, Word);
SHAPE6(0x08BE5010u, func_08BE5010, Word);
SHAPE6(0x08BE5040u, func_08BE5040, Word);
SHAPE6(0x08BE5070u, func_08BE5070, Word);
SHAPE6(0x08BE50A0u, func_08BE50A0, Word);
SHAPE6(0x08BE50D0u, func_08BE50D0, Word);
SHAPE6(0x08BE5100u, func_08BE5100, Word);
SHAPE6(0x08BE5138u, func_08BE5138, Word);
SHAPE6(0x08BE5168u, func_08BE5168, Word);
SHAPE6(0x08BE5198u, func_08BE5198, Word);
SHAPE6(0x08BE51C8u, func_08BE51C8, Word);
SHAPE6(0x08BE51F8u, func_08BE51F8, Word);
SHAPE6(0x08BE5228u, func_08BE5228, Word);
SHAPE6(0x08BE5260u, func_08BE5260, Word);
SHAPE6(0x08BE5290u, func_08BE5290, Word);
SHAPE6(0x08BE52C0u, func_08BE52C0, Word);
SHAPE6(0x08BE52FCu, func_08BE52FC, Word);
SHAPE6(0x08BE532Cu, func_08BE532C, Word);
SHAPE6(0x08BE5384u, func_08BE5384, Word);
SHAPE6(0x08BE53B4u, func_08BE53B4, Word);
SHAPE6(0x08BE53E4u, func_08BE53E4, Word);
SHAPE6(0x08BE5414u, func_08BE5414, Word);
SHAPE6(0x08BE5444u, func_08BE5444, Word);
SHAPE6(0x08BE5474u, func_08BE5474, Word);
SHAPE6(0x08BE54A4u, func_08BE54A4, Word);
SHAPE6(0x08BE54D4u, func_08BE54D4, Word);
SHAPE6(0x08BE550Cu, func_08BE550C, Word);
SHAPE6(0x08BE553Cu, func_08BE553C, Word);
SHAPE6(0x08BE556Cu, func_08BE556C, Word);
SHAPE6(0x08BE559Cu, func_08BE559C, Word);
SHAPE6(0x08BE55CCu, func_08BE55CC, Word);
SHAPE6(0x08BE55FCu, func_08BE55FC, Word);
SHAPE6(0x08BE562Cu, func_08BE562C, Word);
SHAPE6(0x08BE565Cu, func_08BE565C, Word);
SHAPE6(0x08BE568Cu, func_08BE568C, Word);
SHAPE6(0x08BE56BCu, func_08BE56BC, Word);
SHAPE6(0x08BE56ECu, func_08BE56EC, Word);
SHAPE6(0x08BE577Cu, func_08BE577C, Word);
SHAPE6(0x08BE57ACu, func_08BE57AC, Word);
SHAPE6(0x08BE57DCu, func_08BE57DC, Word);
SHAPE6(0x08BE580Cu, func_08BE580C, Word);
SHAPE6(0x08BE583Cu, func_08BE583C, Word);
SHAPE6(0x08BE586Cu, func_08BE586C, Word);
SHAPE6(0x08BE8D6Cu, func_08BE8D6C, Word);
SHAPE6(0x08BE8D9Cu, func_08BE8D9C, Word);
SHAPE6(0x08BE8DCCu, func_08BE8DCC, Word);
SHAPE6(0x08BEDC8Cu, func_08BEDC8C, Word);
SHAPE6(0x08BF4080u, func_08BF4080, Word);
SHAPE6(0x08C007F0u, func_08C007F0, Word);
SHAPE6(0x08C0B40Cu, func_08C0B40C, Word);
SHAPE6(0x08C15E14u, func_08C15E14, Word);
SHAPE6(0x08C18F74u, func_08C18F74, Word);
SHAPE6(0x08C18FA4u, func_08C18FA4, Word);
SHAPE6(0x08C18FD4u, func_08C18FD4, Word);
SHAPE6(0x08C19004u, func_08C19004, Word);
SHAPE6(0x08C19034u, func_08C19034, Word);
SHAPE6(0x08C19064u, func_08C19064, Word);
SHAPE6(0x08C19E28u, func_08C19E28, Word);
SHAPE6(0x08C19E60u, func_08C19E60, Word);
SHAPE6(0x08C19E98u, func_08C19E98, Word);
SHAPE6(0x08C19EC8u, func_08C19EC8, Word);
SHAPE6(0x08C19EF8u, func_08C19EF8, Word);
SHAPE6(0x08C19F28u, func_08C19F28, Word);
SHAPE6(0x08C19F58u, func_08C19F58, Word);
SHAPE6(0x08C19F88u, func_08C19F88, Word);
SHAPE6(0x08C19FB8u, func_08C19FB8, Word);
SHAPE6(0x08C19FE8u, func_08C19FE8, Word);
SHAPE6(0x08C1A018u, func_08C1A018, Word);
SHAPE6(0x08C1A048u, func_08C1A048, Word);
SHAPE6(0x08C1A078u, func_08C1A078, Word);
SHAPE6(0x08C1A0A8u, func_08C1A0A8, Word);
SHAPE6(0x08C1E0B0u, func_08C1E0B0, Word);
SHAPE6(0x08C1E4BCu, func_08C1E4BC, Word);
SHAPE6(0x08C1EC14u, func_08C1EC14, Word);
SHAPE6(0x08C1EC44u, func_08C1EC44, Word);
SHAPE6(0x08C1F58Cu, func_08C1F58C, Word);
SHAPE6(0x08C1F5CCu, func_08C1F5CC, Word);
SHAPE6(0x08C1F984u, func_08C1F984, Word);
SHAPE6(0x08C1FA40u, func_08C1FA40, Word);
SHAPE6(0x08C1FA90u, func_08C1FA90, Word);
SHAPE6(0x08C244A4u, func_08C244A4, Word);
SHAPE6(0x08C24500u, func_08C24500, Word);
SHAPE6(0x08C258F8u, func_08C258F8, Word);
SHAPE6(0x08C25930u, func_08C25930, Word);
SHAPE6(0x08C3043Cu, func_08C3043C, Word);
SHAPE6(0x08C30474u, func_08C30474, Word);
SHAPE6(0x08C304B8u, func_08C304B8, Word);
SHAPE6(0x08C304FCu, func_08C304FC, Word);
SHAPE6(0x08C30540u, func_08C30540, Word);
SHAPE6(0x08C30CC8u, func_08C30CC8, Word);
SHAPE6(0x08C30CF8u, func_08C30CF8, Word);
SHAPE6(0x08C30D28u, func_08C30D28, Word);
SHAPE6(0x08B9B594u, func_08B9B594, Word);
SHAPE6(0x08BE8C18u, func_08BE8C18, Word);
SHAPE6(0x08C3C584u, func_08C3C584, Word);
SHAPE6(0x08C4F94Cu, func_08C4F94C, Word);
SHAPE6(0x08876B8Cu, func_08876B8C, Word);
SHAPE6(0x0887B740u, func_0887B740, Word);
SHAPE6(0x0888B960u, func_0888B960, Word);
SHAPE6(0x08896C88u, func_08896C88, Word);
SHAPE6(0x088A3EF0u, func_088A3EF0, Word);
SHAPE6(0x088A3F70u, func_088A3F70, Float);
SHAPE6(0x088A8F70u, func_088A8F70, Float);
SHAPE6(0x088A8F90u, func_088A8F90, Float);
SHAPE6(0x088A8FB0u, func_088A8FB0, Float);
SHAPE6(0x088A902Cu, func_088A902C, Float);
SHAPE6(0x088A93B0u, func_088A93B0, Float);
SHAPE6(0x088A93D0u, func_088A93D0, Float);
SHAPE6(0x088A93F0u, func_088A93F0, Float);
SHAPE6(0x088B43A8u, func_088B43A8, Word);
SHAPE6(0x088B43C8u, func_088B43C8, Word);
SHAPE6(0x088CE088u, func_088CE088, Word);
SHAPE6(0x088CE0A8u, func_088CE0A8, Word);
SHAPE6(0x088CE2A0u, func_088CE2A0, DoubleWord);
SHAPE6(0x08979154u, func_08979154, Word);
SHAPE6(0x089C48B4u, func_089C48B4, Word);
SHAPE6(0x089D6EACu, func_089D6EAC, Float);
SHAPE6(0x08A18E28u, func_08A18E28, Word);
SHAPE6(0x08A7B42Cu, func_08A7B42C, Word);
SHAPE6(0x08A84990u, func_08A84990, Word);
SHAPE6(0x08A91914u, func_08A91914, Word);
SHAPE6(0x08A1E03Cu, func_08A1E03C, Word);
SHAPE6(0x08A1E05Cu, func_08A1E05C, Word);
SHAPE6(0x08A1E07Cu, func_08A1E07C, Word);
SHAPE6(0x08A1E09Cu, func_08A1E09C, Word);
SHAPE6(0x08A1E3D0u, func_08A1E3D0, Word);
SHAPE6(0x08A1E3F0u, func_08A1E3F0, Word);
SHAPE6(0x08A1E410u, func_08A1E410, Word);
SHAPE6(0x08A1E93Cu, func_08A1E93C, Word);
SHAPE6(0x08A1E95Cu, func_08A1E95C, Word);
SHAPE6(0x08A1E97Cu, func_08A1E97C, Word);
SHAPE6(0x08A24A2Cu, func_08A24A2C, Word);
SHAPE6(0x08A24AE4u, func_08A24AE4, Word);
SHAPE6(0x08A445F4u, func_08A445F4, Word);
SHAPE6(0x08A94928u, func_08A94928, Word);
SHAPE6(0x08A50F50u, func_08A50F50, Word);
SHAPE6(0x08A530B8u, func_08A530B8, Word);
SHAPE6(0x08A5B8C0u, func_08A5B8C0, Word);
SHAPE6(0x08A9E190u, func_08A9E190, DoubleWord);
SHAPE6(0x08A9E1E4u, func_08A9E1E4, DoubleWord);
SHAPE6(0x08AB5FACu, func_08AB5FAC, Float);
SHAPE6(0x08AC1434u, func_08AC1434, Word);
SHAPE6(0x08AC1454u, func_08AC1454, Word);
SHAPE6(0x08AC2520u, func_08AC2520, Word);
SHAPE6(0x08AC4FF4u, func_08AC4FF4, Word);
SHAPE6(0x08AC76C8u, func_08AC76C8, Word);
SHAPE6(0x08AC8928u, func_08AC8928, Word);
SHAPE6(0x08AC90D0u, func_08AC90D0, Word);
SHAPE6(0x08AC9500u, func_08AC9500, Word);
SHAPE6(0x08AD1BE4u, func_08AD1BE4, Word);
SHAPE6(0x08AD20A8u, func_08AD20A8, Word);
SHAPE6(0x08AD20C8u, func_08AD20C8, Word);
SHAPE6(0x08AD20E8u, func_08AD20E8, Word);
SHAPE6(0x08AD59E4u, func_08AD59E4, Word);
SHAPE6(0x08B0DF18u, func_08B0DF18, Word);
SHAPE6(0x08B0E498u, func_08B0E498, Word);
SHAPE6(0x08B108C8u, func_08B108C8, Word);
SHAPE6(0x08B1DFC0u, func_08B1DFC0, Word);
SHAPE6(0x08B2E230u, func_08B2E230, Word);
SHAPE6(0x08B59394u, func_08B59394, Word);
SHAPE6(0x08BA5E9Cu, func_08BA5E9C, Word);
SHAPE6(0x08BA5EBCu, func_08BA5EBC, Word);
SHAPE6(0x08896204u, func_08896204, Word);
SHAPE6(0x088A365Cu, func_088A365C, Word);
SHAPE6(0x088A3680u, func_088A3680, Word);
SHAPE6(0x088A3B60u, func_088A3B60, Float);
SHAPE6(0x088A8EC0u, func_088A8EC0, DoubleWord);
SHAPE6(0x088A8EE4u, func_088A8EE4, Float);
SHAPE6(0x088A8F08u, func_088A8F08, Float);
SHAPE6(0x088A9060u, func_088A9060, Float);
SHAPE6(0x088A9464u, func_088A9464, Word);
SHAPE6(0x088A96D8u, func_088A96D8, Float);
