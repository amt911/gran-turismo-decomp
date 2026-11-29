// New batch main 934 (124- and 128-byte functions), hand-written structured C from `tools.disasm`. Delay slots are
// read as "before the branch / call"; `v0` (and `v1`) end as the asm leaves them on every exit path, including the
// early returns, and a `jalr` leaves the v0 its caller had at the callee's entry. Callee-saved registers are never
// written here, so the caller's s0-s7 come back by construction, as the original's epilogue restores them. No names:
// none of these has evidence yet.
// Audits: `tools.frame_audit` 0 wrong; `tools.arg_reads` clean; `tools.literal_check` clean; `tools.sp_loads` reports
// the 12 reporting functions' `lw $s0, 0x0/0x4($sp)` — the word the constructor stored in the frame slot, which the
// C++ reads as `word(rt, object_slot)` (a false positive of the "loaded from the slot it was not saved to" check).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_934 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call: v0 / v1 / f0 afterwards are the callee's, as after the original's `jal`.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).v0;
}
// The same for a callee that takes its value in $f12.
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, float value) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {value});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }

// 0x08B0A13C (a0 = object): under the lock at +0x48, folds the bytes of the 16-slot ring at +8 — from the index at +4
// up to the one at +0 (each `next` masked to the ring) — into a word, byte by byte; then the lock is released and the
// folded word is v0.

// 0x08B10B38 (a0 = this, a1 = other): locks this + 0x14 and other + 4 (0x08B34888), moves the pair (this + 0x4C,
// other + 0x3C) with 0x08B1FCD4, clears other + 0xA4 (in the call's delay slot), unlocks other + 4 with 0x08B34B24,
// runs 0x08B10A7C(this, other) and ends by unlocking this + 0x14.

// 0x08B1728C (a0 = object): 0x08B0CC04 primes the 0x130-byte block at sp, the object's state words are set (-1 at
// +0x19F8, the block's address at +0x19E0, the byte at +0x19DC and the words at +0x19EC, +0x19F0, +0x19FC zero, the
// last one in the call's delay slot), the six members from +0x18D4 to +0x19B0 are primed with 0x08B28C74 and
// 0x08B0C808(sp) finishes.
void func_08B1728C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x130u);
    call(rt, ctx, 0x08B0CC04u, {frame.at(0u)});
    put(rt, self + 0x19F8u, 0xFFFFFFFFu);
    put(rt, self + 0x19E0u, frame.at(0u));
    rt.memory().store8(self + 0x19DCu, 0u);
    put(rt, self + 0x19FCu, 0u);
    put(rt, self + 0x19F0u, 0u);
    put(rt, self + 0x19ECu, 0u);
    call(rt, ctx, 0x08B28C74u, {self + 0x18D4u});
    call(rt, ctx, 0x08B28C74u, {self + 0x1900u});
    call(rt, ctx, 0x08B28C74u, {self + 0x192Cu});
    call(rt, ctx, 0x08B28C74u, {self + 0x1958u});
    call(rt, ctx, 0x08B28C74u, {self + 0x1984u});
    call(rt, ctx, 0x08B28C74u, {self + 0x19B0u});
    call(rt, ctx, 0x08B0C808u, {frame.at(0u)});
}

// 0x08B2DFB4: 0x08B2DEE4 and 0x08B2DF58 each answer 64 bits (v0 / v1); the difference that comes out the same twice
// in a row is the answer — low half in v0, high half in v1. Both remembered halves start at -1.

// 0x08B323E4 (a0 = out): 0x08B2E0B0(out), then under the lock 0x08B35214() the 0x2C00-byte block 0x08B318E4 answers
// is built (and kept at *out) after 0x08C7AF08(); 0x08B3457C releases the lock, 0x08B2E0A4 runs and v0 = the
// 0x08C7AF08 answer.

