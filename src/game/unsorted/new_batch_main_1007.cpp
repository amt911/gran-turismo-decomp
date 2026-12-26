// New batch, main-session 1007. Functions drafted from `tools.disasm` with the gate's old mismatches in hand
// (/home/andres/repos/gt-ops/drafts/fix_info.txt): structured C, named locals, G[n] only where a call needs the register.
// Every call passes the argument registers the original sets before the jal; branch-likely delays are annulled when the
// branch is not taken; v0 is set as the original leaves it on every exit path.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1007 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

struct CallResult {
    u32 v0;
    u32 v1;
    float f0;
};
// A guest call with the argument registers set as the original sets them before the jal (a0-a3, t0-t3 and f12-f15 in
// order): v0 / v1 / f0 of the callee stay in the context, as the instruction after the jal sees them.
CallResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                     std::initializer_list<float> float_arguments = {}) {
    u32 reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    u32 freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return {result.v0, result.v1, result.f0};
}
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_setf(rt, ctx, target, arguments).v0;
}

// The s registers (16-23) and the callee-saved f registers (20-31) a function restores in its epilogue.
struct SavedS {
    AllegrexContext &ctx;
    u32 saved[8];
    explicit SavedS(AllegrexContext &c) : ctx(c) {
        for (u32 index = 0u; index < 8u; ++index) saved[index] = c.gpr[16u + index];
    }
    ~SavedS() {
        for (u32 index = 0u; index < 8u; ++index) ctx.gpr[16u + index] = saved[index];
    }
};
struct SavedF {
    AllegrexContext &ctx;
    float saved[12];
    explicit SavedF(AllegrexContext &c) : ctx(c) {
        for (u32 index = 0u; index < 12u; ++index) saved[index] = c.fpr[20u + index];
    }
    ~SavedF() {
        for (u32 index = 0u; index < 12u; ++index) ctx.fpr[20u + index] = saved[index];
    }
};

// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// -------------------------------------------------------------------------------------------------------------------------------------------------
// 0x0893CBCC (a0 = the object): when the byte at +0x69C of the object's word +8 is set and 0x089557BC answers 0, the
// update runs: 0x089547A0, 0x0893CA3C with the float at +0x6A8, 0x0893C870 with the byte shifted left by 4 whose low
// nibble decides whether the four per-slot differences run (each slot reads +0x364 of its 116-byte record minus +0xC8 of
// 0x08955300's answer, clamped at 0); the two clamped pairs feed a per-axis low/high accumulator at +0x6FC / +0x700 and
// the total at +0x18; 0x0893C3E4 then runs on the six records, three weighted terms at +0x4C / +0x58 against +0x6CC fold
// into the maximum at +0x6D4. v0 = the object's word +8 + 0xC.

// -------------------------------------------------------------------------------------------------------------------------------------------------
// 0x088679D4 (a0 = the object, a1 = an input vector, a2 = a byte string, f12 / f13 / f14 = three floats): f13 <= 0 is a
// no-op. The vector (its y raised by 1.5) goes through two 0x08B4A774 transforms (the object's +0x4390 and +0x4290), a
// negative result is a no-op, and the rest arms the graphics library (0x08AFBEF4, 0x08B54FB8, 0x08B58874, 0x08B584B4,
// 0x08B58AD0) and fills the global object 0x08CF68E8 (+0x0, +0x4, +0x8, +0xC, +0x20, +0x24, +0x48..+0x60, +0x58 flag,
// 0x08A4CE38 / 0x08A4CE60 / 0x08A4CEB4 with the five float arguments). The byte string is then copied into a stack buffer
// while 0.7 per 0x40 byte and 1.0 per 0xC0 byte accumulate; past 10.7 the four bytes -30, -128, -90, 0 are written and
// 0x08A4DB50 runs on the global object and the buffer.

// -------------------------------------------------------------------------------------------------------------------------------------------------
// 0x0887B40C (a0 = the container, a1 / a2 = two numbers): a counted range insert of 0x10-byte records into a tree-like
// list. 0x08B9AB4C / 0x08B9A958 / 0x08B8ED98 / 0x08B8FE44 set up the record area, 0x089626C8 answers the pair the record
// holds, 0x08B904D8 builds it, 0x08962AC0 inserts it, and the same sequence runs a second time for the trailing pair.
// Each inserted pair is a counted pointer (the count at +4, taken with ll/sc) and the pairs shadowed at +0x4C / +0x54
// release their old pointer, its two virtual destructors running when the count reaches zero. v0 = the last call's answer.

// -------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08839A44 (a0 = the object): the object's seven released members. 0x08838FBC fills a holder at sp + 0x20 (its word is
// asserted non-zero by 0x08A5BB7C) whose 0x08838DC4 answer is the shared record; 0x08A5B9EC releases the holder and
// 0x08A98C1C builds the two iterators at sp + 0x24 and sp + 0x28. Each of the seven members (at +0x14, its +4, +8 and
// +0xC of the word at sp + 0x28 or +0x24) is then released through 0x08A5BAD8 when it is not the iterator itself, and the
// iterator is closed by 0x08A5B9EC (the ones at +0x28 rebuilt by 0x08A98C1C with 2). The object itself goes last.

} // namespace
} // namespace new_batch_main_1007
} // namespace gt::game

#define NEW1007(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1007::name, gt::ReturnKind::kind)
