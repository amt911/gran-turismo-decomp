// New batch main 185: thirty functions written by hand from `tools/disasm` as structured C. DRAFT: the
// differential gate has not run them (their commands could not build useful inputs before); config/synth_shapes.txt
// (kept with the batch, not in the repo) lays out the argument struct each one reads.
//
// Two shapes are one helper with the instance's call targets in the wrapper:
//   * holder_cast — the Adhoc "cast a holder to a class" template, 14 instances (as_class.cpp holds the same
//     template under the gt::adhoc namespace for the instances whose routes reach it; these are the ones no
//     route reached).
//   * dispatch_pair — the member-pointer dispatch over two (offset, function) pairs, 5 instances.
//
// Every call passes the argument registers the original sets before the `jal` (`call` writes them into ctx, so a
// register the original leaves holding an earlier value keeps the caller's). A `jal`'s delay slot runs BEFORE the
// callee and a `beql`/`bnel`/`bgtz` delay slot runs before its branch is decided; each is written where it runs.
// v0 is set as the original leaves it on every exit path: a path ending in a call keeps that call's v0, a path that
// never writes v0 keeps the caller's. The callee-saved registers are never written here, as the originals restore
// them; the frames callees read or write are modelled with GuestFrame at the original's size.
//
// No names: none of these has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_185 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kHolderReset = 0x08A5BAD8u;    // (holder *out, object *): out = object
constexpr u32 kHolderDestroy = 0x08A5B9ECu;  // (holder *)
constexpr u32 kIsInstanceOf = 0x08A76F20u;   // (object *, class *) -> bool
constexpr u32 kNilHolder = 0x08A76AA0u;      // (holder *out): out = the global nil

// Calls the guest function with the argument registers the original sets before its `jal`, and leaves its v0 in v0
// (a callee that never writes v0 answers with what it was called with).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// --- 0x0880881C family: the holder cast template (14 instances) ------------------------------------------------
// out = a0 (holder *), source = a1 (const holder *). object = *source; an empty source resets out to nothing and
// answers 1. Otherwise the class getter runs on out (its a1 is 0) and, when the object is an instance of that class,
// out is reset to *source and the answer is 1. Otherwise the fallback makes a temporary at sp (the nil holder for
// every instance but 0x08A82EC0, whose fallback takes the source): out takes the temporary's value when it holds
// something — the answer is 1 then, else 0 — and the temporary is destroyed. v0 = the answer.
u32 holder_cast(Runtime &rt, AllegrexContext &ctx, u32 class_of, u32 fallback, bool fallback_takes_source) {
    GuestFrame frame(ctx, 0x30u);
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 object = word(rt, source);
    if (object == 0u) {
        call(rt, ctx, kHolderReset, {out, 0u});
        ctx.gpr[2] = 1u;
        return ctx.gpr[2];
    }
    const u32 cls = call(rt, ctx, class_of, {out, 0u});
    if (call(rt, ctx, kIsInstanceOf, {object, cls}) != 0u) {
        call(rt, ctx, kHolderReset, {out, word(rt, source)});
        ctx.gpr[2] = 1u;
        return ctx.gpr[2];
    }
    call(rt, ctx, fallback, {frame.at(0u), fallback_takes_source ? source : cls});
    u32 holds = 0u;
    if (const u32 made = word(rt, frame.at(0u)); made != 0u) {
        call(rt, ctx, kHolderReset, {out, made});
        holds = 1u;
    }
    call(rt, ctx, kHolderDestroy, {frame.at(0u)});
    ctx.gpr[2] = holds;
    return holds;
}

