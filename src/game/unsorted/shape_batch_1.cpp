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

// Passes on with the fifth argument cut to a byte.
void func_088612B8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[8] &= 0xFFu;
    gt::tail_call(ctx, 0x08861168u, {});
}

// Passes on with the third argument as the second.
void func_088CD2F4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[5] = ctx.gpr[6];
    gt::tail_call(ctx, 0x088CD208u, {});
}

// Passes on with the fourth argument as the first.
void func_0892A924(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = ctx.gpr[7];
    gt::tail_call(ctx, 0x08B20BA0u, {});
}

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

// Passes on the constants 1 and 0xFFFF.
void func_08804560(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0880451Cu, {});
}
// func_08804560 with other constants:
void func_08804610(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08804578u, {});
}
void func_08804BF4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088046ACu, {});
}
void func_08804E34(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08804C0Cu, {});
}
void func_08804F88(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08804E4Cu, {});
}
void func_08804FDC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08804FA0u, {});
}
void func_08805028(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08804FE8u, {});
}
void func_08805078(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08805034u, {});
}
void func_0880516C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08805090u, {});
}
void func_08805220(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08805184u, {});
}
void func_088053BC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08805320u, {});
}
void func_0880542C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088053D4u, {});
}
void func_08805560(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08805510u, {});
}
void func_088085AC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0880855Cu, {});
}
void func_08809B80(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08809B30u, {});
}
void func_0880A600(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0880A5B0u, {});
}
void func_0880AB08(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0880AAB8u, {});
}
void func_0880B714(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0880B678u, {});
}
void func_0880D738(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0880D6E8u, {});
}
void func_0880DE34(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0880DDC0u, {});
}
void func_08817AFC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08817A68u, {});
}
void func_0881B0CC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0881B07Cu, {});
}
void func_08820A3C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088209A0u, {});
}
void func_08824768(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08824718u, {});
}
void func_08829440(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08829370u, {});
}
void func_0883520C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088351BCu, {});
}
void func_08835A94(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088359E8u, {});
}
void func_08837568(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08837518u, {});
}
void func_08838E1C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08838DCCu, {});
}
void func_088417D4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08841784u, {});
}
void func_08843464(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08843414u, {});
}
void func_0884469C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0884464Cu, {});
}
void func_088457F0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088457A0u, {});
}
void func_08846EBC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08846E6Cu, {});
}
void func_0884C724(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0884C6D4u, {});
}
void func_0884D43C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0884D3ECu, {});
}
void func_088546E4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08854694u, {});
}
void func_08858758(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08858708u, {});
}
void func_0885E3E4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0885E360u, {});
}
void func_088664F8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088664B4u, {});
}
void func_08866A84(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088669F8u, {});
}
void func_0886B7D0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0886B6F0u, {});
}
void func_0887BE58(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0887BDBCu, {});
}
void func_0887CC28(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0887CB50u, {});
}
void func_08899E28(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08899DDCu, {});
}
void func_088B3D14(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088B3C40u, {});
}
void func_088B5528(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088B5414u, {});
}
void func_088BA418(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088BA30Cu, {});
}
void func_088C36D8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088C35F0u, {});
}
void func_088C49E4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088C4910u, {});
}
void func_088C7D44(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088C7C40u, {});
}
void func_088C98E4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088C97DCu, {});
}
void func_088CBE60(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088CBC70u, {});
}
void func_088F085C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088F0794u, {});
}
void func_088F2A3C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088F29ECu, {});
}
void func_088F4154(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088F4104u, {});
}
void func_088F9570(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088F9548u, {});
}
void func_088FBF4C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x088FBE8Cu, {});
}
void func_089005A4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089004E4u, {});
}
void func_089062F8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089062A8u, {});
}
void func_08906730(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08906670u, {});
}
void func_0890B20C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0890B19Cu, {});
}
void func_0890B554(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0890B504u, {});
}
void func_0890E7D0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0890E764u, {});
}
void func_08911538(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089112C8u, {});
}
void func_089162E4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089161F0u, {});
}
void func_0891E04C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0891CA34u, {});
}
void func_089219DC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08921944u, {});
}
void func_0892647C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08926454u, {});
}
void func_08929C44(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08929ADCu, {});
}
void func_08929FC0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08929F14u, {});
}
void func_0892C9E4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0892C974u, {});
}
void func_08944AA0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08944A7Cu, {});
}
void func_0895F14C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0895F128u, {});
}
void func_08964148(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08964124u, {});
}
void func_089655A8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08965558u, {});
}
void func_0896852C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089675C8u, {});
}
void func_08973D20(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08973CD0u, {});
}
void func_0897454C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08974388u, {});
}
void func_089768C0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08976870u, {});
}
void func_08976DE4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08976D94u, {});
}
void func_08977754(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089776D8u, {});
}
void func_0897D5C4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0897D580u, {});
}
void func_0897D864(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0897D814u, {});
}
void func_0897E68C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0897E594u, {});
}
void func_08983A0C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089834A4u, {});
}
void func_08989258(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089890C8u, {});
}
void func_0898DB4C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0898DABCu, {});
}
void func_08991738(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089916E8u, {});
}
void func_08991C28(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08991BD8u, {});
}
void func_089926DC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0899268Cu, {});
}
void func_08993468(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08993304u, {});
}
void func_0899455C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089944CCu, {});
}
void func_089952B0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08995188u, {});
}
void func_0899619C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08995F54u, {});
}
void func_08999880(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08999784u, {});
}
void func_0899AC90(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0899AAD0u, {});
}
void func_0899B940(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0899B8F0u, {});
}
void func_0899C2A4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0899C254u, {});
}
void func_0899D8B8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x0899D690u, {});
}
void func_089A0974(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089A07B0u, {});
}
void func_089A26A0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089A2650u, {});
}
void func_089A2FB4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089A2C00u, {});
}
void func_089A6A1C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089A698Cu, {});
}
void func_089A92F4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089A91D4u, {});
}
void func_089B367C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089B35BCu, {});
}
void func_089B4890(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089B4840u, {});
}
void func_089B5134(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089B50E4u, {});
}
void func_089B5B30(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089B5A3Cu, {});
}
void func_089B88E8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089B88A4u, {});
}
void func_089B94A0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089B93ACu, {});
}
void func_089B9F74(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089B9F24u, {});
}
void func_089BA91C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089BA75Cu, {});
}
void func_089BEA08(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089BE978u, {});
}
void func_089C19DC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089C17B4u, {});
}
void func_089C37A4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089C3754u, {});
}
void func_089C4DC0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089C4CD0u, {});
}
void func_089CA940(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089CA7B0u, {});
}
void func_089CBFBC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089CBF78u, {});
}
void func_089CD048(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089CCAA4u, {});
}
void func_089D4D60(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089D4D10u, {});
}
void func_089D510C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089D50BCu, {});
}
void func_089D556C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089D551Cu, {});
}
void func_089D5C84(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089D5C34u, {});
}
void func_089D7524(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089D7300u, {});
}
void func_089D86DC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089D84E8u, {});
}
void func_089DAD84(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089DA994u, {});
}
void func_089E0074(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089DFAD4u, {});
}
void func_089E5554(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089E519Cu, {});
}
void func_089ED0B0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089ED060u, {});
}
void func_089ED5D4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089ED584u, {});
}
void func_089EDEC4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089EDC38u, {});
}
void func_089F0C84(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089F0C34u, {});
}
void func_089F1AE0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089F1850u, {});
}
void func_089F54FC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089F54ACu, {});
}
void func_089F5B50(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089F5B00u, {});
}
void func_089F65E4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089F63BCu, {});
}
void func_089F7B08(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089F7944u, {});
}
void func_089FC4AC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089FC45Cu, {});
}
void func_089FCA04(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089FC944u, {});
}
void func_089FDA38(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089FD9E8u, {});
}
void func_089FE040(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089FDFF0u, {});
}
void func_089FE710(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089FE61Cu, {});
}
void func_089FEE90(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089FEE40u, {});
}
void func_089FF388(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x089FF260u, {});
}
void func_08A00844(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A00648u, {});
}
void func_08A03668(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A03618u, {});
}
void func_08A03B58(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A03B08u, {});
}
void func_08A04E78(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A04CB4u, {});
}
void func_08A073D4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A06FC0u, {});
}
void func_08A0BB2C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A0BADCu, {});
}
void func_08A0C174(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A0C124u, {});
}
void func_08A0C5D0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A0C580u, {});
}
void func_08A0C9E0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A0C990u, {});
}
void func_08A0D4A4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A0D214u, {});
}
void func_08A0EA30(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A0E9E0u, {});
}
void func_08A0F7E8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A0F5D4u, {});
}
void func_08A11800(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A117B0u, {});
}
void func_08A11FF4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A11FA4u, {});
}
void func_08A142AC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A1425Cu, {});
}
void func_08A175A8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A174CCu, {});
}
void func_08A19A90(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A19834u, {});
}
void func_08A1B424(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A1B3D4u, {});
}
void func_08A1C1D4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A1C184u, {});
}
void func_08A1CDB0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A1CD60u, {});
}
void func_08A20B34(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A20AE4u, {});
}
void func_08A21684(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A21634u, {});
}
void func_08A21F78(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A21EE4u, {});
}
void func_08A23A10(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A239C0u, {});
}
void func_08A26E80(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A26E3Cu, {});
}
void func_08A29718(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A29688u, {});
}
void func_08A2A20C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A2A1BCu, {});
}
void func_08A2D1AC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A2D15Cu, {});
}
void func_08A2E07C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A2E02Cu, {});
}
void func_08A31684(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A31634u, {});
}
void func_08A31DB8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A31D68u, {});
}
void func_08A32454(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A32404u, {});
}
void func_08A332C4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A33274u, {});
}
void func_08A34198(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A34148u, {});
}
void func_08A34EFC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A34EACu, {});
}
void func_08A36E38(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A36DE8u, {});
}
void func_08A376A4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A37654u, {});
}
void func_08A37E84(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A37E34u, {});
}
void func_08A38D1C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A38CCCu, {});
}
void func_08A399AC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A3995Cu, {});
}
void func_08A3A88C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A3A83Cu, {});
}
void func_08A3CC34(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A3CBE4u, {});
}
void func_08A3D7D8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A3D788u, {});
}
void func_08A3EF04(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A3ED98u, {});
}
void func_08A40BEC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A40B58u, {});
}
void func_08A43D84(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A43D34u, {});
}
void func_08A44704(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A446B4u, {});
}
void func_08A4D414(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A4D3E0u, {});
}
void func_08A50FB4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A50F70u, {});
}
void func_08A51D1C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A51CCCu, {});
}
void func_08A521EC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A5219Cu, {});
}
void func_08A528B8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A52868u, {});
}
void func_08A53128(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A530D8u, {});
}
void func_08A551D4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A55184u, {});
}
void func_08A5590C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A558BCu, {});
}
void func_08A56230(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A561E0u, {});
}
void func_08A589C4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A58974u, {});
}
void func_08A591F4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A591A4u, {});
}
void func_08A596C4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A59674u, {});
}
void func_08A59B88(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A59B38u, {});
}
void func_08A5A050(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A5A000u, {});
}
void func_08A5A538(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A5A4E8u, {});
}
void func_08A5B8E0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A5B8C0u, {});
}
void func_08A5CB1C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A5BE8Cu, {});
}
void func_08A5D0B0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A5D060u, {});
}
void func_08A5DBC4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A5DB74u, {});
}
void func_08A5F780(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A5F730u, {});
}
void func_08A60C4C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A60BFCu, {});
}
void func_08A61A78(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A619FCu, {});
}
void func_08A68DF4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A68DA4u, {});
}
void func_08A695F0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A695A0u, {});
}
void func_08A6AD4C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A6ACFCu, {});
}
void func_08A6C334(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A6C258u, {});
}
void func_08A7024C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A701FCu, {});
}
void func_08A70CD8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A70C88u, {});
}
void func_08A71CEC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A71C9Cu, {});
}
void func_08A73040(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A72FF0u, {});
}
void func_08A76FE4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A76F94u, {});
}
void func_08A7AE3C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A7ADECu, {});
}
void func_08A7BD98(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A7BD0Cu, {});
}
void func_08A8045C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A8040Cu, {});
}
void func_08A80F78(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A80F28u, {});
}
void func_08A82E3C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A82DECu, {});
}
void func_08A84560(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A84510u, {});
}
void func_08A84DE4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A84D94u, {});
}
void func_08A85810(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A857C0u, {});
}
void func_08A86E14(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A86DC4u, {});
}
void func_08A87B44(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A87AF4u, {});
}
void func_08A88E40(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A88DF0u, {});
}
void func_08A8995C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A8990Cu, {});
}
void func_08A8A208(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A8A1B8u, {});
}
void func_08A8ACE0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A8AC90u, {});
}
void func_08A8C060(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A8C010u, {});
}
void func_08A903F0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A903A0u, {});
}
void func_08A92230(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A921E0u, {});
}
void func_08A936F8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A936A8u, {});
}
void func_08A94B18(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A94AC8u, {});
}
void func_08A95DB4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A95D64u, {});
}
void func_08A976D4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A97684u, {});
}
void func_08A983C4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A98374u, {});
}
void func_08A9B7FC(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08A9B7ACu, {});
}
void func_08AA8F10(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AA8E00u, {});
}
void func_08AABB68(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AABB18u, {});
}
void func_08AAC030(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AABFE0u, {});
}
void func_08AAC4F8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AAC4A8u, {});
}
void func_08AAF55C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AAF50Cu, {});
}
void func_08AAFF20(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AAFED0u, {});
}
void func_08AB16A4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AB1654u, {});
}
void func_08AB2C5C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AB2C0Cu, {});
}
void func_08AB3DE4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AB3D94u, {});
}
void func_08AB4BC8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AB4B78u, {});
}
void func_08AB55A8(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AB5558u, {});
}
void func_08AB6038(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AB5FE8u, {});
}
void func_08AB9E24(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AB9D48u, {});
}
void func_08ABA258(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08ABA200u, {});
}
void func_08ABA744(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08ABA6A4u, {});
}
void func_08ABB5E4(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08ABB5ACu, {});
}
void func_08ABD70C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08ABD6BCu, {});
}
void func_08ABDFF0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08ABDF94u, {});
}
void func_08AC0B08(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AC0AC4u, {});
}
void func_08AC476C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AC46B8u, {});
}
void func_08AC6D20(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AC6C60u, {});
}
void func_08AC8A40(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AC899Cu, {});
}
void func_08AC8F5C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] = 0x1u;
    ctx.gpr[5] = 0xFFFFu;
    gt::tail_call(ctx, 0x08AC8E2Cu, {});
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

