// New batch, main session 465: two long functions whose first drafts mismatched the original in the gate, written again from
// `tools.disasm` as structured C. No names: none of the two has evidence for one; the comments describe the access shapes.
//
// What the gate saw on the first draft, and where this draft differs:
// - 0x08B02938 (commit 1e0dfee): "RAM at 0x09ED537C: original 63, decompiled F8" — that address is `container + 0x1C`, and
//   the draft wrote ONE index there. The asm computes two different ones with the same `sra 4` / `mult 0xEEEEEEEF` trick: the
//   index relative to `word(container + 0)` goes into the 2-byte list at +0x2C (0x08B02D30), and the index relative to
//   `*(word(container + 0x24))` into the halfwords at +0x1C / +0x1E (0x08B02CF8). The draft used the first one for both.
// - 0x088FD508 (commit 720e308): "v0: original 0x00000000, decompiled 0x00000001" with a2 = 0 — the first draft returned
//   0x089624FC's answer on that path. The asm zeroes v0 in the *delay slot* of `beqz $v0` (0x088FD544, a plain branch, so the
//   slot always runs), so `beqz $s1` at 0x088FD548 leaves the epilogue with v0 = 0. The rest of the body is the draft's,
//   re-read against the asm: the pair of `lw $a1, 0x4(...)` / `lw $a2, 0x0(...)` globals the 0x08BBC08C call passes in a1/a2
//   is now passed explicitly.
//
// Not drafted: 0x08C66844 (306 instructions, a number formatter). It addresses its locals through a frame pointer and a
// variable-length stack (`subu $sp, $sp, $ins(...)` at five sites, one of them inside a loop, plus an accumulated 0x100-byte
// table at fp + 0x20) and hands those buffers to its callees through a3/t2/t3. Reproducing the alloca'd buffers exactly is a
// precondition for every callee's behaviour and I could not pin it down with confidence: skipped, not guessed.
//
// tools.literal_check: 0xEEEEEEEF in 0x08B02938 needs `--allow 0x08B02938:0xEEEEEEEF` — the asm builds it as `lui $v1, 0xEEEE`
// then `ori $a1, $v1, 0xEEEF`, a pair into a register other than the lui's, which the tool cannot pair up.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_465 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s16 = std::int16_t;

// A guest call whose v0 / v1 / f0 stay in the registers as the original's `jal` leaves them.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}
// `lw v0, offset(vtable); jalr v0`: v1 holds the vtable the slot came from, as the original loads it.
GuestResult virtual_call(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 offset, std::initializer_list<u32> arguments) {
    const u32 target = word(rt, vtable + offset);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = target;
    return call_keep(rt, ctx, target, arguments);
}
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// The ll / sc counters, one thread: a load, an add and a store. A decrement leaves the old value in a0 (its answer) and v0 = 1
// (the sc's success flag); the caller compares the old value, as the originals' `bne`/`bnel $a0, 1` does.
u32 atomic_decrement(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old;
}
void atomic_increment(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}
// The 0xF0-byte element copy: 16-byte chunks, the loads of a chunk before its stores (0x08B02A4C / 0x08B02C7C).
void copy_record(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0xF0u; offset += 0x10u) {
        const u32 first = word(rt, source + offset);
        const u32 second = word(rt, source + offset + 4u);
        const u32 third = word(rt, source + offset + 8u);
        const u32 fourth = word(rt, source + offset + 0xCu);
        put(rt, destination + offset, first);
        put(rt, destination + offset + 4u, second);
        put(rt, destination + offset + 8u, third);
        put(rt, destination + offset + 0xCu, fourth);
    }
}

