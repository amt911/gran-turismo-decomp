// Hot batch 166: two-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases. Most are a tail call with one argument register set in the delay slot; the rest are one-line
// leaves. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_166 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}

} // namespace

// Tail calls with a constant argument.
void func_0885DDC8(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x0892A07Cu, {0u}); }
void func_088B40F8(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x088B4080u, {ctx.gpr[4], 0u}); }
void func_08930908(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08930888u, {1u}); }
void func_08930910(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08930888u, {0u}); }
void func_08931098(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08931044u, {0x22u}); }
void func_0898930C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x089892ECu, {ctx.gpr[4], 1u}); }
// func_0898930C with other constants:
void func_08AD56A4(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08AD5658u, {ctx.gpr[4], 1u}); }
void func_08B1C0FC(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08B1C03Cu, {ctx.gpr[4], 4294967295u}); }
void func_08B1C31C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08B1C264u, {ctx.gpr[4], 4294967295u}); }
void func_08A69528(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08A5BC54u, {ctx.gpr[4], ctx.gpr[5], 4u}); }
void func_08A8DB8C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08A8DAB4u, {ctx.gpr[4], ctx.gpr[5], 5u}); }
void func_08AC2C8C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08AC1060u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], 0u}); }
void func_08B0F824(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08B0F780u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], 2u}); }
// func_08B0F824 with other constants:
void func_08A203FC(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08A202F0u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], 4u}); }
void func_08A20404(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08A202F0u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], 3u}); }
void func_08A2040C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08A202F0u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], 2u}); }
void func_08A2041C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08A202F0u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], 1u}); }
void func_08B0F838(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08B0F780u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], 3u}); }
void func_08B19354(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08B1928Cu, {ctx.gpr[4], ctx.gpr[5], 1u}); }
void func_08B33948(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08C7B128u, {0x20u}); }  // an import stub
void func_08C723C0(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08C72194u, {ctx.gpr[4], 0u}); }
void func_08C75AF0(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08C75A68u, {ctx.gpr[4], ctx.gpr[5], 0u}); }
// func_08876B7C with other constants:
void func_08B52550(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08B5240Cu, {ctx.gpr[4], ctx.gpr[5], 0u}); }
// func_08B52550 with other constants:
void func_08876B7C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x088762F8u, {ctx.gpr[4], ctx.gpr[5], 0u}); }

// Tail calls with an argument derived from another.
void func_089B8BAC(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x089B8A6Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[5]}); }
void func_08AA1E6C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {  // `mfc1 a1, f12`: the float's bits
    tail_call(ctx, 0x08AA1BE4u, {ctx.gpr[4], std::bit_cast<std::uint32_t>(ctx.fpr[12])});
}
// func_08AA1E6C with other constants:
void func_08AB5548(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {  // `mfc1 a1, f12`: the float's bits
    tail_call(ctx, 0x08C37CC0u, {ctx.gpr[4], std::bit_cast<std::uint32_t>(ctx.fpr[12])});
}
void func_08C3132C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08AA1A8Cu, {ctx.gpr[4], ctx.gpr[5] & 0xFFFFu}); }
// func_08C3132C with other constants:
void func_08AB5530(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08C37C64u, {ctx.gpr[4], ctx.gpr[5] & 0xFFFFu}); }
// func_08AB5530 with other constants:
void func_08B3FA4C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08B3FA3Cu, {ctx.gpr[4], ctx.gpr[5] & 0xFFFFu}); }
void func_08C70FE0(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08C70D64u, {ctx.gpr[4], ctx.gpr[5] & 0xFFFFu}); }
void func_08C728BC(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08C72614u, {ctx.gpr[4], sext(ctx.gpr[5], 8u)}); }
// func_08C728BC with other constants:
void func_08AB5508(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08C37AD4u, {ctx.gpr[4], sext(ctx.gpr[5], 8u)}); }
// func_08AB5508 with other constants:
void func_08C73828(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08C737D0u, {ctx.gpr[4], sext(ctx.gpr[5], 8u)}); }
void func_08C73A90(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08C73A28u, {ctx.gpr[4], sext(ctx.gpr[5], 8u)}); }
void func_08C728C4(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { tail_call(ctx, 0x08C72614u, {ctx.gpr[4], sext(ctx.gpr[5], 8u)}); }

// Tail calls that store first.
void func_089D9B88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x90u, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x089D9A84u;
}
// func_089D9B88 with other constants:
void func_08A2394C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x80u, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x08A238A8u;
}
void func_08A2396C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x88u, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x08A238A8u;
}
// func_089D9B88 with other constants:
void func_08A07614(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x13Cu, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x08A075E4u;
}
void func_08A23944(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x74u, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x08A238A8u;
}
void func_08A23954(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x78u, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x08A238A8u;
}
void func_08A2395C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x84u, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x08A238A8u;
}
void func_08A23964(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x7Cu, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x08A238A8u;
}
void func_08A23974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 0x70u, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.pc = 0x08A238A8u;
}
void func_08AC22EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 8u, ctx.gpr[5]);
    ctx.pc = 0x08AC223Cu;
}
// func_08AC22EC with other constants:
void func_089097E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 12u, ctx.gpr[5]);
    ctx.pc = 0x08909628u;
}
void func_089097E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 16u, ctx.gpr[5]);
    ctx.pc = 0x08909628u;
}
// func_08AC22EC with other constants:
void func_089C48AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    put(rt, ctx.gpr[4] + 388u, ctx.gpr[5]);
    ctx.pc = 0x089C4810u;
}

