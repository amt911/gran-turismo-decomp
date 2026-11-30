// New batch (main session 914): functions the earlier drafts skipped or mismatched, written from `tools.disasm`.
// Draft only: the differential gate decides which of them land. Every body keeps the original's exits (`v0` on each
// path), the call order, the delay slots (they run before the call/branch) and the memory it writes; arguments go in
// a0-a3 / t0-t3, float arguments in f12-f15.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_914 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call; afterwards `v0`, `v1`, `f0` and `a1` hold what the callee left, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
// The same with float arguments ($f12, $f13, ...).
u32 call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
           std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
// `lw v0, slot(v)` / `jalr v0`: the callee starts with v0 = its own address.
u32 call_target(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result.v0;
}

// Callee-saved registers a body keeps its arguments in and puts back.
struct SavedS0 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS0(AllegrexContext &c) : ctx(c), value(c.gpr[16]) {}
    ~SavedS0() { ctx.gpr[16] = value; }
};
struct SavedS1 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS1(AllegrexContext &c) : ctx(c), value(c.gpr[17]) {}
    ~SavedS1() { ctx.gpr[17] = value; }
};
struct SavedS2 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS2(AllegrexContext &c) : ctx(c), value(c.gpr[18]) {}
    ~SavedS2() { ctx.gpr[18] = value; }
};
struct SavedS3 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS3(AllegrexContext &c) : ctx(c), value(c.gpr[19]) {}
    ~SavedS3() { ctx.gpr[19] = value; }
};
struct SavedS4 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS4(AllegrexContext &c) : ctx(c), value(c.gpr[20]) {}
    ~SavedS4() { ctx.gpr[20] = value; }
};
struct SavedS5 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS5(AllegrexContext &c) : ctx(c), value(c.gpr[21]) {}
    ~SavedS5() { ctx.gpr[21] = value; }
};
struct SavedS6 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS6(AllegrexContext &c) : ctx(c), value(c.gpr[22]) {}
    ~SavedS6() { ctx.gpr[22] = value; }
};
struct SavedS7 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS7(AllegrexContext &c) : ctx(c), value(c.gpr[23]) {}
    ~SavedS7() { ctx.gpr[23] = value; }
};
struct SavedF20 {
    AllegrexContext &ctx;
    u32 bits;
    explicit SavedF20(AllegrexContext &c) : ctx(c), bits(c.fpr_bits(20)) {}
    ~SavedF20() { ctx.set_fpr_bits(20, bits); }
};