// --- 0x08BEB9E4 family: the two-pair member-pointer dispatch (5 instances) -------------------------------------
// pairs = a1: packed offset at +0x18 / +0x20, function word at +0x14 / +0x1C. Bit 0 of the packed word set means the
// function word is a vtable displacement, resolved on the object at base + (offset >> 1) (first; base = a2) or at
// first_result + (offset >> 1) (second); clear means the word is the function. Both calls get a0 = the object and
// a1 = its function word (the second also finds the first result in a1). The last call gets a0 = a0 (the output
// holder) and a1 = the second result, and v0 = that holder however the calls went.
u32 dispatch_pair(Runtime &rt, AllegrexContext &ctx, u32 last_call) {
    GuestFrame frame(ctx, 0x10u);
    const u32 holder = ctx.gpr[4];
    const u32 pairs = ctx.gpr[5];
    const u32 base = ctx.gpr[6];
    const u32 first_offset = word(rt, pairs + 0x18u);
    const u32 first_object = base + static_cast<u32>(static_cast<s32>(first_offset) >> 1);
    const u32 first_function = word(rt, pairs + 0x14u);
    const u32 first_target =
        (first_offset & 1u) != 0u ? word(rt, word(rt, first_object) + first_function) : first_function;
    const u32 first_result = call_indirect(rt, ctx, first_target, {first_object, first_function});
    const u32 second_offset = word(rt, pairs + 0x20u);
    const u32 second_object = first_result + static_cast<u32>(static_cast<s32>(second_offset) >> 1);
    const u32 second_function = word(rt, pairs + 0x1Cu);
    const u32 second_target =
        (second_offset & 1u) != 0u ? word(rt, word(rt, second_object) + second_function) : second_function;
    const u32 second_result = call_indirect(rt, ctx, second_target, {second_object, first_result});
    call(rt, ctx, last_call, {holder, second_result});
    ctx.gpr[2] = holder;
    return holder;
}

void func_08A31E30(Runtime &rt, AllegrexContext &ctx) { holder_cast(rt, ctx, 0x08A31CC8u, kNilHolder, false); }
void func_08A55984(Runtime &rt, AllegrexContext &ctx) { holder_cast(rt, ctx, 0x08A55884u, kNilHolder, false); }
// 0x08A82EC0: the one instance whose fallback takes the source instead of the class.


// 0x08A2D434 (a0 = object passed to the reader, a1 = a value): the reader 0x08B0979C runs first and its answer is
// 0x08A2D338's a0 when that builds a handle at sp from the value (a null handle hits the assert at 0x08A5BB7C with
// the table 0x08CAC2A8). 0x08A2D1B8 reads the handle's object, 0x08B0A034 combines it with the reader's answer and
// 0x08A97A6C stores that in a record at sp+4; the output holder takes the record unless it is the record, then the
// record and the handle are destroyed. v0 = the last destruction's answer.

// 0x08A9AF28 (a0 = an object whose vector starts at +0x14, a1 = a wanted count): round the capacity up from 1 by
// doubling until it covers a1 + 1 (the count a1 + 1 is formed before the frame), build a nil temporary at sp, and
// resize the vector at +0x14: 0x08B85798 erases [begin + capacity, end) when the capacity is below the element count,
// else 0x08B85F30 inserts capacity - count nils at the end. v0 = the temporary's destruction.

// 0x08AD83B8 (a0 = a 0x400-byte destination, a1 = a text, a2/a3/t0/t1 = the first varargs): the text after its
// first '/' (0x08B7C9E4 with 0x2F; the text itself when absent), then 0x08B37640 formats into sp with the table
// 0x08C9084C, the destination, that position and the four varargs (t2/t3 go to the va area at sp+0x820 with t0/t1).
// 0x08B373EC finishes the text into sp+0x400 with the va area and 0x08AD8464 reads it. v0 = the last answer.

// 0x08B22204 (a0 = the object, a1/a2 = two members): a constructor. The vtable 0x08CD9538 at +0, the member at +4
// built by 0x08B28DCC, the two arguments at +0x2C / +0x30, the members at +0x34 (0x08C4FB18 with the object) and +0x40
// (0x08C4FB30), the vtable words 0x08D68B7C at +0x5C / +0x60 and zeros at +0x64..+0x6C. With a non-zero member at
// +0x30 the work ends in the tail call 0x08B221B4(member, object); otherwise v0 = 0x08D68B7C.