// Float setters: this->[offset] = f12.
void func_0891A87C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { put(rt, ctx.gpr[4] + 0x1Cu, std::bit_cast<std::uint32_t>(ctx.fpr[12])); }
void func_0899D16C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { put(rt, ctx.gpr[4] + 0x134u, std::bit_cast<std::uint32_t>(ctx.fpr[12])); }
void func_08A3A330(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { put(rt, ctx.gpr[4] + 0x20u, std::bit_cast<std::uint32_t>(ctx.fpr[12])); }
void func_08A87814(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { put(rt, ctx.gpr[4] + 0x14u, std::bit_cast<std::uint32_t>(ctx.fpr[12])); }

// Leaves.
void func_088D0974(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = ctx.gpr[5] - ctx.gpr[6]; }
void func_088D46B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load8(ctx.gpr[4] + 0x78u), 8u); }
// func_088D46B8 with other constants:
void func_08893250(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load8(ctx.gpr[4] + 0x3u), 8u); }
// func_08893250 with other constants:
void func_08A95BC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load8(ctx.gpr[4] + 0x14u), 8u); }
void func_08932790(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load8(ctx.gpr[4] + 0x10u), 8u); }
void func_08A5D908(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load8(ctx.gpr[4] + 0x18u), 8u); }
void func_08A5F528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load8(ctx.gpr[4] + 0x14u), 8u); }
void func_08A72E68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load8(ctx.gpr[4] + 0x14u), 8u); }
void func_08A82C58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load8(ctx.gpr[4] + 0x18u), 8u); }
void func_08A855FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load8(ctx.gpr[4] + 0x14u), 8u); }
void func_08A95BDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load8(ctx.gpr[4] + 0x14u), 8u); }
void func_08A95BE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load8(ctx.gpr[4] + 0x14u), 8u); }
void func_08A95BEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load8(ctx.gpr[4] + 0x14u), 8u); }
void func_08A974DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load8(ctx.gpr[4] + 0x14u), 8u); }
void func_08AAFD28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load8(ctx.gpr[4] + 0x14u), 8u); }
void func_08AB14AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load8(ctx.gpr[4] + 0x14u), 8u); }
void func_08BDB0C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load8(ctx.gpr[4] + 0x10u), 8u); }
void func_08959344(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
// func_08959344 with other constants:
void func_0888701C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
// func_0888701C with other constants:
void func_088EF934(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_0893EB58(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08AD06A8(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08AD5F10(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08AF7E84(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08AF7E8C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08AFCC64(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08946688(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08AF646C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BABFE0(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BADEBC(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BADEC4(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BADF74(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BADF7C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BADF98(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BADFA0(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BB1740(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BB1748(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BB1750(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BB176C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BB179C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BB17A4(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BB17E4(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BB17EC(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BB17F4(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BB17FC(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BB1804(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BB180C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BB81E8(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BDC97C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BDC984(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08BDC9AC(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08C1A57C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08A76DF8(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = 0.0f; }
void func_08ADFC5C(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = ctx.gpr[4] << 5; }
void func_08B815DC(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {  // `clz`: 32 for 0
    ctx.gpr[2] = static_cast<std::uint32_t>(std::countl_zero(ctx.gpr[4]));
}
void func_08C46D6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0xEEu), 16u); }
// func_08C46D6C with other constants:
void func_08A5D910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0x18u), 16u); }
// func_08A5D910 with other constants:
void func_089518FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0x0u), 16u); }
void func_0895190C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0x2u), 16u); }
void func_08A72E54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0x14u), 16u); }
void func_08A5F530(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0x14u), 16u); }
void func_08A72E70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0x14u), 16u); }
void func_08A72E78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0x14u), 16u); }
void func_08A82C60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0x18u), 16u); }
void func_08A85604(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0x14u), 16u); }
void func_08AAFD30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0x14u), 16u); }
void func_08BF340C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0x120u), 16u); }
void func_08BF341C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0x122u), 16u); }
void func_08BF342C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0x124u), 16u); }
void func_08BF343C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0x126u), 16u); }
void func_08BF344C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0x128u), 16u); }
void func_08BF345C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0x12Au), 16u); }
void func_08C1ADA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.gpr[2] = sext(rt.memory().load16(ctx.gpr[4] + 0x14u), 16u); }

} // namespace hot_batch_166
} // namespace gt::game