// 0x08B33218: 0x08C7ABE8(1) and 0x08C7ABF8(0), then the one-time block at 0x08D691D8 — when its word at +8 is zero,
// 0x08B2E314(3, 0) and 0x08B2E134 give the value 0x08B1BA54(&table, value) takes (kept at +8), the byte at +0xC is
// cleared, and 0x08B2E214 runs the value. v0 on the early return is the `lui` the state's address was built from.

// 0x08B5D6B0 (a0 = out, a1 = state, a2 = value): the index 0x08B5C2B0(value) must select a nonzero entry below the
// count at state + 8 of the table at word(state + 4); 0x08B5D3DC(out, value, entry) ends the function. An index at or
// above the count, or a null entry, goes on in 0x08B5AFDC(0x08CB57AC), which does not return.

// 0x08B85948 (a0 = this, a1 = holder, a2 = value): the object at *holder (reported through 0x08A5BB7C(0x08C97BA4)
// when null) answers through its slot 0x4C, and the function the word at +0x88 of this's table names finishes with
// (this, answer, value).

// 0x08B89BB0: the same as 0x08B85948 with the report message 0x08C98D34.

// 0x08BE4008 (a0 = object): empties the two node lists at +4 and +8 — each walked through 0x08B64654 while the
// node's word at +8 is nonzero — then hands the lock at +0xC to 0x08B3457C (a tail call). The `beql` at the start
// runs its delay slot (reading +8) only when it is taken, so the first walk is decided by +4 alone.

// 0x08C20AD0 (a0 = object, a1 = holder): with the signed count at +8 positive, 0x08A6159C(holder, count) takes it and
// it is re-read; the count in hand (re-read or not) is boxed at sp with 0x08A85B1C, moved into the holder with
// 0x08A61584 and both stay with 0x08A5B9EC.

// 0x08C79828 (a0 = object): constructor — the vtable word at +0 and the one at +0xAC, 0x08C786B4 on +8, then the base
// pointer and the second word the table at 0x08CDC2F8 holds (at +4 and +8) replace +0, the second going to the offset
// the base's word at -0xC names; +4 is zeroed, +0xAC gets the final vtable and 0x08B6543C(+0xAC) ends the function.

// 0x08864A74 (a0 = object): a teardown — 0x088D9B1C on the word at +0x5AC of the object's first word with a1 = 1,
// then four calls on the object, then 0x0885F428 on it (a tail call).

// 0x0889D6B8 (a0 = holder of the object, a1 = argument): the object *a0 is locked (0x08B344E0) and every (function,
// argument) pair of its table at +0x28 is called with a1 = the argument, the count at +0x30 and the table base being
// re-read after each call; the object is unlocked with 0x08B3457C (a tail call).

// 0x08918068 (a0 = array of 4-byte entries, a1 = index): entry = word(a0 + a1*4 + 8). When 0x089277BC(entry,
// a0 + a1*4) answers zero and the object 0x08918040(array, 0) holds a null word at +0x9C, the answer is 1; otherwise
// it is 1 only when 0x089277BC(entry, 0) answers zero and 0x0891FF94(entry) answers non-zero.

// --- the reporting family: a constructor on a temporary, one field of the object it leaves there is reported through
// a second temporary, the answer is moved into the caller's holder and both temporaries are released ---

enum class Reported { Word, UnsignedHalf, UnsignedByte, Object, Address, Float };