// Passes on the object held in a global.
void func_08808E54(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE28FCu);
    gt::tail_call(ctx, 0x08808D54u, {});
}
// func_08808E54 with other constants:
void func_08A2E020(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6648u);
    gt::tail_call(ctx, 0x08B09518u, {});
}
void func_08ABD180(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFFABCu);
    gt::tail_call(ctx, 0x08ABD144u, {});
}
void func_08ABD18C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFFAB8u);
    gt::tail_call(ctx, 0x08ABD144u, {});
}
void func_08B785B0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE0E60u);
    gt::tail_call(ctx, 0x08B785A4u, {});
}
// func_08808E54 with other constants:
void func_0880A240(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2940u);
    gt::tail_call(ctx, 0x0880A130u, {});
}
void func_0880AA04(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE295Cu);
    gt::tail_call(ctx, 0x0880A924u, {});
}
void func_0880B0EC(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2978u);
    gt::tail_call(ctx, 0x0880AFACu, {});
}
void func_0880C578(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2994u);
    gt::tail_call(ctx, 0x0880C3A8u, {});
}
void func_0880DB3C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE29CCu);
    gt::tail_call(ctx, 0x0880DA5Cu, {});
}
void func_0880FBF4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE29E8u);
    gt::tail_call(ctx, 0x0880FA20u, {});
}
void func_08818C2C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2A94u);
    gt::tail_call(ctx, 0x08818A04u, {});
}
void func_0881C890(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2AC0u);
    gt::tail_call(ctx, 0x0881C3E8u, {});
}
void func_088257FC(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2B34u);
    gt::tail_call(ctx, 0x0882506Cu, {});
}
void func_0882D3D8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2B54u);
    gt::tail_call(ctx, 0x0882C2A8u, {});
}
void func_08835928(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2BA8u);
    gt::tail_call(ctx, 0x088357A0u, {});
}
void func_08836838(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2BC4u);
    gt::tail_call(ctx, 0x08836544u, {});
}
void func_08837DA4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2BF8u);
    gt::tail_call(ctx, 0x08837BECu, {});
}
void func_08839FD0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2C14u);
    gt::tail_call(ctx, 0x08839D78u, {});
}
void func_08842CAC(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2C38u);
    gt::tail_call(ctx, 0x088429A0u, {});
}
void func_08844174(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2C54u);
    gt::tail_call(ctx, 0x08843F8Cu, {});
}
void func_08845090(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2C70u);
    gt::tail_call(ctx, 0x08844EF0u, {});
}
void func_08846070(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2C8Cu);
    gt::tail_call(ctx, 0x08845F08u, {});
}
void func_0884838C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2CA8u);
    gt::tail_call(ctx, 0x08847C90u, {});
}
void func_0884CF6C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2CC4u);
    gt::tail_call(ctx, 0x0884CDB8u, {});
}
void func_0884ED38(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2CE0u);
    gt::tail_call(ctx, 0x0884E9D4u, {});
}
void func_088554CC(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2D20u);
    gt::tail_call(ctx, 0x08854EB4u, {});
}
void func_08858BD4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CE0000u;
    ctx.gpr[4] = word(rt, 0x08CE2D3Cu);
    gt::tail_call(ctx, 0x08858AC4u, {});
}
void func_08965698(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF3A4Cu);
    gt::tail_call(ctx, 0x089655B4u, {});
}
void func_0896D650(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF3A78u);
    gt::tail_call(ctx, 0x0896C088u, {});
}
void func_08974298(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF3F7Cu);
    gt::tail_call(ctx, 0x08974180u, {});
}
void func_0897596C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF3FB8u);
    gt::tail_call(ctx, 0x089757A4u, {});
}
void func_08976CC4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4028u);
    gt::tail_call(ctx, 0x08976BE4u, {});
}
void func_089771E8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4044u);
    gt::tail_call(ctx, 0x08977108u, {});
}
void func_0897A238(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4060u);
    gt::tail_call(ctx, 0x08979D50u, {});
}
void func_0897E21C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF40BCu);
    gt::tail_call(ctx, 0x0897E0ACu, {});
}
void func_0897F128(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF40E8u);
    gt::tail_call(ctx, 0x0897EBCCu, {});
}
void func_0898A0C0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF42F4u);
    gt::tail_call(ctx, 0x08989B34u, {});
}
void func_089905C0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4370u);
    gt::tail_call(ctx, 0x08990190u, {});
}
void func_0899185C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4390u);
    gt::tail_call(ctx, 0x08991794u, {});
}
void func_089922D0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF43ACu);
    gt::tail_call(ctx, 0x089921F0u, {});
}
void func_08992F5C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF43C8u);
    gt::tail_call(ctx, 0x08992E7Cu, {});
}
void func_089940B0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF43F4u);
    gt::tail_call(ctx, 0x08993FCCu, {});
}
void func_08994F84(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4468u);
    gt::tail_call(ctx, 0x08994E6Cu, {});
}
void func_08995894(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF44BCu);
    gt::tail_call(ctx, 0x08995794u, {});
}
void func_08999208(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4518u);
    gt::tail_call(ctx, 0x08998CF4u, {});
}
void func_0899A654(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF45E4u);
    gt::tail_call(ctx, 0x0899A540u, {});
}
void func_0899B490(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4648u);
    gt::tail_call(ctx, 0x0899B224u, {});
}
void func_0899C204(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF46C4u);
    gt::tail_call(ctx, 0x0899C0C4u, {});
}
void func_0899C650(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF46E0u);
    gt::tail_call(ctx, 0x0899C558u, {});
}
void func_0899E65C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF470Cu);
    gt::tail_call(ctx, 0x0899E370u, {});
}
void func_089A1CC4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF47C8u);
    gt::tail_call(ctx, 0x089A1AFCu, {});
}
void func_089A2B44(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4834u);
    gt::tail_call(ctx, 0x089A2A64u, {});
}
void func_089A4AD8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4860u);
    gt::tail_call(ctx, 0x089A4648u, {});
}
void func_089A79E8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF498Cu);
    gt::tail_call(ctx, 0x089A76A4u, {});
}
void func_089B2E88(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF49D4u);
    gt::tail_call(ctx, 0x089B25B4u, {});
}
void func_089B3CD8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4B8Cu);
    gt::tail_call(ctx, 0x089B3BB0u, {});
}
void func_089B4FB8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4BB8u);
    gt::tail_call(ctx, 0x089B4E2Cu, {});
}
void func_089B57D8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4BD4u);
    gt::tail_call(ctx, 0x089B56F8u, {});
}
void func_089B8574(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4C00u);
    gt::tail_call(ctx, 0x089B837Cu, {});
}
void func_089B9B3C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4C7Cu);
    gt::tail_call(ctx, 0x089B99E4u, {});
}
void func_089BA0A0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4CB8u);
    gt::tail_call(ctx, 0x089B9F80u, {});
}
void func_089BE7E4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4CE4u);
    gt::tail_call(ctx, 0x089BE4BCu, {});
}
void func_089C0D9C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4D74u);
    gt::tail_call(ctx, 0x089C09ACu, {});
}
void func_089C2FA0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4DA4u);
    gt::tail_call(ctx, 0x089C2D2Cu, {});
}
void func_089C38B0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4E40u);
    gt::tail_call(ctx, 0x089C37B0u, {});
}
void func_089C79E4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4E90u);
    gt::tail_call(ctx, 0x089C7710u, {});
}
void func_089C85A0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4E78u);
    gt::tail_call(ctx, 0x089C84D8u, {});
}
void func_089C8674(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4E60u);
    gt::tail_call(ctx, 0x089C85ACu, {});
}
void func_089CAF80(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4EE4u);
    gt::tail_call(ctx, 0x089CAEA0u, {});
}
void func_089D3CB0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF4F8Cu);
    gt::tail_call(ctx, 0x089D31C0u, {});
}
void func_089D4E34(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5170u);
    gt::tail_call(ctx, 0x089D4D6Cu, {});
}
void func_089D53B0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF518Cu);
    gt::tail_call(ctx, 0x089D52D0u, {});
}
void func_089D5A84(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF51A8u);
    gt::tail_call(ctx, 0x089D5970u, {});
}
void func_089D6608(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF51C4u);
    gt::tail_call(ctx, 0x089D64B8u, {});
}
void func_089D95C4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5294u);
    gt::tail_call(ctx, 0x089D9080u, {});
}
void func_089DBB5C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5330u);
    gt::tail_call(ctx, 0x089DB7D0u, {});
}
void func_089E2DA4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5474u);
    gt::tail_call(ctx, 0x089E2860u, {});
}
void func_089E94F8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF564Cu);
    gt::tail_call(ctx, 0x089E8CF4u, {});
}
void func_089ED4B4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF579Cu);
    gt::tail_call(ctx, 0x089ED3D4u, {});
}
void func_089ED9D8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF57B8u);
    gt::tail_call(ctx, 0x089ED8F8u, {});
}
void func_089EF564(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF57E4u);
    gt::tail_call(ctx, 0x089EF278u, {});
}
void func_089F1054(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF58C0u);
    gt::tail_call(ctx, 0x089F0F5Cu, {});
}
void func_089F4500(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF58ECu);
    gt::tail_call(ctx, 0x089F4360u, {});
}
void func_089F58A0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF59ACu);
    gt::tail_call(ctx, 0x089F57A8u, {});
}
void func_089F5EF4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF59C8u);
    gt::tail_call(ctx, 0x089F5DFCu, {});
}
void func_089F7534(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF59F4u);
    gt::tail_call(ctx, 0x089F7298u, {});
}
void func_089F9164(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5AB0u);
    gt::tail_call(ctx, 0x089F8F9Cu, {});
}
void func_089FC8B0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5B5Cu);
    gt::tail_call(ctx, 0x089FC7D0u, {});
}
void func_089FD2B4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5B88u);
    gt::tail_call(ctx, 0x089FD1BCu, {});
}
void func_089FDF74(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5BBCu);
    gt::tail_call(ctx, 0x089FDE5Cu, {});
}
void func_089FE114(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5BD8u);
    gt::tail_call(ctx, 0x089FE04Cu, {});
}
void func_089FEAD8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5C08u);
    gt::tail_call(ctx, 0x089FEA10u, {});
}
void func_089FEF64(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5C44u);
    gt::tail_call(ctx, 0x089FEE9Cu, {});
}
void func_08A001C8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5C70u);
    gt::tail_call(ctx, 0x08A00010u, {});
}
void func_08A03070(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5CCCu);
    gt::tail_call(ctx, 0x08A02D70u, {});
}
void func_08A03A6C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5D70u);
    gt::tail_call(ctx, 0x08A0398Cu, {});
}
void func_08A04BC4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5D8Cu);
    gt::tail_call(ctx, 0x08A04860u, {});
}
void func_08A0640C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5DC8u);
    gt::tail_call(ctx, 0x08A06244u, {});
}
void func_08A09268(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5E44u);
    gt::tail_call(ctx, 0x08A08F7Cu, {});
}
void func_08A0C054(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5FD8u);
    gt::tail_call(ctx, 0x08A0BF5Cu, {});
}
void func_08A0C418(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF5FF4u);
    gt::tail_call(ctx, 0x08A0C338u, {});
}
void func_08A0C874(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6010u);
    gt::tail_call(ctx, 0x08A0C794u, {});
}
void func_08A0CF74(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF602Cu);
    gt::tail_call(ctx, 0x08A0CDA4u, {});
}
void func_08A0DF10(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6058u);
    gt::tail_call(ctx, 0x08A0DDC0u, {});
}
void func_08A0F030(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6114u);
    gt::tail_call(ctx, 0x08A0EF38u, {});
}
void func_08A11700(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6140u);
    gt::tail_call(ctx, 0x08A11180u, {});
}
void func_08A11DFC(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF61ECu);
    gt::tail_call(ctx, 0x08A11D04u, {});
}
void func_08A124F0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF620Cu);
    gt::tail_call(ctx, 0x08A123E8u, {});
}
void func_08A14B08(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6230u);
    gt::tail_call(ctx, 0x08A14980u, {});
}
void func_08A1AA18(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF68E8u);
    gt::tail_call(ctx, 0x08A4D300u, {});
}
void func_08A1BE64(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6428u);
    gt::tail_call(ctx, 0x08A1BCC4u, {});
}
void func_08A1C6F8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6444u);
    gt::tail_call(ctx, 0x08A1C5CCu, {});
}
void func_08A1D904(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6460u);
    gt::tail_call(ctx, 0x08A1D728u, {});
}
void func_08A1EC0C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF68E8u);
    gt::tail_call(ctx, 0x08A4D2F8u, {});
}
void func_08A211B0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6484u);
    gt::tail_call(ctx, 0x08A21054u, {});
}
void func_08A21C3C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF64A0u);
    gt::tail_call(ctx, 0x08A21AF8u, {});
}
void func_08A2310C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF64BCu);
    gt::tail_call(ctx, 0x08A22E38u, {});
}
void func_08A242EC(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF64E8u);
    gt::tail_call(ctx, 0x08A24038u, {});
}
void func_08A2A5EC(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6580u);
    gt::tail_call(ctx, 0x08A2A50Cu, {});
}
void func_08A2D758(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6624u);
    gt::tail_call(ctx, 0x08A2D610u, {});
}
void func_08A2DFCC(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6648u);
    gt::tail_call(ctx, 0x08B0939Cu, {});
}
void func_08A2DFD8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6648u);
    gt::tail_call(ctx, 0x08B09448u, {});
}
void func_08A2DFE4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6648u);
    gt::tail_call(ctx, 0x08B094ACu, {});
}
void func_08A2E008(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6648u);
    gt::tail_call(ctx, 0x08B09A10u, {});
}
void func_08A2E014(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6648u);
    gt::tail_call(ctx, 0x08B09A7Cu, {});
}
void func_08A2EDD8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6640u);
    gt::tail_call(ctx, 0x08A2E8CCu, {});
}
void func_08A31CB0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6668u);
    gt::tail_call(ctx, 0x08A31B54u, {});
}
void func_08A320B8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6684u);
    gt::tail_call(ctx, 0x08A31FD8u, {});
}
void func_08A32D08(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF66A0u);
    gt::tail_call(ctx, 0x08A32BF4u, {});
}
void func_08A33FA0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF66BCu);
    gt::tail_call(ctx, 0x08A33D28u, {});
}
void func_08A34D28(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF66D8u);
    gt::tail_call(ctx, 0x08A34BACu, {});
}
void func_08A35EE0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF66F4u);
    gt::tail_call(ctx, 0x08A35C30u, {});
}
void func_08A37398(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6710u);
    gt::tail_call(ctx, 0x08A37258u, {});
}
void func_08A37AD8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF672Cu);
    gt::tail_call(ctx, 0x08A37998u, {});
}
void func_08A38A20(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6748u);
    gt::tail_call(ctx, 0x08A388ACu, {});
}
void func_08A398A4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6768u);
    gt::tail_call(ctx, 0x08A3972Cu, {});
}
void func_08A3A0E4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6784u);
    gt::tail_call(ctx, 0x08A39FA4u, {});
}
void func_08A3B8B8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF67A0u);
    gt::tail_call(ctx, 0x08A3B5CCu, {});
}
void func_08A3D388(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF67BCu);
    gt::tail_call(ctx, 0x08A3D1D0u, {});
}
void func_08A3DE10(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF67DCu);
    gt::tail_call(ctx, 0x08A3DC54u, {});
}
void func_08A40518(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF67F8u);
    gt::tail_call(ctx, 0x08A4037Cu, {});
}
void func_08A40640(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6810u);
    gt::tail_call(ctx, 0x08A40524u, {});
}
void func_08A40850(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6828u);
    gt::tail_call(ctx, 0x08A4076Cu, {});
}
void func_08A40940(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6840u);
    gt::tail_call(ctx, 0x08A4085Cu, {});
}
void func_08A42210(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6878u);
    gt::tail_call(ctx, 0x08A42028u, {});
}
void func_08A42364(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6860u);
    gt::tail_call(ctx, 0x08A4221Cu, {});
}
void func_08A443D4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6894u);
    gt::tail_call(ctx, 0x08A442DCu, {});
}
void func_08A45324(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF68B0u);
    gt::tail_call(ctx, 0x08A45188u, {});
}
void func_08A520B0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6D78u);
    gt::tail_call(ctx, 0x08A51FD0u, {});
}
void func_08A52574(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6D94u);
    gt::tail_call(ctx, 0x08A52494u, {});
}
void func_08A52D30(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6DB0u);
    gt::tail_call(ctx, 0x08A52C1Cu, {});
}
void func_08A53EA4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6DCCu);
    gt::tail_call(ctx, 0x08A53D4Cu, {});
}
void func_08A5586C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6DE8u);
    gt::tail_call(ctx, 0x08A55774u, {});
}
void func_08A55C98(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6E04u);
    gt::tail_call(ctx, 0x08A55BB8u, {});
}
void func_08A582C4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6E24u);
    gt::tail_call(ctx, 0x08A58118u, {});
}
void func_08A58DE0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6E40u);
    gt::tail_call(ctx, 0x08A58CE8u, {});
}
void func_08A59588(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6E60u);
    gt::tail_call(ctx, 0x08A594A8u, {});
}
void func_08A59A4C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6E7Cu);
    gt::tail_call(ctx, 0x08A5996Cu, {});
}
void func_08A59F14(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6E98u);
    gt::tail_call(ctx, 0x08A59E34u, {});
}
void func_08A5A3DC(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CF0000u;
    ctx.gpr[4] = word(rt, 0x08CF6EB4u);
    gt::tail_call(ctx, 0x08A5A2FCu, {});
}
void func_08A5D184(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF17Cu);
    gt::tail_call(ctx, 0x08A5D0BCu, {});
}
void func_08A5F244(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF19Cu);
    gt::tail_call(ctx, 0x08A5F0A4u, {});
}
void func_08A60A84(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF1B8u);
    gt::tail_call(ctx, 0x08A608E4u, {});
}
void func_08A61438(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF1D4u);
    gt::tail_call(ctx, 0x08A61310u, {});
}
void func_08A62170(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF1F4u);
    gt::tail_call(ctx, 0x08A62010u, {});
}
void func_08A69330(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF304u);
    gt::tail_call(ctx, 0x08A69208u, {});
}
void func_08A6AB5C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF320u);
    gt::tail_call(ctx, 0x08A6A94Cu, {});
}
void func_08A6B154(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF33Cu);
    gt::tail_call(ctx, 0x08A6B044u, {});
}
void func_08A6F4CC(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF360u);
    gt::tail_call(ctx, 0x08A6F010u, {});
}
void func_08A70934(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF37Cu);
    gt::tail_call(ctx, 0x08A70820u, {});
}
void func_08A719A0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF398u);
    gt::tail_call(ctx, 0x08A71844u, {});
}
void func_08A724A8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF3B4u);
    gt::tail_call(ctx, 0x08A72364u, {});
}
void func_08A742EC(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF3D8u);
    gt::tail_call(ctx, 0x08A7414Cu, {});
}
void func_08A7AD80(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF40Cu);
    gt::tail_call(ctx, 0x08A7A614u, {});
}
void func_08A7B420(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF428u);
    gt::tail_call(ctx, 0x08A7B358u, {});
}
void func_08A7F134(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF448u);
    gt::tail_call(ctx, 0x08A7EF54u, {});
}
void func_08A80EC4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF490u);
    gt::tail_call(ctx, 0x08A80D88u, {});
}
void func_08A82588(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF4ACu);
    gt::tail_call(ctx, 0x08A823E4u, {});
}
void func_08A84394(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF4C8u);
    gt::tail_call(ctx, 0x08A841F4u, {});
}
void func_08A84C80(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF4E4u);
    gt::tail_call(ctx, 0x08A84B28u, {});
}
void func_08A84ED4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF500u);
    gt::tail_call(ctx, 0x08A84DF0u, {});
}
void func_08A86AB0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF51Cu);
    gt::tail_call(ctx, 0x08A86910u, {});
}
void func_08A87678(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF53Cu);
    gt::tail_call(ctx, 0x08A87558u, {});
}
void func_08A88B74(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF558u);
    gt::tail_call(ctx, 0x08A889E4u, {});
}
void func_08A89744(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF574u);
    gt::tail_call(ctx, 0x08A8964Cu, {});
}
void func_08A89C90(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF590u);
    gt::tail_call(ctx, 0x08A89B78u, {});
}
void func_08A8A7E8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF5ACu);
    gt::tail_call(ctx, 0x08A8A720u, {});
}
void func_08A8BEF4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF5C8u);
    gt::tail_call(ctx, 0x08A8BD64u, {});
}
void func_08A8E634(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF5E4u);
    gt::tail_call(ctx, 0x08A8E554u, {});
}
void func_08A907C0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF600u);
    gt::tail_call(ctx, 0x08A906F8u, {});
}
void func_08A92F54(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF628u);
    gt::tail_call(ctx, 0x08A92DF8u, {});
}
void func_08A94448(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF648u);
    gt::tail_call(ctx, 0x08A94338u, {});
}
void func_08A95A1C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF664u);
    gt::tail_call(ctx, 0x08A957C4u, {});
}
void func_08A97060(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF680u);
    gt::tail_call(ctx, 0x08A96EC0u, {});
}
void func_08A98188(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF6A4u);
    gt::tail_call(ctx, 0x08A97FF8u, {});
}
void func_08A9B73C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF6C4u);
    gt::tail_call(ctx, 0x08A9B404u, {});
}
void func_08A9B8D0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF6E0u);
    gt::tail_call(ctx, 0x08A9B808u, {});
}
void func_08AABEF4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF834u);
    gt::tail_call(ctx, 0x08AABE14u, {});
}
void func_08AAC3BC(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF850u);
    gt::tail_call(ctx, 0x08AAC2DCu, {});
}
void func_08AAC888(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF86Cu);
    gt::tail_call(ctx, 0x08AAC7A8u, {});
}
void func_08AAFB68(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF898u);
    gt::tail_call(ctx, 0x08AAF9C8u, {});
}
void func_08AB11CC(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF8B4u);
    gt::tail_call(ctx, 0x08AB102Cu, {});
}
void func_08AB2978(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF8D0u);
    gt::tail_call(ctx, 0x08AB27D8u, {});
}
void func_08AB315C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF8ECu);
    gt::tail_call(ctx, 0x08AB3034u, {});
}
void func_08AB43A8(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF90Cu);
    gt::tail_call(ctx, 0x08AB4248u, {});
}
void func_08AB4FE0(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF928u);
    gt::tail_call(ctx, 0x08AB4EE8u, {});
}
void func_08AB5E44(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF948u);
    gt::tail_call(ctx, 0x08AB5B2Cu, {});
}
void func_08AB6958(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08D00000u;
    ctx.gpr[4] = word(rt, 0x08CFF964u);
    gt::tail_call(ctx, 0x08AB6654u, {});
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

// Passes on with a global address as the fifth argument.
void func_0883627C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[8] = 0x08CF1B30u;
    gt::tail_call(ctx, 0x08836124u, {});
}
// func_0883627C with other constants:
void func_08836288(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[8] = 0x08CF1B4Cu;
    gt::tail_call(ctx, 0x08836124u, {});
}
void func_08836294(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[8] = 0x08CF1B68u;
    gt::tail_call(ctx, 0x08836124u, {});
}
void func_088362A0(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[8] = 0x08CF1B84u;
    gt::tail_call(ctx, 0x08836124u, {});
}
void func_08836514(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[8] = 0x08CF1B30u;
    gt::tail_call(ctx, 0x088362ACu, {});
}
void func_08836520(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[8] = 0x08CF1B4Cu;
    gt::tail_call(ctx, 0x088362ACu, {});
}
void func_0883652C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[8] = 0x08CF1B68u;
    gt::tail_call(ctx, 0x088362ACu, {});
}
void func_08836538(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[8] = 0x08CF1B84u;
    gt::tail_call(ctx, 0x088362ACu, {});
}
void func_08837114(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[8] = 0x08CF1B30u;
    gt::tail_call(ctx, 0x08836FD4u, {});
}
void func_08837120(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[8] = 0x08CF1B68u;
    gt::tail_call(ctx, 0x08836FD4u, {});
}