#define HOT166(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_166::name, gt::ReturnKind::kind)
HOT166(0x0885DDC8u, func_0885DDC8, Word);
HOT166(0x088B40F8u, func_088B40F8, Word);
HOT166(0x08930908u, func_08930908, Word);
HOT166(0x08930910u, func_08930910, Word);
HOT166(0x08931098u, func_08931098, Word);
HOT166(0x0898930Cu, func_0898930C, Word);
HOT166(0x08AD56A4u, func_08AD56A4, Word);
HOT166(0x08B1C0FCu, func_08B1C0FC, Word);
HOT166(0x08B1C31Cu, func_08B1C31C, Word);
HOT166(0x08A69528u, func_08A69528, Word);
// HOT166(0x08A8DB8Cu, func_08A8DB8C, Word);  // no comparable synthetic case yet
HOT166(0x08AC2C8Cu, func_08AC2C8C, Word);
HOT166(0x08B0F824u, func_08B0F824, Word);
HOT166(0x08A203FCu, func_08A203FC, Word);
HOT166(0x08A20404u, func_08A20404, Word);
HOT166(0x08A2040Cu, func_08A2040C, Word);
HOT166(0x08A2041Cu, func_08A2041C, Word);
HOT166(0x08B0F838u, func_08B0F838, Word);
HOT166(0x08B19354u, func_08B19354, Word);
HOT166(0x08B33948u, func_08B33948, Word);
// HOT166(0x08C723C0u, func_08C723C0, Word);  // no comparable synthetic case yet
HOT166(0x08C75AF0u, func_08C75AF0, Word);
HOT166(0x08B52550u, func_08B52550, Word);
HOT166(0x08876B7Cu, func_08876B7C, Word);
HOT166(0x089B8BACu, func_089B8BAC, Word);
HOT166(0x08AA1E6Cu, func_08AA1E6C, Word);
HOT166(0x08AB5548u, func_08AB5548, Word);
HOT166(0x08C3132Cu, func_08C3132C, Word);
HOT166(0x08AB5530u, func_08AB5530, Word);
HOT166(0x08B3FA4Cu, func_08B3FA4C, Word);
HOT166(0x08C70FE0u, func_08C70FE0, Word);
HOT166(0x08C728BCu, func_08C728BC, Word);
HOT166(0x08AB5508u, func_08AB5508, Word);
HOT166(0x08C73828u, func_08C73828, Word);
HOT166(0x08C73A90u, func_08C73A90, Word);
HOT166(0x08C728C4u, func_08C728C4, Word);
HOT166(0x089D9B88u, func_089D9B88, Word);
HOT166(0x08A2394Cu, func_08A2394C, Word);
HOT166(0x08A2396Cu, func_08A2396C, Word);
HOT166(0x08A07614u, func_08A07614, Word);
HOT166(0x08A23944u, func_08A23944, Word);
HOT166(0x08A23954u, func_08A23954, Word);
HOT166(0x08A2395Cu, func_08A2395C, Word);
HOT166(0x08A23964u, func_08A23964, Word);
HOT166(0x08A23974u, func_08A23974, Word);
HOT166(0x08AC22ECu, func_08AC22EC, Word);
HOT166(0x089097E0u, func_089097E0, Word);
HOT166(0x089097E8u, func_089097E8, Word);
HOT166(0x089C48ACu, func_089C48AC, Word);
HOT166(0x0891A87Cu, func_0891A87C, Word);
HOT166(0x0899D16Cu, func_0899D16C, Word);
HOT166(0x08A3A330u, func_08A3A330, Word);
HOT166(0x08A87814u, func_08A87814, Word);
HOT166(0x088D0974u, func_088D0974, Word);
HOT166(0x088D46B8u, func_088D46B8, Word);
HOT166(0x08893250u, func_08893250, Word);
HOT166(0x08A95BC8u, func_08A95BC8, Word);
HOT166(0x08932790u, func_08932790, Word);
HOT166(0x08A5D908u, func_08A5D908, Word);
HOT166(0x08A5F528u, func_08A5F528, Word);
HOT166(0x08A72E68u, func_08A72E68, Word);
HOT166(0x08A82C58u, func_08A82C58, Word);
HOT166(0x08A855FCu, func_08A855FC, Word);
HOT166(0x08A95BDCu, func_08A95BDC, Word);
HOT166(0x08A95BE4u, func_08A95BE4, Word);
HOT166(0x08A95BECu, func_08A95BEC, Word);
HOT166(0x08A974DCu, func_08A974DC, Word);
HOT166(0x08AAFD28u, func_08AAFD28, Word);
HOT166(0x08AB14ACu, func_08AB14AC, Word);
HOT166(0x08BDB0C4u, func_08BDB0C4, Word);
HOT166(0x08959344u, func_08959344, Float);
HOT166(0x0888701Cu, func_0888701C, Float);
HOT166(0x088EF934u, func_088EF934, Float);
HOT166(0x0893EB58u, func_0893EB58, Float);
HOT166(0x08AD06A8u, func_08AD06A8, Float);
HOT166(0x08AD5F10u, func_08AD5F10, Float);
HOT166(0x08AF7E84u, func_08AF7E84, Float);
HOT166(0x08AF7E8Cu, func_08AF7E8C, Float);
HOT166(0x08AFCC64u, func_08AFCC64, Float);
HOT166(0x08946688u, func_08946688, Float);
HOT166(0x08AF646Cu, func_08AF646C, Float);
HOT166(0x08BABFE0u, func_08BABFE0, Float);
HOT166(0x08BADEBCu, func_08BADEBC, Float);
HOT166(0x08BADEC4u, func_08BADEC4, Float);
HOT166(0x08BADF74u, func_08BADF74, Float);
HOT166(0x08BADF7Cu, func_08BADF7C, Float);
HOT166(0x08BADF98u, func_08BADF98, Float);
HOT166(0x08BADFA0u, func_08BADFA0, Float);
HOT166(0x08BB1740u, func_08BB1740, Float);
HOT166(0x08BB1748u, func_08BB1748, Float);
HOT166(0x08BB1750u, func_08BB1750, Float);
HOT166(0x08BB176Cu, func_08BB176C, Float);
HOT166(0x08BB179Cu, func_08BB179C, Float);
HOT166(0x08BB17A4u, func_08BB17A4, Float);
HOT166(0x08BB17E4u, func_08BB17E4, Float);
HOT166(0x08BB17ECu, func_08BB17EC, Float);
HOT166(0x08BB17F4u, func_08BB17F4, Float);
HOT166(0x08BB17FCu, func_08BB17FC, Float);
HOT166(0x08BB1804u, func_08BB1804, Float);
HOT166(0x08BB180Cu, func_08BB180C, Float);
HOT166(0x08BB81E8u, func_08BB81E8, Float);
HOT166(0x08BDC97Cu, func_08BDC97C, Float);
HOT166(0x08BDC984u, func_08BDC984, Float);
HOT166(0x08BDC9ACu, func_08BDC9AC, Float);
HOT166(0x08C1A57Cu, func_08C1A57C, Float);
HOT166(0x08A76DF8u, func_08A76DF8, Float);
HOT166(0x08ADFC5Cu, func_08ADFC5C, Word);
HOT166(0x08B815DCu, func_08B815DC, Word);
HOT166(0x08C46D6Cu, func_08C46D6C, Word);
HOT166(0x08A5D910u, func_08A5D910, Word);
HOT166(0x089518FCu, func_089518FC, Word);
HOT166(0x0895190Cu, func_0895190C, Word);
HOT166(0x08A72E54u, func_08A72E54, Word);
HOT166(0x08A5F530u, func_08A5F530, Word);
HOT166(0x08A72E70u, func_08A72E70, Word);
HOT166(0x08A72E78u, func_08A72E78, Word);
HOT166(0x08A82C60u, func_08A82C60, Word);
HOT166(0x08A85604u, func_08A85604, Word);
HOT166(0x08AAFD30u, func_08AAFD30, Word);
HOT166(0x08BF340Cu, func_08BF340C, Word);
HOT166(0x08BF341Cu, func_08BF341C, Word);
HOT166(0x08BF342Cu, func_08BF342C, Word);
HOT166(0x08BF343Cu, func_08BF343C, Word);
HOT166(0x08BF344Cu, func_08BF344C, Word);
HOT166(0x08BF345Cu, func_08BF345C, Word);
HOT166(0x08C1ADA0u, func_08C1ADA0, Word);
