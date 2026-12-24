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

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// func_08966BF0(this, f12, f13): when func_08966174(this) answers non-zero, the object this[0x80] gets the float f12 at +0x10 and f13 at +0x14, each clamped: a value that is not >= 0 (a negative or a NaN) is stored as 0.0.
// v0 = this[0x80] as the last load leaves it (0 when func_08966174 answered 0), f0 = 0.0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): func_08966174 always answers non-zero (the early exit with v0 = 0 is not taken) and both floats are always >= 0 (the clamp to 0.0 for a negative or NaN value is not taken).
void func_08966BF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const float first = ctx.fpr[12], second = ctx.fpr[13];
    GuestFrame frame(ctx, 0x20u);
    if (call_keep(rt, ctx, 0x08966174u, {self}) == 0u) return;
    ctx.fpr[0] = 0.0f;
    ctx.gpr[2] = word(rt, self + 0x80u);
    put_float(rt, ctx.gpr[2] + 0x10u, 0.0f <= first ? first : 0.0f);
    ctx.fpr[0] = 0.0f;
    ctx.gpr[2] = word(rt, self + 0x80u);
    put_float(rt, ctx.gpr[2] + 0x14u, 0.0f <= second ? second : 0.0f);
}

// func_08C20060(-, key): the object o = *func_08A6158C(key) and the argument b = func_08A61594(key); an o of 0 first runs func_08A5BB7C(D_08CB0284); the tail call is o's vtable slot 0xC4 with (o, b).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the object is never null (that path calls func_08A5BB7C and then reads through address 0).
void func_08C20060(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t key = ctx.gpr[5];
    std::uint32_t object, argument, function;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = key;
        const std::uint32_t holder = call_keep(rt, ctx, 0x08A6158Cu, {key});
        ctx.gpr[4] = key;
        argument = call_keep(rt, ctx, 0x08A61594u, {key});
        object = word(rt, holder);
        ctx.gpr[4] = 0x08CB0284u;
        if (object == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CB0284u});
        const std::uint32_t vtable = word(rt, object);
        function = word(rt, vtable + 0xC4u);
        ctx.gpr[2] = vtable;
        ctx.gpr[4] = object;
        ctx.gpr[5] = argument;
        ctx.gpr[25] = function;
    }
    tail_call(ctx, function, {object, argument});
}

// func_08B644BC(size): the C++ allocator: n = size or 1; func_08B35DA0(n) answers the block; while it answers 0 the new-handler word at 0x08D721B4 is called when set (otherwise v0 = 0) and the allocation retried.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): size is never 0 (n = 1 is not taken) and the allocation never fails: the new-handler loop (handler call, retry, v0 = 0 without a handler) is read from the asm only.
void func_08B644BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t size = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t count = size != 0u ? size : 1u;
    ctx.gpr[4] = count;
    std::uint32_t block = call_keep(rt, ctx, 0x08B35DA0u, {count});
    while (block == 0u) {
        const std::uint32_t handler = word(rt, 0x08D721B4u);
        ctx.gpr[2] = handler;
        if (handler == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        (void)call_keep(rt, ctx, handler, {});
        ctx.gpr[4] = count;
        block = call_keep(rt, ctx, 0x08B35DA0u, {count});
    }
}

// func_08C46508(a, b): a vector of three floats: a[i] += b[i] (a[0] first, then a[1], then a[2]).
// Branches: none (a straight line).
void func_08C46508(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a = ctx.gpr[4], b = ctx.gpr[5];
    const float f1 = float_at(rt, b);
    const float f0 = float_at(rt, a);
    float f2 = float_at(rt, a + 4u);
    float f3 = float_at(rt, a + 8u);
    put_float(rt, a, f0 + f1);
    const float g1 = float_at(rt, b + 4u);
    f2 += g1;
    put_float(rt, a + 4u, f2);
    const float g0 = float_at(rt, b + 8u);
    f3 += g0;
    put_float(rt, a + 8u, f3);
    ctx.fpr[0] = g0;
    ctx.fpr[1] = g1;
    ctx.fpr[2] = f2;
    ctx.fpr[3] = f3;
}
// func_08C46508 with other constants:
void func_088F6844(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a = ctx.gpr[4], b = ctx.gpr[5];
    const float f1 = float_at(rt, b);
    const float f0 = float_at(rt, a);
    float f2 = float_at(rt, a + 4u);
    float f3 = float_at(rt, a + 8u);
    put_float(rt, a, f0 + f1);
    const float g1 = float_at(rt, b + 4u);
    f2 += g1;
    put_float(rt, a + 4u, f2);
    const float g0 = float_at(rt, b + 8u);
    f3 += g0;
    put_float(rt, a + 8u, f3);
    ctx.fpr[0] = g0;
    ctx.fpr[1] = g1;
    ctx.fpr[2] = f2;
    ctx.fpr[3] = f3;
}

// func_08BAE7A0(out, x, y, z): out[0] = (float) of the 32-bit integer stored at x, out[1] = (float) of the one at y, out[2] = (float) of the one at z.
// Branches: none (a straight line).
void func_08BAE7A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4], x = ctx.gpr[5], y = ctx.gpr[6], z = ctx.gpr[7];
    put_float(rt, out, static_cast<float>(signed_of(word(rt, x))));
    put_float(rt, out + 4u, static_cast<float>(signed_of(word(rt, y))));
    const std::uint32_t last = word(rt, z);
    ctx.fpr[1] = fbits(last);
    ctx.fpr[0] = static_cast<float>(signed_of(last));
    put_float(rt, out + 8u, ctx.fpr[0]);
}

