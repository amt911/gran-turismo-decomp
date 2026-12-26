// Main-session batch 996 (draft only — the gate runs elsewhere): eight functions of 166-167 instructions written by
// hand as structured C from `tools.disasm`. No name has evidence, so they keep the recompiler's func_XXXXXXXX names.
// 0x088FC794 and 0x088FCA30 are the same constructor body byte for byte (two entry points); they share one helper.
// Every exit path leaves v0 as the asm does: a call's result where the asm ends with a call, the value it keeps in
// s0 across the epilogue, the word it loads before returning, or (Void) whatever the last call left there.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_996 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call through `jal`: afterwards v0 / v1 / f0 are the callee's, as the instruction after the jal sees them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
u32 wsbw(u32 value) { return __builtin_bswap32(value); }  // Allegrex wsbw: the bytes of the word reversed

// --- 0x0895BD2C ---
// a0 = owner: state = word(a0+8), sub = word(a0+0xC) + 0x270. Two queries (0x0895549C, 0x0895BC94) run first; the
// first one's f0 is the gain used at the end. The byte at state+0x5F8 picks an entry of the table at sub+0x58, the
// byte at state+0x5F9 = 1 turns on the step computation: a ratio (state+0x590 / state+0x5E8) clamped between the
// table entry at sub+0x58+4*byte(sub+0x10) and 1.0 is either used directly or, when 0x0895BBA4 answers non-zero,
// derived from the halfword at sub+0x48 by lerping two constants with state+0x530. The result moves the value at
// state+0x5F0 towards that target by gain*rate, setting the flag byte at state+0x512 when it lands short, and f0 =
// the new value * 0x089491A0(a0, f12 = state+0x534).

// --- 0x08882030 ---
// --- 0x088E06E8 ---
// a0 = owner. 0x088DAA84(a0) must answer non-zero; when either word at the +0x130 object's +0x40/+0x44 is set the
// function answers that object. Otherwise a count ((a0+0x660 - a0+0x65C) >> 4) is compared against 0x088DAA8C's
// answer, and when the count is smaller that answer is the result. With a0+0x640 null or 0x088E5218 accepting it, the
// first walk visits each 0x2F8-byte record at word(a0+0xC0) and passes the accepted ones to 0x088DC180. The second
// walk over the same records (index = a0+0x130 + i, record = word(a0+0xC0)+0x2F8*i) handles the ones whose +4 word is
// 1: two probes (0x088E85E8, 0x088E8778) accept, 0x088F8D58 and 0x088F8A84 answer two objects, the object at
// a0+0x148 is asked through its slot 0x60 (a2 = (word(record for byte at +0x54)+0x1C) == 0, t1 = that record's
// +0x2C), the second 0x088F8D58 answer gets its slots 0x10 / 0x1C called and byte +0xC set / +0xB cleared, and the
// +0x134 object is called through slot 0x18. v0 = 0 after the walk.

// --- 0x088FC794 / 0x088FCA30 (the same body, two entry points) ---

// --- 0x089DE324 ---
// a0 = owner (the two 12-byte vectors at +0x100 (bit 8 of +0x140 clear) and +0x10C), a1 = a pointer to the object.
// The object's slot 0x7C answers a count. With a count the vector is shortened or grown to it, then per element the
// object at *(a1) is asked through slot 0x84 into the temporary at sp+0xC, that temporary's object through slot 0x84
// into sp+8 (slot 0x54's float lands at element+0), and through 0x84 into sp+4 with index 1 (slot 0x54's float at
// element+4); every temporary is released through 0x08A5B9EC. With a zero count the vector's three words are zeroed
// and 0x08BF0BF0 / 0x08B35254 dispose of them. A null where an object is expected takes the 0x08A5BB7C assert path.

} // namespace

#define NEW996(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_996::name, gt::ReturnKind::kind)

} // namespace new_batch_main_996
} // namespace gt::game
