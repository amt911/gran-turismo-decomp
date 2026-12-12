// New batch main 538: the functions the main session could not get useful inputs for before, written as structured
// C from `tools.disasm`. DRAFT: unverified until the verifier's gate runs (the input shapes are in
// config/synth_shapes.txt).
// What the batch is: the two-lookup combiner (0x088549C4), the teardown walk (0x088E5A34, 0x08AC6B24, 0x08B1A9E4,
// 0x08C18D28), the thread-block releaser (0x08B30110), the streaming/ring/counted-pointer group
// (0x08B28470, 0x08ACEA8C, 0x0886A464, 0x0886BB40), the block walkers (0x08BB0D40, 0x08BE864C, 0x08BF4814,
// 0x08C4B43C), the tagged-callback pair (0x08BEBF8C), the value builders (0x08828024 / 0x088280F8 / 0x088281CC /
// 0x088282A0, 0x089F9234 / 0x089F9308), the small setters (0x089061F4, 0x08C54C20, 0x088BF978, 0x0888B88C,
// 0x088756F0) and the container selectors (0x08B62934, 0x08C3A1A4).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace new_batch_main_538_p36 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same, keeping the callee's `f1` too (a caller reads the float result of a `jal`).
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments (EABI: they go in $f12-$f15).
u32 callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
          std::initializer_list<float> floats) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments, floats).v0;
    return ctx.gpr[2];
}
// A `lw v0, slot(vtable); jalr v0` call, keeping the callee's `v1` and `f0` as well.
GuestResult call_indirect_result(Runtime &rt, AllegrexContext &ctx, u32 target,
                                 std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `sra` (arithmetic) as the asm spells it; >> on an unsigned local would be a logical shift.
u32 sra(u32 value, unsigned bits) { return static_cast<u32>(static_cast<s32>(value) >> bits); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// Allegrex trunc.w.s: toward zero, NaN and out-of-range values give INT_MAX (portable: no C++ UB).
s32 trunc_w_s(float value) {
    if (!(value > -2147483648.0f && value < 2147483648.0f)) return std::numeric_limits<s32>::max();
    return static_cast<s32>(value);
}

// 0x088549C4 (a0 = destination, a1 = the first key, a3 = the second key): two lookups, each func_088547C4(cell,
// key) + func_08854678(holder) (the holder reported through func_08A5BB7C(0x08C9E188) when null) +
// func_08A5B9EC(cell), then func_088A6C48(first, second) combines them. v0 = that last answer.

// 0x088E5A34 (a0 = object with the owner at +0 and a member at +4): func_088E59A0(a0) and func_088E57CC(a0) clear
// it; when the owner has a child at +0xA4, func_08B2E2B8(0x4E20) runs, the child's virtual +0x2C is called and the
// owner's +0xA4 cleared; the member's virtual +4 runs; a non-null owner ends the function with its virtual +4 as a
// tail call, otherwise v0 = 0.

// 0x089061F4 (a0 = a holder of five members at +4..+0x14, f12 = a value): the value is scaled by 1000, added to
// the word accumulator at 0x08CE9F2C and stored at 0x08CE9F28; each member goes to func_08905984 and then to
// func_089061D8; the function ends with a tail call of func_08905EB4(a0, -1) with f12 = the incoming value.

// 0x08AC6B24: six records of 0x1C bytes from 0x08CFFD90 are torn down (func_08B28C74 on the word at +4, the byte
// at +0xC cleared, func_08B1B99C on the word at +0, then func_08B28BE0 + func_08B64654 on the words at +4 and +8
// when non-null); the function ends with a tail call of func_08B35254(func_08B2B6F4(0x08CFFD58)).

// 0x08ACEA8C (a0 unused, a1 = the object at +0xD8 float / +0xE4 buffer / +0xE8 handle / +0xED byte):
// func_08B35840(0x40, 0x2000) allocates the buffer (stored at +0xE4) that func_08B36018 clears and func_08AF0508
// (0, 2, buffer, 0x2000) registers; func_08AF0A74(0, f12 = f13 = the float at +0xD8) starts it, the byte at +0xED
// is set, and a four-word descriptor on the frame (0, 0x2800, 0x08ACE6D4, the object) goes to
// func_08B1B92C(descriptor + 8, descriptor, func_08B2E134(func_08B2E314(3, -1)), 0), whose answer is the handle at
// +0xE8. v0 = that answer.

// 0x08B1A9E4: the shutdown walk. The byte 0x08D689E0 and (inside the lock 0x08D689E4) 0x08D68A2F are set; when
// 0x08D68A2F was already set v0 = 0x000A0000, otherwise every node of the list at 0x08D773DC calls its entry's
// callback at [word(node + 4) + 8] with [entry + 0xC] and the finalizer at 0x08D68A28 is a tail call when non-null.
// v0 = 0x00090000 when there is no finalizer (both codes are this function's own).

// 0x08B28470 (a0 = object with a buffer at +0x5C and a length at +0x64, a1 = a value): func_08B273CC(a0, a1),
// func_08B27384(a0) and func_08B27460(a0) start it; while bytes remain, func_08B2811C(a0, cursor, remaining)
// consumes them (a negative answer answers 0); then func_08B273A0(a0, 0x100) gates func_08B2740C / func_08B27780 /
// func_08B27C28, whose non-zero answer is 1. v0 = 0 or 1.

// 0x08B30110 (a0 = object with a thread handle at +0xC and a block at +0x964C): a negative handle returns it;
// else func_08C7AE78(handle), func_08B2E0B0()'s answer kept for later, func_08B35214()'s answer is locked
// (func_08B344E0), func_08C7AEB8(handle) runs, func_08B2F17C(0x4C00, 0) allocates the block when it is null
// (then func_08B35238(0)), the lock is released (func_08B3457C) and func_08B2E0A4 undoes func_08B2E0B0; the
// handle becomes -1 and v0 = -1.

// 0x08BB0D40 (a0 = first, a1 = end, a2 = descriptor: function at +0, stride at +4): for each 0x400-byte block from
// a0 to a1 the descriptor's function is called with (block + stride/2), or with the target
// [word(argument) + function] when the stride's low bit is set. v0 = the function, v1 = the stride.

// 0x08BE864C (a0 = first, a1 = end, a2 = destination): copies 0x40-byte records from a0 to the destination (words
// at +4 and +8, the float words +0xC..+0x1C and the vtable 0x08CCFC90 at +0) while both advance, calling
// func_089FA280 on the sub-objects at +0x20 and +0x30; a null destination is skipped. v0 = the destination.

// 0x08BEBF8C (a0 = the answer, a1 = an object with the tagged pairs at +0x14/+0x18 and +0x1C/+0x20, a2 = a base
// pointer): each pair is a tagged pointer — a clear low bit calls the word at +0x14 (resp. +0x1C) with
// base + (tag >> 1), a set one calls [word(argument) + that word]; the first call also gets the pair's word in a1,
// the second gets the first answer. The first answer's two words land at the answer's +0 and +4, and v0 = the answer.
void func_08BEBF8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 base = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 first_tag = word(rt, holder + 0x18u);
    const u32 first_base = word(rt, holder + 0x14u);
    const u32 first_argument = base + sra(first_tag, 1);
    u32 first_target = first_base;
    if ((first_tag & 1u) != 0u) first_target = word(rt, word(rt, first_argument) + first_base);
    // The original keeps the object in $s1 and the holder in $s0 across both calls.
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    ctx.gpr[16] = holder;
    ctx.gpr[17] = self;
    ctx.gpr[3] = first_tag;  // $v1 at the first `jalr`
    // The first callee's $f0 stays in place: the second callee starts from it.
    const GuestResult first_call = call_indirect_result(rt, ctx, first_target, {first_argument, first_base});
    const u32 first = first_call.v0;
    const u32 second_tag = word(rt, holder + 0x20u);
    const u32 second_base = word(rt, holder + 0x1Cu);
    const u32 second_argument = first + sra(second_tag, 1);
    u32 second_target = second_base;
    if ((second_tag & 1u) != 0u) second_target = word(rt, word(rt, second_argument) + second_base);
    // $v1 at the second `jalr`: the word at +0x1C on the indirect path, the shifted tag otherwise.
    ctx.gpr[3] = (second_tag & 1u) != 0u ? second_base : sra(second_tag, 1);
    const GuestResult second_call = call_indirect_result(rt, ctx, second_target, {second_argument, first});
    const u32 second = second_call.v0;
    // $a1 after the original's second `jalr` is the callee's leftover $a1 (GuestResult::a1), not the stale holder.
    ctx.gpr[5] = second_call.a1;
    // The asm copies the answer's first word (f1), stores it, then loads the second word (f0) after that store.
    const u32 second_first_word = word(rt, second);
    put(rt, self, second_first_word);
    const u32 second_second_word = word(rt, second + 4u);
    put(rt, self + 4u, second_second_word);
    // Exit registers as the asm leaves them: v0 = the object, v1 = the answer, f0 / f1 = the copied words.
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[2] = self;
    ctx.gpr[3] = second;
    ctx.fpr[0] = std::bit_cast<float>(second_second_word);
    ctx.fpr[1] = std::bit_cast<float>(second_first_word);
}

// 0x08C18D28 (a0 = the sentinel of a circular list): every node up to the sentinel is freed: the word at +0xC
// through func_08A5B930, the block at +8 through func_08B60804(-1) and func_08B8542C unless it is the shared empty
// 0x08D74FD0 and func_08B60804 answered > 0, and the node itself (0x10 bytes, align 4) with func_08A5BC54. Nothing
// is written to v0: an empty list returns the caller's.

// 0x08C54C20 (a0 = the answer, a1 = an object with a child at +0x78, a2 = a value): func_08B5C450(a0, a1 + 0x6C),
// func_08B6594C(sp + 4, a1, a2) with func_08B5D34C(sp + 4), func_08C548C4(a1, a2), and — when the child exists —
// func_08B5C450(sp, child + 0x1C), the child's virtual +8(a1 = a2), func_08B5D1E0(child + 0x1C, a2) and
// func_08B5D34C(sp). v0 = a0.

// 0x088756F0 (a0 = a pointer to the owner, a1 = a name, a2 = a qualifier): a name whose first byte is zero counts
// as empty; an empty or absent qualifier makes the caller pass 0 and takes the owner's default through
// func_0886B2F4(word(a0)). A present name is matched with func_0886A950(found, name); on a hit (or without a
// name/target) the tail call func_0886B9A4(word(a0), name, qualifier) does the work, and otherwise v0 = found.

// 0x08B62934 (a0 = a node, a1 = a signed index, a2 = a value, a3 = another node, t0 = a key, t1 = a third node,
// t2 = a counter, t3 = the output record): when the two nodes share the word at +4 the record is filled — key at
// +0, value at +4, and +0xC gets 1 (6) when (counter ^ (key + index)) is clear (set), except a negative index,
// where only -2 writes a 1 — and v0 = 0. Otherwise, with key == counter and the third node's +4 equal, only the
// value is stored at +8; anything else falls through to the node's +8 object's virtual +0x1C, whose answer is v0.

// 0x08BAB554 (a0 = object): the destructor. Vtable 0x08CC1A10 at +0; the three 0x50-byte records from +0x10
// (ignored when the object is at 0xFFFFFFF0) run func_08BAA4E0(word(+0x40), word(+0x44), sp) and release their
// +0x40 through func_08B35254; the member at +0xC gets its virtual 0 (a1 = the word at +8) and both slots are
// cleared; the vtable 0x08CBF368 goes to +0 and the tail call func_08B64654(a0) ends it.

// 0x08BF4814 (a0 = container with its end at +4, a1 = destination): the 0x28-byte records after the destination
// are shifted down onto it ((end - a1 - 0x28) >> 3 low-product count), the container's end drops one record and the
// record now at the end runs its virtual 0 (the destructor of the removed element). v0 = a1.

// 0x08C3A1A4 (a0 = object, a1 = the output, a2 = a pointer to a base, a3 unused): two indexed lookups through the
// size/pointer pairs at a0+0x14/+0x18 and a0+0x1C/+0x20 (an odd size selects the word at [at + pointer]), then
// func_08C3141C builds a temporary at sp; the temporary is assigned to a1 when a1 is not sp and released with
// func_08A5B9EC. v0 = that last answer.

// 0x08C4B43C (a0 = container with its end at +4, a1 = destination, a2 = source): copies the whole range
// [a2, word(a0+4)) in 0x18-byte records onto the destination, appends it through func_08C4B42C and shrinks the
// container's size by the copied byte count with the low three bits cleared. v0 = a1.

// 0x0880E024 (a0 = range object whose first word is an element array, a1/a2 = call arguments, a3 = an index,
// f12/f13 = floats): picks element a3 - (int)trunc(float at head+8) + 1 of the 16-byte array, forwards its floats
// to func_089DB078, then two scaled pairs of it to func_089DAEA0, and answers f0 = element[+8] * head[+0] (with
// v0 = the head word at the end).

// The shared body of 0x08828024 / 0x088280F8 / 0x088281CC / 0x088282A0: a temporary at sp+4 gets a value from
// func_088248E4, its +0x14 goes through the site's own accessor, the temporary is released with func_08A5B9EC, a
// second temporary at sp+8 comes from func_08824774, func_08A52AB8(sp, second, value, -1, 0, 0) builds the result,
// which is assigned to a0 when a0 is not sp; both temporaries are released. v0 = the last release's answer.
void build_value_from_temporaries(Runtime &rt, AllegrexContext &ctx, u32 accessor) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x088248E4u, {frame.at(4u)});
    u32 first = word(rt, frame.at(4u));
    if (first == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
    first = word(rt, first + 0x14u);
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    const u32 value = call(rt, ctx, accessor, {first});
    call(rt, ctx, 0x08824774u, {frame.at(8u)});
    const u32 second = word(rt, frame.at(8u));
    if (second == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A1A8u});
    call(rt, ctx, 0x08A52AB8u, {frame.at(0u), second, value, 0xFFFFFFFFu, 0u, 0u});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}


