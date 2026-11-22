// New batch, main session 440: the functions the fix-list of 2026-11-22 named, written by hand as structured C from
// `tools.disasm`. Most were drafted before and mismatched the original in the gate; each fix is named on the function.
// v0 is left as the original leaves it on every path: a callee that never writes v0 hands the caller's value on, and the
// call helpers (`call_full`, `call_virtual`) also keep v1 / f0, so a callee that leaves v1 alone leaves the caller's
// there (the `jalr` convention the asm relies on: v1 holds the vtable at the call, and a slot that never writes v1 hands
// it back — 0x08A83FB8 and 0x08B42618 store it).
//
// Skipped, with the reason read from the asm (do not draft these without a harness answer for them):
//   0x08BB1534: `j 0x08BB1534` (two instructions, a self jump) — an endless loop; a case can only hang.
//   0x08B35530: `break 0` then `jr $ra` — a trap on entry; the original faults, so no case compares.
//   0x08B7B2E4: setjmp (stores s0-s7, sp, fp, ra, f20-f31 into the buffer and returns 0) — out of scope by rule.
//   0x08B7B34C: the matching longjmp (reloads that block, including sp and ra, and returns a1 or 1) — out of scope.
//   0x08B17104: its first call is 0x08B7B34C(member + 0x2C, 1) — a context restore that reloads sp and ra before the
//     body runs, so a case jumps to whatever saved ra the synthetic record holds and never comes back.
//   0x08B6250C: an exception-registration walk with no `jr ra` and no epilogue: it ends by calling 0x08B6459C, which
//     calls through the handler at 0x08CE0E54 and never returns to it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_440 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values (call_guest's result keeps a1 too).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// `lw v1, (object); lw v0, slot(v1); jalr v0`: v0 holds the target at the call and v1 the vtable, so a slot that never
// writes v1 hands the vtable back to the caller.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The high half the loader leaves in a relocated `lui` (the low half is the `addiu`'s immediate): a function that returns
// with such a pair untouched leaves this value in v0.
constexpr u32 lui_of(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// vmmul.q's source register operand as the instruction encodes it: matrix 2, column 0, transposed (E200).
constexpr u32 kTransposedMatrix2 = 0x28u;

// 0x0886A704 (a0 = object): stores the vtable 0x08CBF680, the handle 0x08B62344(0x4244) at +4 and a string table at +8;
// when the flag byte at 0x08D752D0 is clear it re-registers 0x08D752D8 first (0x08B6441C, 0x08B64494). A flag byte that
// is set returns with v0 = v1 = the relocated `lui` 0x08D70000, not its raw 0xA0000.
void func_0886A704(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 high = lui_of(0x08D752D8u);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = 0x08CBF680u;
    put(rt, self, 0x08CBF680u);
    const u32 handle = call_full(rt, ctx, 0x08B62344u, {0x4244u}).v0;
    call_full(rt, ctx, 0x0886A5C8u, {handle});
    put(rt, self + 4u, handle);
    ctx.gpr[3] = high;
    ctx.gpr[2] = high;
    const u32 flag = static_cast<u32>(signed_byte(rt, 0x08D752D0u));
    ctx.gpr[5] = flag;
    ctx.gpr[4] = 0x08D752D0u;
    if (flag != 0u) {
        put(rt, self + 8u, 0x08D752D8u);
        ctx.gpr[2] = high;
        return;
    }
    if (call_full(rt, ctx, 0x08B6441Cu, {0x08D752D0u}).v0 != 0u) {
        ctx.gpr[2] = 0x08CBF690u;
        put(rt, 0x08D752D8u, 0x08CBF690u);
        call_full(rt, ctx, 0x08B64494u, {0x08D752D0u});
    }
    put(rt, self + 8u, 0x08D752D8u);
}

// 0x0887336C (a0 = object): a destructor. It stamps 0x08CBFA2C at +0xC and 0x08CBFA00 at +0, releases the object at +0x60
// through its vtable slot 0 (the string at +0x5C goes as a1; both words are cleared), re-stamps +0xC with 0x08CD7310 and
// runs 0x08AF484C(+0xC), then leaves 0x08CBF428 in both +0 and v0.
void func_0887336C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 0xCu, 0x08CBFA2Cu);
    put(rt, self, 0x08CBFA00u);
    const u32 member = word(rt, self + 0x5Cu + 4u);  // s1 + 4: s1 is the object's +0x5C
    ctx.gpr[3] = member;
    if (member != 0u) {
        (void)call_virtual(rt, ctx, member, 0u, {member, word(rt, self + 0x5Cu)});
        put(rt, self + 0x5Cu + 4u, 0u);
        put(rt, self + 0x5Cu, 0u);
    }
    put(rt, self + 0xCu, 0x08CD7310u);
    call_full(rt, ctx, 0x08AF484Cu, {self + 0xCu});
    put(rt, self, 0x08CBF428u);
    ctx.gpr[2] = 0x08CBF428u;
}