// 0x08B02938 (a0 = a container of 0xF0-byte elements, a1 = the element to copy in): inserts or appends one element and
// returns it (0 when an append lands at the container's null end). The halfword at +0x0C is the selector: -1 appends (the
// element goes to the end pointer at +4 when it differs from the limit at +8; a null end stores the literal size 0xF0 as the
// new end, an end equal to the limit asks 0x08C48488(container, end, value) to grow the vector and copy), anything else copies
// the element into the slot at `*(word(container + 0x14)) + selector * 0xF0` (a negative selector leaves the slot at 0 and the
// element at 0, and the copy then faults — as it does in the original). 0x08C48120(frame + 0x60, container + 0x0C,
// frame + 0x14) runs between, with the three iterator-shaped blocks at frame + 0x04 / 0x38 / 0x48 it reads; the two words it is
// handed from frame + 0x44 and frame + 0x34 are dead stack the original copies from the same slots.
//
// Both paths meet in the same tail: the old selector goes to element + 0xE8, the element's index (the `>> 4` times 15's
// inverse modulo 2^32, i.e. a division by 0xF0) is written through a halfword pair (+0x1E when the first was -1, then +0x1C)
// and the count at +0x20 rises; when bit 7 of the value's +0xE2 is clear the index goes into the 2-byte list at +0x2C
// (0x08C47EA4 grows it; a null end stores 2 as the new end without the store).
void func_08B02938(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x90u);
    const u32 container = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const s32 selector = static_cast<s16>(half_u(rt, container + 0x0Cu));
    u32 element;  // s0
    if (selector == -1) {
        const u32 end = word(rt, container + 4u);  // t8
        if (end == word(rt, container + 8u)) {
            // The vector grows: the callee copies the element and writes the new end; t8 is only re-read here.
            (void)call(rt, ctx, 0x08C48488u, {container, end, value});
            element = word(rt, container + 4u) - 0xF0u;
        } else {
            if (end != 0u) copy_record(rt, end, value);
            const u32 new_end = end != 0u ? end + 0xF0u : 0xF0u;  // the `addiu` runs on the null end too
            put(rt, container + 4u, new_end);
            element = new_end - 0xF0u;
        }
        if (element == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
    } else {
        const u32 table = word(rt, container + 0x14u);
        const u32 slot = selector >= 0 ? word(rt, table) + static_cast<u32>(selector) * 0xF0u : 0u;
        element = slot;
        put(rt, frame.at(0x04u), word(rt, frame.at(0x44u)));  // dead stack, as the original reads it
        put(rt, frame.at(0x08u), table);
        put(rt, frame.at(0x0Cu), slot);
        put(rt, frame.at(0x10u), 0u);
        put(rt, frame.at(0x14u), word(rt, frame.at(0x34u)));  // dead stack again
        put(rt, frame.at(0x18u), table);
        put(rt, frame.at(0x1Cu), slot);
        put(rt, frame.at(0x20u), 0u);
        put(rt, frame.at(0x38u), table);
        put(rt, frame.at(0x3Cu), slot);
        put(rt, frame.at(0x40u), 0u);
        put(rt, frame.at(0x48u), table);
        put(rt, frame.at(0x4Cu), slot);
        put(rt, frame.at(0x50u), 0u);
        (void)call(rt, ctx, 0x08C48120u, {frame.at(0x60u), container + 0x0Cu, frame.at(0x14u)});
        put(rt, frame.at(0x24u), word(rt, frame.at(0x60u)));
        put(rt, frame.at(0x28u), word(rt, frame.at(0x64u)));
        put(rt, frame.at(0x2Cu), word(rt, frame.at(0x68u)));
        put(rt, frame.at(0x30u), word(rt, frame.at(0x6Cu)));
        copy_record(rt, slot, value);
    }
    // One index per base: the vector at +0 (used for the list at +0x2C, 0x08B02CB4) and *(word(container + 0x24)) (used for
    // +0x1C / +0x1E, 0x08B02CD8). Both are `((element - base) >> 4) * 0xEEEEEEEF` truncated to a signed halfword, in the asm's
    // order (the first one before the +0xE8 store).
    const u32 index_in_vector = static_cast<u32>(static_cast<s16>(
        static_cast<u32>(static_cast<s32>(element - word(rt, container)) >> 4) * 0xEEEEEEEFu));
    const s32 previous = static_cast<s16>(half_u(rt, container + 0x1Cu));  // a0 at 0x08B02CC0
    put16(rt, element + 0xE8u, static_cast<u32>(previous));
    const u32 base = word(rt, word(rt, container + 0x24u));  // v1 then v0 at 0x08B02CD8
    const u32 index_in_node = static_cast<u32>(static_cast<s16>(
        static_cast<u32>(static_cast<s32>(element - base) >> 4) * 0xEEEEEEEFu));
    if (previous == -1) put16(rt, container + 0x1Cu + 2u, index_in_node);  // the beql's delay slot, when it was -1
    put16(rt, container + 0x1Cu, index_in_node);
    put(rt, container + 0x20u, word(rt, container + 0x20u) + 1u);
    if ((half_u(rt, value + 0xE2u) & 0x80u) == 0u) {
        const u32 end = word(rt, container + 0x30u);
        put16(rt, frame.at(0u), index_in_vector);  // the beq's delay slot, whatever it decides
        if (end == word(rt, container + 0x34u)) {
            (void)call(rt, ctx, 0x08C47EA4u, {container + 0x2Cu, end, frame.at(0u)});
        } else if (end != 0u) {
            put16(rt, end, index_in_vector);
            put(rt, container + 0x30u, word(rt, container + 0x30u) + 2u);
        } else {
            put(rt, container + 0x30u, 2u);  // a null end: the new end is the element's size, nothing stored
        }
    }
    ctx.gpr[2] = element;
}