// func_088AA698(this): func_0896275C(this[0]) and then the tail call func_0896275C(this[0] + 0x10).
// Branches: none that the compared cases skip (a straight line, or every branch took both ways).
void func_088AA698(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    std::uint32_t second;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = word(rt, self);
        (void)call_keep(rt, ctx, 0x0896275Cu, {ctx.gpr[4]});
        second = word(rt, self) + 0x10u;
        ctx.gpr[4] = second;
    }
    tail_call(ctx, 0x0896275Cu, {second});
}

// func_08869B28(this, a1, a2, f12): under the lock this (func_08B344E0 .. the tail call func_08B3457C(this)): o = func_0886A020(this + 0x1B0, a1, a2); a non-null o goes through func_0886A9A0(o, 4) and func_08B93734, and a
// non-null result p gets func_08870870(p, f12). v0 is the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the object func_0886A020 answers and the one func_08B93734 answers are never null (the exits of a null one are not taken).
void func_08869B28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], a1 = ctx.gpr[5], a2 = ctx.gpr[6];
    const float angle = ctx.fpr[12];
    {
        GuestFrame frame(ctx, 0x20u);
        (void)call_keep(rt, ctx, 0x08B344E0u, {self});
        ctx.gpr[5] = a1;
        ctx.gpr[4] = self + 0x1B0u;
        ctx.gpr[6] = a2;
        const std::uint32_t object = call_keep(rt, ctx, 0x0886A020u, {self + 0x1B0u, a1, a2});
        ctx.gpr[4] = object;
        ctx.gpr[5] = 4u;
        if (object != 0u) {
            const std::uint32_t found = call_keep(rt, ctx, 0x0886A9A0u, {object, 4u});
            ctx.gpr[4] = found;
            const std::uint32_t part = call_keep(rt, ctx, 0x08B93734u, {found});
            ctx.gpr[4] = part;
            ctx.fpr[12] = angle;
            if (part != 0u) (void)call_keep(rt, ctx, 0x08870870u, {part}, {angle});
        }
        ctx.gpr[4] = self;
    }
    tail_call(ctx, 0x08B3457Cu, {self});
}

// func_0886978C(this, a1): under the lock this (func_08B344E0 .. the tail call func_08B3457C(this)): o = func_0886A020(this + 0x1B0, D_08C9F650, 0); a non-null o gets func_0886E008(o, a1). v0 is the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): func_0886A020 always answers an object (the null answer is not taken).
void func_0886978C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], a1 = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_keep(rt, ctx, 0x08B344E0u, {self});
        ctx.gpr[5] = 0x08C9F650u;
        ctx.gpr[4] = self + 0x1B0u;
        ctx.gpr[6] = 0u;
        const std::uint32_t object = call_keep(rt, ctx, 0x0886A020u, {self + 0x1B0u, 0x08C9F650u, 0u});
        ctx.gpr[4] = object;
        ctx.gpr[5] = a1;
        if (object != 0u) (void)call_keep(rt, ctx, 0x0886E008u, {object, a1});
        ctx.gpr[4] = self;
    }
    tail_call(ctx, 0x08B3457Cu, {self});
}

// func_0880B5E8(this, a1): func_0886923C(this + 0x30, this + 0x28), func_088692E8(this + 0x30) and this[0x80] (word +0x200) = a1. v0 is func_088692E8's.
// Branches: none that the compared cases skip (a straight line, or every branch took both ways).
void func_0880B5E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = self + 0x30u;
    ctx.gpr[5] = self + 0x28u;
    (void)call_keep(rt, ctx, 0x0886923Cu, {self + 0x30u, self + 0x28u});
    ctx.gpr[4] = self + 0x30u;
    (void)call_keep(rt, ctx, 0x088692E8u, {self + 0x30u});
    put(rt, self + 0x200u, a1);
}

}  // namespace
}  // namespace hot_batch_84
}  // namespace gt::game

#define HOT84(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_84::name, gt::ReturnKind::kind)
#define HOT84N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_84::name, gt::ReturnKind::kind)
HOT84(0x08966BF0u, func_08966BF0, Word);
// Not registered (compared 0 in the fast gate): HOT84(0x08B6E4FCu, func_08B6E4FC, Word);
// Not registered (compared 0 in the fast gate): HOT84(0x08B6E268u, func_08B6E268, DoubleWord);
// Not registered (compared only on its op 0 early exit): HOT84(0x08A1F520u, func_08A1F520, Word);
// Not registered (every case stops at a blocking import (not comparable)): HOT84(0x089C4C20u, func_089C4C20, Word);
// Not registered (compared only on its empty-range early exit): HOT84(0x08BDD7D8u, func_08BDD7D8, Word);
HOT84(0x08C20060u, func_08C20060, Word);
HOT84(0x08B644BCu, func_08B644BC, Word);
HOT84(0x08C46508u, func_08C46508, Word);
HOT84(0x088F6844u, func_088F6844, Word);
HOT84(0x08BAE7A0u, func_08BAE7A0, Word);
HOT84N(0x088AA698u, func_088AA698, Word);
HOT84N(0x08869B28u, func_08869B28, Word);
HOT84N(0x0886978Cu, func_0886978C, Word);
HOT84(0x0880B5E8u, func_0880B5E8, Word);
// Not registered (the tail call reaches func_088A599C, CarParameter::set_color, registered Void and nested: its decompiled run leaves the entry v0 where the original leaves 1, and this function hands that v0 on; 3 full-gate cases mismatched on v0): HOT84(0x08881C38u, func_08881C38, Word);
// Not registered (compared 0 in the fast gate): HOT84(0x0887BC90u, func_0887BC90, Word);
// Not registered (compared 0 in the fast gate (its callers never ran in the routes' window)): HOT84(0x08875038u, func_08875038, Word);
// Not registered (compared 0 in the fast gate): HOT84(0x0886C31Cu, func_0886C31C, Word);
