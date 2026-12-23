// shape_batch_1: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_1 {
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

// The halfword at +0x18.
void func_08A5D934(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load16(ctx.gpr[4] + 0x18u);
}
// func_08A5D934 with other constants:
void func_08A5F554(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load16(ctx.gpr[4] + 0x14u);
}
void func_08A72E98(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load16(ctx.gpr[4] + 0x14u);
}
void func_08A72EA0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load16(ctx.gpr[4] + 0x14u);
}
void func_08A82C84(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load16(ctx.gpr[4] + 0x18u);
}
void func_08A8562C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load16(ctx.gpr[4] + 0x14u);
}
void func_08AAFD38(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load16(ctx.gpr[4] + 0x14u);
}
void func_08AAFD54(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load16(ctx.gpr[4] + 0x14u);
}
void func_08AAFD5C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load16(ctx.gpr[4] + 0x14u);
}
void func_08AC142C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load16(ctx.gpr[4] + 0x3Cu);
}
void func_08C4F07C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load16(ctx.gpr[4] + 0x8u);
}
// func_08C4F07C with other constants:
void func_08AAFD14(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load16(ctx.gpr[4] + 0x14u);
}
void func_08C4F08C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load16(ctx.gpr[4] + 0xAu);
}

// The word at +0x50 of the second argument.
void func_08B1284C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[5] + 0x50u);
}
// func_08B1284C with other constants:
void func_08C5B99C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[5] + 0x0u);
}
// func_08B1284C with other constants:
void func_08B1681C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[5] + 0x50u);
}

// Passes on the word the second argument points at.
void func_08B4880C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[5] = word(rt, ctx.gpr[5]);
    gt::tail_call(ctx, 0x08B35FD8u, {});
}
// func_08B4880C with other constants:
void func_08B48840(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[5] = word(rt, ctx.gpr[5]);
    gt::tail_call(ctx, 0x08B35FD8u, {});
}

// Reads the byte at address 0, as the original does.
void func_08B8C47C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load8(0x0u);
}

// Reads the float at address 0, as the original does.
void func_08B8C554(Runtime &rt, AllegrexContext &ctx) {
    ctx.fpr[0] = float_at(rt, 0x0u);
}

// Passes on with the second argument moved back 12 bytes.
void func_08B96E84(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[5] -= 0xCu;
    gt::tail_call(ctx, 0x08872484u, {});
}
// func_08B96E84 with other constants:
void func_08B96F68(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[5] -= 0xCu;
    gt::tail_call(ctx, 0x08872940u, {});
}

// Reads the word at address 0, as the original does.
void func_08BE8EE4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, 0x0u);
}
// func_08BE8EE4 with other constants:
void func_08BF3BC0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, 0x0u);
}
void func_08BF7A78(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, 0x0u);
}

// The second argument sign-extended from a byte.
void func_08C58894(Runtime &, AllegrexContext &ctx) {
    const auto value = static_cast<std::int8_t>(ctx.gpr[5]);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(value));
}
// func_08C58894 with other constants:
void func_08C588CC(Runtime &, AllegrexContext &ctx) {
    const auto value = static_cast<std::int8_t>(ctx.gpr[5]);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(value));
}