// 0x0886A464 (a0 = owner whose +4 is a ring buffer base, a1 = data, a2 = a kind byte, a3 = a value word): kind 0
// hands the object at base+8 to func_088750AC; otherwise it appends an entry to the ring (index at table+0x4200,
// tail index at +0x4202, 132-byte slots at base+0xC) — which func_08B7C830 fills, when the ring is not full — and
// releases the lock at base+0x4210 that func_08B344E0 took. Both ends are tail calls.

// 0x0886BB40 (a0 = owner, a1 = a source of two words): the counted pointer at word(a0+4)+0xF4 takes the source's
// pointer at +4 with its count incremented, while the source's word at +0 is stored at +0xF0; the old pointer's
// count drops and its virtuals at table+8 / table+0xC run when the counts reach zero. v0 as the asm leaves it: the
// owner when there is nothing to do, the incremented count when the slot was empty, 1 after a count that did not
// reach zero, and the last virtual's answer.

// 0x0888B88C (a0 = object, a1 = index): when the object's +0xC answers a word with bit 1 and func_088DB2C8
// accepts the object's +4, the object's virtual +0x70 runs (the index goes to a halfword at sp, the byte at
// (*+0x618) is cleared, a2 = sp, a3 = 1, t0 = t1 = 0); otherwise the 432-byte record at
// (*+0x34) + index*432 + 0x1560 gets its halfword count bumped and func_088936A4(word(a0+0x18), sp + 8) builds a
// 0x21 descriptor with the index at sp+0x10. v0 = the last call's answer.

