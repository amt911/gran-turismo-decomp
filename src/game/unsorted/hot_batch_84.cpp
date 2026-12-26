// Hot batch 84: reached functions that no earlier batch has written, picked from the call probe of batch 78 (every function of up to 70 instructions not yet decompiled, run on the five routes with --decomp off;
// batch 83 = PR #204 excluded with --exclude-ref origin/decomp/hot-batch-83, and no address that #204 writes is taken here). Before reading any function its address was searched for in src/ and in the branch of batch 83.
// The pool of hot singles is nearly drained (the first 80 functions by calls are done, written-and-unregistered, import stubs or VFPU), so most of this batch is the next tier: functions the routes call a few
// times each. Candidates without VFPU, without imports that the harness cannot replay, without variadic spills and without multi-entry blobs; each was read by hand word by word with `tools/disasm.py` (branch
// targets and relocations resolved by the tool, every delay slot part of its branch's path).
//
//  - the menu-object cluster (func_0880B5E8 .. func_0880BF70, func_0886xxxx, func_0887xxxx): constructors, a locked setter chain (func_0880BA98 -> func_0886978C -> func_0886E008 -> func_0886AA0C), a tree insert;
//  - strings: operator+ (func_08BEEED0), find (func_08C1C89C), find_first_not_of (func_08C24530), the allocator (func_08B644BC), guarded static holders (func_08894444, func_08893F7C);
//  - small floats and vectors (func_08C46508, func_08BAE7A0, func_08B6E4FC, func_08B6E268, func_08966BF0, func_08966E24, func_08870870), destructors and holders (func_08AA96B4, func_08A8A464, func_08C283A8, ...).
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f14): the ones it leaves alone keep the caller's value, which call_guest
// copies from ctx. Every call goes through `call_keep` (the callee's v0, v1 and f0 stay in the registers like the original's; a callee that sets no v0 hands the previous one on).
//
// Written but not registered (the commented HOT84 lines say why): func_08881C38 (its tail call reaches the Void-registered, nested func_088A599C = CarParameter::set_color, whose decompiled run leaves a different v0: the full gate mismatched on v0), func_08B6E4FC, func_08B6E268, func_0887BC90, func_08875038 and func_0886C31C were compared 0 times (the last five) in the fast gate (their callers did not run in the
// routes' window); func_089C4C20 stops every case at a blocking import; func_08A1F520 (only op 0) and func_08BDD7D8 (only the empty range) were compared on their early exit only, so their bodies are unverified.
// Compared on a side path only, kept registered (their comments list what was read from the asm only): func_0886E008 (flag != 0 side) and func_08BF8A7C (answer 1 only).
// s0 / s1 are loaded with the original's values around calls in func_0880BF70, func_08869988 and func_08B1BC98: a callee
// (the lock created by func_08B28DCC) stores the caller's s0, which the harness saw as 306 bytes of RAM (FINDINGS).
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_84 {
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

}  // namespace
}  // namespace hot_batch_84
}  // namespace gt::game

#define HOT84(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_84::name, gt::ReturnKind::kind)
#define HOT84N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_84::name, gt::ReturnKind::kind)
// Not registered (compared 0 in the fast gate): HOT84(0x08B6E4FCu, func_08B6E4FC, Word);
// Not registered (compared 0 in the fast gate): HOT84(0x08B6E268u, func_08B6E268, DoubleWord);
// Not registered (compared only on its op 0 early exit): HOT84(0x08A1F520u, func_08A1F520, Word);
// Not registered (every case stops at a blocking import (not comparable)): HOT84(0x089C4C20u, func_089C4C20, Word);
// Not registered (compared only on its empty-range early exit): HOT84(0x08BDD7D8u, func_08BDD7D8, Word);
// Not registered (the tail call reaches func_088A599C, CarParameter::set_color, registered Void and nested: its decompiled run leaves the entry v0 where the original leaves 1, and this function hands that v0 on; 3 full-gate cases mismatched on v0): HOT84(0x08881C38u, func_08881C38, Word);
// Not registered (compared 0 in the fast gate): HOT84(0x0887BC90u, func_0887BC90, Word);
// Not registered (compared 0 in the fast gate (its callers never ran in the routes' window)): HOT84(0x08875038u, func_08875038, Word);
// Not registered (compared 0 in the fast gate): HOT84(0x0886C31Cu, func_0886C31C, Word);