void func_08ACA138(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08ACA02Cu, {});
}
void func_08ACAA08(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08ACA9B4u, {});
}
void func_08ACB2F4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08ACB1C8u, {});
}
void func_08ACB8F8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08ACB7CCu, {});
}
void func_08ACC440(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08ACC314u, {});
}
void func_08ACF2BC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08ACF190u, {});
}
void func_08ACFF74(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08ACFF50u, {});
}
void func_08AD0224(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AD00F8u, {});
}
void func_08AD35B0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AD3558u, {});
}
void func_08AD508C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AD4FE8u, {});
}
void func_08AD5EA4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AD5E4Cu, {});
}
void func_08AF4C60(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AF4BF8u, {});
}
void func_08AF4F78(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AF4F34u, {});
}
void func_08AF96B4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AF961Cu, {});
}
void func_08AFBD74(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AFBD44u, {});
}
void func_08B0ACD0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B0AC14u, {});
}
void func_08B0C3C4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B0C380u, {});
}
void func_08B117A8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B1171Cu, {});
}
void func_08B12570(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B12490u, {});
}
void func_08B15518(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B154D4u, {});
}
void func_08B15B80(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B15B20u, {});
}
void func_08B17738(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B17698u, {});
}
void func_08B17DC0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B17D00u, {});
}
void func_08B18898(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B187E4u, {});
}
void func_08B18998(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B188D4u, {});
}
void func_08B19DBC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B19A8Cu, {});
}
void func_08B1A638(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B1A5E8u, {});
}
void func_08B1A9AC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B1A904u, {});
}
void func_08B1C3CC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B1C388u, {});
}
void func_08B1C450(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B1C40Cu, {});
}
void func_08B1C4E8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B1C4A4u, {});
}
void func_08B1D7A4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B1D748u, {});
}
void func_08B1DD14(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B1DCB8u, {});
}
void func_08B1E030(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B1E00Cu, {});
}
void func_08B1E51C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B1E484u, {});
}
void func_08B1ED54(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B1ED2Cu, {});
}
void func_08B21394(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B212D8u, {});
}
void func_08B21B74(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B21B10u, {});
}
void func_08B22E08(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B22DB8u, {});
}
void func_08B23F94(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B23F3Cu, {});
}
void func_08B2B478(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B2B434u, {});
}
void func_08B2EA7C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B2EA38u, {});
}
void func_08B2ED60(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B2ECF0u, {});
}
void func_08B2F164(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B2F120u, {});
}
void func_08B2F848(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B2F808u, {});
}
void func_08B32A28(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B329D8u, {});
}
void func_08B32EAC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B32DA0u, {});
}
void func_08B33198(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B330E0u, {});
}
void func_08B333B0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B33328u, {});
}
void func_08B33930(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B338ECu, {});
}
void func_08B34190(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B34158u, {});
}
void func_08B35580(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B3553Cu, {});
}
void func_08B388C8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B3883Cu, {});
}
void func_08B49534(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B49504u, {});
}
void func_08B4961C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B495F8u, {});
}
void func_08B518DC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B51898u, {});
}
void func_08B520E0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B5209Cu, {});
}
void func_08B53838(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B53814u, {});
}
void func_08B6055C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08B601D0u, {});
}

void func_08B785B0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE0E60u);
    gt::tail_call(ctx, 0x08B785A4u, {});
}
void func_089A79E8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF498Cu);
    gt::tail_call(ctx, 0x089A76A4u, {});
}
// The flag byte at +0x81, inverted.
void func_08835150(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[4] + 0x81u) ^ 0x1u;
}
// func_08835150 with other constants:
void func_088FE2E0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[4] + 0x9u) ^ 0x1u;
}
// func_08835150 with other constants:
void func_08BE4F44(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[4] + 0x98u) ^ 0x1u;
}
void func_08BE52F0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[4] + 0xC8u) ^ 0x1u;
}

// Stores the inverted flag at +0x81.
void func_0883515C(Runtime &rt, AllegrexContext &ctx) {
    rt.memory().store8(ctx.gpr[4] + 0x81u, static_cast<std::uint8_t>(ctx.gpr[5] ^ 0x1u));
}
// func_0883515C with other constants:
void func_089C174C(Runtime &rt, AllegrexContext &ctx) {
    rt.memory().store8(ctx.gpr[4] + 0xC8u, static_cast<std::uint8_t>(ctx.gpr[5] ^ 0x1u));
}
void func_089F62F4(Runtime &rt, AllegrexContext &ctx) {
    rt.memory().store8(ctx.gpr[4] + 0x98u, static_cast<std::uint8_t>(ctx.gpr[5] ^ 0x1u));
}

// func_08876B68 with other constants:
void func_08B77C08(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[6] = 0x0u;
    ctx.gpr[7] = 0xAu;
    gt::tail_call(ctx, 0x08B7DD9Cu, {});
}

