// New batch main-session 949: 29 functions that were drafted before (new_batch_main_14_p31 / _15) and either mismatched the gate
// or were skipped twice, rewritten by hand as structured C from `tools.disasm`. Draft, unverified: the writer does not run the
// gate (docs/agents/decomp-workflow.md), so nothing here is "done".
//
// What the earlier drafts got wrong and this file fixes:
//   * 0x08B301C4 - func_08B2E0A4 gets the answer of func_08B2E0B0 (s1), not the thread handle func_08B35214 returned.
//   * 0x08B62260 - v0 at the refcount exits is the loaded count (or the word at +0x10 when a bump wraps to 0), not the holder.
//   * 0x08B8ECAC / 0x08BA8FB0 - v0 on the way out is the last `addiu v0, a0, -1` of the ll/sc pair or the last virtual call's
//     answer, so the loop carries it.
//   * the tagged delegates (0x08B8CB18 group, 0x08BF0570 group, 0x08C25A3C group) hand the first callee the argument registers
//     the original leaves there (a1 = the dereferenced index / base, a2, a3) instead of only a0.
//
// Rules followed: a `jal` / `jalr` delay slot runs BEFORE the call (stores and loads the delay slot performs happen first), v0
// is what the asm leaves on every exit path, `sra` stays arithmetic, and only the argument registers a callee reads are passed.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_949_p31 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using GuestResult = gt::GuestResult;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call: arguments go in a0-a3 (and f12.. for the float list), and afterwards v0 / v1 / f0 / a1 are the callee's, as
// after the original's `jal` (call_guest reports v1, f0 and a1; the rest of the context is the caller's own).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).v0;
}
// A virtual call: `lw v1, 0(object); lw v0, offset(v1); jalr v0`, so the callee starts with v1 = the vtable and v0 = its own
// address (an empty virtual then answers that address, hot_common's note).
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    const u32 target = word(rt, table + offset);
    ctx.gpr[2] = target;
    return call_full(rt, ctx, target, arguments).v0;
}
u32 shr1(u32 value) { return static_cast<u32>(static_cast<s32>(value) >> 1); }
u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// 0x08AB5620 (a0 = object with the vtable word at +0 and the +0x108 handler, a1 = pointer to the holder pointer): the holder's
// object (null ends the function with v0 untouched) answers its virtual +0xDC with (object, 0); the holder is re-read (reported
// through func_08A5BB7C(0x08CB3EC4) when null), its virtual +0xD8 runs, and the handler is the tail call with
// (a0, the first answer, the second).

// 0x08ABD034 (a0 = object): the state word at +0x10 takes func_08B2E750(a0)'s answer; virtual +0x2C runs, then virtual +8
// while it answers non-zero: +0x34, +0x38, +8 again and, when it is still non-zero, +0x3C before the loop repeats. Virtual
// +0x30 ends the work, +0x10 becomes -1 and so does v0.

// 0x08AC7EDC (a0 = object with a member at +4, a state byte at +0xC, a worker at +8, a callback at +0x10, its argument at
// +0x14 and a reporter at +0x18): until the byte at +0xC is clear: func_08B2E0B0(), func_08B28C44(a0's +4), the worker through
// func_08B34888 / func_08B34B24, func_08B2E0EC(reporter), the callback (a0 = its argument) when non-null, the byte at +0xD
// cleared, then func_08B34888 / func_08B28BE8 / func_08B34B24 on the worker again.

// 0x08B301C4 (a0 = object with a state byte at +4, a lock at +0x8FC and a handle at +0x12A8): func_08B30110(a0) then, when
// the byte at +4 is set, the func_08B2E0B0 / func_08B35214 / func_08B344E0 lock (the handle func_08B35214 answers), func_08C7AE88
// on that handle, func_08B2F17C(0x1800, 1) stored at 0x08D69164, func_08B3457C on the handle and func_08B2E0A4 on
// func_08B2E0B0's own answer; then the lock at +0x8FC, func_08B2F548(a0), the handle -1, the byte at +4 and the word at +0x14
// cleared, and a tail call of func_08B3457C(lock).

// 0x08B62260 (a0 = an argument passed on to func_08B62178): its holder (null ends the function with v0 = the holder) holds an
// object whose words +0x30/+0x34 must be the C++ ABI id (0x432B2B00 / 0x474E5543); otherwise the holder is cleared and the
// object's +0x30 goes to func_08B733F0 as a tail call. With the id the reference count at +0x14 is bumped when negative (a bump
// that wraps to 0 makes the holder take the word at +0x10) or decremented: a count that reaches 0 hands the string at +0x30 to
// func_08B733F0 (after the holder takes the word at +0x10), and a count of 1 takes the reported path (func_08B6459C). v0 on
// the plain returns is the count the function loaded, or the word at +0x10 where the holder takes it.

