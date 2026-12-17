// New batch, main session 701: functions no file had decompiled (or whose earlier draft never compared), written by
// hand as structured C from `tools.disasm`. Draft only: the differential gate is run by the verifier, not here.
//
// Conventions: every call sets only the argument registers the original sets before the `jal` (the other ones keep
// the caller's value, or the previous callee's for the `a1` two of these pass on); a `jal` / `jalr` delay slot runs
// BEFORE the call; a plain branch's delay slot runs on both paths, a `*l` form's only when taken; `v0` (and `v1` /
// `f0` where a caller reads them) is left as the original leaves it on every exit path. The dead stack is not
// reproduced; the frames a callee reads or writes are (`GuestFrame`, size = the original's `addiu sp, sp, -N`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_701 {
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
// The same, keeping the whole result: v1 (the high word of a 64-bit answer, or an output half) and a1 (what the
// callee left there, which a later call in these functions reads again).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A `lw v0, slot(vtable); jalr v0` call: v0 starts as the address the caller loaded (the callee's own entry, which
// a callee that never writes v0 returns), and afterwards v0 / v1 / f0 are the callee's, as after the `jalr`.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;  // what the `lw v0, slot(vtable)` left there: the callee's own entry
    return call_full(rt, ctx, target, arguments).v0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
u32 unsigned_half(Runtime &rt, u32 a) { return rt.memory().load16(a); }
void put8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }
void put16(Runtime &rt, u32 a, u32 v) { rt.memory().store16(a, static_cast<std::uint16_t>(v)); }

// The callee-saved registers (s0-s7, fp) the original saves in its prologue and restores before returning.
struct SavedRegs {
    AllegrexContext &ctx;
    u32 saved[9];
    explicit SavedRegs(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved[8];
    }
};

// The `ll` / `addiu` / `sc` loop these destructors inline: the word at `address` drops by one, and the answer is the
// old value (the loop is retried until the store goes through).
u32 decrement_refcount(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

// --- 0x08BAFF8C, 0x08B98B8C, 0x08BA6C60, 0x08BA6E6C ---
// The shared destructor shape (a0 = object): `first_vtable` goes to *object (before that, with `release`, the
// handler at +8 is released through it), 0x08CC2F78 replaces it, and the four reference-counted members at +0x28,
// +0x20, +0x14, +0x0C are released in that order. A member's count at +4 drops; when that was the last one its
// vtable +8 runs, then its count at +8 drops and at zero the vtable +0xC runs. With `member_tail` the fourth
// member's +0xC call is the function's tail call instead (the frame is popped first, v0 = the member's vtable);
// without it the four are plain calls and the function ends with a tail call to `final_tail` (0x08B64654) with the
// object. v0 = 1 when a count was not the last one, 0x08CC2F78 when nothing was released, otherwise the last
// call's result. 0x08BAFF8C has neither handler nor final tail; 0x08B98B8C releases its handler with a1 untouched,
// 0x08BA6C60 / 0x08BA6E6C with a1 = 0.
void destroy_object(Runtime &rt, AllegrexContext &ctx, u32 first_vtable, u32 release, bool zero_release_argument,
                    bool member_tail, u32 final_tail) {
    const u32 self = ctx.gpr[4];
    const u32 offsets[4] = {0x28u, 0x20u, 0x14u, 0x0Cu};
    u32 v0 = 0x08CC2F78u;
    u32 tail_target = 0u;
    u32 tail_v0 = 0u;
    u32 tail_argument = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegs saved(ctx);
        const u32 handler = release != 0u ? word(rt, self + 0x8u) : 0u;
        put(rt, self, first_vtable);
        if (handler != 0u) {
            if (zero_release_argument) call(rt, ctx, release, {handler, 0u});
            else call(rt, ctx, release, {handler});
        }
        u32 member = word(rt, self + 0x28u);
        if (release != 0u) put(rt, self, 0x08CC2F78u);
        for (unsigned i = 0; i < 4u; ++i) {
            if (member != 0u) {
                if (decrement_refcount(rt, member + 4u) != 1u) {
                    v0 = 1u;
                } else {
                    v0 = call_virtual(rt, ctx, word(rt, word(rt, member) + 8u), {member});
                    if (decrement_refcount(rt, member + 8u) != 1u) {
                        v0 = 1u;
                    } else {
                        const u32 table = word(rt, member);
                        const u32 target = word(rt, table + 0xCu);
                        if (member_tail && i == 3u) {
                            tail_target = target;
                            tail_v0 = table;
                            tail_argument = member;
                        } else {
                            v0 = call_virtual(rt, ctx, target, {member});
                        }
                    }
                }
            }
            if (i + 1u < 4u) member = word(rt, self + offsets[i + 1u]);
        }
    }
    if (tail_target != 0u) {
        ctx.gpr[2] = tail_v0;
        tail_call(ctx, tail_target, {tail_argument});
        return;
    }
    ctx.gpr[2] = v0;
    if (final_tail != 0u) tail_call(ctx, final_tail, {self});
}