// 0x08A83FB8 (a0 = object, a1 = destination, a3 = holder of the value): the object at *a3 answers its virtual at +0x50
// with a 64-bit value that is xored with a0's +0x18 / +0x1C, turned into a new shared control block by 0x08A83160
// (v0/v1 of the slot are its high/low words) and assigned to a1 unless a1 is the frame, which is released instead.
// The slot's v1 is the vtable word when the slot leaves v1 alone; reading the callee's stale v1 here put another arena
// pointer into the block at +0x1C (the gate compared the block's word).

// 0x08AF2D20 (a0 = holder): 0x08AF296C(a0) answers holder[0] + 0x40, a record of three words; they move into the frame's
// stack triple (the record is left zeroed), the triple's first two words and its address go to 0x08C3F8BC, and a non-zero
// first word is released with 0x08B35254. v0 is 0 when there is nothing to release, else that call's answer.
void func_08AF2D20(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 record = call_full(rt, ctx, 0x08AF296Cu, {holder}).v0;
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0xCu), 0u);
    const u32 first = word(rt, record);
    put(rt, frame.at(4u), first);
    put(rt, record, 0u);
    const u32 second = word(rt, record + 4u);
    put(rt, frame.at(8u), second);
    put(rt, record + 4u, 0u);  // the word the frame held there: the zero just stored
    const u32 third = word(rt, record + 8u);
    put(rt, frame.at(0xCu), third);
    put(rt, record + 8u, 0u);
    ctx.gpr[6] = frame.at(0u);
    call_full(rt, ctx, 0x08C3F8BCu, {first, second, frame.at(0u)});
    const u32 pending = word(rt, frame.at(4u));
    ctx.gpr[2] = pending;
    if (pending != 0u) {
        ctx.gpr[4] = pending;
        call_full(rt, ctx, 0x08B35254u, {pending});
    }
}

// 0x08B42618 (a0 = object, a1 = first, a2 = output, a3 = flag byte): the member at +0xB0's virtual at +0x3C answers a
// 64-bit word (member, a1) that goes to the output's +8 / +0xC; 0x08B3FF90(+sp, a1 + 0x12) and 0x08B3FA3C(+sp, 0x4E9D)
// build a record on the frame, and the member's virtual at +0x64 ends with (member, output, record, flag). The slot's v1
// is the member's vtable word when the slot leaves v1 alone — the output's +0xC takes it (the gate compared that word).

// 0x08B56D4C (a0 = object): with bit 10 of the word at +0xD1C set, clears it, takes the matrix 0x08B56A88(object) and the
// one at *(object + 0xD00), multiplies them (vmmul.q M000, E200, M100) and stores the four columns at +0x840 .. +0x870;
// v0 = object + 0x800 either way. The earlier draft loaded the second matrix into C000..C030 instead of C100..C130 and
// multiplied M200 (the untransposed operand), so C000 and the stored matrix came out zero.
void func_08B56D4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 flags = word(rt, self + 0xD1Cu);
    const u32 cleared = flags & ~0x400u;
    ctx.gpr[3] = cleared;  // `ins $v1, $zero, 10, 1`, in the branch's delay slot
    ctx.gpr[2] = flags & 0x400u;
    if ((flags & 0x400u) != 0u) {
        put(rt, self + 0xD1Cu, cleared);  // the jal's delay slot
        const u32 matrix = call_full(rt, ctx, 0x08B56A88u, {self}).v0;
        for (u32 column = 0u; column < 4u; ++column) gt::vfpu::load_quad(rt, ctx, 8u + column, matrix + 0x10u * column);
        const u32 other = word(rt, self + 0xD00u);
        for (u32 column = 0u; column < 4u; ++column) gt::vfpu::load_quad(rt, ctx, 4u + column, other + 0x10u * column);
        gt::vfpu::matrix_multiply(ctx, 0u, kTransposedMatrix2, 4u, 4u);
        for (u32 column = 0u; column < 4u; ++column) gt::vfpu::store_quad(rt, ctx, column, self + 0x840u + 0x10u * column);
    }
    ctx.gpr[2] = self + 0x800u;
}