// 0x08B8ECAC / 0x08BA8FB0 (a0 = first, a1 = end, records of 8 bytes): each record's object at +4 is skipped when null; its
// counters at +4 and +8 are decremented (the original's ll/sc pairs, a plain read-modify-write here) and a counter that reaches
// zero calls the object's virtual +8 (the first) or +0xC (the second) with the object. v0 on the way out is whatever the last
// write left: the decremented counter, the last virtual answer, or - where nothing was decremented - the entry value.
void release_reference_range(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 result = ctx.gpr[2];
    for (u32 at = begin; at != end; at += 8u) {
        const u32 object = word(rt, at + 4u);
        if (object == 0u) continue;
        const u32 first = word(rt, object + 4u);
        result = first - 1u;
        put(rt, object + 4u, result);
        if (first != 1u) continue;
        result = virtual_call(rt, ctx, object, 8u, {object});
        const u32 second = word(rt, object + 8u);
        result = second - 1u;
        put(rt, object + 8u, result);
        if (second != 1u) continue;
        result = virtual_call(rt, ctx, object, 0xCu, {object});
    }
    ctx.gpr[2] = result;
}

// 0x08BF0570 / 0x08C08E1C / 0x08C13230 (a0 = the result object, a1 = the invoker, a2 = a base): a tagged pair of dispatches.
// Each tag (+0x18 first, +0x20 second) is halved for the pointer adjustment and its bit 0 says whether the function comes from
// the vtable pair (+0x14 / +0x1C of the invoker) or is that base itself. The first target runs with the adjusted pointer, the
// second one with the first answer plus its own half, then func_0896418C(a0, second) and the second answer's word at +0x10 is
// stored at a0's +0x10; v0 = a0.
void tagged_pair(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 invoker = ctx.gpr[5];
    const u32 tag = word(rt, invoker + 0x18u);
    const u32 base = word(rt, invoker + 0x14u);
    const u32 at = ctx.gpr[6] + shr1(tag);
    ctx.gpr[3] = tag & 1u;
    ctx.gpr[5] = base;
    u32 function = base;
    if ((tag & 1u) != 0u) function = word(rt, word(rt, at) + base);
    ctx.gpr[2] = function;
    const u32 first = call_full(rt, ctx, function, {at}).v0;
    const u32 second_tag = word(rt, invoker + 0x20u);
    const u32 second_at = first + shr1(second_tag);
    ctx.gpr[3] = shr1(second_tag);
    ctx.gpr[2] = word(rt, invoker + 0x1Cu);
    if ((second_tag & 1u) != 0u) {
        ctx.gpr[3] = word(rt, invoker + 0x1Cu);
        ctx.gpr[2] = word(rt, second_at) + ctx.gpr[3];
    }
    const u32 second = call_full(rt, ctx, ctx.gpr[2], {second_at}).v0;
    call(rt, ctx, 0x0896418Cu, {self, second});
    put(rt, self + 0x10u, word(rt, second + 0x10u));
    ctx.gpr[2] = self;
}

// 0x08C25A3C / 0x08C2CDC4 (a0 = the invoker, a2 = pointer to the pointer the first dispatch adjusts, t0 = handed to
// func_08AA2920): the same tagged pair as above on the invoker's +0x18/+0x14 and +0x20/+0x1C, but the second target is the tail
// call with (adjusted first answer, func_08AA2920(t0)'s answer). 0x08C37E8C is the same shape through func_08AA2AFC.
void pointer_pair(Runtime &rt, AllegrexContext &ctx, u32 prepare) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 index_ptr = ctx.gpr[6];
    const u32 prepared = call(rt, ctx, prepare, {ctx.gpr[8]});
    const u32 index = word(rt, index_ptr);
    const u32 tag = word(rt, self + 0x18u);
    const u32 base = word(rt, self + 0x14u);
    const u32 at = index + shr1(tag);
    ctx.gpr[5] = tag;
    ctx.gpr[6] = base;
    u32 function = base;
    if ((tag & 1u) != 0u) {
        ctx.gpr[2] = word(rt, at) + base;
        function = word(rt, ctx.gpr[2]);
    } else {
        ctx.gpr[2] = prepared;
    }
    ctx.gpr[7] = function;
    const u32 first = call_full(rt, ctx, function, {at}).v0;
    const u32 second_tag = word(rt, self + 0x20u);
    const u32 half = shr1(second_tag);
    const u32 second_at = first + half;
    ctx.gpr[3] = half;
    ctx.gpr[2] = 0u;
    u32 target = word(rt, self + 0x1Cu);
    if ((second_tag & 1u) != 0u) {
        ctx.gpr[3] = word(rt, self + 0x1Cu);
        ctx.gpr[2] = word(rt, second_at) + ctx.gpr[3];
        target = word(rt, ctx.gpr[2]);
    }
    tail_call(ctx, target, {second_at, prepared});
}