// Copies the word at +0x16C of the source to the destination.
void func_08884B80(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[5] + 0x16Cu);
    put(rt, ctx.gpr[4], value);
    ctx.gpr[2] = value;
}
// func_08884B80 with other constants:
void func_08899680(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[5] + 0x74u);
    put(rt, ctx.gpr[4], value);
    ctx.gpr[2] = value;
}
void func_0889A0F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[5] + 0xB00u);
    put(rt, ctx.gpr[4], value);
    ctx.gpr[2] = value;
}

// Copies the float at +0x168 of the source to the destination.
void func_08884B8C(Runtime &rt, AllegrexContext &ctx) {
    const float value = float_at(rt, ctx.gpr[5] + 0x168u);
    put_float(rt, ctx.gpr[4], value);
    ctx.fpr[0] = value;
}

// Stores the value at +0x2FC and passes on the member at +8.
void func_088A41E8(Runtime &rt, AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x2FCu, ctx.gpr[5]);
    ctx.gpr[4] += 0x8u;
    gt::tail_call(ctx, 0x088A599Cu, {});
}

// func_0890013C with other constants:
void func_08B866FC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] += 0x14u;
    ctx.gpr[6] = 0x0u;
    gt::tail_call(ctx, 0x08B86674u, {});
}

// Passes on the member at +0xC with 0.0.
void func_089201B4(Runtime &, AllegrexContext &ctx) {
    ctx.fpr[12] = 0.0f;
    ctx.gpr[4] += 0xCu;
    gt::tail_call(ctx, 0x08926384u, {});
}

// Clears the two words of the second argument.
void func_08929424(Runtime &rt, AllegrexContext &ctx) {
    put(rt, ctx.gpr[5] + 0x4u, 0x0u);
    put(rt, ctx.gpr[5], 0x0u);
}

// Stores the second byte of the value at +0x12.
void func_0892AB60(Runtime &rt, AllegrexContext &ctx) {
    const s32 high = static_cast<s32>(ctx.gpr[5]) >> 8;
    rt.memory().store8(ctx.gpr[4] + 0x12u, static_cast<std::uint8_t>(high));
}
// func_0892AB60 with other constants:
void func_0892AB6C(Runtime &rt, AllegrexContext &ctx) {
    const s32 high = static_cast<s32>(ctx.gpr[5]) >> 8;
    rt.memory().store8(ctx.gpr[4] + 0x13u, static_cast<std::uint8_t>(high));
}

void func_08C10128(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] += 0x20u;
    ctx.gpr[5] = 0x0u;
    gt::tail_call(ctx, 0x08A0AE60u, {});
}

// The word at +0x80 as a 64-bit value.
void func_08A12C40(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0x80u);
    ctx.gpr[3] = 0x0u;
}
// func_08A12C40 with other constants:
void func_08A5F540(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0x14u);
    ctx.gpr[3] = 0x0u;
}
void func_08A5F564(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0x14u);
    ctx.gpr[3] = 0x0u;
}
void func_08ACCC80(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0x320u);
    ctx.gpr[3] = 0x0u;
}
void func_08ACCC8C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0x324u);
    ctx.gpr[3] = 0x0u;
}
void func_08B12174(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0x274u);
    ctx.gpr[3] = 0x0u;
}

// Whether the halfword at +0x14 is set.
void func_08A72E5C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load16(ctx.gpr[4] + 0x14u) != 0u ? 1u : 0u;
}

// The integer at +0x14 as a float.
void func_08A8564C(Runtime &rt, AllegrexContext &ctx) {
    const auto value = static_cast<s32>(word(rt, ctx.gpr[4] + 0x14u));
    ctx.fpr[0] = static_cast<float>(value);
}

// Whether the byte at +0x14 is set.
void func_08A95BD0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[4] + 0x14u) != 0u ? 1u : 0u;
}

// The byte at +0x14 as a 64-bit value.
void func_08A974F4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[4] + 0x14u);
    ctx.gpr[3] = 0x0u;
}
// func_08A974F4 with other constants:
void func_08A97518(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[4] + 0x14u);
    ctx.gpr[3] = 0x0u;
}
void func_08AB14C4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[4] + 0x14u);
    ctx.gpr[3] = 0x0u;
}
void func_08AB14E8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load8(ctx.gpr[4] + 0x14u);
    ctx.gpr[3] = 0x0u;
}