// Passes on two members of the object.
void func_0885F430(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[6] = ctx.gpr[4] + 0x4508u;
    ctx.gpr[4] += 0x4518u;
    gt::tail_call(ctx, 0x0890F1C0u, {});
}

// Passes on with the flags (1, 0).
void func_08876B50(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[6] = 0x1u;
    ctx.gpr[7] = 0x0u;
    gt::tail_call(ctx, 0x08876188u, {});
}

// Passes on with the flags (0, 1).
void func_08876B68(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[6] = 0x0u;
    ctx.gpr[7] = 0x1u;
    gt::tail_call(ctx, 0x08876188u, {});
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

// Passes on the member at +4, with the fifth argument cut to a byte.
void func_0889E24C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] += 0x4u;
    ctx.gpr[8] &= 0xFFu;
    gt::tail_call(ctx, 0x0889E01Cu, {});
}

// Passes on the object at +0x54.
void func_088A1940(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[4] = word(rt, ctx.gpr[4] + 0x54u);
    ctx.gpr[5] = ctx.gpr[6];
    gt::tail_call(ctx, 0x0894DAD0u, {});
}

// Passes on the object at +0x3C.
void func_088A26D4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[4] = word(rt, ctx.gpr[4] + 0x3Cu);
    ctx.gpr[6] = 0x0u;
    gt::tail_call(ctx, 0x088A258Cu, {});
}

