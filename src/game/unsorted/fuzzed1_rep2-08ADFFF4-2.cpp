// Main-session batch 3565: functions no route reaches, structured C from tools.disasm, to be verified by
// formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3565_f1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using s32 = std::int32_t;

// A `jal` / `jalr` through a register other than v0: v0 / v1 / f0 back as the callee left them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// Four member calls, then the float counter at +0x90 goes up by one.

// Asks the object held at a1+8 (virtual +0x20, argument a2) for a child and forwards to the child's virtual
// +0x20 with a3; no child gives 0.0f.

// 64-bit product of three words filled by func_08B3433C (+8, +0xC, +4 of its record); -1 when it fails.

// Looks up func_088FE518(self+0x14) and hands record a1 (760 bytes each, table at +0xC0) to func_088E9054.

// Sum of the three floats at +0xC of the item the virtual +0x1D0 returns; with the flag at +0x8C set the index
// counts from the end (virtual +0x1C8 gives the count).

// Builds a stack buffer of (word at 0x08D4069C) words, fills it (func_08ADE2B4) and passes it on under the
// pair func_08AEB808 / func_08AEB82C.
void func_08ADFFF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_fp = ctx.gpr[30];
    const u32 saved_ra = ctx.gpr[31];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 fp = ctx.gpr[29];
        // sw fp,0x18; fp = sp; sw ra,0x1C; sw s1,0x14; s1 = a0; then the first jal, whose delay slot is sw s0,0x10.
        put(rt, frame.at(0x18u), saved_fp);
        ctx.gpr[30] = fp;
        put(rt, frame.at(0x1Cu), saved_ra);
        put(rt, frame.at(0x14u), saved_s1);
        ctx.gpr[17] = self;
        put(rt, frame.at(0x10u), saved_s0);
        call(rt, ctx, 0x08AEB808u, {self});
        // lui $v1, 0x8D4; lw $v0, 0x69C($v1) is the relocated 0x08D4069C; sll 2 + 0xF, ins zero, 0, 4 rounds it to 16.
        ctx.gpr[3] = 0x08D40000u;
        const u32 words = word(rt, ctx.gpr[3] + 0x69Cu);
        const u32 bytes = ((words << 2) + 0xFu) & ~0xFu;
        ctx.gpr[2] = bytes;
        ctx.gpr[29] = fp - bytes;
        const u32 buffer = ctx.gpr[29];
        // ADE2B4 returns its count in v0 (= a3), leaves a1 at 0 and ends its list with a2 = 0; a0 walks one word per count.
        const u32 count = call(rt, ctx, 0x08ADE2B4u, {buffer, 0u});
        ctx.gpr[16] = count;
        call(rt, ctx, 0x08AEB82Cu, {buffer + 4u * count, 0u, 0u, count});
        call(rt, ctx, 0x08ADFD8Cu, {buffer, count, self});
        // Epilogue: sp = fp, then the four registers come back from the frame, as the original's lw's do.
        ctx.gpr[29] = fp;
        ctx.gpr[31] = word(rt, frame.at(0x1Cu));
        ctx.gpr[30] = word(rt, frame.at(0x18u));
        ctx.gpr[17] = word(rt, frame.at(0x14u));
        ctx.gpr[16] = word(rt, frame.at(0x10u));
    }
}

// Constructor: base, vtable 0x08CCD190, defaults, member at +0x188; then rounds the two floats at 0x08CDE760
// toward zero into the object pointed to by 0x08CF68E8.

// Runs the static constructor list (cursor at 0x08CDC504) once, registers 0x08C7C430 with func_08B76A84 and
// sets the done flag at 0x08CE1400.

} // namespace
} // namespace new_batch_main_3565_f1
} // namespace gt::game

#define NEW3565(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3565_f1::name, gt::ReturnKind::kind)
NEW3565(0x08ADFFF4u, func_08ADFFF4, Word);