// 0x08C72CF8 (a0 = destination, a1 = pointer to the object whose virtual +0x14 runs, a2 = an 8-word descriptor): the descriptor
// is copied to the stack at sp, the virtual gets (sp + 0x20, a1, sp) and the words it leaves at sp+0x20..0x3C are copied to the
// destination's +0..+0x1C; v0 = the destination.

// -------------------------------------------------------------------------------------------------------------------------
// The tagged delegates (a0 = the invoker, a1 points at the index, a2 = the value). The invoker holds a tag at +0x18 (>>1 for
// the pointer adjustment, bit 0 = "go through the object's vtable") and a base at +0x14; the same pair at +0x28/+0x24 picks
// the tail call's target. The first dispatch runs with the adjusted pointer and the original's a1 / a2 / a3 (the dereferenced
// index, the base, the tag), the second one - func_08B8C590 for the int members, func_08B8C5D4 for the float ones - with the
// value argument in a0, and the tail call goes to the second target with (adjusted first answer, its answer).
struct Dispatch {
    u32 function;
    u32 pointer;
    u32 v0;
    u32 v1;
};
Dispatch second_dispatch(Runtime &rt, u32 invoker, u32 pointer) {
    const u32 tag = word(rt, invoker + 0x28u);
    const u32 half = shr1(tag);
    const u32 at = pointer + half;
    if ((tag & 1u) == 0u) return {word(rt, invoker + 0x24u), at, 0u, half};
    const u32 base = word(rt, invoker + 0x24u);
    const u32 sum = word(rt, at) + base;
    return {word(rt, sum), at, sum, base};
}
u32 first_dispatch(Runtime &rt, AllegrexContext &ctx, u32 invoker, u32 index) {
    const u32 tag = word(rt, invoker + 0x18u);
    const u32 base = word(rt, invoker + 0x14u);
    const u32 at = index + shr1(tag);
    ctx.gpr[5] = index;
    ctx.gpr[6] = base;
    ctx.gpr[7] = tag;
    ctx.gpr[3] = tag & 1u;
    u32 function = base;
    if ((tag & 1u) != 0u) function = word(rt, word(rt, at) + base);
    ctx.gpr[2] = function;
    return call_full(rt, ctx, function, {at}).v0;
}
void tagged_int(Runtime &rt, AllegrexContext &ctx, u32 second_call) {
    GuestFrame frame(ctx, 0x10u);
    const u32 invoker = ctx.gpr[4];
    const u32 value_argument = ctx.gpr[6];
    const u32 result = first_dispatch(rt, ctx, invoker, word(rt, ctx.gpr[5]));
    const Dispatch target = second_dispatch(rt, invoker, result);
    ctx.gpr[2] = target.v0;
    ctx.gpr[3] = target.v1;
    const u32 value = call(rt, ctx, second_call, {value_argument});
    tail_call(ctx, target.function, {target.pointer, value});
}
void tagged_float(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 invoker = ctx.gpr[4];
    const u32 value_argument = ctx.gpr[6];
    const u32 result = first_dispatch(rt, ctx, invoker, word(rt, ctx.gpr[5]));
    const Dispatch target = second_dispatch(rt, invoker, result);
    ctx.gpr[2] = target.v0;
    ctx.gpr[3] = target.v1;
    const GuestResult value = call_full(rt, ctx, 0x08B8C5D4u, {value_argument});
    ctx.fpr[12] = value.f0;
    tail_call(ctx, target.function, {target.pointer});
}


// 0x089B8DA0 (a0 = self, a1 = a flag, a2 = an object, a3 = an extra value): 0x08A5BA28(object); the object's +0x48 member
// through 0x089B8BB4(member, flag, object) when set; with the flag, 0x089BA6CC(object, self), 0x089BAA60(object, flag) and
// 0x089BA6CC(object, 0); 0x089B8C6C(self, object, extra); the virtual +0x190 of the object at self's +4 with (it, object); then
// the tail call 0x08A5B970(object).