// Stores the value at +0x2FC and passes on the member at +8.
void func_088A41E8(Runtime &rt, AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x2FCu, ctx.gpr[5]);
    ctx.gpr[4] += 0x8u;
    gt::tail_call(ctx, 0x088A599Cu, {});
}

// Passes on the member at +0xC.
void func_0890013C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] += 0xCu;
    ctx.gpr[6] = 0x0u;
    gt::tail_call(ctx, 0x089000C4u, {});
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

// Passes on with the third and fourth arguments moved down one.
void func_089A890C(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[5] = ctx.gpr[6];
    ctx.gpr[6] = ctx.gpr[7];
    gt::tail_call(ctx, 0x08978080u, {});
}

// Passes on the member at +0x240.
void func_08A12C28(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] += 0x240u;
    ctx.gpr[5] = 0x0u;
    gt::tail_call(ctx, 0x08ACCC80u, {});
}
// func_08A12C28 with other constants:
void func_08A12C34(Runtime &, AllegrexContext &ctx) {
    ctx.gpr[4] += 0x240u;
    ctx.gpr[5] = 0x0u;
    gt::tail_call(ctx, 0x08ACCC8Cu, {});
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

// Passes on the object the second argument holds, with a byte.
void func_08AC9630(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[4] = word(rt, ctx.gpr[5] + 0x4u);
    ctx.gpr[5] = ctx.gpr[6] & 0xFFu;
    gt::tail_call(ctx, 0x08AD5658u, {});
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

// Stores the third argument through the fifth and answers 3.
void func_08B6467C(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x3u;
    put(rt, ctx.gpr[8], ctx.gpr[6]);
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

SHAPE1(0x088612B8u, func_088612B8, Word);
SHAPE1(0x088CD2F4u, func_088CD2F4, Word);
SHAPE1(0x0892A924u, func_0892A924, Word);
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
SHAPE1(0x08804560u, func_08804560, Word);
SHAPE1(0x08804610u, func_08804610, Word);
SHAPE1(0x08804BF4u, func_08804BF4, Word);
SHAPE1(0x08804E34u, func_08804E34, Word);
SHAPE1(0x08804F88u, func_08804F88, Word);
SHAPE1(0x08804FDCu, func_08804FDC, Word);
SHAPE1(0x08805028u, func_08805028, Word);
SHAPE1(0x08805078u, func_08805078, Word);
SHAPE1(0x0880516Cu, func_0880516C, Word);
SHAPE1(0x08805220u, func_08805220, Word);
SHAPE1(0x088053BCu, func_088053BC, Word);
SHAPE1(0x0880542Cu, func_0880542C, Word);
SHAPE1(0x08805560u, func_08805560, Word);
SHAPE1(0x088085ACu, func_088085AC, Word);
SHAPE1(0x08809B80u, func_08809B80, Word);
SHAPE1(0x0880A600u, func_0880A600, Word);
SHAPE1(0x0880AB08u, func_0880AB08, Word);
SHAPE1(0x0880B714u, func_0880B714, Word);
SHAPE1(0x0880D738u, func_0880D738, Word);
SHAPE1(0x0880DE34u, func_0880DE34, Word);
SHAPE1(0x08817AFCu, func_08817AFC, Word);
SHAPE1(0x0881B0CCu, func_0881B0CC, Word);
SHAPE1(0x08820A3Cu, func_08820A3C, Word);
SHAPE1(0x08824768u, func_08824768, Word);
SHAPE1(0x08829440u, func_08829440, Word);
SHAPE1(0x0883520Cu, func_0883520C, Word);
SHAPE1(0x08835A94u, func_08835A94, Word);
SHAPE1(0x08837568u, func_08837568, Word);
SHAPE1(0x08838E1Cu, func_08838E1C, Word);
SHAPE1(0x088417D4u, func_088417D4, Word);
SHAPE1(0x08843464u, func_08843464, Word);
SHAPE1(0x0884469Cu, func_0884469C, Word);
SHAPE1(0x088457F0u, func_088457F0, Word);
SHAPE1(0x08846EBCu, func_08846EBC, Word);
SHAPE1(0x0884C724u, func_0884C724, Word);
SHAPE1(0x0884D43Cu, func_0884D43C, Word);
SHAPE1(0x088546E4u, func_088546E4, Word);
SHAPE1(0x08858758u, func_08858758, Word);
SHAPE1(0x0885E3E4u, func_0885E3E4, Word);
SHAPE1(0x088664F8u, func_088664F8, Word);
SHAPE1(0x08866A84u, func_08866A84, Word);
SHAPE1(0x0886B7D0u, func_0886B7D0, Word);
SHAPE1(0x0887BE58u, func_0887BE58, Word);
SHAPE1(0x0887CC28u, func_0887CC28, Word);
SHAPE1(0x08899E28u, func_08899E28, Word);
SHAPE1(0x088B3D14u, func_088B3D14, Word);
SHAPE1(0x088B5528u, func_088B5528, Word);
SHAPE1(0x088BA418u, func_088BA418, Word);
SHAPE1(0x088C36D8u, func_088C36D8, Word);
SHAPE1(0x088C49E4u, func_088C49E4, Word);
SHAPE1(0x088C7D44u, func_088C7D44, Word);
SHAPE1(0x088C98E4u, func_088C98E4, Word);
SHAPE1(0x088CBE60u, func_088CBE60, Word);
SHAPE1(0x088F085Cu, func_088F085C, Word);
SHAPE1(0x088F2A3Cu, func_088F2A3C, Word);
SHAPE1(0x088F4154u, func_088F4154, Word);
SHAPE1(0x088F9570u, func_088F9570, Word);
SHAPE1(0x088FBF4Cu, func_088FBF4C, Word);
SHAPE1(0x089005A4u, func_089005A4, Word);
SHAPE1(0x089062F8u, func_089062F8, Word);
SHAPE1(0x08906730u, func_08906730, Word);
SHAPE1(0x0890B20Cu, func_0890B20C, Word);
SHAPE1(0x0890B554u, func_0890B554, Word);
SHAPE1(0x0890E7D0u, func_0890E7D0, Word);
SHAPE1(0x08911538u, func_08911538, Word);
SHAPE1(0x089162E4u, func_089162E4, Word);
SHAPE1(0x0891E04Cu, func_0891E04C, Word);
SHAPE1(0x089219DCu, func_089219DC, Word);
SHAPE1(0x0892647Cu, func_0892647C, Word);
SHAPE1(0x08929C44u, func_08929C44, Word);
SHAPE1(0x08929FC0u, func_08929FC0, Word);
SHAPE1(0x0892C9E4u, func_0892C9E4, Word);
SHAPE1(0x08944AA0u, func_08944AA0, Word);
SHAPE1(0x0895F14Cu, func_0895F14C, Word);
SHAPE1(0x08964148u, func_08964148, Word);
SHAPE1(0x089655A8u, func_089655A8, Word);
SHAPE1(0x0896852Cu, func_0896852C, Word);
SHAPE1(0x08973D20u, func_08973D20, Word);
SHAPE1(0x0897454Cu, func_0897454C, Word);
SHAPE1(0x089768C0u, func_089768C0, Word);
SHAPE1(0x08976DE4u, func_08976DE4, Word);
SHAPE1(0x08977754u, func_08977754, Word);
SHAPE1(0x0897D5C4u, func_0897D5C4, Word);
SHAPE1(0x0897D864u, func_0897D864, Word);
SHAPE1(0x0897E68Cu, func_0897E68C, Word);
SHAPE1(0x08983A0Cu, func_08983A0C, Word);
SHAPE1(0x08989258u, func_08989258, Word);
SHAPE1(0x0898DB4Cu, func_0898DB4C, Word);
SHAPE1(0x08991738u, func_08991738, Word);
SHAPE1(0x08991C28u, func_08991C28, Word);
SHAPE1(0x089926DCu, func_089926DC, Word);
SHAPE1(0x08993468u, func_08993468, Word);
SHAPE1(0x0899455Cu, func_0899455C, Word);
SHAPE1(0x089952B0u, func_089952B0, Word);
SHAPE1(0x0899619Cu, func_0899619C, Word);
SHAPE1(0x08999880u, func_08999880, Word);
SHAPE1(0x0899AC90u, func_0899AC90, Word);
SHAPE1(0x0899B940u, func_0899B940, Word);
SHAPE1(0x0899C2A4u, func_0899C2A4, Word);
SHAPE1(0x0899D8B8u, func_0899D8B8, Word);
SHAPE1(0x089A0974u, func_089A0974, Word);
SHAPE1(0x089A26A0u, func_089A26A0, Word);
SHAPE1(0x089A2FB4u, func_089A2FB4, Word);
SHAPE1(0x089A6A1Cu, func_089A6A1C, Word);
SHAPE1(0x089A92F4u, func_089A92F4, Word);
SHAPE1(0x089B367Cu, func_089B367C, Word);
SHAPE1(0x089B4890u, func_089B4890, Word);
SHAPE1(0x089B5134u, func_089B5134, Word);
SHAPE1(0x089B5B30u, func_089B5B30, Word);
SHAPE1(0x089B88E8u, func_089B88E8, Word);
SHAPE1(0x089B94A0u, func_089B94A0, Word);
SHAPE1(0x089B9F74u, func_089B9F74, Word);
SHAPE1(0x089BA91Cu, func_089BA91C, Word);
SHAPE1(0x089BEA08u, func_089BEA08, Word);
SHAPE1(0x089C19DCu, func_089C19DC, Word);
SHAPE1(0x089C37A4u, func_089C37A4, Word);
SHAPE1(0x089C4DC0u, func_089C4DC0, Word);
SHAPE1(0x089CA940u, func_089CA940, Word);
SHAPE1(0x089CBFBCu, func_089CBFBC, Word);
SHAPE1(0x089CD048u, func_089CD048, Word);
SHAPE1(0x089D4D60u, func_089D4D60, Word);
SHAPE1(0x089D510Cu, func_089D510C, Word);
SHAPE1(0x089D556Cu, func_089D556C, Word);
SHAPE1(0x089D5C84u, func_089D5C84, Word);
SHAPE1(0x089D7524u, func_089D7524, Word);
SHAPE1(0x089D86DCu, func_089D86DC, Word);
SHAPE1(0x089DAD84u, func_089DAD84, Word);
SHAPE1(0x089E0074u, func_089E0074, Word);
SHAPE1(0x089E5554u, func_089E5554, Word);
SHAPE1(0x089ED0B0u, func_089ED0B0, Word);
SHAPE1(0x089ED5D4u, func_089ED5D4, Word);
SHAPE1(0x089EDEC4u, func_089EDEC4, Word);
SHAPE1(0x089F0C84u, func_089F0C84, Word);
SHAPE1(0x089F1AE0u, func_089F1AE0, Word);
SHAPE1(0x089F54FCu, func_089F54FC, Word);
SHAPE1(0x089F5B50u, func_089F5B50, Word);
SHAPE1(0x089F65E4u, func_089F65E4, Word);
SHAPE1(0x089F7B08u, func_089F7B08, Word);
SHAPE1(0x089FC4ACu, func_089FC4AC, Word);
SHAPE1(0x089FCA04u, func_089FCA04, Word);
SHAPE1(0x089FDA38u, func_089FDA38, Word);
SHAPE1(0x089FE040u, func_089FE040, Word);
SHAPE1(0x089FE710u, func_089FE710, Word);
SHAPE1(0x089FEE90u, func_089FEE90, Word);
SHAPE1(0x089FF388u, func_089FF388, Word);
SHAPE1(0x08A00844u, func_08A00844, Word);
SHAPE1(0x08A03668u, func_08A03668, Word);
SHAPE1(0x08A03B58u, func_08A03B58, Word);
SHAPE1(0x08A04E78u, func_08A04E78, Word);
SHAPE1(0x08A073D4u, func_08A073D4, Word);
SHAPE1(0x08A0BB2Cu, func_08A0BB2C, Word);
SHAPE1(0x08A0C174u, func_08A0C174, Word);
SHAPE1(0x08A0C5D0u, func_08A0C5D0, Word);
SHAPE1(0x08A0C9E0u, func_08A0C9E0, Word);
SHAPE1(0x08A0D4A4u, func_08A0D4A4, Word);
SHAPE1(0x08A0EA30u, func_08A0EA30, Word);
SHAPE1(0x08A0F7E8u, func_08A0F7E8, Word);
SHAPE1(0x08A11800u, func_08A11800, Word);
SHAPE1(0x08A11FF4u, func_08A11FF4, Word);
SHAPE1(0x08A142ACu, func_08A142AC, Word);
SHAPE1(0x08A175A8u, func_08A175A8, Word);
SHAPE1(0x08A19A90u, func_08A19A90, Word);
SHAPE1(0x08A1B424u, func_08A1B424, Word);
SHAPE1(0x08A1C1D4u, func_08A1C1D4, Word);
SHAPE1(0x08A1CDB0u, func_08A1CDB0, Word);
SHAPE1(0x08A20B34u, func_08A20B34, Word);
SHAPE1(0x08A21684u, func_08A21684, Word);
SHAPE1(0x08A21F78u, func_08A21F78, Word);
SHAPE1(0x08A23A10u, func_08A23A10, Word);
SHAPE1(0x08A26E80u, func_08A26E80, Word);
SHAPE1(0x08A29718u, func_08A29718, Word);
SHAPE1(0x08A2A20Cu, func_08A2A20C, Word);
SHAPE1(0x08A2D1ACu, func_08A2D1AC, Word);
SHAPE1(0x08A2E07Cu, func_08A2E07C, Word);
SHAPE1(0x08A31684u, func_08A31684, Word);
SHAPE1(0x08A31DB8u, func_08A31DB8, Word);
SHAPE1(0x08A32454u, func_08A32454, Word);
SHAPE1(0x08A332C4u, func_08A332C4, Word);
SHAPE1(0x08A34198u, func_08A34198, Word);
SHAPE1(0x08A34EFCu, func_08A34EFC, Word);
SHAPE1(0x08A36E38u, func_08A36E38, Word);
SHAPE1(0x08A376A4u, func_08A376A4, Word);
SHAPE1(0x08A37E84u, func_08A37E84, Word);
SHAPE1(0x08A38D1Cu, func_08A38D1C, Word);
SHAPE1(0x08A399ACu, func_08A399AC, Word);
SHAPE1(0x08A3A88Cu, func_08A3A88C, Word);
SHAPE1(0x08A3CC34u, func_08A3CC34, Word);
SHAPE1(0x08A3D7D8u, func_08A3D7D8, Word);
SHAPE1(0x08A3EF04u, func_08A3EF04, Word);
SHAPE1(0x08A40BECu, func_08A40BEC, Word);
SHAPE1(0x08A43D84u, func_08A43D84, Word);
SHAPE1(0x08A44704u, func_08A44704, Word);
SHAPE1(0x08A4D414u, func_08A4D414, Word);
SHAPE1(0x08A50FB4u, func_08A50FB4, Word);
SHAPE1(0x08A51D1Cu, func_08A51D1C, Word);
SHAPE1(0x08A521ECu, func_08A521EC, Word);
SHAPE1(0x08A528B8u, func_08A528B8, Word);
SHAPE1(0x08A53128u, func_08A53128, Word);
SHAPE1(0x08A551D4u, func_08A551D4, Word);
SHAPE1(0x08A5590Cu, func_08A5590C, Word);
SHAPE1(0x08A56230u, func_08A56230, Word);
SHAPE1(0x08A589C4u, func_08A589C4, Word);
SHAPE1(0x08A591F4u, func_08A591F4, Word);
SHAPE1(0x08A596C4u, func_08A596C4, Word);
SHAPE1(0x08A59B88u, func_08A59B88, Word);
SHAPE1(0x08A5A050u, func_08A5A050, Word);
SHAPE1(0x08A5A538u, func_08A5A538, Word);
SHAPE1(0x08A5B8E0u, func_08A5B8E0, Word);
SHAPE1(0x08A5CB1Cu, func_08A5CB1C, Word);
SHAPE1(0x08A5D0B0u, func_08A5D0B0, Word);
SHAPE1(0x08A5DBC4u, func_08A5DBC4, Word);
SHAPE1(0x08A5F780u, func_08A5F780, Word);
SHAPE1(0x08A60C4Cu, func_08A60C4C, Word);
SHAPE1(0x08A61A78u, func_08A61A78, Word);
SHAPE1(0x08A68DF4u, func_08A68DF4, Word);
SHAPE1(0x08A695F0u, func_08A695F0, Word);
SHAPE1(0x08A6AD4Cu, func_08A6AD4C, Word);
SHAPE1(0x08A6C334u, func_08A6C334, Word);
SHAPE1(0x08A7024Cu, func_08A7024C, Word);
SHAPE1(0x08A70CD8u, func_08A70CD8, Word);
SHAPE1(0x08A71CECu, func_08A71CEC, Word);
SHAPE1(0x08A73040u, func_08A73040, Word);
SHAPE1(0x08A76FE4u, func_08A76FE4, Word);
SHAPE1(0x08A7AE3Cu, func_08A7AE3C, Word);
SHAPE1(0x08A7BD98u, func_08A7BD98, Word);
SHAPE1(0x08A8045Cu, func_08A8045C, Word);
SHAPE1(0x08A80F78u, func_08A80F78, Word);
SHAPE1(0x08A82E3Cu, func_08A82E3C, Word);
SHAPE1(0x08A84560u, func_08A84560, Word);
SHAPE1(0x08A84DE4u, func_08A84DE4, Word);
SHAPE1(0x08A85810u, func_08A85810, Word);
SHAPE1(0x08A86E14u, func_08A86E14, Word);
SHAPE1(0x08A87B44u, func_08A87B44, Word);
SHAPE1(0x08A88E40u, func_08A88E40, Word);
SHAPE1(0x08A8995Cu, func_08A8995C, Word);
SHAPE1(0x08A8A208u, func_08A8A208, Word);
SHAPE1(0x08A8ACE0u, func_08A8ACE0, Word);
SHAPE1(0x08A8C060u, func_08A8C060, Word);
SHAPE1(0x08A903F0u, func_08A903F0, Word);
SHAPE1(0x08A92230u, func_08A92230, Word);
SHAPE1(0x08A936F8u, func_08A936F8, Word);
SHAPE1(0x08A94B18u, func_08A94B18, Word);
SHAPE1(0x08A95DB4u, func_08A95DB4, Word);
SHAPE1(0x08A976D4u, func_08A976D4, Word);
SHAPE1(0x08A983C4u, func_08A983C4, Word);
SHAPE1(0x08A9B7FCu, func_08A9B7FC, Word);
SHAPE1(0x08AA8F10u, func_08AA8F10, Word);
SHAPE1(0x08AABB68u, func_08AABB68, Word);
SHAPE1(0x08AAC030u, func_08AAC030, Word);
SHAPE1(0x08AAC4F8u, func_08AAC4F8, Word);
SHAPE1(0x08AAF55Cu, func_08AAF55C, Word);
SHAPE1(0x08AAFF20u, func_08AAFF20, Word);
SHAPE1(0x08AB16A4u, func_08AB16A4, Word);
SHAPE1(0x08AB2C5Cu, func_08AB2C5C, Word);
SHAPE1(0x08AB3DE4u, func_08AB3DE4, Word);
SHAPE1(0x08AB4BC8u, func_08AB4BC8, Word);
SHAPE1(0x08AB55A8u, func_08AB55A8, Word);
SHAPE1(0x08AB6038u, func_08AB6038, Word);
SHAPE1(0x08AB9E24u, func_08AB9E24, Word);
SHAPE1(0x08ABA258u, func_08ABA258, Word);
SHAPE1(0x08ABA744u, func_08ABA744, Word);
SHAPE1(0x08ABB5E4u, func_08ABB5E4, Word);
SHAPE1(0x08ABD70Cu, func_08ABD70C, Word);
SHAPE1(0x08ABDFF0u, func_08ABDFF0, Word);
SHAPE1(0x08AC0B08u, func_08AC0B08, Word);
SHAPE1(0x08AC476Cu, func_08AC476C, Word);
SHAPE1(0x08AC6D20u, func_08AC6D20, Word);
SHAPE1(0x08AC8A40u, func_08AC8A40, Word);
SHAPE1(0x08AC8F5Cu, func_08AC8F5C, Word);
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
SHAPE1(0x08808E54u, func_08808E54, Word);
SHAPE1(0x08A2E020u, func_08A2E020, Word);
SHAPE1(0x08ABD180u, func_08ABD180, Word);
SHAPE1(0x08ABD18Cu, func_08ABD18C, Word);
SHAPE1(0x08B785B0u, func_08B785B0, Word);
SHAPE1(0x0880A240u, func_0880A240, Word);
SHAPE1(0x0880AA04u, func_0880AA04, Word);
SHAPE1(0x0880B0ECu, func_0880B0EC, Word);
SHAPE1(0x0880C578u, func_0880C578, Word);
SHAPE1(0x0880DB3Cu, func_0880DB3C, Word);
SHAPE1(0x0880FBF4u, func_0880FBF4, Word);
SHAPE1(0x08818C2Cu, func_08818C2C, Word);
SHAPE1(0x0881C890u, func_0881C890, Word);
SHAPE1(0x088257FCu, func_088257FC, Word);
SHAPE1(0x0882D3D8u, func_0882D3D8, Word);
SHAPE1(0x08835928u, func_08835928, Word);
SHAPE1(0x08836838u, func_08836838, Word);
SHAPE1(0x08837DA4u, func_08837DA4, Word);
SHAPE1(0x08839FD0u, func_08839FD0, Word);
SHAPE1(0x08842CACu, func_08842CAC, Word);
SHAPE1(0x08844174u, func_08844174, Word);
SHAPE1(0x08845090u, func_08845090, Word);
SHAPE1(0x08846070u, func_08846070, Word);
SHAPE1(0x0884838Cu, func_0884838C, Word);
SHAPE1(0x0884CF6Cu, func_0884CF6C, Word);
SHAPE1(0x0884ED38u, func_0884ED38, Word);
SHAPE1(0x088554CCu, func_088554CC, Word);
SHAPE1(0x08858BD4u, func_08858BD4, Word);
SHAPE1(0x08965698u, func_08965698, Word);
SHAPE1(0x0896D650u, func_0896D650, Word);
SHAPE1(0x08974298u, func_08974298, Word);
SHAPE1(0x0897596Cu, func_0897596C, Word);
SHAPE1(0x08976CC4u, func_08976CC4, Word);
SHAPE1(0x089771E8u, func_089771E8, Word);
SHAPE1(0x0897A238u, func_0897A238, Word);
SHAPE1(0x0897E21Cu, func_0897E21C, Word);
SHAPE1(0x0897F128u, func_0897F128, Word);
SHAPE1(0x0898A0C0u, func_0898A0C0, Word);
SHAPE1(0x089905C0u, func_089905C0, Word);
SHAPE1(0x0899185Cu, func_0899185C, Word);
SHAPE1(0x089922D0u, func_089922D0, Word);
SHAPE1(0x08992F5Cu, func_08992F5C, Word);
SHAPE1(0x089940B0u, func_089940B0, Word);
SHAPE1(0x08994F84u, func_08994F84, Word);
SHAPE1(0x08995894u, func_08995894, Word);
SHAPE1(0x08999208u, func_08999208, Word);
SHAPE1(0x0899A654u, func_0899A654, Word);
SHAPE1(0x0899B490u, func_0899B490, Word);
SHAPE1(0x0899C204u, func_0899C204, Word);
SHAPE1(0x0899C650u, func_0899C650, Word);
SHAPE1(0x0899E65Cu, func_0899E65C, Word);
SHAPE1(0x089A1CC4u, func_089A1CC4, Word);
SHAPE1(0x089A2B44u, func_089A2B44, Word);
SHAPE1(0x089A4AD8u, func_089A4AD8, Word);
SHAPE1(0x089A79E8u, func_089A79E8, Word);
SHAPE1(0x089B2E88u, func_089B2E88, Word);
SHAPE1(0x089B3CD8u, func_089B3CD8, Word);
SHAPE1(0x089B4FB8u, func_089B4FB8, Word);
SHAPE1(0x089B57D8u, func_089B57D8, Word);
SHAPE1(0x089B8574u, func_089B8574, Word);
SHAPE1(0x089B9B3Cu, func_089B9B3C, Word);
SHAPE1(0x089BA0A0u, func_089BA0A0, Word);
SHAPE1(0x089BE7E4u, func_089BE7E4, Word);
SHAPE1(0x089C0D9Cu, func_089C0D9C, Word);
SHAPE1(0x089C2FA0u, func_089C2FA0, Word);
SHAPE1(0x089C38B0u, func_089C38B0, Word);
SHAPE1(0x089C79E4u, func_089C79E4, Word);
SHAPE1(0x089C85A0u, func_089C85A0, Word);
SHAPE1(0x089C8674u, func_089C8674, Word);
SHAPE1(0x089CAF80u, func_089CAF80, Word);
SHAPE1(0x089D3CB0u, func_089D3CB0, Word);
SHAPE1(0x089D4E34u, func_089D4E34, Word);
SHAPE1(0x089D53B0u, func_089D53B0, Word);
SHAPE1(0x089D5A84u, func_089D5A84, Word);
SHAPE1(0x089D6608u, func_089D6608, Word);
SHAPE1(0x089D95C4u, func_089D95C4, Word);
SHAPE1(0x089DBB5Cu, func_089DBB5C, Word);
SHAPE1(0x089E2DA4u, func_089E2DA4, Word);
SHAPE1(0x089E94F8u, func_089E94F8, Word);
SHAPE1(0x089ED4B4u, func_089ED4B4, Word);
SHAPE1(0x089ED9D8u, func_089ED9D8, Word);
SHAPE1(0x089EF564u, func_089EF564, Word);
SHAPE1(0x089F1054u, func_089F1054, Word);
SHAPE1(0x089F4500u, func_089F4500, Word);
SHAPE1(0x089F58A0u, func_089F58A0, Word);
SHAPE1(0x089F5EF4u, func_089F5EF4, Word);
SHAPE1(0x089F7534u, func_089F7534, Word);
SHAPE1(0x089F9164u, func_089F9164, Word);
SHAPE1(0x089FC8B0u, func_089FC8B0, Word);
SHAPE1(0x089FD2B4u, func_089FD2B4, Word);
SHAPE1(0x089FDF74u, func_089FDF74, Word);
SHAPE1(0x089FE114u, func_089FE114, Word);
SHAPE1(0x089FEAD8u, func_089FEAD8, Word);
SHAPE1(0x089FEF64u, func_089FEF64, Word);
SHAPE1(0x08A001C8u, func_08A001C8, Word);
SHAPE1(0x08A03070u, func_08A03070, Word);
SHAPE1(0x08A03A6Cu, func_08A03A6C, Word);
SHAPE1(0x08A04BC4u, func_08A04BC4, Word);
SHAPE1(0x08A0640Cu, func_08A0640C, Word);
SHAPE1(0x08A09268u, func_08A09268, Word);
SHAPE1(0x08A0C054u, func_08A0C054, Word);
SHAPE1(0x08A0C418u, func_08A0C418, Word);
SHAPE1(0x08A0C874u, func_08A0C874, Word);
SHAPE1(0x08A0CF74u, func_08A0CF74, Word);
SHAPE1(0x08A0DF10u, func_08A0DF10, Word);
SHAPE1(0x08A0F030u, func_08A0F030, Word);
SHAPE1(0x08A11700u, func_08A11700, Word);
SHAPE1(0x08A11DFCu, func_08A11DFC, Word);
SHAPE1(0x08A124F0u, func_08A124F0, Word);
SHAPE1(0x08A14B08u, func_08A14B08, Word);
SHAPE1(0x08A1AA18u, func_08A1AA18, Word);
SHAPE1(0x08A1BE64u, func_08A1BE64, Word);
SHAPE1(0x08A1C6F8u, func_08A1C6F8, Word);
SHAPE1(0x08A1D904u, func_08A1D904, Word);
SHAPE1(0x08A1EC0Cu, func_08A1EC0C, Word);
SHAPE1(0x08A211B0u, func_08A211B0, Word);
SHAPE1(0x08A21C3Cu, func_08A21C3C, Word);
SHAPE1(0x08A2310Cu, func_08A2310C, Word);
SHAPE1(0x08A242ECu, func_08A242EC, Word);
SHAPE1(0x08A2A5ECu, func_08A2A5EC, Word);
SHAPE1(0x08A2D758u, func_08A2D758, Word);
SHAPE1(0x08A2DFCCu, func_08A2DFCC, Word);
SHAPE1(0x08A2DFD8u, func_08A2DFD8, Word);
SHAPE1(0x08A2DFE4u, func_08A2DFE4, Word);
SHAPE1(0x08A2E008u, func_08A2E008, Word);
SHAPE1(0x08A2E014u, func_08A2E014, Word);
SHAPE1(0x08A2EDD8u, func_08A2EDD8, Word);
SHAPE1(0x08A31CB0u, func_08A31CB0, Word);
SHAPE1(0x08A320B8u, func_08A320B8, Word);
SHAPE1(0x08A32D08u, func_08A32D08, Word);
SHAPE1(0x08A33FA0u, func_08A33FA0, Word);
SHAPE1(0x08A34D28u, func_08A34D28, Word);
SHAPE1(0x08A35EE0u, func_08A35EE0, Word);
SHAPE1(0x08A37398u, func_08A37398, Word);
SHAPE1(0x08A37AD8u, func_08A37AD8, Word);
SHAPE1(0x08A38A20u, func_08A38A20, Word);
SHAPE1(0x08A398A4u, func_08A398A4, Word);
SHAPE1(0x08A3A0E4u, func_08A3A0E4, Word);
SHAPE1(0x08A3B8B8u, func_08A3B8B8, Word);
SHAPE1(0x08A3D388u, func_08A3D388, Word);
SHAPE1(0x08A3DE10u, func_08A3DE10, Word);
SHAPE1(0x08A40518u, func_08A40518, Word);
SHAPE1(0x08A40640u, func_08A40640, Word);
SHAPE1(0x08A40850u, func_08A40850, Word);
SHAPE1(0x08A40940u, func_08A40940, Word);
SHAPE1(0x08A42210u, func_08A42210, Word);
SHAPE1(0x08A42364u, func_08A42364, Word);
SHAPE1(0x08A443D4u, func_08A443D4, Word);
SHAPE1(0x08A45324u, func_08A45324, Word);
SHAPE1(0x08A520B0u, func_08A520B0, Word);
SHAPE1(0x08A52574u, func_08A52574, Word);
SHAPE1(0x08A52D30u, func_08A52D30, Word);
SHAPE1(0x08A53EA4u, func_08A53EA4, Word);
SHAPE1(0x08A5586Cu, func_08A5586C, Word);
SHAPE1(0x08A55C98u, func_08A55C98, Word);
SHAPE1(0x08A582C4u, func_08A582C4, Word);
SHAPE1(0x08A58DE0u, func_08A58DE0, Word);
SHAPE1(0x08A59588u, func_08A59588, Word);
SHAPE1(0x08A59A4Cu, func_08A59A4C, Word);
SHAPE1(0x08A59F14u, func_08A59F14, Word);
SHAPE1(0x08A5A3DCu, func_08A5A3DC, Word);
SHAPE1(0x08A5D184u, func_08A5D184, Word);
SHAPE1(0x08A5F244u, func_08A5F244, Word);
SHAPE1(0x08A60A84u, func_08A60A84, Word);
SHAPE1(0x08A61438u, func_08A61438, Word);
SHAPE1(0x08A62170u, func_08A62170, Word);
SHAPE1(0x08A69330u, func_08A69330, Word);
SHAPE1(0x08A6AB5Cu, func_08A6AB5C, Word);
SHAPE1(0x08A6B154u, func_08A6B154, Word);
SHAPE1(0x08A6F4CCu, func_08A6F4CC, Word);
SHAPE1(0x08A70934u, func_08A70934, Word);
SHAPE1(0x08A719A0u, func_08A719A0, Word);
SHAPE1(0x08A724A8u, func_08A724A8, Word);
SHAPE1(0x08A742ECu, func_08A742EC, Word);
SHAPE1(0x08A7AD80u, func_08A7AD80, Word);
SHAPE1(0x08A7B420u, func_08A7B420, Word);
SHAPE1(0x08A7F134u, func_08A7F134, Word);
SHAPE1(0x08A80EC4u, func_08A80EC4, Word);
SHAPE1(0x08A82588u, func_08A82588, Word);
SHAPE1(0x08A84394u, func_08A84394, Word);
SHAPE1(0x08A84C80u, func_08A84C80, Word);
SHAPE1(0x08A84ED4u, func_08A84ED4, Word);
SHAPE1(0x08A86AB0u, func_08A86AB0, Word);
SHAPE1(0x08A87678u, func_08A87678, Word);
SHAPE1(0x08A88B74u, func_08A88B74, Word);
SHAPE1(0x08A89744u, func_08A89744, Word);
SHAPE1(0x08A89C90u, func_08A89C90, Word);
SHAPE1(0x08A8A7E8u, func_08A8A7E8, Word);
SHAPE1(0x08A8BEF4u, func_08A8BEF4, Word);
SHAPE1(0x08A8E634u, func_08A8E634, Word);
SHAPE1(0x08A907C0u, func_08A907C0, Word);
SHAPE1(0x08A92F54u, func_08A92F54, Word);
SHAPE1(0x08A94448u, func_08A94448, Word);
SHAPE1(0x08A95A1Cu, func_08A95A1C, Word);
SHAPE1(0x08A97060u, func_08A97060, Word);
SHAPE1(0x08A98188u, func_08A98188, Word);
SHAPE1(0x08A9B73Cu, func_08A9B73C, Word);
SHAPE1(0x08A9B8D0u, func_08A9B8D0, Word);
SHAPE1(0x08AABEF4u, func_08AABEF4, Word);
SHAPE1(0x08AAC3BCu, func_08AAC3BC, Word);
SHAPE1(0x08AAC888u, func_08AAC888, Word);
SHAPE1(0x08AAFB68u, func_08AAFB68, Word);
SHAPE1(0x08AB11CCu, func_08AB11CC, Word);
SHAPE1(0x08AB2978u, func_08AB2978, Word);
SHAPE1(0x08AB315Cu, func_08AB315C, Word);
SHAPE1(0x08AB43A8u, func_08AB43A8, Word);
SHAPE1(0x08AB4FE0u, func_08AB4FE0, Word);
SHAPE1(0x08AB5E44u, func_08AB5E44, Word);
SHAPE1(0x08AB6958u, func_08AB6958, Word);
SHAPE1(0x08835150u, func_08835150, Word);
SHAPE1(0x088FE2E0u, func_088FE2E0, Word);
SHAPE1(0x08BE4F44u, func_08BE4F44, Word);
SHAPE1(0x08BE52F0u, func_08BE52F0, Word);
SHAPE1(0x0883515Cu, func_0883515C, Void);
SHAPE1(0x089C174Cu, func_089C174C, Void);
SHAPE1(0x089F62F4u, func_089F62F4, Void);
SHAPE1(0x0883627Cu, func_0883627C, Word);
SHAPE1(0x08836288u, func_08836288, Word);
SHAPE1(0x08836294u, func_08836294, Word);
SHAPE1(0x088362A0u, func_088362A0, Word);
SHAPE1(0x08836514u, func_08836514, Word);
SHAPE1(0x08836520u, func_08836520, Word);
SHAPE1(0x0883652Cu, func_0883652C, Word);
SHAPE1(0x08836538u, func_08836538, Word);
SHAPE1(0x08837114u, func_08837114, Word);
SHAPE1(0x08837120u, func_08837120, Word);
SHAPE1(0x0885F430u, func_0885F430, Word);
SHAPE1(0x08876B50u, func_08876B50, Word);
SHAPE1(0x08876B68u, func_08876B68, Word);
SHAPE1(0x08B77C08u, func_08B77C08, Word);
SHAPE1(0x08884B80u, func_08884B80, Word);
SHAPE1(0x08899680u, func_08899680, Word);
SHAPE1(0x0889A0F4u, func_0889A0F4, Word);
SHAPE1(0x08884B8Cu, func_08884B8C, Float);
SHAPE1(0x0889E24Cu, func_0889E24C, Word);
SHAPE1(0x088A1940u, func_088A1940, Word);
SHAPE1(0x088A26D4u, func_088A26D4, Word);
SHAPE1(0x088A41E8u, func_088A41E8, Word);
SHAPE1(0x0890013Cu, func_0890013C, Word);
SHAPE1(0x08B866FCu, func_08B866FC, Word);
SHAPE1(0x089201B4u, func_089201B4, Word);
SHAPE1(0x08929424u, func_08929424, Void);
SHAPE1(0x0892AB60u, func_0892AB60, Void);
SHAPE1(0x0892AB6Cu, func_0892AB6C, Void);
SHAPE1(0x089A890Cu, func_089A890C, Word);
SHAPE1(0x08A12C28u, func_08A12C28, Word);
SHAPE1(0x08A12C34u, func_08A12C34, Word);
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
SHAPE1(0x08AC9630u, func_08AC9630, Word);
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
SHAPE1(0x08B6467Cu, func_08B6467C, Word);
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
