// Big function 0x08AE4BB0 (2,592 B): the SGX sequencer's SESQ message evaluator (`sgxseq.c`, the file name logged by its own
// default arm). a0 is the interpreter context handed to the handlers, a1 the message object (a byte stream: +0x2C peek, +0x34
// next byte, +0x38 bytes left, +0x40 start, +0x44 length, +0x48 cursor, +0x4C, +0x55 the "unknown message" flag byte, +0x10 the
// owner case 0xF9 asks), a2 a nonzero flag. The token is the byte fn_34 answers once its high nibble is >= 0xA0 (below that
// the object is expanded through fn_38 and re-asked); the table at 0x08C91574 maps token - 0xB0 (< 0x50) to the arms below,
// the inner table 0x08C916B4 maps 0xE0..0xE8 to the arithmetic/bit operators. Every arm ends in the shared epilogue that
// returns v1: 1 "handled", 0 "the handler took the message object over" (the arms that store +0x48/+0x4C).
// Written from the asm; the draft's switch was on token - 0xB0 with token labels (every arm unreachable), fixed here.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AE4BB0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// func_08AE3DB4(self, default): evaluates the next value of the message object.
u32 evaluate(Runtime &rt, AllegrexContext &ctx, u32 self, u32 deflt) {
    return call(rt, ctx, 0x08AE3DB4u, {self, deflt});
}
// The shared epilogue: `addu v0, v1, zero` returns v1 in v0.
void finish(AllegrexContext &ctx, u32 value) {
    ctx.gpr[3] = value;
    ctx.gpr[2] = value;
}
// The three arms that gave the message object to a handler store the word read from +0x48 at entry back and clear +0x4C.
void keep_message(Runtime &rt, u32 self, u32 saved) {
    put(rt, self + 0x48u, saved);
    put(rt, self + 0x4Cu, 0u);
}
// The PSP's `div` in LO: a zero divisor (impossible here, func_08AE4BA4 replaces it) leaves the dividend, and the
// overflow INT_MIN / -1 leaves INT_MIN as the ALU and the recompiler do.
u32 div_lo(u32 dividend, u32 divisor) {
    if (divisor == 0u) return dividend;
    if (dividend == 0x80000000u && divisor == 0xFFFFFFFFu) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(dividend) / static_cast<s32>(divisor));
}
// The same in HI: the remainder.
u32 div_hi(u32 dividend, u32 divisor) {
    if (divisor == 0u) return dividend;
    if (dividend == 0x80000000u && divisor == 0xFFFFFFFFu) return 0u;
    return static_cast<u32>(static_cast<s32>(dividend) % static_cast<s32>(divisor));
}

} // namespace
} // namespace big_08AE4BB0
} // namespace gt::game

#define BIG08AE4BB0(address, name, kind) GT_DECOMP(address, gt::game::big_08AE4BB0::name, gt::ReturnKind::kind)