// Whether the halfword at +0x14 is set.
void func_08AAFD1C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load16(ctx.gpr[4] + 0x14u) != 0u ? 1u : 0u;
}

// The halfword at +0x14 as a 64-bit value.
void func_08AAFD40(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load16(ctx.gpr[4] + 0x14u);
    ctx.gpr[3] = 0x0u;
}
// func_08AAFD40 with other constants:
void func_08AAFD64(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = rt.memory().load16(ctx.gpr[4] + 0x14u);
    ctx.gpr[3] = 0x0u;
}

// Stores a byte at +0x4C of the object the second argument holds.
void func_08AC8E20(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[5] + 0x4u);
    rt.memory().store8(object + 0x4Cu, static_cast<std::uint8_t>(ctx.gpr[6]));
    ctx.gpr[2] = object;
}

// Stores a word at +0x48 of the object the second argument holds.
void func_08AC9104(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[5] + 0x4u);
    put(rt, object + 0x48u, ctx.gpr[6]);
    ctx.gpr[2] = object;
}
// func_08AC9104 with other constants:
void func_08AC9110(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[5] + 0x4u);
    put(rt, object + 0x34u, ctx.gpr[6]);
    ctx.gpr[2] = object;
}

// Stores a float at +0x40 of the object the second argument holds.
void func_08AC9130(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[5] + 0x4u);
    put_float(rt, object + 0x40u, ctx.fpr[12]);
    ctx.gpr[2] = object;
}
// func_08AC9130 with other constants:
void func_08AC913C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[5] + 0x4u);
    put_float(rt, object + 0x44u, ctx.fpr[12]);
    ctx.gpr[2] = object;
}
void func_08AC94DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[5] + 0x4u);
    put_float(rt, object + 0x14u, ctx.fpr[12]);
    ctx.gpr[2] = object;
}
void func_08AC94E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[5] + 0x4u);
    put_float(rt, object + 0x18u, ctx.fpr[12]);
    ctx.gpr[2] = object;
}
void func_08AC94F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[5] + 0x4u);
    put_float(rt, object + 0x1Cu, ctx.fpr[12]);
    ctx.gpr[2] = object;
}

// Whether the second and third arguments are equal.
void func_08AD8068(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[2] = ctx.gpr[5] == ctx.gpr[6] ? 1u : 0u;
}

// Passes on the member at +0x2C.
void func_08AFA57C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] += 0x2Cu;
    ctx.gpr[7] = 0x0u;
    gt::tail_call(ctx, 0x08B52B08u, {});
}

// Passes on the pointed word with its bytes reversed.
void func_08B0B870(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[5] = __builtin_bswap32(word(rt, ctx.gpr[5]));
    gt::tail_call(ctx, 0x08B35FD8u, {});
}

// Sets the state at +0xA8 of the second argument to 2.
void func_08B104B0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x2u;
    put(rt, ctx.gpr[5] + 0xA8u, 0x2u);
}
// func_08B104B0 with other constants:
void func_08B108E8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x2u;
    put(rt, ctx.gpr[5] + 0xA8u, 0x2u);
}
void func_08B108F4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x2u;
    put(rt, ctx.gpr[5] + 0xA8u, 0x2u);
}
void func_08B10900(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x2u;
    put(rt, ctx.gpr[5] + 0xA8u, 0x2u);
}
void func_08B1090C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x2u;
    put(rt, ctx.gpr[5] + 0xA8u, 0x2u);
}
void func_08B10918(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x2u;
    put(rt, ctx.gpr[5] + 0xA8u, 0x2u);
}
void func_08B10924(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x2u;
    put(rt, ctx.gpr[5] + 0xA8u, 0x2u);
}
void func_08B10930(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x2u;
    put(rt, ctx.gpr[5] + 0xA8u, 0x2u);
}

