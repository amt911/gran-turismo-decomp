// shape_batch_31: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_31 {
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

// Forwards with the third argument cut to a byte.
void func_088C22C0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[6] &= 0xFFu;
    gt::tail_call(ctx, 0x088C12B0u, {});
}

// Forwards with the member at +0x200 as second argument.
void func_08922EB0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[5] = ctx.gpr[4] + 0x200u;
    gt::tail_call(ctx, 0x08922DF4u, {});
}

// Forwards with a null fourth argument.
void func_089B8EDC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[7] = 0u;
    gt::tail_call(ctx, 0x089B8DA0u, {});
}

// Adjustor thunk: moves the second argument back to the object start.
void func_08BA4694(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[5] -= 0x70u;
    gt::tail_call(ctx, 0x0887ED1Cu, {});
}

// Adjustor thunk: moves the second argument back to the object start.
void func_08BA4A48(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[5] -= 0x70u;
    gt::tail_call(ctx, 0x0887FA54u, {});
}

// Adjustor thunk: moves the second argument back to the object start.
void func_08BA8E48(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[5] -= 0x8u;
    gt::tail_call(ctx, 0x088885E4u, {});
}

// Adjustor thunk: moves the second argument back to the object start.
void func_08BA8E50(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[5] -= 0x8u;
    gt::tail_call(ctx, 0x08888640u, {});
}

// Adjustor thunk: moves the second argument back to the object start.
void func_08BA8E58(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[5] -= 0x8u;
    gt::tail_call(ctx, 0x08888694u, {});
}

// Forwards with two fields of the object as third and fourth arguments.
void func_08865D10(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[7] = word(rt, ctx.gpr[4] + 0x84u);
    ctx.gpr[6] = word(rt, ctx.gpr[4] + 0x74u);
    gt::tail_call(ctx, 0x08864B60u, {});
}

// Field 0x34u of the object at +0x4.
void func_0886AF30(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = word(rt, object + 0x34u);
}

// Field 0x44u of the object at +0x4.
void func_0886AF84(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = word(rt, object + 0x44u);
}

// Field 0x44u of the object at +0x4.
void func_0886AF90(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = word(rt, object + 0x44u);
}

// Field 0x180u of the object at +0x4.
void func_0886AFB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = word(rt, object + 0x180u);
}

// Sets the byte at +0x14C of the object at +4.
void func_0886B0D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    rt.memory().store8(object + 0x14Cu, static_cast<std::uint8_t>(ctx.gpr[5]));
    ctx.gpr[2] = object;
}

// Field 0xCu of the object at +0x4.
void func_0886B300(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = word(rt, object + 0xCu);
}

// Field 0x80u of the object at +0x4.
void func_0886B414(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = word(rt, object + 0x80u);
}

// Field 0xF0u of the object at +0x4.
void func_0886B420(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = word(rt, object + 0xF0u);
}

// Clears the word at +0x144 of the object at +4.
void func_0886B58C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    put(rt, object + 0x144u, 0u);
    ctx.gpr[2] = object;
}

// Forwards with the first word of the object at +4.
void func_0887C5C8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[4] = word(rt, ctx.gpr[2] + 0x0u);
    gt::tail_call(ctx, 0x0886A948u, {});
}

// Field 0x4Cu of the object at +0xC.
void func_08885274(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = word(rt, object + 0x4Cu);
}

// Field 0x40u of the object at +0xC.
void func_0888549C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = word(rt, object + 0x40u);
}

// Forwards with the pointed-to object and a null seventh argument.
void func_0889245C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[4] = word(rt, ctx.gpr[4] + 0x0u);
    ctx.gpr[10] = 0u;
    gt::tail_call(ctx, 0x088921E0u, {});
}

// Stores a global byte flag.
void func_08892C10(Runtime &rt, AllegrexContext &ctx) {
    rt.memory().store8(0x08CE2FA4u, static_cast<std::uint8_t>(ctx.gpr[4]));
    ctx.gpr[2] = 0x08CE0000u;
}

// Field 0xAC0u of the object at +0x8.
void func_088A03C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(object + 0xAC0u))));
}

// Field 0xAC4u of the object at +0x8.
void func_088A03E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(object + 0xAC4u))));
}

// Field 0x424u of the object at +0x8.
void func_088A9B30(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[2] = word(rt, object + 0x424u);
}

// Field 0x8u of the object at +0x4.
void func_088B19D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = word(rt, object + 0x8u);
}

// Field 0x4u of the object at +0x4.
void func_088C5740(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = word(rt, object + 0x4u);
}

// Field 0x4u of the object at +0x618.
void func_088DA814(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x618u);
    ctx.gpr[2] = word(rt, object + 0x4u);
}

// Field 0x14u of the object at +0x130.
void func_088DAD08(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x130u);
    ctx.gpr[2] = word(rt, object + 0x14u);
}

