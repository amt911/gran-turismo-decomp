// Hot batch 82: reached functions that no earlier batch has written, picked from the call probe of batch 78 (every function of up to 70 instructions not yet decompiled, run on the five routes with
// --decomp off; batch 81 = PR #202 excluded with --exclude-ref origin/decomp/hot-batch-81, and no address that #202 writes, registers or leaves unregistered is taken here). Before reading any
// function its address was searched for in src/ and in the branch of batch 81. The candidates are the reached singles called by all five routes, ordered by calls, read by hand word by word
// with `tools/disasm.py` of #202 (since merged; branch targets and relocations resolved by the tool, never counted by hand; every delay slot is part of its branch's path).
// The descriptive words (ceilf, strcat, string compare, ...) rest on the behaviour each comment derives from the asm; the symbols keep
// their func_XXXXXXXX names and nothing goes into config/symbol_addrs.txt until a caller or string confirms them.
//
//  - holders, smart pointers and virtual getters of the engine (func_08C20838, func_08C21C84, func_08C20224, func_08C218D0, func_08C25CCC, func_08C34520, func_08C31FB4, func_088FC214, ...);
//  - soft-float and libm: int to double func_08B71CE0 (DoubleWord), ceilf func_08B661E8 (Float), a generator step func_08B3A37C, a float settings update func_089455E0;
//  - strings and libc: strcat func_08B7B9AC, string compare func_08C1CDCC, the representation allocator func_08B8543C, deleting destructors, string-keyed tree insert / operator[] (func_08C1BE44,
//    func_08C338D4, func_08C1CFD0), string range destruction func_08C1DA0C;
//  - ring buffer reader / writer func_08B2440C / func_08B2432C, queue helpers (func_08B34CA0), counters, constructors and small initialisers.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f14): the ones it leaves alone keep the caller's value, which call_guest
// copies from ctx. Every call goes through `call_keep` (the callee's v0, v1 and f0 stay in the registers like the original's; a callee that sets no v0 hands the previous one on).
//
// Written but not registered (the commented HOT82 lines say why): func_08B59A24, func_08ACF390, func_08B33E50, func_08B0EBF0, func_08AD083C and func_08ABCE2C reach imports that stop the case (the
// vblank wait, sceIoRead, a thread start, sceUtility): every case was not comparable; func_08B7B2E4 (setjmp) stores ra, which inside a harness case is the case sentinel, so the first longjmp stopped
// the run; func_08B44B24, func_08BE834C, func_08C15E8C and func_08BE6674 write memory but no compared case changed it (the gate cannot see their stores).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_82 {
namespace {

using namespace gt::game::hot;

constexpr std::uint32_t kStringEmpty = 0x08D74FD0u;  // the shared empty representation of the 1-byte-character string (its characters follow at +0xC)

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
inline std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
// cvt.s.w: the word read as a signed integer.
inline float cvt_sw(std::uint32_t word_bits) { return static_cast<float>(static_cast<std::int32_t>(word_bits)); }

inline std::uint32_t bit_reverse(std::uint32_t value) {
    std::uint32_t result = 0u;
    for (unsigned i = 0; i < 32u; ++i) result |= ((value >> i) & 1u) << (31u - i);
    return result;
}
inline std::uint32_t byte_swap(std::uint32_t value) {
    return (value << 24) | ((value & 0xFF00u) << 8) | ((value >> 8) & 0xFF00u) | (value >> 24);
}

// Release of a temporary string (data at [string]; representation at data - 0xC): unless it is the shared empty one the count at data - 4 loses a reference
// (func_08B60804) and a representation left with none is freed (func_08B8542C(rep, &frame)). The three functions below end with this same tail.
inline void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t chars, std::uint32_t frame_address) {
    const std::uint32_t rep = chars - 0xCu;
    ctx.gpr[2] = kStringEmpty;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == kStringEmpty) return;
    const std::uint32_t count = call_keep(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu});
    if (static_cast<std::int32_t>(count) > 0) return;
    (void)call_keep(rt, ctx, 0x08B8542Cu, {rep, frame_address});
}

}  // namespace
}  // namespace hot_batch_82
}  // namespace gt::game

#define HOT82(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_82::name, gt::ReturnKind::kind)
// HOT82(0x08B59A24u, func_08B59A24, Word);  // not registered: its blocker is the sceDisplay vblank wait, still never allowed in a case; only the cases that skip the wait compare, so the loop and call arms stay unverified (review of #251)
// Not registered (its cases stop at the sceDisplay vblank import (not comparable)): HOT82(0x08ACF390u, func_08ACF390, Word);
// Not registered (no compared case changed memory (every case left at the inactive byte), so the gate cannot see its stores): HOT82(0x08B44B24u, func_08B44B24, Word);
// Not registered (every compared case stopped at the sceIoRead import (not comparable)): HOT82(0x08B33E50u, func_08B33E50, Word);
// Not registered (no compared case changed memory (every compared case has a count of 0), so the gate cannot see its stores): HOT82(0x08BE6674u, func_08BE6674, Word);
// Not registered (no compared case changed memory (the copies were already equal), so the gate cannot see its stores): HOT82(0x08BE834Cu, func_08BE834C, Word);
// Not registered (setjmp stores ra, which inside a harness case is the case sentinel: the later longjmp would return to it and stop the run): HOT82(0x08B7B2E4u, func_08B7B2E4, Word);
// Not registered (no compared case changed memory (the erased range was empty or moved onto itself), so the gate cannot see its stores): HOT82(0x08C15E8Cu, func_08C15E8C, Word);
// Not registered (all 5 cases stop at imports (not comparable)): HOT82(0x08ABCE2Cu, func_08ABCE2C, Word);
// Not registered (its case stops at a thread start that would preempt (not comparable)): HOT82(0x08B0EBF0u, func_08B0EBF0, Word);
// Not registered (its case stops at an sceUtility import (not comparable)): HOT82(0x08AD083Cu, func_08AD083C, Word);