s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// `lw v0, -0xC(object); beq v0, 0x08D74FD0`: the COW string block's release (0x08B60804 answers its remaining
// count; a non-positive answer runs the deallocator with the block and a byte of the frame).
void release_shared_string(Runtime &rt, AllegrexContext &ctx, u32 object, u32 scratch) {
    const u32 block = object - 0xCu;
    if (block == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {object - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {block, scratch});
}

// ---- 0x089EF980 ----
// Destructor: two vtables (0x08CBF080, then 0x08CBF2BC at +0x38), two COW strings released (the blocks at +0x23C and
// +0x238, each with a byte of this frame as the deallocator's scratch), then the base destructor 0x089E2430(self).
// v0 = that last call's answer.
void func_089EF980(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedS0 saved0(ctx);
    SavedS1 saved1(ctx);
    SavedS2 saved2(ctx);
    GuestFrame frame(ctx, 0x20u);
    const u32 sp = frame.at(0u);
    put(rt, self, 0x08CBF080u);
    put(rt, self + 0x38u, 0x08CBF2BCu);
    call(rt, ctx, 0x08A5B9ECu, {self + 0x244u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x240u});
    release_shared_string(rt, ctx, word(rt, self + 0x23Cu), sp + 1u);
    release_shared_string(rt, ctx, word(rt, self + 0x238u), sp);
    call(rt, ctx, 0x089E2430u, {self});
}

// ---- 0x08A8DFC8 ----
// a0 = the container. It drops one from the count at +0x48, takes the byte at +0x20 of the object at +0x50, and when
// that object exists runs 0x08C2BA70(object, *(object + 8)) then 0x08B64654(object), reloading the count. With the
// head word at +0x44 different from the count it re-reads the object from +0x50 and clears the slot; the new head is
// the word before the old one. Two exits, both tail calls: the object path builds 0x08A8BFE8(container)'s answer plus
// the block at +8 of the object at +0x60 through 0x08A67DE4 and continues into 0x08A8C628(container, that), the
// other continues into 0x08A8C688(container) with v0 as the last word read.

// ---- 0x08AA2F1C ----
// a0 = the destination string, a1 = a pointer to an object whose slot 0xC formats into this frame's +4. A null
// object runs the library's null-object handler (0x08A5BB7C) and then faults like the original. The formatted block
// goes through 0x08A6D2D4 into +8, 0x08A76ABC joins it to a0, +8 is released (0x08A5B9EC) and the string at +4 is
// released from its shared block. v0 = a0.

// ---- 0x08B126BC ----
// a0 = an object; slot 0xD0 answers a 64-bit value (v0 low, v1 high). That value plus 0x100000 (`lui $a0, 0x10`) is
// compared with what 0x08B122C4 builds from a small 0x80-byte buffer 0x08B1262C fills and 0x08B23A70 labels
// (0x08CB4BD4): the higher of the two is subtracted from the object's and the difference comes back in v0/v1, or zero
// when it would be negative.

// ---- 0x08B617E4 ----
// a0 = a container, a1 = a key, a2 = a count, a3 / t0 = two fallback keys. The count path looks the key up in
// 0x08B61664(a0) through 0x08B61484 and answers a hit at once; a miss (or a zero count) falls back to the a3 / t0
// pair and adds its answer to the hit's (zero when the first pass was skipped).

// ---- 0x08B77654 ----
// a0 = an argument kept for the failure path. 0x08B79E68 and 0x08B796C4 answer two registry handles; when they
// differ the mismatch is reported (0x08C7A960) and 0x08C7AAA8(a0) runs. The first handle is fed to 0x08B7AE14 and
// 0x08B7A0A8, then 0x08C7A8E0(handle) is compared with the second; when it differs, 0x08C7A8D0 / 0x08C7A8C8 clean up
// and 0x08C7AAA8(a0) runs. Either way 0x08C7A908(1, 0, 0, 0, 0) is the last call.

// ---- 0x08BF8858 ----
// a0 = a member-function record (this-adjustment word at +0x18, the call target at +0x14), a1 = a pointer to the
// holder whose first word is the object, a2 = the argument handed to the built thunk. The low bit of the
// adjustment picks between the record's own +0x14 word and the word at that slot of the object's vtable; the
// receiver is the object moved by the adjustment's signed half. The thunk's answer then adjusts the same way
// through +0x28 / +0x24 for the second call, which gets the frame at sp as its only argument. v0 = the last
// 0x08A5B9EC's answer.

// ---- 0x08C1370C ----
// The same body as 0x08BF8858 with its own two constants: 0x08C0C3C4 fills the frame and 0x089F9B74 releases it.

// ---- 0x08C1CE44 ----
// Splices two intrusive list heads (a0 = the destination, a1 = the source): each is a head word at +8, a tail word at
// +0xC, an anchor at +4 and a flag at +0x10; both layouts end by swapping the words at +0x14. Which half is moved
// depends on which head is empty, and when both are full only the link words swap. v0 = the source's +0x14.
void func_08C1CE44(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 destination_anchor = destination + 4u;
    const u32 source_anchor = source + 4u;
    const u32 first = word(rt, destination + 8u);
    if (first != 0u) {
        const u32 second = word(rt, source + 8u);
        if (second == 0u) {
            put(rt, source + 8u, first);
            put(rt, source + 0xCu, word(rt, destination + 0xCu));
            put(rt, source + 0x10u, word(rt, destination + 0x10u));
            put(rt, first + 4u, source_anchor);
            put(rt, destination + 0x10u, destination_anchor);
            put(rt, destination + 8u, 0u);
            put(rt, destination + 0xCu, destination_anchor);
        } else {
            put(rt, destination + 8u, second);
            put(rt, source + 8u, first);
            const u32 destination_tail = word(rt, destination + 0xCu);
            const u32 source_tail = word(rt, source + 0xCu);
            put(rt, destination + 0xCu, source_tail);
            put(rt, source + 0xCu, destination_tail);
            const u32 source_end = word(rt, source + 0x10u);
            const u32 destination_end = word(rt, destination + 0x10u);
            put(rt, destination + 0x10u, source_end);
            put(rt, source + 0x10u, destination_end);
            put(rt, word(rt, destination + 8u) + 4u, destination_anchor);
            put(rt, word(rt, source + 8u) + 4u, source_anchor);
        }
    } else {
        const u32 second = word(rt, source + 8u);
        if (second != 0u) {
            put(rt, destination + 8u, second);
            put(rt, destination + 0xCu, word(rt, source + 0xCu));
            put(rt, destination + 0x10u, word(rt, source + 0x10u));
            put(rt, second + 4u, destination_anchor);
            put(rt, source + 0x10u, source_anchor);
            put(rt, source + 8u, 0u);
            put(rt, source + 0xCu, source_anchor);
        }
    }
    const u32 destination_extra = word(rt, destination + 0x14u);
    const u32 source_extra = word(rt, source + 0x14u);
    put(rt, destination + 0x14u, source_extra);
    put(rt, source + 0x14u, destination_extra);
    ctx.gpr[2] = source_extra;
}

// ---- 0x08C215DC ----
// a0 = the owner (its word at +8 becomes the factory's argument), a1 = a locator. 0x08A6158C(locator)'s first word is
// an object; when its slot 0x30 answers zero the path builds into this frame's +4 and names it 1, otherwise it keeps
// the factory's own +8 argument and names it 0. Both paths hand the block to 0x08A61584(locator, block) and release
// it. v0 = the last 0x08A5B9EC's answer.

// ---- 0x08C216A4 ----
// The same body as 0x08C215DC with the object test inverted in the source: the slot 0x30 answer being non-zero takes
// this frame's block with the factory's +8 argument named 1, zero takes +4 named 0.

// ---- 0x08C38048 ----
// a0 = the owner (returned in v0), a1 = a key passed to the thunk as it comes in, a2 = a pointer to the holder whose
// first word is the object, t0 = 0x08AA2854's argument. That call's 64-bit answer (v0/v1) becomes the thunk's third
// and fourth arguments; the thunk's own answer is the second call's. Both calls are dispatched through the
// this-adjustment at +0x18 / +0x20 with their targets at +0x14 / +0x1C, and the second one is the tail call
// (`jr t9`) with v0 as the loaded target.

// ---- 0x08C3E628 ----
// a0 = an array of 8-byte records (a float key at +4, a payload word at +0), a1 = the slot to fill, a2 = the heap's
// bottom index, a3 = the record being inserted. The record walks up towards the root while its key is larger than the
// parent's, moving each parent down; it stops at the first parent whose key is not smaller, or at the bottom index,
// and lands at that slot. v0 = the address it was written at.
void func_08C3E628(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const s32 start = static_cast<s32>(ctx.gpr[5]);
    const s32 bottom = static_cast<s32>(ctx.gpr[6]);
    const u32 record = ctx.gpr[7];
    const u32 payload = word(rt, record);
    const float key = float_at(rt, record + 4u);
    s32 slot = start;
    if (!(bottom < start)) {
        const u32 address = base + 8u * static_cast<u32>(slot);
        put_float(rt, address + 4u, key);
        put(rt, address, payload);
        ctx.gpr[2] = address;
        return;
    }
    for (s32 parent = (start - 1) / 2;; parent = (parent - 1) / 2) {
        const u32 parent_at = base + 8u * static_cast<u32>(parent);
        if (!(key <= float_at(rt, parent_at + 4u))) {
            const u32 parent_key = word(rt, parent_at + 4u);
            const u32 parent_payload = word(rt, parent_at);
            const u32 here = base + 8u * static_cast<u32>(slot);
            put(rt, here + 4u, parent_key);
            put(rt, here, parent_payload);
            slot = parent;
            if (!(bottom < parent)) break;
            continue;
        }
        break;
    }
    const u32 address = base + 8u * static_cast<u32>(slot);
    put_float(rt, address + 4u, key);
    put(rt, address, payload);
    ctx.gpr[2] = address;
}

// ---- 0x08C5F8A8 ----
// Constructor: the flag at +4 is a2 != 0, +0 takes 0x08CDB7C0, +8 the answer of 0x08B5C230(a0) and then 0x08CDBA98.
// Two optional lookups on a1 (0x08CB57E4, then 0x08CB57E8) decide the rest: only when both answer non-zero does the
// block at +8 go through 0x08B61BC8 and 0x08B61B90(+8, a1, 0). v0 = 0 on both early exits, else that last answer.

// ---- 0x08C5F9A8 ----
// The same constructor body as 0x08C5F8A8, byte for byte.

// ---- 0x08850684 ----
// a0 = a value handed back to the caller through 0x08A5BAD8 when it is not this frame's block. 0x088547C4 fills the
// frame, its first word (`lw $s0, 0($sp)`, the frame's word and not a register restore) 0x08854678 turns into an
// object which 0x088A6C68 and 0x08B2B5E0 measure (a length and a capacity), 0x088A748C records both on the object and
// 0x08A44D9C builds the copy at +4. v0 = the last 0x08A5B9EC.

// ---- 0x0888BF70 ----
// a0 = the state (its word at +0x34 is the table base, +0x18 the last argument), a1 = a table index, a2 = a flag,
// a3 = the object 0x088A5EE0 reads (from a3 + 8) into this frame's +0x10, t0 = the source of the 0x80-byte string
// copied to sp + 0x18 (a lone terminator when it is null). The index picks the 0x1B0-byte table entry (48 * index * 9
// past 0x1560) whose halves at +0 and +4 are bumped: +4 copies to +2 and +0 gains one. Finally 0x088936A4(state's
// +0x18, frame) runs. v0 = its answer.

// ---- 0x088A3070 ----
// Destructor: vtable 0x08CC27E8, the member at +0xC freed with 0x08B61FC0, the member at +8 destroyed through its
// slot 4, then the vector at +4: `count` at four bytes before the array, each of its 0x7C-byte elements destroyed
// from the end down (its slot 0) and the array freed with 0x08B61FC0. The vtable ends as 0x08CC2990.

// ---- 0x088BF760 ----
// a0 = an owner, a1 = a record (its word at +4 carries the byte at +0x69E, +8 / +0xC feed 0x088DF13C, and +0 is an
// object whose float at +8 is the fourth value). With the byte set, the owner's slot 0x18 is asked first; a non-zero
// answer ends the work with v0 = 3. Otherwise the lookup's float plus the record's floats at +0x10 / +0x14 (and, in
// the unset path, the object's +8) go into f12-f15 and the body continues in 0x088BBED4 / 0x088BDC24 with a1 = 0.

// ---- 0x088C066C ----
// a0 = a graphics object. 0x088BCA5C runs first; the member at +0x24 is then examined: with its word at +8 zero and
// the byte at +3 of the object's +8 word equal to 2, its float at +0x28 is put back and the three words at +0x24 /
// +0x34 cleared through 0x088BCC9C. The byte at +0xA5 picks the exit: 7 or 9 go to 0x088BD0C4 (f12 = 0), anything
// else clears bit 0 of the word the object's +0x2C member points at and runs 0x088BFE70. v0 = that last answer.

// ---- 0x0892D520 ----
// a0 = unused, a1 = a state whose 16-bit fields are scaled by the bytes at a2 + 3..7, a2 = the byte source. Each field
// is multiplied by its byte and divided by 100 (`0x51EB851F` magic, the 16-bit word at +0xBA unsigned, the signed
// halves at +0x174 / +0x176 / +0x164 / +0x166 signed) and stored back truncated. v0 = the last value written (+0x164).
void func_0892D520(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = ctx.gpr[6];
    const u32 state = ctx.gpr[5];
    const u32 first = (rt.memory().load16(state + 0xBAu) * rt.memory().load8(source + 3u)) / 100u;
    rt.memory().store16(state + 0xBAu, first);
    const s32 second = (signed_half(rt, state + 0x174u) * static_cast<s32>(rt.memory().load8(source + 4u))) / 100;
    rt.memory().store16(state + 0x174u, static_cast<u32>(second));
    const s32 third = (signed_half(rt, state + 0x176u) * static_cast<s32>(rt.memory().load8(source + 5u))) / 100;
    rt.memory().store16(state + 0x176u, static_cast<u32>(third));
    const s32 fourth = (signed_half(rt, state + 0x164u) * static_cast<s32>(rt.memory().load8(source + 6u))) / 100;
    rt.memory().store16(state + 0x164u, static_cast<u32>(fourth));
    rt.memory().store16(state + 0x166u,
                        static_cast<u32>((signed_half(rt, state + 0x166u) *
                                          static_cast<s32>(rt.memory().load8(source + 7u))) / 100));
    ctx.gpr[2] = static_cast<u32>(fourth);
}

// ---- 0x08A50AC0 ----
// a0 = the state, a1 = a sub-object, a2 = a key. 0x08A50634(sub, key) writes two words into this frame (+0 and +4);
// when either differs from the state's +0x84 / +0x88 they are cached there through 0x08B544B0(0x08CF6930, 0x08C8E8D0,
// word, word). Then 0x08A50328(sub, key)'s answer is compared with the state's +0x8C: a new answer is stored and
// announced through 0x08B54694(new, 0x08CF6930) and 0x08B55B90(). v0 = the old +0x8C when it matches, else 0x08B55B90's.
void func_08A50AC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = ctx.gpr[4];
    const u32 sub = ctx.gpr[5];
    const u32 key = ctx.gpr[6];
    SavedS0 saved0(ctx);
    SavedS1 saved1(ctx);
    SavedS2 saved2(ctx);
    GuestFrame frame(ctx, 0x20u);
    const u32 sp = frame.at(0u);
    ctx.gpr[16] = state;  // s0
    ctx.gpr[17] = sub;    // s1
    ctx.gpr[18] = key;    // s2
    call(rt, ctx, 0x08A50634u, {sub, key, sp, sp + 4u});
    const u32 first = word(rt, sp);
    const u32 second = word(rt, sp + 4u);
    if (word(rt, state + 0x84u) != first || word(rt, state + 0x88u) != second) {
        put(rt, state + 0x84u, first);
        put(rt, state + 0x88u, second);
        call(rt, ctx, 0x08B544B0u, {0x08CF6930u, 0x08C8E8D0u, first, second});
    }
    const u32 current = call(rt, ctx, 0x08A50328u, {sub, key});
    if (current != word(rt, state + 0x8Cu)) {
        put(rt, state + 0x8Cu, current);
        call(rt, ctx, 0x08B54694u, {current, 0x08CF6930u});
        call(rt, ctx, 0x08B55B90u, {});
        return;
    }
    ctx.gpr[2] = word(rt, state + 0x8Cu);
}