// 0x089C946C (a0 = object): the ring at +0x48 (its sentinel at +0x4C) is emptied under the global lock 0x08CF4E98: every node
// from the word at +0x54 releases its +0x14 through 0x089F0AFC (a null one reported through func_08A5BB7C(0x08CA638C)) and the
// next node comes from 0x08B5F100; then 0x08C01C34(ring, ring's +8), the ring reset to empty and the lock released by tail call.

// 0x08A13844 (a0 = the object): constructor-shaped - the vtable 0x08CD0418 at +0, 0x08ACF184(word(0x08CFFAAC), 0), the byte at
// +0x41 set, then 0x08A1371C(this), the members at +0x10, +0x3C (through its word), this again, +0x240, +0x200, +0x178, +0x140,
// +0xA0, +0x5C and +0x10 again each torn down, 0x089C16C8(this), and the tail call 0x08A5BC54(this, 0x7C0, 4).

// 0x08B10A7C (a0 = a tree owner, a1 = the keyed object): the list at a0+0x58 is walked while the key (a1+0xF0, a1+0xF4) sorts
// after a node's range (the +0xF0 / +0xF4 of the object the node's word points at), all comparisons signed (the asm's `slt`); then
// 0x08B34888(a1+4), the word at +0xA4 = 2, 0x08B1FC10(list, node, a1+0x3C), 0x08B34B24(a1+4) and the tail call
// 0x08B28C74(a0+0x64).
void func_08B10A7C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 keyed = ctx.gpr[5];
    const u32 list = self + 0x58u;
    // a1 / a2 of the asm after `lw a1, 0xF0(a1)` and `lw a2, 0xF4(a2)`: they stay the key's words through the loop.
    const u32 key_low = word(rt, keyed + 0xF0u);
    const u32 key_high = word(rt, keyed + 0xF4u);
    // v0 / v1 as the asm leaves them: the loop's compare results and the loaded range words. A list that is empty
    // leaves the entry values in place.
    const auto slt = [](u32 a, u32 b) -> u32 { return static_cast<s32>(a) < static_cast<s32>(b) ? 1u : 0u; };
    u32 v0 = ctx.gpr[2];
    u32 v1 = ctx.gpr[3];
    u32 node = word(rt, list + 4u);
    if (node != 0u) {
        v1 = word(rt, node);                      // lw v1, 0(s1)
        for (;;) {
            const u32 range = v1;
            const u32 low = word(rt, range + 0xF0u);
            v0 = slt(key_low, low);               // slt v0, a1, a0
            v1 = word(rt, range + 0xF4u);         // lw v1, 0xF4(v1): the high word, in the delay slot of the bnez
            if (v0 != 0u) break;                  // key below this range: stop on this node (v0 = 1, v1 = high)
            v0 = slt(low, key_low);               // slt v0, a0, a1
            v1 = slt(key_high, v1);               // slt v1, a2, high: delay slot of the bnez below, always run
            if (v0 == 0u && v1 != 0u) break;      // same low, key_high < high: stop on this node (v0 = 0, v1 = 1)
            node = word(rt, node + 8u);           // lw s1, 8(s1)
            if (node == 0u) break;                // bnel not taken: falls out with the last v0 / v1
            v1 = word(rt, node);                  // bnel delay slot: range of the next node
        }
    }
    const u32 slot = keyed + 4u;
    ctx.gpr[2] = v0;
    ctx.gpr[3] = v1;
    call(rt, ctx, 0x08B34888u, {slot, key_low, key_high});
    ctx.gpr[2] = 2u;                              // addiu v0, zero, 2 (after the call returns)
    put(rt, keyed + 0xA4u, 2u);                   // sw v0, 0xA4(s2)
    call(rt, ctx, 0x08B1FC10u, {list, node, keyed + 0x3Cu});
    call(rt, ctx, 0x08B34B24u, {slot});
    tail_call(ctx, 0x08B28C74u, {self + 0x64u});
}

// 0x08B1A338 (a0 = a source, a1 = a target, a2 = a pair): 0x08B1A2AC(source, target) and 0x08B1A0B4(source); a 0x20-byte block
// (two zeroed head words, 0x08B34DA8 on its tail) takes the source's {+0, +4} at +0x10/+0x14 - the word at +4 with its count at
// +4 bumped when set - and the pair at +0x18/+0x1C; 0x08B1F1C4(target+0x2C, block), 0x08B28C74(target), v0 = source.

} // namespace
} // namespace new_batch_main_949_p31
} // namespace gt::game

#define NEW949(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_949_p31::name, gt::ReturnKind::kind)
NEW949(0x08B10A7Cu, func_08B10A7C, Word);
