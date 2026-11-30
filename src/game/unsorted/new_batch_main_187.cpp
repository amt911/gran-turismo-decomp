// New batch main 187 (main session): 29 functions written as structured C from `tools.disasm`, started from the old
// drafts (new_batch_main_14 @ 71efdd7 and new_batch_main_15 @ e242d11) and re-read against the asm line by line.
// DRAFT: none has been through the differential gate yet (the main session writes, the verifier gates).
//
// Groups:
//   * `invoke_member` - 18 instances of one 47-instruction shape: calling through a pointer-to-member function. The
//     invoker (a0) holds two of them: the getter's {function/call-offset +0x14, tagged delta +0x18} and the setter's
//     {+0x24, +0x28}. The getter is called on *a1; the setter's target is resolved on the getter's result; the value
//     (a2) goes through a small conversion function; the setter is the tail call. Nine members convert to an int
//     (0x08B8C590, or 0x08BE9068 for two of them), nine to a float (0x08B8C5D4, moved to $f12).
//   * `counted_range` (0x0881888C, whose twin 0x08818948 sums the ends), `destroy_member`-shaped one-offs
//     (0x089B8DA0, 0x089C946C), `divide_through`'s remainder instance (0x08AB1E50) and the rest, each noted above
//     its function.
//
// Rules followed here: a `jal` / `jalr` delay slot runs BEFORE the call (arguments are computed and stores happen
// before it); a `jalr $v0` hands the callee its own address in v0 (call_indirect), a `jalr $t6` does not (call);
// every argument register the original sets before a call is passed (a0-a3, t0-t3); a `bnel` delay slot runs only
// when the branch is taken, an ordinary branch's on both paths. Callee-saved registers are never written here: the
// original restores s0-s2 (and fp where it saves it) before returning or tail calling, so leaving them alone is the
// same end state. v0 is set where the asm leaves it, on every exit path. The input shapes these functions need are
// in /tmp/claude-1000/shapes_main187.txt (the verifier's synthetic cases read them).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_187 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using GuestResult = gt::GuestResult;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; v0 afterwards is the callee's, as after the original's `jal`. The callee starts from ctx, so a
// register this call does not pass keeps whatever the decompiled caller last put there, like the original's.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same with float arguments and the callee's v0 / v1 / f0 left in the context (a 64-bit result pair, a float).
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                  std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v1, 0(object); lw v0, offset(v1); jalr v0`: v1 holds the vtable and v0 the slot's address when the callee starts.
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    ctx.gpr[2] = word(rt, table + offset);
    return callf(rt, ctx, ctx.gpr[2], arguments, {}).v0;
}
// `sra rd, rs, 1` on the tagged deltas of the pointer-to-member words.
u32 half(u32 value) { return static_cast<u32>(static_cast<s32>(value) >> 1); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }

// `divu` / `div` as the Allegrex leaves them: a zero divisor answers quotient 0xFFFFFFFF and the dividend as the
// remainder (the divider's own answer, hot_batch_121), 0x80000000 / -1 has no trap.
u32 unsigned_remainder(u32 dividend, u32 divisor) {
    if (divisor == 0u) return dividend;
    return dividend % divisor;
}

// -------------------------------------------------------------------------------------------------------------------------
// Pointer-to-member invocation (18 members below).
// The dispatch of one pointer-to-member word {base, tag}: the adjusted object is `pointer + (tag >> 1)`; with bit 0
// of the tag set the target is the vtable slot `base` of that object's class, otherwise `base` is the function
// address itself. The asm keeps v1 = tag & 1 and v0 = the target (the callee of a `jalr $v0` starts with v0 = its own
// address); both are set here the same way.
struct MemberTarget {
    u32 function;
    u32 object;
};
MemberTarget resolve_member(Runtime &rt, u32 pointer, u32 base, u32 tag) {
    const u32 object = pointer + half(tag);
    if ((tag & 1u) == 0u) return {base, object};
    return {word(rt, word(rt, object) + base), object};
}
void invoke_member(Runtime &rt, AllegrexContext &ctx, u32 convert, bool float_value) {
    const u32 invoker = ctx.gpr[4];
    const u32 index = word(rt, ctx.gpr[5]);  // a1 points at the index the getter takes
    const u32 value_argument = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 getter_tag = word(rt, invoker + 0x18u);
    const u32 getter_base = word(rt, invoker + 0x14u);
    const MemberTarget getter = resolve_member(rt, index, getter_base, getter_tag);
    ctx.gpr[3] = getter_tag & 1u;  // v1 as the `andi` leaves it
    ctx.gpr[2] = getter.function;
    const u32 result = call_indirect(rt, ctx, getter.function, {getter.object, index, getter_base, getter_tag});
    // The setter is resolved on the getter's result, before the conversion call (it reads memory the call may change).
    // The v0 / v1 the asm leaves here are not modelled: the conversion `jal` below overwrites both.
    const u32 setter_tag = word(rt, invoker + 0x28u);
    const u32 setter_base = word(rt, invoker + 0x24u);
    const MemberTarget setter = resolve_member(rt, result, setter_base, setter_tag);
    if (float_value) {
        const GuestResult converted = callf(rt, ctx, convert, {value_argument}, {});
        ctx.gpr[25] = setter.function;  // $t9, as the `jr $t9` correctness of the tail call expects
        ctx.fpr[12] = converted.f0;     // mov.s $f12, $f0
        tail_call(ctx, setter.function, {setter.object});
    } else {
        const u32 converted = call(rt, ctx, convert, {value_argument});
        ctx.gpr[25] = setter.function;
        tail_call(ctx, setter.function, {setter.object, converted});
    }
}

void func_08BF2A78(Runtime &rt, AllegrexContext &ctx) { invoke_member(rt, ctx, 0x08B8C590u, false); }
void func_08B8CDC4(Runtime &rt, AllegrexContext &ctx) { invoke_member(rt, ctx, 0x08B8C5D4u, true); }

// -------------------------------------------------------------------------------------------------------------------------
// 0x08C56A90 (a0 = object, a1 = a key, a2 = the value): clears the word at +4, then 0x08C55FDC(&byte, object, 1)
// decides. When the byte is set, the object at [object + vtable[-0xC] + 0x78] has its virtual +0x20 called with
// (it, key, value) and the answer stored at +4; when the answer is not the value, the same adjusted object's +0x14
// word (with bit 1 and bit 2 set) goes to 0x08C54CFC. v0 = the object on every path.

// -------------------------------------------------------------------------------------------------------------------------
// 0x08C72CF8 (a0 = destination, a1 = a pointer to the object pointer, a2 = the 8-word source): the source's eight
// words are copied to sp, the object's virtual +0x14 is called with (sp + 0x20, a1, sp, a3, t0-t3 = the copied
// words +4..+0x10), and the eight words it leaves at sp + 0x20 go to the destination. v0 = the destination.

// -------------------------------------------------------------------------------------------------------------------------
// A counted-range description (two instances: 0x0881888C subtracts the range's ends, 0x08818948 adds them; a0 =
// destination, a1 = a count, a2 = a pointer to the holder pointer): with a positive count the holder (reported through
// 0x08A5BB7C(0x08C98D34) when null) answers the range's end through its virtual +0x3C and the start through
// 0x08817924 (a constant-argument stub, so its a0 is dead), and 0x08A85B1C(cell, end-start) describes it; otherwise
// 0x08A76AAC(cell, 0x08CF6ED8) builds an empty description. 0x08A5BAD8 assigns it to a0 unless it is its own frame
// cell and 0x08A5B9EC releases it. v0 = the last call's, as the asm leaves it.
void counted_range(Runtime &rt, AllegrexContext &ctx, bool sum) {
    const u32 out = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    const u32 holder_ref = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 cell = count > 0 ? frame.at(4u) : frame.at(0u);
    if (count > 0) {
        const u32 object = word(rt, holder_ref);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C98D34u});
        const u32 end = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
        const u32 begin = call(rt, ctx, 0x08817924u);
        call(rt, ctx, 0x08A85B1Cu, {cell, sum ? end + begin : end - begin});
    } else {
        call(rt, ctx, 0x08A76AACu, {cell, 0x08CF6ED8u});
    }
    if (out != cell) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, cell)});
    call(rt, ctx, 0x08A5B9ECu, {cell});
}

// -------------------------------------------------------------------------------------------------------------------------
// 0x0888CFCC (a0 = object with a table at +4 and a reporter at +0x18, a1 = a key, a2 = a flag, a3 = a source, t0 = an
// optional text holder): a descriptor at sp (kind 2, the key, the flag as a byte, the 64-bit result at +0x10 / +0x14)
// goes through 0x088A5EE0(a3 + 8, key, flag, a3); a non-null t0 has 0x08896FB8(t0 + 0x20) copied into the descriptor's
// 0x80-byte text (else the byte at sp + 0x18 is cleared); 0x088936A4(object[+0x18], &descriptor) reports it, and the
// object 0x088DA588(object[+4], key) answers (when not null) has its virtual +0x10 called with (it, 0).

// -------------------------------------------------------------------------------------------------------------------------
// 0x0892A2C0 (a0 = a byte vector {begin, end}, a1 = a {count, source} pair): makes room for `count` two-byte records
// through 0x08BDDBA0 (append at begin + 2*count) when the vector has that many, else through 0x08BDE864 (grow by
// count - room, with a zero pair on the stack), then copies `count` two-byte records from the source to the vector's
// new begin. v0 = 0.

// -------------------------------------------------------------------------------------------------------------------------
// 0x089B8DA0 (a0 = self, a1 = a flag, a2 = an object, a3 = an extra value): 0x08A5BA28(object) takes a reference;
// the object's +0x48 member (read after that call) is released through 0x089B8BB4(member, flag, object); when the flag
// is set, 0x089BA6CC(object, self), 0x089BAA60(object, flag) and 0x089BA6CC(object, 0); 0x089B8C6C(self, object, extra);
// the virtual +0x190 of self's +4 owner with (owner, object); then the tail call 0x08A5B970(object).

// -------------------------------------------------------------------------------------------------------------------------
// 0x089C946C (a0 = object): under the global lock 0x08CF4E98, walks the ring at +0x48 from +0x54 up to its sentinel
// +0x4C: each node's +0x14 (reported through 0x08A5BB7C(0x08CA638C) when null) is released through 0x089F0AFC and the
// next node comes back from 0x08B5F100; then 0x08C01C34(ring, ring[+8]) empties it, the four ring words are reset and
// the lock is released (tail call 0x08B3457C).

// -------------------------------------------------------------------------------------------------------------------------
// 0x08A13844 (a0 = the object): constructor-shaped - store the vtable 0x08CD0418, 0x08ACF184(word(0x08CFFAAC), 0), set
// the byte at +0x41, then destruct the members at +0x10, +0x3C, +0x240, +0x200, +0x178, +0x140, +0xA0, +0x5C and +0x10
// again (0x08A12AE0 and 0x089C16C8 take the object itself), and tail-call 0x08A5BC54(object, 0x7C0, 4).

// -------------------------------------------------------------------------------------------------------------------------
// Divide a field of a0 by a virtual getter's answer (a3 = the holder pointer, read twice around the calls as the asm
// does): the object at *a3 (reported through 0x08A5BB7C(text) when null) answers the divisor through its virtual
// `vtable_offset`; the dividend is the byte at +0x14 of a0, loaded between the two calls. The remainder (mfhi of
// `divu`) is built on the stack by `builder` (0x08A85B1C), assigned to a1 unless a1 is that very cell, and released.
void divide_through(Runtime &rt, AllegrexContext &ctx, u32 vtable_offset, u32 guard_text, u32 builder) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    u32 holder = word(rt, ctx.gpr[7]);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {guard_text});
    call_slot(rt, ctx, holder, vtable_offset, {holder});
    holder = word(rt, ctx.gpr[7]);
    const u32 dividend = load8(rt, self + 0x14u);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {guard_text});
    const u32 divisor = call_slot(rt, ctx, holder, vtable_offset, {holder});
    call(rt, ctx, builder, {frame.at(0u), unsigned_remainder(dividend, divisor)});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// -------------------------------------------------------------------------------------------------------------------------
// 0x08B10A7C (a0 = a tree owner with its list at +0x58, a1 = the keyed object): walks the list from owner[+0x5C] while
// the key pair (keyed +0xF0, keyed +0xF4, compared signed as the `slt`s do) sorts after a node's range (+0xF0, +0xF4 of
// the object the node's first word points at); then 0x08B34888(keyed + 4), keyed[+0xA4] = 2,
// 0x08B1FC10(owner + 0x58, node, keyed + 0x3C), 0x08B34B24(keyed + 4) and the tail call 0x08B28C74(owner + 0x64).

// -------------------------------------------------------------------------------------------------------------------------
// 0x08B1A338 (a0 = a source, a1 = a target, a2 = a pair): 0x08B1A2AC(source, target), 0x08B1A0B4(source), then a 0x20-byte
// block (its first two words zeroed, 0x08B34DA8 on the tail) receives source's {+0, +4} at +0x10/+0x14 - the word at +4
// is a shared control block whose count at +4 is bumped atomically when set (the asm's ll/sc; a plain read-modify-write
// is the same on the harness's single thread) - and the pair's two words at +0x18/+0x1C; 0x08B1F1C4(target + 0x2C, block),
// 0x08B28C74(target); v0 = source.

} // namespace
} // namespace new_batch_main_187
} // namespace gt::game

#define MAIN187(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_187::name, gt::ReturnKind::kind)
MAIN187(0x08B8CDC4u, func_08B8CDC4, Word);
MAIN187(0x08BF2A78u, func_08BF2A78, Word);