// ---- 0x08A79354 ----
// a0 = a value handed back through 0x08A5BAD8, a1 = a pointer to an object. The object's slot 0x5C formats into this
// frame's +4; a 0x18-byte block from 0x08A5BC20(0x18, 4) gets vtable 0x08CB6B88 and its +0x14 built from that block
// by 0x08A6972C. The block is wrapped at +8 (0x08A76AB4), handed back through 0x08A5BAD8 when it is not a0's, and
// released with 0x08A5B9EC; the formatted block is released by 0x08A69D68. v0 = that last answer.
void func_08A79354(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    SavedS0 saved0(ctx);
    SavedS1 saved1(ctx);
    SavedS2 saved2(ctx);
    SavedS3 saved3(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 out = sp + 4u;
    const u32 wrapper = sp + 8u;
    ctx.gpr[18] = owner;    // s2
    ctx.gpr[19] = out;      // s3
    ctx.gpr[17] = wrapper;  // s1
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
    call_target(rt, ctx, word(rt, word(rt, object) + 0x5Cu), {out, object});
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    ctx.gpr[16] = block;  // s0
    call(rt, ctx, 0x08A76ACCu, {block});
    put(rt, block, 0x08CB6B88u);
    call(rt, ctx, 0x08A6972Cu, {block + 0x14u, out});
    put(rt, sp, block);
    call(rt, ctx, 0x08A76AB4u, {wrapper, sp});
    if (owner != wrapper) call(rt, ctx, 0x08A5BAD8u, {owner, word(rt, wrapper)});
    call(rt, ctx, 0x08A5B9ECu, {wrapper});
    call(rt, ctx, 0x08A69D68u, {out});
}

// ---- 0x08A7D418 ----
// a0 = the owner (returned in v0), a1 = the source object. A 0x2C-byte block gets vtable 0x08CD1F30, 0x08A76AA0 at
// +4, then vtable 0x08CD4108, +8 through 0x08A76AAC with a1 on the frame, the anchor at +0x18 / +0x1C pointing at
// +0x10, three zero words, and 0x08A7D1F8(source, block + 0xC). The block's +0x24 takes the anchor word and +0x28 the
// anchor, and 0x08A851CC(owner, block) ends it.

// ---- 0x08A83758 ----
// a0 = a pair of words at +0x18 / +0x1C handed to 0x08B6EE80 (its 64-bit answer kept in s2 / s3), a1 = a locator
// handed back through 0x08A5BAD8, a3 = a pointer to the object whose slot 0x40 answers a 64-bit value. That value's
// halves go through 0x08B6EE80, 0x08B6683C(low, high, that), 0x08B6F300 and finally 0x08A83160 into this frame; the
// frame is handed back and released. v0 = the last 0x08A5B9EC's answer.

// ---- 0x08A882A0 ----
// a0 = the owner, a1 = a locator handed back through 0x08A5BAD8, a3 = a pointer to an object. That object's slot 0x54
// runs twice (the pointer re-read from a3 in between); the second answer (a float) and the owner's float at +0x14 go
// to 0x08B6728C, whose answer feeds 0x08A87EEC into this frame. The frame is handed back and released. v0 = the last
// 0x08A5B9EC's answer.

// ---- 0x08B17924 ----
// One-time setup of two library tables. Each block runs only while its global (0x08D62B40, then 0x08D62B3C) is zero:
// a descriptor on the frame (0x08B17444 / 0x08B174C8, 0x08D6112C, 0x2800 / 0), 0x08B2E314(3, 2 or -1) through
// 0x08B2E134, then 0x08B1B92C / 0x08B1B96C and the answer stored in the global. v0 = the last answer.

// ---- 0x08B47708 ----
// a0 = a container (its slot 0x14 runs first, its slot 0x18 last), a1 = the key looked for, a2 / a3 = two contexts
// given the entry's blocks at +4 / +0x1A through 0x08B3F7CC. The list starts at the word +0x30 and follows its +8
// links; the entry is the one whose first word equals a1. v0 = 1 on a hit, 0 otherwise.
void func_08B47708(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 first_context = ctx.gpr[6];
    const u32 second_context = ctx.gpr[7];
    SavedS0 saved0(ctx);
    SavedS1 saved1(ctx);
    SavedS2 saved2(ctx);
    SavedS3 saved3(ctx);
    SavedS4 saved4(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[18] = container;       // s2
    ctx.gpr[17] = key;             // s1
    ctx.gpr[19] = first_context;   // s3
    ctx.gpr[20] = second_context;  // s4
    call_target(rt, ctx, word(rt, word(rt, container) + 0x14u), {container});
    u32 node = word(rt, container + 0x30u);
    while (node != 0u) {
        const u32 entry = word(rt, node);  // s0
        if (key == word(rt, entry)) {
            if (first_context != 0u) call(rt, ctx, 0x08B3F7CCu, {first_context, entry + 4u});
            if (second_context != 0u) call(rt, ctx, 0x08B3F7CCu, {second_context, entry + 0x1Au});
            call_target(rt, ctx, word(rt, word(rt, container) + 0x18u), {container});
            ctx.gpr[2] = 1u;
            return;
        }
        node = word(rt, node + 8u);
    }
    call_target(rt, ctx, word(rt, word(rt, container) + 0x18u), {container});
    ctx.gpr[2] = 0u;
}

} // namespace
} // namespace new_batch_main_914
} // namespace gt::game

#define NEW914(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_914::name, gt::ReturnKind::kind)
NEW914(0x089EF980u, func_089EF980, Word);
NEW914(0x08C1CE44u, func_08C1CE44, Word);
NEW914(0x08C3E628u, func_08C3E628, Word);
NEW914(0x0892D520u, func_0892D520, Word);
NEW914(0x08A50AC0u, func_08A50AC0, Word);
NEW914(0x08A79354u, func_08A79354, Word);
NEW914(0x08B47708u, func_08B47708, Word);
