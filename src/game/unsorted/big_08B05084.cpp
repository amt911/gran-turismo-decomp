// Big function 0x08B05084 (written by hand from the asm).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B05084 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose result lands in v0.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const u32 ra = ctx.gpr[31];
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    // call_guest hands the callee its own return sentinel; the original's `jal` leaves the address after it, and a callee that
    // spills $ra leaves that word in stack the gate compares. Put the original's value where the sentinel was spilled.
    constexpr u32 kSentinel = 0x0BADC0D8u;
    for (u32 at = (ctx.gpr[29] - 0x400u) & ~3u; at < ctx.gpr[29]; at += 4u)
        if (rt.memory().load32(at) == kSentinel) rt.memory().store32(at, ra);
    return ctx.gpr[2];
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// 0x08B05084(out, size, a, b): builds the 0x120-byte object o = 0x08B62344(0x120) and stores it in out[0]. The intrusive list
// heads (a halfword -1 at +2 of a node, the node's own address or a neighbour's at +8) and the counters are linked by hand,
// then the seven members are initialised: 0x08C4A6B0(o, n), 0x08C4A4AC(o + 0x2C, n), 0x08C4A3B8(o + 0xA8, k),
// 0x08C4A2C4(o + 0x38, 2), 0x08C4A8F8(o + 0x44, 0x20), 0x08C4A7CC(o + 0x60, 4k or 0x100) and 0x08C4A594(o + 0x7C, n), with
// n = a (0x40 when a is 0) and k = b (0x40 when b is 0, and then sp[0] = 0x100 instead of 4k). The tuning floats follow, then
// out[4] = the address of a function-local static (guard 0x08D77330: when its byte is 0 and 0x08B6441C(guard) answers non-zero
// the static is set to 0x08CD79B0 and 0x08B64494(guard) closes it). The work goes on in the tail call 0x08B039F8(out, size or
// 0x60, 0x10), so v0 is that callee's.
void func_08B05084(Runtime &rt, AllegrexContext &ctx) {
    // The original pops its frame in the delay slot of the tail jump: the callee's frame sits at entry sp - 0xB0, over stale
    // stack the gate compares, so the frame must be gone before tail_call.
    u32 tail[8]{};
    {
    GuestFrame frame(ctx, 0x40u);
    const u32 out = ctx.gpr[4];
    const u32 size = ctx.gpr[5];
    const u32 a = ctx.gpr[6];
    const u32 b = ctx.gpr[7];
    const u32 entry_t0 = ctx.gpr[8], entry_t1 = ctx.gpr[9], entry_t2 = ctx.gpr[10], entry_t3 = ctx.gpr[11];
    const u32 n = a != 0u ? a : 0x40u;
    // The callees spill the caller's saved registers (fp, s0..s7) into stack the gate compares; keep them as the asm has them.
    u32 saved_regs[9];
    for (u32 i = 0u; i < 8u; ++i) saved_regs[i] = ctx.gpr[16u + i];
    saved_regs[8] = ctx.gpr[30];
    const u32 saved_ra = ctx.gpr[31];
    // The prologue's spills (asm 4D9C-4DD4): later callees read this stack as their uninitialised locals.
    for (u32 i = 0u; i < 8u; ++i) put(rt, frame.at(0x10u + 4u * i), saved_regs[i]);
    put(rt, frame.at(0x30u), saved_regs[8]);
    put(rt, frame.at(0x34u), saved_ra);
    ctx.gpr[30] = out;
    ctx.gpr[23] = n;
    ctx.gpr[16] = b;
    put(rt, frame.at(8u), size);
    ctx.gpr[31] = 0x08B050CCu;
    const u32 o = call(rt, ctx, 0x08B62344u, {0x120u, size, a, b, entry_t0, entry_t1, entry_t2, entry_t3});  // a1..a3 are still the entry values (asm 4DA4-4DDC)
    ctx.gpr[22] = o;
    put(rt, frame.at(0u), 0x100u);
    put(rt, frame.at(4u), 0x40u);
    if (b != 0u) {
        put(rt, frame.at(4u), b);
        put(rt, frame.at(0u), b << 2u);
    }
    const u32 n12 = o + 0xCu, n1C = o + 0x1Cu, n50 = o + 0x50u, n6C = o + 0x6Cu;
    const u32 n88 = o + 0x88u, n98 = o + 0x98u, n7C = o + 0x7Cu, n44 = o + 0x44u;
    const u32 n60 = o + 0x60u, nA8 = o + 0xA8u, n2C = o + 0x2Cu, n38 = o + 0x38u;
    put16(rt, o + 0xCu, 0xFFFFFFFFu);
    put16(rt, o + 0x1Cu, 0xFFFFFFFFu);
    put(rt, o, 0u);
    put(rt, o + 4u, 0u);
    put(rt, o + 8u, 0u);
    put16(rt, n12 + 2u, 0xFFFFFFFFu);
    put(rt, n12 + 8u, o);
    put(rt, n12 + 4u, 0u);
    put16(rt, n1C + 2u, 0xFFFFFFFFu);
    put(rt, n1C + 8u, o);
    put(rt, n1C + 4u, 0u);
    put(rt, n2C + 4u, 0u);
    put(rt, n2C + 8u, 0u);
    put(rt, o + 0x2Cu, 0u);
    put(rt, o + 0x38u, 0u);
    put(rt, n38 + 4u, 0u);
    put(rt, n38 + 8u, 0u);
    put(rt, n44 + 4u, 0u);
    put(rt, n44 + 8u, 0u);
    put(rt, o + 0x44u, 0u);
    put16(rt, o + 0x50u, 0xFFFFFFFFu);
    put16(rt, n50 + 2u, 0xFFFFFFFFu);
    put(rt, n50 + 8u, n44);
    put(rt, n50 + 4u, 0u);
    put(rt, n60 + 4u, 0u);
    put(rt, n60 + 8u, 0u);
    put(rt, o + 0x60u, 0u);
    put16(rt, o + 0x6Cu, 0xFFFFFFFFu);
    put16(rt, n6C + 2u, 0xFFFFFFFFu);
    put(rt, n6C + 8u, n60);
    put(rt, n6C + 4u, 0u);
    put(rt, o + 0x7Cu, 0u);
    put(rt, n7C + 4u, 0u);
    put(rt, n7C + 8u, 0u);
    put16(rt, n88 + 2u, 0xFFFFFFFFu);
    put(rt, n88 + 8u, n7C);
    put16(rt, n98 + 2u, 0xFFFFFFFFu);
    put(rt, n88 + 4u, 0u);
    put(rt, n98 + 8u, n7C);
    put16(rt, o + 0x88u, 0xFFFFFFFFu);
    put(rt, n98 + 4u, 0u);
    put16(rt, o + 0x98u, 0xFFFFFFFFu);
    put(rt, o + 0xA8u, 0u);
    put(rt, nA8 + 4u, 0u);
    put(rt, nA8 + 8u, 0u);
    ctx.gpr[16] = n7C; ctx.gpr[17] = nA8; ctx.gpr[18] = n44; ctx.gpr[19] = n2C; ctx.gpr[20] = n60; ctx.gpr[21] = n38;
    ctx.gpr[31] = 0x08B051E4u;
    call(rt, ctx, 0x08C4A6B0u, {o, n, n1C, n50, n6C, n88, n98, entry_t3});  // a2 = o+0x1C (asm 4E0C), a3 = o+0x50 (asm 4E10)
    ctx.gpr[31] = 0x08B051ECu;
    call(rt, ctx, 0x08C4A4ACu, {n2C, n, n1C, n50, n6C, n88, n98, entry_t3});
    ctx.gpr[31] = 0x08B051FCu;
    call(rt, ctx, 0x08C4A3B8u, {nA8, word(rt, frame.at(4u)), n1C, n50, n6C, n88, n98, entry_t3});
    ctx.gpr[31] = 0x08B05208u;
    call(rt, ctx, 0x08C4A2C4u, {n38, 2u, n1C, n50, n6C, n88, n98, entry_t3});
    ctx.gpr[31] = 0x08B05214u;
    call(rt, ctx, 0x08C4A8F8u, {n44, 0x20u, n1C, n50, n6C, n88, n98, entry_t3});
    ctx.gpr[31] = 0x08B05220u;
    call(rt, ctx, 0x08C4A7CCu, {n60, word(rt, frame.at(0u)), n1C, n50, n6C, n88, n98, entry_t3});
    ctx.gpr[31] = 0x08B0522Cu;
    call(rt, ctx, 0x08C4A594u, {n7C, n, n1C, n50, n6C, n88, n98, entry_t3});
    const u32 nB4 = o + 0xB4u;
    put(rt, o + 0xB4u, 0u);
    const u32 nC8 = o + 0xC8u, nD4 = o + 0xD4u, nE0 = o + 0xE0u, nEC = o + 0xECu;
    put_float(rt, nB4 + 4u, std::bit_cast<float>(0xC11CCCCDu));
    put(rt, nB4 + 8u, 0u);
    put(rt, o + 0xC0u, 0u);
    put8(rt, o + 0xC4u, 0u);
    put(rt, o + 0xC8u, 0u);
    put(rt, nC8 + 4u, 0u);
    put(rt, nC8 + 8u, 0u);
    put(rt, nD4 + 8u, 0u);
    put(rt, nD4 + 4u, 0u);
    put(rt, o + 0xD4u, 0u);
    put(rt, o + 0xE0u, 0u);
    put(rt, nE0 + 8u, 0u);
    put(rt, nE0 + 4u, 0u);
    put(rt, nEC + 8u, 0u);
    put(rt, o + 0xECu, 0u);
    put(rt, nEC + 4u, 0u);
    put_float(rt, nC8 + 0x54u, 0.5f);
    put(rt, nC8 + 0x40u, 5u);
    put_float(rt, nC8 + 0x44u, std::bit_cast<float>(0x37D1B717u));
    put_float(rt, nC8 + 0x48u, std::bit_cast<float>(0x3A9FB50Fu));
    put_float(rt, nC8 + 0x50u, std::bit_cast<float>(0x3DCCCCCDu));
    put(rt, nC8 + 0x30u, 0u);
    put_float(rt, nC8 + 0x4Cu, std::bit_cast<float>(0x3DCCCCCDu));
    put(rt, out, o);
    // a3 keeps the `lui a3` value of asm 4F94 for the rest of the function: the relocated high half of the guard (0x08D7 << 16;
    // the low halves 0x7330 / 0x7338 are below 0x8000, so the high half is exact). The raw immediate 0xA is not the runtime value.
    constexpr u32 kGuard = 0x08D77330u;
    constexpr u32 kStatic = 0x08D77338u;
    constexpr u32 kA3 = 0x08D70000u;
    ctx.gpr[17] = kGuard;
    ctx.gpr[31] = 0x08B052F4u;
    if (byte_at(rt, kGuard) == 0u && call(rt, ctx, 0x08B6441Cu, {kGuard, nE0, nEC, kA3, n6C, n88, n98, entry_t3}) != 0u) {
        put(rt, kStatic, 0x08CD79B0u);
        ctx.gpr[16] = kStatic;
        ctx.gpr[31] = 0x08B05328u;
    call(rt, ctx, 0x08B64494u, {kGuard, nE0, nEC, kA3, n6C, n88, n98, entry_t3});
    }
    put(rt, out + 4u, kStatic);
    const u32 saved = word(rt, frame.at(8u));
    for (u32 i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved_regs[i];
    ctx.gpr[30] = saved_regs[8];
    ctx.gpr[31] = saved_ra;
    tail[0] = out; tail[1] = saved != 0u ? saved : 0x60u; tail[2] = 0x10u; tail[3] = kA3; tail[4] = n6C; tail[5] = n88; tail[6] = n98; tail[7] = entry_t3;
    }
    tail_call(ctx, 0x08B039F8u, {tail[0], tail[1], tail[2], tail[3], tail[4], tail[5], tail[6], tail[7]});
}

} // namespace
} // namespace big_08B05084
} // namespace gt::game

GT_DECOMP(0x08B05084u, gt::game::big_08B05084::func_08B05084, gt::ReturnKind::Word);
