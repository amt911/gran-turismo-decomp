// Hot batch 81: reached functions that no earlier batch has written, picked from the call probe of batch 78 (every function of up to 70 instructions not yet
// decompiled, run on the five routes with --decomp off; batch 80 = PR #201 excluded with --exclude-ref origin/decomp/hot-batch-80, and no address that #201 writes, registers
// or leaves unregistered is taken here). Before reading any function its address was searched for in src/ and in the branch of batch 80. The families that remained
// (`tools.family_members --list --limit 0 --any-template --min-reached 1`) were almost all written by batch 80 already (its unregistered ones are left alone); the one new
// member found is func_08BE6154, a member of batch 80's "new holder from a temporary" shape (the extra argument from a3, a copy of that body here). Everything else is a
// single: the reached functions without a sibling of the same shape, ordered by calls on the five routes, each read by hand word by word with its branch targets and delay slots
// (the branch targets taken from the disassembler's resolved column, never counted by hand: func_08B54FB8 was first read one word off).
//
//  - float math of the libm: sin / cos kernels (func_08B499B8, func_08B49CC8, func_08B6DEF8), the range-reduced wrappers (func_08B66604, func_08B662C4), log (func_08B847A8), exp
//    (func_08B84954), pow (func_08B84A2C), atan2 (func_08B4A430), with the result bits compared in f0 (ReturnKind::Float); each operation keeps the asm's operand order (the PSP
//    multiply is psp_mul) and the conversions go through the context's own `fpu_float_to_word_ct`;
//  - matrix and quaternion builders (func_08B4B114, func_08C46184, func_08B4C804, func_08B4CBDC, func_08B4E360), the Euler angle extractors (func_08C52868, func_08C527C0);
//  - graphics library state (func_08B54FB8 with 15.8 million calls, func_08B58D08, func_08B58F84, func_08B5547C);
//  Evidence for the descriptive words (sin, cos, log, exp, pow, atan2, strcasecmp, strchr) is the behaviour each comment
//  derives from the asm (range reduction by 2 pi, the polynomial, the ctype table, ...); the symbols keep their func_XXXXXXXX
//  names and nothing goes into config/symbol_addrs.txt until a caller or string confirms them.
//  - strings and libc (func_08B864EC reserve, func_08BEFC38 / func_08B86674 replace and resize, func_08B7B8C4 strcasecmp, func_08B7BA50 strchr);
//  - for_each over lists and arrays with a pointer to member, serializers over virtual getters, holder / pointer-to-member chains and guarded statics.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f14): the ones it leaves alone keep the caller's value, which call_guest
// copies from ctx. Every call goes through `call_keep` (the callee's v0, v1 and f0 stay in the registers like the original's; a callee that sets no v0 hands the previous one on).
//
// Written but not registered (the commented HOT81 lines say why): func_088AA074, func_088FA224 and func_08AF2D20 — no compared case changed memory, so the gate cannot see their stores.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_81 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets
// no v0 hands the previous one on to the code after it (the caller's own v0 is what call_guest starts the callee with).
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}

inline float fbits(std::uint32_t bits) { return std::bit_cast<float>(bits); }
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// Graphics state and holders
// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// Float math
// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_08B4C804 / func_08B4CBDC(out, x, y, z): a quaternion from three Euler angles: with the half angles (x, y, z halved) func_08B498AC(&s, &c) gives the sine and cosine of each (three calls into
// a 24-byte frame), then out[1] = s_x*c... in the order of the asm; the two functions differ only in the signs of four of the eight sums (`sign` columns).
// Branches: none, the function is straight-line.
template <bool MinusFirst, bool MinusThird>
void euler_quaternion(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    const float half = fbits(0x3F000000u);
    const float f12 = psp_mul(ctx.fpr[12], half);
    const float f22 = ctx.fpr[13], f21 = ctx.fpr[14];
    GuestFrame frame(ctx, 0x40u);
    (void)call_keep(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {f12});
    (void)call_keep(rt, ctx, 0x08B498ACu, {frame.at(8u), frame.at(0xCu)}, {psp_mul(f22, half)});
    (void)call_keep(rt, ctx, 0x08B498ACu, {frame.at(0x10u), frame.at(0x14u)}, {psp_mul(f21, half)});
    float f0 = float_at(rt, frame.at(8u));
    float f5 = float_at(rt, frame.at(0u));
    float f3 = float_at(rt, frame.at(0xCu));
    float f1 = float_at(rt, frame.at(4u));
    const float f2 = float_at(rt, frame.at(0x14u));
    float f6 = psp_mul(f5, f3);
    f3 = psp_mul(f3, f1);
    f5 = psp_mul(f5, f0);
    f1 = psp_mul(f1, f0);
    f0 = float_at(rt, frame.at(0x10u));
    const float f7 = psp_mul(f2, f3);
    float f4 = psp_mul(f2, f1);
    const float f8 = psp_mul(f6, f0);
    const float f9 = psp_mul(f0, f5);
    f6 = psp_mul(f6, f2);
    f1 = psp_mul(f1, f0);
    const float f2b = psp_mul(f2, f5);
    f0 = psp_mul(f0, f3);
    f4 = MinusFirst ? f4 - f8 : f4 + f8;
    f6 = f6 + f1;
    const float f7b = MinusThird ? f7 - f9 : f7 + f9;
    f0 = f0 - f2b;
    put_float(rt, out + 4u, f4);
    put_float(rt, out + 0xCu, f7b);
    put_float(rt, out, f6);
    put_float(rt, out + 8u, f0);
}
// The two entry points differ only in the signs of two sums (func_08B4C804: first sum plus, third minus; func_08B4CBDC: first minus, third plus); the rest of the words are the same.
void func_08B4C804(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    euler_quaternion<false, true>(rt, ctx);
}
void func_08B4CBDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    euler_quaternion<true, false>(rt, ctx);
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// Serializers (virtual getters of an object packed into a block)
// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// Singles, second round
// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// Math and graphics-state singles
// ---------------------------------------------------------------------------------------------------------------------------------------------------

}  // namespace
}  // namespace hot_batch_81
}  // namespace gt::game

#define HOT81(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_81::name, gt::ReturnKind::kind)
HOT81(0x08B4C804u, func_08B4C804, Word);
HOT81(0x08B4CBDCu, func_08B4CBDC, Word);
// Not registered (no compared case changed memory: the packed word was already what the call stores, so the gate cannot see its store): HOT81(0x088FA224u, func_088FA224, Word);
// Not registered (no compared case changed memory: every compared case saw a null object, so the gate cannot see its stores): HOT81(0x088AA074u, func_088AA074, Word);
// Not registered (no compared case changed memory: the record's words were already zero, so the gate cannot see its moves): HOT81(0x08AF2D20u, func_08AF2D20, Word);