// --- 0x08C35D44 ---
// a0 = position, a1 = limit, a2 = pivot element of a quicksort over 0x0C-byte elements: walks `position` forward
// while its key (the word at +0x14 of the node the word at +4 points to) is below the pivot's, then walks `limit`
// backward while the pivot's key is below, and swaps the two elements through the temporary based at sp+4
// (0x08AAE214 copies the pointer field in, 0x08A5BAD8 assigns it, 0x08A5B9EC destroys the temporary) until the
// positions cross; 0x08B35FD8(nothing, node) < 0 decides the ties in both directions. Every node pointer is
// asserted non-null (0x08A5BB7C, message 0x08CB39CC). v0 = the position where they crossed.

// --- 0x08C70A50 ---
// a0 = object, a1 = argument: builds the temporary at sp+0x20 (0x08C70314) and, through the virtual slot 3 (slot 4
// when the mask word at +0xC gives 0x40 or 8) of the holder at +0x80 of the sub-object at a0 + *(*(a0) - 0xC), asks
// the holder to accept the temporary at sp+8 (sp+0x18 for slot 4), the sub-object, its signed byte at +0x74 and the
// argument; when the answer's second half is non-zero, bit 0 of the sub-object's +0x14 goes up through 0x08C54CFC.
// The +0x75 flag of the sub-object selects 0x08C5477C (0x20) as the selector source first. Then, when the +0x2000
// bit of the temporary's head (at temporary + *(*(temporary) - 0xC)) is set and 0x08B62318 answers non-zero, the
// temporary's +0x78 object is asked through virtual slot 6 and a -1 answer sets bit 0 too. v0 = a0, except when the
// holder is null: that path ends in 0x08B5A9FC (noreturn) and v0 is its result.

// --- 0x0886D3AC ---
// a0 = a table owner, a1 = key, a2 = value: looks the key up in the ordered map body at *(a0) + 0x1C4 (0x08B93AB0
// with the key's address in the frame at sp+0x120) and, when the answer sits before the key or is the end marker
// (*(a0) + 0x1C8), builds a node through 0x08B9432C / 0x08B94ED0 with the key at sp+0x10, releases the two
// temporaries whose heads are not the sentinel 0x08D75298 (0x08B60804 > 0 keeps them, else 0x08B93554) and stores
// the built node's +0x14 through 0x08B945C4(a2's value from 0x08B35F60). A non-zero key ends there; key 0 formats
// through 0x08930170 / 0x08930EBC and reports through 0x0886C44C. v0 = the last call's result.

// --- 0x0896F3B4 ---
// a0 = object, a1 / a2 = two values: when bit 2 of the object's +0x60 flag word is clear v0 = 0. Otherwise it builds
// the query at sp+0x14 (0x08A76AA0), initialises sp+0x10 from 0x08CA2B10 (0x08A69B3C), runs 0x08A7BFD0(self,
// sp+0x14, sp+0x10), destroys sp+0x10 (0x08A69D68 / 0x08A5B9EC), and when the query object at sp+0x14 is non-null
// builds sp+0x18 and the two elements at sp+0x1C / sp+0x20, copies a1 and a2 into temporaries (0x08A76AAC, the
// pointer assigned through 0x08A5BAD8 unless the target already holds it, the temporary destroyed by 0x08A5B9EC),
// and asks the query object's virtual slot 0xCC with (sp+0x18, 2, sp+0x1C). The word at sp+0x18, when non-null, is
// asked through its virtual slot 0x3C and that answer is v0; the builds are destroyed in reverse order. v0 = 0 on
// every other path.