// 0x08BE6D44 (dest = a0, count = a1, source = a2): fills `count` 0x28-byte records at dest (a null dest is skipped but
// still advances) from the same source record, stamping dest[0] = 0x08CCE6E0 and copying source +4 .. +0x24 (the two last
// words are read after the first seven stores, so overlapping source and dest copy as the original does). v0 / v1 are
// source +4 / +8 of the last copy; with count 0 v0 keeps the relocated `lui` 0x08CD0000 (the earlier draft returned its
// raw 0x4D0000).
void func_08BE6D44(Runtime &rt, AllegrexContext &ctx) {
    u32 dest = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    ctx.gpr[2] = lui_of(0x08CCE6E0u);  // the first branch's delay slot
    if (count == 0u) return;
    for (u32 done = 1u;; ++done) {
        if (dest != 0u) {
            const u32 w1 = word(rt, source + 4u);
            const u32 w2 = word(rt, source + 8u);
            const u32 w3 = word(rt, source + 0xCu);
            const u32 w4 = word(rt, source + 0x10u);
            const u32 w5 = word(rt, source + 0x14u);
            const u32 w6 = word(rt, source + 0x18u);
            const u32 w7 = word(rt, source + 0x1Cu);
            put(rt, dest + 4u, w1);
            put(rt, dest + 8u, w2);
            put(rt, dest + 0xCu, w3);
            put(rt, dest + 0x10u, w4);
            put(rt, dest + 0x14u, w5);
            put(rt, dest + 0x18u, w6);
            put(rt, dest + 0x1Cu, w7);
            const u32 w8 = word(rt, source + 0x20u);
            const u32 w9 = word(rt, source + 0x24u);
            put(rt, dest, 0x08CCE6E0u);
            put(rt, dest + 0x20u, w8);
            put(rt, dest + 0x24u, w9);
            ctx.gpr[2] = w1;
            ctx.gpr[3] = w2;
        }
        dest += 0x28u;
        if (count == done) return;
    }
}

// 0x08C73920 (a0 = string, a1 / a3 = the two arguments of 0x08B36170, a2 = the start position): walks backwards from
// min(a2, length - a3) (the length is the word at data - 0xC) while 0x08B36170(data + position, a1, a3) answers non-zero,
// and answers the position where it answers 0, or -1 when a3 is longer than the string or the walk runs out.
void func_08C73920(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    const u32 position = ctx.gpr[6];
    const u32 count = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    const u32 data = word(rt, self);
    const u32 length = word(rt, data - 0xCu);
    if (length < count) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const u32 last = length - count;
    put(rt, frame.at(0x10u), position);
    put(rt, frame.at(0u), last);
    const u32 start = position < last ? position : last;  // `movz $v0, $sp, $a2`: the frame word unless a2 is below it
    put(rt, frame.at(0x10u), start);
    u32 current = word(rt, frame.at(0x10u));  // `lw $s0, 0x10($sp)`: the position is lived in the frame
    for (;;) {
        if (call_full(rt, ctx, 0x08B36170u, {data + current, other, count}).v0 == 0u) break;
        const u32 next = current - 1u;
        put(rt, frame.at(0x10u), next);
        current = word(rt, frame.at(0x10u));
        if (current == 0xFFFFFFFFu) break;
    }
    ctx.gpr[2] = current;
}

// 0x08C73A98 (a0 = string, a1 = the string 0x08B79998 gets, a2 = the first position, a3 = its third argument): when the
// count is non-zero and the position is below the length (the word at data - 0xC), tests the signed byte at data + position
// forward until 0x08B79998 answers non-zero, and answers that position, else -1. A zero count answers -1 before the data
// word is read at all: dereferencing a0 first walked the arena at +0 (the earlier draft faulted at address 0).
void func_08C73A98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    const u32 count = ctx.gpr[7];
    u32 position = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    if (count == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    u32 data = word(rt, self);
    ctx.gpr[3] = data;
    while (position < word(rt, data - 0xCu)) {
        const u32 character = static_cast<u32>(signed_byte(rt, data + position));
        if (call_full(rt, ctx, 0x08B79998u, {other, character, count}).v0 != 0u) {
            ctx.gpr[2] = position;
            return;
        }
        data = word(rt, self);
        ctx.gpr[3] = data;
        ++position;
    }
    ctx.gpr[2] = 0xFFFFFFFFu;
}

} // namespace
} // namespace new_batch_main_440
} // namespace gt::game

#define MAIN440(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_440::name, gt::ReturnKind::kind)
MAIN440(0x0886A704u, func_0886A704, Word);
MAIN440(0x0887336Cu, func_0887336C, Word);
MAIN440(0x08AF2D20u, func_08AF2D20, Word);
MAIN440(0x08B56D4Cu, func_08B56D4C, Word);
MAIN440(0x08BE6D44u, func_08BE6D44, Word);
MAIN440(0x08C73920u, func_08C73920, Word);
MAIN440(0x08C73A98u, func_08C73A98, Word);
