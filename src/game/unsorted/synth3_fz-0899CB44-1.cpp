// New batch (main session 3873): functions no game route reaches, drafted for the formal proof (tools.equiv).
// Every path is kept, error and early-exit paths included, so the proof can compare it with the original for every input.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3873_s3 {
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
// The asm's `subu` + `sra 2`: the element count of a range of 4-byte words, rounded towards minus infinity.
s32 words_between(u32 high, u32 low) { return static_cast<s32>(high - low) >> 2; }

// func_0899CB44(this): a virtual guard first, slot 0x10C of *this (s5 = this in the delay slot of the call); a zero answer is a
// success, like a null pointer at this+0x24 — both exits return v0 = 1. Otherwise it rebuilds the container at this+0x28 (its object
// has {begin, end} at +0x14 / +0x18; a null object is reported through func_08A5BB7C(D_08CA483C) and then still read) into the
// scratch vector {sp+0x14, sp+0x18, sp+0x1C} of (end - begin) / 4 + 1 words from func_08A5BC20((n + 1) * 4, 4): the range is closed,
// filled by func_08B85AF4(block, n + 1, sp+0x4, sp+0x1), word 0 is this+0x1C installed through func_08A76AAC(sp+0xC, sp+0x8) and
// words 1..n are copied from the object's elements (func_08A5BAD8(to, *from)) unless destination and source coincide. The scratch
// vector goes to the virtual slot 0xCC of the object at this+0x24 (null: func_08A5BB7C(D_08CA47D4) first, then the slot is read off
// the null word too), is released, and the block goes through func_08B856B0(begin, end, sp) before func_08A5BC54 frees it.
} // namespace
} // namespace new_batch_main_3873_s3
} // namespace gt::game

#define NEW3873(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3873_s3::name, gt::ReturnKind::kind)