// --- 0x08C4E244 ---
// a0 = a typed value (type tag at +0, data pointer at +4), a1 = where the value goes: the tag is compared against
// the twelve registered type descriptors (each query answers its own id) and the first match stores the pointed-to
// value converted to that type (a float as `trunc.w.s` of it, a 64-bit pair through 0x08B71DC8, signed byte, byte,
// signed half, half, then words, a byte and a signed byte). v0 = 1 when something was stored, 0 when no type
// matched. The tag is read before each query, in the `jal` delay slot.

// --- 0x08C4D2E4 ---
// a0 = a typed value (type tag at +0, data pointer at +4), a1 = the value byte: the setter sibling of 0x08C4E244.
// The tag selects which descriptor's store runs: a float made from the byte, a 64-bit value through 0x08B71CE0
// (0x08B71328 with a3 = 0x40700000 when the byte is negative), a byte, a byte, a halfword, a halfword, a word, a
// word, a word pair, a word pair, a byte, a byte. v0 = 1 when something was stored, 0 when no type matched.

// --- 0x08A0F5D4 ---
// a0 = a mode, a1 = a selector: mode 1 with selector 0xFFFF runs the init batch (0x08A92114 with six arguments,
// 0x08B28DCC, 0x08B2095C, 0x0897D534, then six 64-bit constants copied to the frame and formatted by 0x08C14850);
// mode 0 with selector 0xFFFF ends in a tail call of 0x08B28DC4 with the state 0x08CF61B0; every other combination
// returns 0xFFFF (the init batch returns the last 0x08C14850's result).
void func_08A0F5D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[4];
    const u32 selector = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    SavedRegs saved(ctx);
    if (mode == 1u) {
        if (selector != 0xFFFFu) {
            ctx.gpr[2] = 0xFFFFu;
            return;
        }
        call(rt, ctx, 0x08A92114u,
             {0x08CF612Cu, 0x08CA96B4u, 0x78u, 0x08A0F050u, 0x08A11700u, 0x08A0F074u});
        call(rt, ctx, 0x08B28DCCu, {0x08CF61B0u});
        call(rt, ctx, 0x08B2095Cu, {0x08CF61A8u, 0x08C8E004u, 0x10u});
        call(rt, ctx, 0x0897D534u, {0x08CF611Cu, 0x08CA96B4u, 0x08A101D8u, 0x08A10194u});
        static constexpr u32 kValues[] = {0x08C8E138u, 0x08C8E130u, 0x08C8E128u,
                                          0x08C8E120u, 0x08C8E118u, 0x08C8E110u};
        static constexpr u32 kDestinations[] = {0x08CF6198u, 0x08CF6188u, 0x08CF6178u,
                                                0x08CF6168u, 0x08CF6158u, 0x08CF6148u};
        static constexpr u32 kFormats[] = {0x08CA96BCu, 0x08CA96CCu, 0x08CA96D4u,
                                           0x08CA9604u, 0x08CA96E4u, 0x08CA96FCu};
        static constexpr u32 kSlots[] = {0x28u, 0x20u, 0x18u, 0x10u, 0x8u, 0x0u};
        for (unsigned i = 0; i < 6u; ++i) {
            put(rt, frame.at(kSlots[i]), word(rt, kValues[i]));
            put(rt, frame.at(kSlots[i]) + 4u, word(rt, kValues[i] + 4u));
            call(rt, ctx, 0x08C14850u,
                 {kDestinations[i], kFormats[i], frame.at(kSlots[i]), 0x08CF611Cu});
        }
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (mode == 0u && selector == 0xFFFFu) tail_call(ctx, 0x08B28DC4u, {0x08CF61B0u});
}

} // namespace
} // namespace new_batch_main_701
} // namespace gt::game

#define NEW701(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_701::name, gt::ReturnKind::kind)
NEW701(0x08A0F5D4u, func_08A0F5D4, Word);