// 0x088BF978 (a0 = an index, a1 = a flag byte, a2 = a state object whose +0x1C is the proxy): the proxy's virtual
// +0x24 runs with (proxy, index, owner); a -1 answer is a failure (v0 = 0). With no flag, the state's virtual-+0x24
// answers drive the blink float at +0x20, the byte at +0x10 takes the answer and its old value goes to +0x15, and
// func_088BF82C(owner, owner, answer) runs; with a flag only func_088BF94C(answer, owner, answer) runs. v0 = 1 when
// the virtual answered.

// 0x089F9234 / 0x089F9308 (a0 = object, a1 = source): a temporary at sp+4 gets func_089FA09C; a stack record at
// sp+0x14 (vtable 0x08CCFCB0, the shared empty 0x08D74FD0 + 0xC, -1, a pointer to the temporary) goes to the
// source's virtual +8, the record's shared pointer is released through func_08B60804 / func_08B8542C, then the
// object takes the temporary (site-specific call) and the temporary is released with func_089F9B74. v0 = that.
void source_record_into_object(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x089FA09Cu, {frame.at(4u)});
    put(rt, frame.at(0x14u), 0x08CCFCB0u);
    put(rt, frame.at(0x18u), 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0x1Cu), 0xFFFFFFFFu);
    put(rt, frame.at(0x20u), frame.at(4u));
    call_indirect_result(rt, ctx, word(rt, word(rt, source) + 8u), {source, frame.at(0x14u), word(rt, source)});
    const u32 header = word(rt, frame.at(0x18u));
    put(rt, frame.at(0x14u), 0x08CCD990u);
    const u32 head = header - 0xCu;
    if (head != 0x08D74FD0u) {
        const u32 remaining = call(rt, ctx, 0x08B60804u, {header - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(remaining) <= 0) call(rt, ctx, 0x08B8542Cu, {head, frame.at(0u)});
    }
    call(rt, ctx, target, {self, frame.at(4u)});
    ctx.gpr[2] = call(rt, ctx, 0x089F9B74u, {frame.at(4u)});
}


} // namespace
} // namespace new_batch_main_538_p36
} // namespace gt::game

#define NEW538(address, name, kind) \
    GT_DECOMP(address, gt::game::new_batch_main_538_p36::name, gt::ReturnKind::kind)
NEW538(0x08BEBF8Cu, func_08BEBF8C, Word);