// `object_below`: the constructor's temporary is at sp (the report's at sp + 4), otherwise at sp + 4 (the report's at
// sp). The release that comes last is the constructor's temporary.
void report_value(Runtime &rt, AllegrexContext &ctx, u32 constructor, u32 error_text, u32 report, Reported reported,
                  u32 offset, bool object_below) {
    const u32 holder = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 object_slot = frame.at(object_below ? 0u : 4u);
    const u32 value_slot = frame.at(object_below ? 4u : 0u);
    call(rt, ctx, constructor, {object_slot});
    const u32 object = word(rt, object_slot);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {error_text});
    switch (reported) {
    case Reported::Word: call(rt, ctx, report, {value_slot, word(rt, object + offset)}); break;
    case Reported::UnsignedHalf: call(rt, ctx, report, {value_slot, rt.memory().load16(object + offset)}); break;
    case Reported::UnsignedByte: call(rt, ctx, report, {value_slot, byte_u(rt, object + offset)}); break;
    case Reported::Object: call(rt, ctx, report, {value_slot, object}); break;
    case Reported::Address: call(rt, ctx, report, {value_slot, object + offset}); break;
    case Reported::Float: call_float(rt, ctx, report, {value_slot}, float_at(rt, object + offset)); break;
    }
    if (holder != value_slot) call(rt, ctx, 0x08A5BAD8u, {holder, word(rt, value_slot)});
    call(rt, ctx, 0x08A5B9ECu, {value_slot});
    call(rt, ctx, 0x08A5B9ECu, {object_slot});
}

// 0x0896DCD4 (a0 = holder): reports the word at +0x8C of 0x08969244(sp + 4) (0x08CA2880 when it is null).
// 0x089740A4 (a0 = holder): reports the word at +0x18 of 0x08973EF8(sp + 4) (0x08CA2BF0 when null).
// 0x089C3A14 (a0 = holder): reports the float at +0x28 of 0x089C39D4(sp + 4) in $f12 (0x08CA62A0 when null).
// 0x089FDC8C (a0 = holder): reports the word at +0x14 of 0x089FDB7C(sp) (0x08CA8818 when null).
// 0x089FFCDC (a0 = holder): reports the word at +0x80 of 0x089FF65C(sp + 4) (0x08CA8A30 when null).
// 0x08A39C4C (a0 = holder): reports the word at +0x20 of 0x08A39AF0(sp) (0x08CAD480 when null).
// 0x08A3B160 (a0 = holder): reports the float at +0x28 of 0x08A3A9D0(sp) in $f12 (0x08CAD544 when null).
// 0x08A3F9D8 (a0 = holder): reports the half at +0x16 of 0x08A3F544(sp + 4) (0x08CADA5C when null).
// 0x08A3FA58 (a0 = holder): reports the byte at +0x18 of 0x08A3F5E4(sp + 4) (0x08CADA70 when null).
// 0x08A3FC30 (a0 = holder): reports the address +0x108 of 0x08A3F76C(sp + 4) (0x08CADA50 when null).
// 0x08A4163C (a0 = holder): reports the object 0x08A40E90(sp) itself (0x08CADBFC when null).

// 0x08991E44 (a0 = object): releases the chain the object's word at +0x84 heads (each node through the virtual at
// +0x19C of its own table, the next one at its +0x54), then asks the object's virtual at +0x1A4 and stores the word
// at +0x10 of the object's +0x78 area when it answered non-zero, the word at (+0x78) + 0xC otherwise, into +0x9C.

// 0x089B22A4 (a0 = object, a1 = value): 0x089AB800 on the object, then three calls on the pair (+0x30, +0x18) — the
// value goes into the second one as a3 with a2 = 0 — then 0x089AB8A8 on the object (a tail call).

// 0x089C5680 (a0 = object, a1 = value): builds a value at sp (0x08A12E38), passes it with the value to the virtual at
// +0x1C of the object it built (0x08CA636C reported when that is null), reports the pair through
// 0x089C160C(object, sp), releases sp and v0 = object.

// 0x08A1369C (a0 = object, a1 = state): locks the object's +0x10 area with 0x08B34888; the state goes into +0xC —
// always, unless it is 2 and one of the bytes at +0x40 and +0x41 is set — and v0 = 1 only when it was stored; the area
// is unlocked with 0x08B34B24.

// ---- end of batch main 934 bodies ----
} // namespace
} // namespace new_batch_main_934
} // namespace gt::game

#define NEWMAIN934(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_934::name, gt::ReturnKind::kind)
NEWMAIN934(0x08B1728Cu, func_08B1728C, Word);