// Forwards with the field at +4 of the object at +0xCC.
void func_088EFD48(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0xCCu);
    ctx.gpr[4] = word(rt, ctx.gpr[2] + 0x4u);
    gt::tail_call(ctx, 0x088EF8C4u, {});
}

// Sets the byte at +0x197 of the object at +8.
void func_088F2818(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    rt.memory().store8(object + 0x197u, static_cast<std::uint8_t>(ctx.gpr[5]));
    ctx.gpr[2] = object;
}

// Field 0x0u of the object at +0x28.
void func_088FBC04(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x28u);
    ctx.gpr[2] = word(rt, object + 0x0u);
}

// Field 0x0u of the object at +0x28.
void func_088FBC10(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x28u);
    ctx.gpr[2] = word(rt, object + 0x0u);
}

// Field 0x0u of the object at +0x2C.
void func_088FBC34(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x2Cu);
    ctx.gpr[2] = word(rt, object + 0x0u);
}

// Field 0x215Cu of the object at +0x8.
void func_089293FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[2] = word(rt, object + 0x215Cu);
}

// Field 0x2130u of the object at +0x4.
void func_08929644(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = word(rt, object + 0x2130u);
}

// Field 0x2134u of the object at +0x4.
void func_08929650(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = word(rt, object + 0x2134u);
}

// Is the argument 8?
void func_0892FB48(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[2] = ctx.gpr[4] == 0x8u ? 1u : 0u;
}

// Field 0x88u of the object at +0x4.
void func_089318F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(object + 0x88u))));
}

// Field 0x0u of the object at +0x18.
void func_08938F00(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x18u);
    ctx.gpr[2] = word(rt, object + 0x0u);
}

// Field 0x4u of the object at +0x18.
void func_08938F0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x18u);
    ctx.gpr[2] = word(rt, object + 0x4u);
}

// Field 0x5u of the object at +0x8.
void func_089525E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(object + 0x5u))));
}

// Clears the halfword at +0x11E and the byte at +0x11D.
void func_08957924(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    rt.memory().store16(self + 0x11Eu, 0u);
    rt.memory().store8(self + 0x11Du, 0u);
}

// Field 0xF4u of the object at +0x60.
void func_08A18868(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x60u);
    ctx.gpr[2] = word(rt, object + 0xF4u);
}

// Field 0xF0u of the object at +0x60.
void func_08A1899C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x60u);
    ctx.gpr[2] = word(rt, object + 0xF0u);
}

// Field 0x4u of the object at +0x14.
void func_08A5D054(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x14u);
    ctx.gpr[2] = word(rt, object + 0x4u);
}

// Forwards with the field at +4 of the object at +0x14.
void func_08A695FC(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0x14u);
    ctx.gpr[4] = word(rt, ctx.gpr[2] + 0x4u);
    gt::tail_call(ctx, 0x08B77BF4u, {});
}

// Field 0x4u of the object at +0x14.
void func_08A69994(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x14u);
    ctx.gpr[2] = word(rt, object + 0x4u);
}

// Field -0xCu of the object at +0x1C.
void func_08A6AD58(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x1Cu);
    ctx.gpr[2] = word(rt, object + -0xCu);
}

// Field -0xCu of the object at +0x14.
void func_08A6BFD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x14u);
    ctx.gpr[2] = word(rt, object + -0xCu);
}

// Sets the byte at +8 of the object at +0x70.
void func_08A8C004(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x70u);
    rt.memory().store8(object + 0x8u, static_cast<std::uint8_t>(ctx.gpr[5]));
    ctx.gpr[2] = object;
}

// Field 0x2ACu of the object at +0x0.
void func_08AB8A94(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x0u);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(object + 0x2ACu))));
}

// Scales the second float argument by the field at +0x14 and forwards.
void func_08AD7460(Runtime &rt, AllegrexContext &ctx) {
    ctx.fpr[0] = float_at(rt, ctx.gpr[4] + 0x14u);
    ctx.fpr[13] = psp_mul(ctx.fpr[0], ctx.fpr[13]);
    gt::tail_call(ctx, 0x08AD735Cu, {});
}

// Field 0x2B4u of the object at +0x4.
void func_08AF1268(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = word(rt, object + 0x2B4u);
}

// Field 0x2A8u of the object at +0x4.
void func_08AF1354(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = word(rt, object + 0x2A8u);
}

// Field 0x2ACu of the object at +0x4.
void func_08AF136C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = word(rt, object + 0x2ACu);
}

// Stores two bytes at +0x14 and +0x15.
void func_08AF23B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    rt.memory().store8(self + 0x15u, static_cast<std::uint8_t>(ctx.gpr[6]));
    rt.memory().store8(self + 0x14u, static_cast<std::uint8_t>(ctx.gpr[5]));
}