// 0x08B59F6C (a0 = a table, a1 = the wanted word): a hash probe. A zero wanted word answers 1. The index at +0x202
// (0xFF ends the walk) picks a 0x10-byte slot; a slot whose word at +8 equals the wanted one runs
// 0x08B59BC0(table, table + 0x202, index) and 0x08B59D6C(table, index) and answers 1, and otherwise the slot's byte
// at +3 is the next index (0xFF answers 0).

// 0x08BBB988 (a0 = a table holder, a1 = an index, a2 = the output record): the entry is index * 4 into the table's
// word at +4; 0x08B03BB4 looks the entry's signed halfword at +0 up under the holder's word at +0x1C. The output gets
// the entry's +2 sign-extended to 15 bits at +0, zero at +2, the object at +4, the object's +0x20 / +0x38 / +0x50 at
// +8 / +0x10 / +0x14 and — unless the object's +0xE2 has bit 0 — the object's +0xB0 at +0xC. v0 = 1 when bit 2 of the
// object's +0xE2 is clear or the entry's +2 has bit 15 set, else 0.

// 0x08BD5D54 (a0 = a map's object, a1 = a key holder): walk the list whose sentinel is a0 + 0x98. Each node's string
// (word at +8) has its length at -0xC; 0x08B36170 compares node and key over the shorter length (a0 = the node's
// string, a1 = the key, a2 = that length). A node whose compare is zero and whose length equals the key's ends the
// walk; a non-zero compare or a different length moves to the node's next word at +0. v0 = the node reached (the
// sentinel when the list ends).

// 0x08C7366C (a0 = a string holder, a1 = an object, a2 = a last index bound, a3 = an argument): the holder's string
// (word at +0 with its length at -0xC) is scanned backwards from min(a2, length - 1) with at most length positions:
// 0x08B79998(object, the byte, a3) answers 0 for the character looked for, and the position found is the answer.
// A zero-length string or no match answers -1.

// 0x0886E6F8 (a0 = the object): a destructor. The vtable 0x08CBF770 at +0, then 0x0886A8B8(object, i, 0) for i = 0..2,
// 0x0886AA0C(object, 2), (object, 5) and (object, 6). A non-zero member at +0x74 is released through its vtable's
// first slot (a1 = the word at +0x70) and both +0x74 and +0x70 are cleared. The work ends in the tail call
// 0x0886A858(object).

// 0x0887FB30 (a0 = the object): a destructor. The vtable 0x08CC11C8 at +0 and 0x08CC1204 at +0x70, then
// 0x0886AA0C(object, n) for n = 5, 2, 4, 6, 3. A non-zero member at +0x78 is released through its vtable's first slot
// (a1 = the word at +0x74) and +0x78 / +0x74 are cleared; +0x70 then takes the vtable word 0x08CC1180. The work ends
// in the tail call 0x0886A858(object).

// 0x08BF7980 (a0 = an owner passed on, a1 = a list node): a recursive free of a singly linked list. Each node's chain
// word at +0xC is freed first (the recursive call), then the holder at +0x14 is destroyed. The block at +0x10 is
// released only when its header at -0xC is not the shared empty block 0x08D74FD0: 0x08B60804(block - 4, -1) decides
// (a positive answer skips the release) and 0x08B8542C(header, sp) frees it. 0x08A5BC54(node, 0x18, 4) releases the
// node itself and the walk goes on with the node's word at +8. v0 = that last release (the caller's when there is no
// node).

} // namespace
} // namespace new_batch_main_185
} // namespace gt::game

#define MAIN185(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_185::name, gt::ReturnKind::kind)
MAIN185(0x08A31E30u, func_08A31E30, Word);
MAIN185(0x08A55984u, func_08A55984, Word);