// 0x088FD508 (a0 = self, a1 = source, a2 = other): installs a new counted pair on self and a delegate. 0x089624FC(source,
// source, other) decides first (zero returns 0), and a null `other` returns 0 as well — the delay slot of that test zeroes v0.
// `other` answers virtual word 0x38 (v1 holds its vtable); two -1 answers return 0. A 0x548-byte object is allocated
// (0x08B62344), constructed by 0x088FCA30(object, source, other, 0) and given the vtable 0x08CC51A8; a 0x10-byte holder takes
// 0x08CC51B8 with the counts 1 / 1 and the object at +0x0C, and 0x08B8E380(frame + 4, object, object, 1) runs on it. The pair at
// self + 0x10 / 0x14 is replaced (the previous holder released through its counted vtable words 8 / 0x0C), the global pair at
// 0x08C8A4E8 is handed to 0x08BBC08C(frame + 8, ...), and the new object's owner word at +4 is locked (0x08B34888) and its
// +0x2C counter read: not zero builds a 0x14-byte node 0x08CC51D0 and links it into the owner's list at +0x34 / +0x38 (with the
// guarded static block 0x08D76498 behind the byte 0x08D761B8), zero invokes the delegate 0x08BBC08C answered with, where bit 0
// of its second word picks a member-function slot and the second word halved is the `this` adjustment. The owner is unlocked
// (0x08B34B24) and the holder released twice more. v0 = 1 on every later exit, 0 on the two early ones.
void func_088FD508(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];    // s2
    const u32 source = ctx.gpr[5];  // s3
    const u32 other = ctx.gpr[6];   // s1
    // a3 / t0-t3 are not set before this call: the callee sees the caller's own.
    if (call(rt, ctx, 0x089624FCu,
             {source, source, other, ctx.gpr[7], ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (other == 0u) {  // the delay slot of the test above zeroed v0, so this answers 0, not the call's answer
        ctx.gpr[2] = 0u;
        return;
    }
    const GuestResult answered = virtual_call(rt, ctx, word(rt, other), 0x38u, {other});
    if (answered.v0 == 0xFFFFFFFFu && answered.v1 == 0xFFFFFFFFu) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 object = call(rt, ctx, 0x08B62344u, {0x548u});
    (void)call(rt, ctx, 0x088FCA30u, {object, source, other, 0u});
    put(rt, object, 0x08CC51A8u);
    put(rt, frame.at(0u), object);
    const u32 holder = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, holder + 4u, 1u);
    put(rt, holder, 0x08CC51B8u);
    put(rt, holder + 8u, 1u);
    put(rt, holder + 0xCu, object);
    put(rt, frame.at(4u), holder);  // the delay slot of the call below
    (void)call(rt, ctx, 0x08B8E380u, {frame.at(4u), object, object, 1u});
    const u32 previous = word(rt, self + 0x14u);  // s0
    put(rt, frame.at(0u), word(rt, self + 0x10u));
    put(rt, self + 0x14u, holder);
    put(rt, self + 0x10u, object);
    put(rt, frame.at(4u), previous);  // the delay slot of the test below
    if (previous != 0u) {
        if (atomic_decrement(rt, ctx, previous + 4u) == 1u) {
            (void)virtual_call(rt, ctx, word(rt, previous), 8u, {previous});
            if (atomic_decrement(rt, ctx, previous + 8u) == 1u)
                (void)virtual_call(rt, ctx, word(rt, previous), 0xCu, {previous});
        }
    }
    put(rt, frame.at(0x0Cu), word(rt, 0x08C8A4E8u + 4u));
    put(rt, frame.at(0x08u), word(rt, 0x08C8A4E8u));
    const GuestResult pair = call_keep(rt, ctx, 0x08BBC08Cu,
                                       {frame.at(8u), word(rt, 0x08C8A4E8u + 4u), word(rt, 0x08C8A4E8u)});
    const u32 keep = word(rt, self + 0x14u);  // s1, the holder just installed
    put(rt, frame.at(0x10u), pair.v0);
    put(rt, frame.at(0x14u), pair.v1);
    put(rt, frame.at(0x20u), pair.v0);
    put(rt, frame.at(0x24u), pair.v1);
    if (keep != 0u) atomic_increment(rt, ctx, keep + 4u);
    const u32 inserted = word(rt, self + 0x10u);  // s3
    const u32 owner = word(rt, object + 4u);      // s6, from s0 = a3 + 4 taken before the call above
    const u32 selector = word(rt, frame.at(0x14u));  // s2, a pointer with a tag in bit 0
    if (keep != 0u) atomic_increment(rt, ctx, keep + 4u);
    const u32 member = word(rt, frame.at(0x10u));  // s5
    (void)call(rt, ctx, 0x08B34888u, {owner});
    if (word(rt, owner + 0x2Cu) != 0u) {
        const u32 slot = owner + 0x34u;  // s4: the node list
        if (keep != 0u) atomic_increment(rt, ctx, keep + 4u);
        const u32 node = call(rt, ctx, 0x08B62344u, {0x14u});
        put(rt, node, 0x08CC51D0u);
        put(rt, node + 4u, inserted);
        put(rt, node + 8u, keep);
        if (keep != 0u) atomic_increment(rt, ctx, keep + 4u);
        put(rt, node + 0x10u, selector);
        put(rt, node + 0xCu, member);
        if (word(rt, slot) != node) {
            const u32 old_node = word(rt, slot + 4u);
            if (old_node == 0u) {
                put(rt, slot, node);  // the beql's delay slot, when it is taken
            } else {
                (void)call_indirect(rt, ctx, word(rt, word(rt, old_node)), {old_node});
                put(rt, slot + 4u, 0u);
                put(rt, slot, 0u);
                put(rt, slot, node);
            }
            // The guarded static block: its vtable word 0x08CC51E8 is installed once, behind the byte 0x08D761B8.
            if (byte_u(rt, 0x08D761B8u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D761B8u}) != 0u) {
                put(rt, 0x08D76498u, 0x08CC51E8u);
                (void)call(rt, ctx, 0x08B64494u, {0x08D761B8u});
            }
            put(rt, slot + 4u, 0x08D76498u);
        }
        if (keep != 0u && atomic_decrement(rt, ctx, keep + 4u) == 1u) {
            (void)virtual_call(rt, ctx, word(rt, keep), 8u, {keep});
            if (atomic_decrement(rt, ctx, keep + 8u) == 1u)
                (void)virtual_call(rt, ctx, word(rt, keep), 0xCu, {keep});
        }
    } else {
        // The delegate: bit 0 of the second answer picks a member-function slot, halved it is the `this` adjustment.
        const u32 argument = inserted + static_cast<u32>(static_cast<s32>(selector) >> 1);
        const u32 target = (selector & 1u) != 0u ? word(rt, word(rt, argument) + member) : member;
        (void)call_indirect(rt, ctx, target, {argument});
    }
    (void)call(rt, ctx, 0x08B34B24u, {owner});
    if (keep == 0u) {
        ctx.gpr[2] = 1u;
        return;
    }
    if (atomic_decrement(rt, ctx, keep + 4u) == 1u) {
        (void)virtual_call(rt, ctx, word(rt, keep), 8u, {keep});
        if (atomic_decrement(rt, ctx, keep + 8u) == 1u)
            (void)virtual_call(rt, ctx, word(rt, keep), 0xCu, {keep});
    }
    if (atomic_decrement(rt, ctx, keep + 4u) != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    (void)virtual_call(rt, ctx, word(rt, keep), 8u, {keep});
    if (atomic_decrement(rt, ctx, keep + 8u) != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    (void)virtual_call(rt, ctx, word(rt, keep), 0xCu, {keep});
    ctx.gpr[2] = 1u;
}
} // namespace
} // namespace new_batch_main_465
} // namespace gt::game

#define MAIN465(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_465::name, gt::ReturnKind::kind)
MAIN465(0x088FD508u, func_088FD508, Word);
MAIN465(0x08B02938u, func_08B02938, Word);
