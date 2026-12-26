// Hot batch 83: reached functions that no earlier batch has written, picked from the call probe of batch 78 (every function of up to 70 instructions not yet decompiled, run on the five routes with
// --decomp off; batch 82 = PR #203 excluded with --exclude-ref origin/decomp/hot-batch-82, and no address that #203 writes, registers or leaves unregistered is taken here). Before reading any function
// its address was searched for in src/ and in the branch of batch 82. The candidates are the reached singles ordered by calls on the five routes, without VFPU, without imports that the harness cannot
// replay (semaphores, the vblank wait, sasCore, threads, setjmp / longjmp), and without functions that are really several entry points; each was read by hand word by word with `tools/disasm.py` (branch
// targets and relocations resolved by the tool, every delay slot part of its branch's path).
//
//  - strings and containers of the engine: append (func_08B89054), range constructor (func_08B85E00), reverse find (func_08BFD224, func_08B7C9E4), substring (func_08B8D96C), representation allocator
//    (func_08B93B20), list / tree walkers and destructors (func_08BEE778, func_08BEEE28, func_08C1ED14, func_08BF913C, func_08A782D8), erase (func_08C01DFC), a sort of 16-bit values (func_08C49140);
//  - the heap's block list (func_08BE3B38, func_08BE40AC, func_08962918, func_089626C8), the thread record stack (func_08B77B1C), guarded statics and static-init holders (func_0890B2F4, func_08B5E0EC, func_08B6441C);
//  - maths: a lerp (func_08BB9130), a sine by range (func_08B66524), quaternion rotation (func_08BAC284, func_08AFEAB8), a component-wise select (func_08C465EC), soft-double helpers (func_08B71A90, func_08B71328);
//  - counters, pools and small initialisers (func_08C3DB68, func_08C3E24C, func_08B1C820, func_08B52730, func_08B344B0, func_08C3C6D4, func_08B515FC, func_08B658FC, func_088A8B14, ...).
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f14): the ones it leaves alone keep the caller's value, which call_guest
// copies from ctx. Every call goes through `call_keep` (the callee's v0, v1 and f0 stay in the registers like the original's; a callee that sets no v0 hands the previous one on).
//
// Compared only on an early exit or a side path (the comment of each function lists what was read from the asm only): func_08C30E0C (count 0 only), func_08A782D8 (empty source only),
// func_08B0B36C (the `*ok = 0` leave only; its success body was first read wrong in the v0 it returns), func_08C49140 (ranges of at most 16 values only), func_08B18A58 (flag clear only),
// func_08BEEE28 (the shared empty representation only), func_08B66524 (quadrant 1 only), func_089445D8 (answers 1 only), func_08ADBFE0 (finds an entry only).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_83 {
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
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
inline std::int8_t byte_at(psprecomp::Runtime &rt, std::uint32_t address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// ---------------------------------------------------------------------------------------------------------------------------------------------------

}  // namespace
}  // namespace hot_batch_83
}  // namespace gt::game

#define HOT83(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_83::name, gt::ReturnKind::kind)
// Not registered: installing func_08A9DD14 stops ~330 functions that run once at start-up from running at all (calls 0 instead of 1 on every
// route), with 0 mismatches in the gate; its body matches the asm word for word, so the difference is in running its calls nested (call_guest).
// See docs/FINDINGS.md. // HOT83(0x08A9DD14u, func_08A9DD14, Word);