// Forwards the second argument as the first, with a null second.
void func_08B08AAC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = ctx.gpr[5];
    ctx.gpr[5] = 0u;
    gt::tail_call(ctx, 0x08B36018u, {});
}

// Forwards with the third argument, an integer, as a float.
void func_08B57300(Runtime &, AllegrexContext &ctx) {
    ctx.fpr[0] = std::bit_cast<float>(ctx.gpr[6]);
    ctx.fpr[12] = static_cast<float>(static_cast<s32>(ctx.gpr[6]));
    gt::tail_call(ctx, 0x08B572C8u, {});
}

} // namespace shape_batch_31
} // namespace gt::game

#define SHAPE31(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_31::name, gt::ReturnKind::kind)

SHAPE31(0x088C22C0u, func_088C22C0, Word);
SHAPE31(0x08922EB0u, func_08922EB0, Word);
SHAPE31(0x089B8EDCu, func_089B8EDC, Word);
SHAPE31(0x08BA4694u, func_08BA4694, Word);
SHAPE31(0x08BA4A48u, func_08BA4A48, Word);
SHAPE31(0x08BA8E48u, func_08BA8E48, Word);
SHAPE31(0x08BA8E50u, func_08BA8E50, Word);
SHAPE31(0x08BA8E58u, func_08BA8E58, Word);
SHAPE31(0x08865D10u, func_08865D10, Word);
SHAPE31(0x0886AF30u, func_0886AF30, Word);
SHAPE31(0x0886AF84u, func_0886AF84, Word);
SHAPE31(0x0886AF90u, func_0886AF90, Word);
SHAPE31(0x0886AFB4u, func_0886AFB4, Word);
SHAPE31(0x0886B0D4u, func_0886B0D4, Void);
SHAPE31(0x0886B300u, func_0886B300, Word);
SHAPE31(0x0886B414u, func_0886B414, Word);
SHAPE31(0x0886B420u, func_0886B420, Word);
SHAPE31(0x0886B58Cu, func_0886B58C, Void);
SHAPE31(0x0887C5C8u, func_0887C5C8, Word);
SHAPE31(0x08885274u, func_08885274, Word);
SHAPE31(0x0888549Cu, func_0888549C, Word);
SHAPE31(0x0889245Cu, func_0889245C, Word);
SHAPE31(0x08892C10u, func_08892C10, Void);
SHAPE31(0x088A03C0u, func_088A03C0, Word);
SHAPE31(0x088A03E8u, func_088A03E8, Word);
SHAPE31(0x088A9B30u, func_088A9B30, Word);
SHAPE31(0x088B19D4u, func_088B19D4, Word);
SHAPE31(0x088C5740u, func_088C5740, Word);
SHAPE31(0x088DA814u, func_088DA814, Word);
SHAPE31(0x088DAD08u, func_088DAD08, Word);
SHAPE31(0x088EFD48u, func_088EFD48, Word);
SHAPE31(0x088F2818u, func_088F2818, Void);
SHAPE31(0x088FBC04u, func_088FBC04, Word);
SHAPE31(0x088FBC10u, func_088FBC10, Word);
SHAPE31(0x088FBC34u, func_088FBC34, Word);
SHAPE31(0x089293FCu, func_089293FC, Word);
SHAPE31(0x08929644u, func_08929644, Word);
SHAPE31(0x08929650u, func_08929650, Word);
SHAPE31(0x0892FB48u, func_0892FB48, Word);
SHAPE31(0x089318F4u, func_089318F4, Word);
SHAPE31(0x08938F00u, func_08938F00, Word);
SHAPE31(0x08938F0Cu, func_08938F0C, Word);
SHAPE31(0x089525E0u, func_089525E0, Word);
SHAPE31(0x08957924u, func_08957924, Void);
SHAPE31(0x08A18868u, func_08A18868, Word);
SHAPE31(0x08A1899Cu, func_08A1899C, Word);
SHAPE31(0x08A5D054u, func_08A5D054, Word);
SHAPE31(0x08A695FCu, func_08A695FC, Word);
SHAPE31(0x08A69994u, func_08A69994, Word);
SHAPE31(0x08A6AD58u, func_08A6AD58, Word);
SHAPE31(0x08A6BFD8u, func_08A6BFD8, Word);
SHAPE31(0x08A8C004u, func_08A8C004, Void);
SHAPE31(0x08AB8A94u, func_08AB8A94, Word);
SHAPE31(0x08AD7460u, func_08AD7460, Word);
SHAPE31(0x08AF1268u, func_08AF1268, Word);
SHAPE31(0x08AF1354u, func_08AF1354, Word);
SHAPE31(0x08AF136Cu, func_08AF136C, Word);
SHAPE31(0x08AF23B4u, func_08AF23B4, Void);
SHAPE31(0x08B08AACu, func_08B08AAC, Word);
SHAPE31(0x08B57300u, func_08B57300, Word);