// Raises the flag at +0x19DC and passes on.
void func_08B17444(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x1u;
    rt.memory().store8(ctx.gpr[4] + 0x19DCu, 0x1u);
    gt::tail_call(ctx, 0x08B173ECu, {});
}
// func_08B17444 with other constants:
void func_08977E70(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x1u;
    rt.memory().store8(ctx.gpr[4] + 0x88u, 0x1u);
    gt::tail_call(ctx, 0x08977E1Cu, {});
}
// func_08B17444 with other constants:
void func_08B174C8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x1u;
    rt.memory().store8(ctx.gpr[4] + 0x19DCu, 0x1u);
    gt::tail_call(ctx, 0x08B17450u, {});
}

// Copies a word from the third argument to the second.
void func_08B9B4F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[6]);
    put(rt, ctx.gpr[5], value);
    ctx.gpr[2] = value;
}
// func_08B9B4F4 with other constants:
void func_08B9B538(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[6]);
    put(rt, ctx.gpr[5], value);
    ctx.gpr[2] = value;
}
void func_08B9B6D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[6]);
    put(rt, ctx.gpr[5], value);
    ctx.gpr[2] = value;
}
void func_08BBC1B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[6]);
    put(rt, ctx.gpr[5], value);
    ctx.gpr[2] = value;
}

// Copies a byte from the third argument to the second.
void func_08B9B64C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = rt.memory().load8(ctx.gpr[6]);
    rt.memory().store8(ctx.gpr[5], static_cast<std::uint8_t>(value));
    ctx.gpr[2] = value;
}
// func_08B9B64C with other constants:
void func_08BBC280(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = rt.memory().load8(ctx.gpr[6]);
    rt.memory().store8(ctx.gpr[5], static_cast<std::uint8_t>(value));
    ctx.gpr[2] = value;
}
void func_08BBC2C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = rt.memory().load8(ctx.gpr[6]);
    rt.memory().store8(ctx.gpr[5], static_cast<std::uint8_t>(value));
    ctx.gpr[2] = value;
}
void func_08BBC308(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = rt.memory().load8(ctx.gpr[6]);
    rt.memory().store8(ctx.gpr[5], static_cast<std::uint8_t>(value));
    ctx.gpr[2] = value;
}

// Copies a float from the third argument to the second.
void func_08B9B690(Runtime &rt, AllegrexContext &ctx) {
    const float value = float_at(rt, ctx.gpr[6]);
    put_float(rt, ctx.gpr[5], value);
    ctx.fpr[0] = value;
}
// func_08B9B690 with other constants:
void func_08BB9444(Runtime &rt, AllegrexContext &ctx) {
    const float value = float_at(rt, ctx.gpr[6]);
    put_float(rt, ctx.gpr[5], value);
    ctx.fpr[0] = value;
}

// The 64-bit value 1.
void func_08BA4C90(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x1u;
    ctx.gpr[3] = 0x0u;
}
// func_08BA4C90 with other constants:
void func_08ACCC74(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x1u;
    ctx.gpr[3] = 0x0u;
}

// Clears the words the second and third arguments point at.
void func_08BADF84(Runtime &rt, AllegrexContext &ctx) {
    put(rt, ctx.gpr[5], 0x0u);
    put(rt, ctx.gpr[6], 0x0u);
}

// Whether the count at +0x10 is below the argument.
void func_08BB1B40(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0x10u) < ctx.gpr[5] ? 1u : 0u;
}

// The count at +0x404 in bytes of words.
void func_08BB9064(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0x404u) << 2;
}

// Copies a halfword from the third argument to the second.
void func_08BBC1F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = rt.memory().load16(ctx.gpr[6]);
    rt.memory().store16(ctx.gpr[5], static_cast<std::uint16_t>(value));
    ctx.gpr[2] = value;
}
// func_08BBC1F8 with other constants:
void func_08BBC23C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = rt.memory().load16(ctx.gpr[6]);
    rt.memory().store16(ctx.gpr[5], static_cast<std::uint16_t>(value));
    ctx.gpr[2] = value;
}

// Passes on the two members of the pair.
void func_08BD307C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[6] = rt.memory().load16(ctx.gpr[4] + 0x8u);
    ctx.gpr[4] = word(rt, ctx.gpr[4] + 0x4u);
    gt::tail_call(ctx, 0x08BD3008u, {});
}

} // namespace shape_batch_1
} // namespace gt::game

#define SHAPE1(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_1::name, gt::ReturnKind::kind)

SHAPE1(0x08A5D934u, func_08A5D934, Word);
SHAPE1(0x08A5F554u, func_08A5F554, Word);
SHAPE1(0x08A72E98u, func_08A72E98, Word);
SHAPE1(0x08A72EA0u, func_08A72EA0, Word);
SHAPE1(0x08A82C84u, func_08A82C84, Word);
SHAPE1(0x08A8562Cu, func_08A8562C, Word);
SHAPE1(0x08AAFD38u, func_08AAFD38, Word);
SHAPE1(0x08AAFD54u, func_08AAFD54, Word);
SHAPE1(0x08AAFD5Cu, func_08AAFD5C, Word);
SHAPE1(0x08AC142Cu, func_08AC142C, Word);
SHAPE1(0x08C4F07Cu, func_08C4F07C, Word);
SHAPE1(0x08AAFD14u, func_08AAFD14, Word);
SHAPE1(0x08C4F08Cu, func_08C4F08C, Word);
SHAPE1(0x08B1284Cu, func_08B1284C, Word);
SHAPE1(0x08C5B99Cu, func_08C5B99C, Word);
SHAPE1(0x08B1681Cu, func_08B1681C, Word);
SHAPE1(0x08B4880Cu, func_08B4880C, Word);
SHAPE1(0x08B48840u, func_08B48840, Word);
SHAPE1(0x08B8C47Cu, func_08B8C47C, Word);
SHAPE1(0x08B8C554u, func_08B8C554, Float);
SHAPE1(0x08B96E84u, func_08B96E84, Word);
SHAPE1(0x08B96F68u, func_08B96F68, Word);
SHAPE1(0x08BE8EE4u, func_08BE8EE4, Word);
SHAPE1(0x08BF3BC0u, func_08BF3BC0, Word);
SHAPE1(0x08BF7A78u, func_08BF7A78, Word);
SHAPE1(0x08C58894u, func_08C58894, Word);
SHAPE1(0x08C588CCu, func_08C588CC, Word);
SHAPE1(0x08ACA138u, func_08ACA138, Word);
SHAPE1(0x08ACAA08u, func_08ACAA08, Word);
SHAPE1(0x08ACB2F4u, func_08ACB2F4, Word);
SHAPE1(0x08ACB8F8u, func_08ACB8F8, Word);
SHAPE1(0x08ACC440u, func_08ACC440, Word);
SHAPE1(0x08ACF2BCu, func_08ACF2BC, Word);
SHAPE1(0x08ACFF74u, func_08ACFF74, Word);
SHAPE1(0x08AD0224u, func_08AD0224, Word);
SHAPE1(0x08AD35B0u, func_08AD35B0, Word);
SHAPE1(0x08AD508Cu, func_08AD508C, Word);
SHAPE1(0x08AD5EA4u, func_08AD5EA4, Word);
SHAPE1(0x08AF4C60u, func_08AF4C60, Word);
SHAPE1(0x08AF4F78u, func_08AF4F78, Word);
SHAPE1(0x08AF96B4u, func_08AF96B4, Word);
SHAPE1(0x08AFBD74u, func_08AFBD74, Word);
SHAPE1(0x08B0ACD0u, func_08B0ACD0, Word);
SHAPE1(0x08B0C3C4u, func_08B0C3C4, Word);
SHAPE1(0x08B117A8u, func_08B117A8, Word);
SHAPE1(0x08B12570u, func_08B12570, Word);
SHAPE1(0x08B15518u, func_08B15518, Word);
SHAPE1(0x08B15B80u, func_08B15B80, Word);
SHAPE1(0x08B17738u, func_08B17738, Word);
SHAPE1(0x08B17DC0u, func_08B17DC0, Word);
SHAPE1(0x08B18898u, func_08B18898, Word);
SHAPE1(0x08B18998u, func_08B18998, Word);
SHAPE1(0x08B19DBCu, func_08B19DBC, Word);
SHAPE1(0x08B1A638u, func_08B1A638, Word);
SHAPE1(0x08B1A9ACu, func_08B1A9AC, Word);
SHAPE1(0x08B1C3CCu, func_08B1C3CC, Word);
SHAPE1(0x08B1C450u, func_08B1C450, Word);
SHAPE1(0x08B1C4E8u, func_08B1C4E8, Word);
SHAPE1(0x08B1D7A4u, func_08B1D7A4, Word);
SHAPE1(0x08B1DD14u, func_08B1DD14, Word);
SHAPE1(0x08B1E030u, func_08B1E030, Word);
SHAPE1(0x08B1E51Cu, func_08B1E51C, Word);
SHAPE1(0x08B1ED54u, func_08B1ED54, Word);
SHAPE1(0x08B21394u, func_08B21394, Word);
SHAPE1(0x08B21B74u, func_08B21B74, Word);
SHAPE1(0x08B22E08u, func_08B22E08, Word);
SHAPE1(0x08B23F94u, func_08B23F94, Word);
SHAPE1(0x08B2B478u, func_08B2B478, Word);
SHAPE1(0x08B2EA7Cu, func_08B2EA7C, Word);
SHAPE1(0x08B2ED60u, func_08B2ED60, Word);
SHAPE1(0x08B2F164u, func_08B2F164, Word);
SHAPE1(0x08B2F848u, func_08B2F848, Word);
SHAPE1(0x08B32A28u, func_08B32A28, Word);
SHAPE1(0x08B32EACu, func_08B32EAC, Word);
SHAPE1(0x08B33198u, func_08B33198, Word);
SHAPE1(0x08B333B0u, func_08B333B0, Word);
SHAPE1(0x08B33930u, func_08B33930, Word);
SHAPE1(0x08B34190u, func_08B34190, Word);
SHAPE1(0x08B35580u, func_08B35580, Word);
SHAPE1(0x08B388C8u, func_08B388C8, Word);
SHAPE1(0x08B49534u, func_08B49534, Word);
SHAPE1(0x08B4961Cu, func_08B4961C, Word);
SHAPE1(0x08B518DCu, func_08B518DC, Word);
SHAPE1(0x08B520E0u, func_08B520E0, Word);
SHAPE1(0x08B53838u, func_08B53838, Word);
SHAPE1(0x08B6055Cu, func_08B6055C, Word);
SHAPE1(0x08B785B0u, func_08B785B0, Word);
SHAPE1(0x089A79E8u, func_089A79E8, Word);
SHAPE1(0x08835150u, func_08835150, Word);
SHAPE1(0x088FE2E0u, func_088FE2E0, Word);
SHAPE1(0x08BE4F44u, func_08BE4F44, Word);
SHAPE1(0x08BE52F0u, func_08BE52F0, Word);
SHAPE1(0x0883515Cu, func_0883515C, Void);
SHAPE1(0x089C174Cu, func_089C174C, Void);
SHAPE1(0x089F62F4u, func_089F62F4, Void);
SHAPE1(0x08B77C08u, func_08B77C08, Word);
SHAPE1(0x08884B80u, func_08884B80, Word);
SHAPE1(0x08899680u, func_08899680, Word);
SHAPE1(0x0889A0F4u, func_0889A0F4, Word);
SHAPE1(0x08884B8Cu, func_08884B8C, Float);
SHAPE1(0x088A41E8u, func_088A41E8, Word);
SHAPE1(0x08B866FCu, func_08B866FC, Word);
SHAPE1(0x089201B4u, func_089201B4, Word);
SHAPE1(0x08929424u, func_08929424, Void);
SHAPE1(0x0892AB60u, func_0892AB60, Void);
SHAPE1(0x0892AB6Cu, func_0892AB6C, Void);
SHAPE1(0x08C10128u, func_08C10128, Word);
SHAPE1(0x08A12C40u, func_08A12C40, DoubleWord);
SHAPE1(0x08A5F540u, func_08A5F540, DoubleWord);
SHAPE1(0x08A5F564u, func_08A5F564, DoubleWord);
SHAPE1(0x08ACCC80u, func_08ACCC80, DoubleWord);
SHAPE1(0x08ACCC8Cu, func_08ACCC8C, DoubleWord);
SHAPE1(0x08B12174u, func_08B12174, DoubleWord);
SHAPE1(0x08A72E5Cu, func_08A72E5C, Word);
SHAPE1(0x08A8564Cu, func_08A8564C, Float);
SHAPE1(0x08A95BD0u, func_08A95BD0, Word);
SHAPE1(0x08A974F4u, func_08A974F4, DoubleWord);
SHAPE1(0x08A97518u, func_08A97518, DoubleWord);
SHAPE1(0x08AB14C4u, func_08AB14C4, DoubleWord);
SHAPE1(0x08AB14E8u, func_08AB14E8, DoubleWord);
SHAPE1(0x08AAFD1Cu, func_08AAFD1C, Word);
SHAPE1(0x08AAFD40u, func_08AAFD40, DoubleWord);
SHAPE1(0x08AAFD64u, func_08AAFD64, DoubleWord);
SHAPE1(0x08AC8E20u, func_08AC8E20, Word);
SHAPE1(0x08AC9104u, func_08AC9104, Word);
SHAPE1(0x08AC9110u, func_08AC9110, Word);
SHAPE1(0x08AC9130u, func_08AC9130, Word);
SHAPE1(0x08AC913Cu, func_08AC913C, Word);
SHAPE1(0x08AC94DCu, func_08AC94DC, Word);
SHAPE1(0x08AC94E8u, func_08AC94E8, Word);
SHAPE1(0x08AC94F4u, func_08AC94F4, Word);
SHAPE1(0x08AD8068u, func_08AD8068, Word);
SHAPE1(0x08AFA57Cu, func_08AFA57C, Word);
SHAPE1(0x08B0B870u, func_08B0B870, Word);
SHAPE1(0x08B104B0u, func_08B104B0, Word);
SHAPE1(0x08B108E8u, func_08B108E8, Word);
SHAPE1(0x08B108F4u, func_08B108F4, Word);
SHAPE1(0x08B10900u, func_08B10900, Word);
SHAPE1(0x08B1090Cu, func_08B1090C, Word);
SHAPE1(0x08B10918u, func_08B10918, Word);
SHAPE1(0x08B10924u, func_08B10924, Word);
SHAPE1(0x08B10930u, func_08B10930, Word);
SHAPE1(0x08B17444u, func_08B17444, Word);
SHAPE1(0x08977E70u, func_08977E70, Word);
SHAPE1(0x08B174C8u, func_08B174C8, Word);
SHAPE1(0x08B9B4F4u, func_08B9B4F4, Word);
SHAPE1(0x08B9B538u, func_08B9B538, Word);
SHAPE1(0x08B9B6D4u, func_08B9B6D4, Word);
SHAPE1(0x08BBC1B4u, func_08BBC1B4, Word);
SHAPE1(0x08B9B64Cu, func_08B9B64C, Word);
SHAPE1(0x08BBC280u, func_08BBC280, Word);
SHAPE1(0x08BBC2C4u, func_08BBC2C4, Word);
SHAPE1(0x08BBC308u, func_08BBC308, Word);
SHAPE1(0x08B9B690u, func_08B9B690, Float);
SHAPE1(0x08BB9444u, func_08BB9444, Float);
SHAPE1(0x08BA4C90u, func_08BA4C90, DoubleWord);
SHAPE1(0x08ACCC74u, func_08ACCC74, DoubleWord);
SHAPE1(0x08BADF84u, func_08BADF84, Void);
SHAPE1(0x08BB1B40u, func_08BB1B40, Word);
SHAPE1(0x08BB9064u, func_08BB9064, Word);
SHAPE1(0x08BBC1F8u, func_08BBC1F8, Word);
SHAPE1(0x08BBC23Cu, func_08BBC23C, Word);
SHAPE1(0x08BD307Cu, func_08BD307C, Word);
