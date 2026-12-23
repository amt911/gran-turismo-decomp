// Main-session batch 527, draft: 30 small functions (108-116 bytes) written by hand from `tools.disasm`. They were drafted
// before in new_batch_15 (commit 3e7c2118) but never verified — the gate had no useful synthetic inputs for them — and
// this batch adds the input shapes (config/synth_shapes.txt) that let the v2 generator build valid arguments.
// Delay slots are read as "before the branch / call"; the callee-saved registers the original keeps values in are set where
// the asm sets them and put back at the end; `v0` ends as the asm leaves it on every exit path; calls pass every argument
// register the callee reads, and a function that ends with `j target` pops its frame and finishes with tail_call().
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_527 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
// The value a relocated `lui` leaves in its register: the high half of the address it builds.
inline constexpr u32 lui_of(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }
// A guest call with float arguments ($f12, $f13, ... in order).
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
               std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// s0-s7 are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// --- 0x08AD2108: rotates two bytes of every entry of a 124-byte-strided chain of a table ----------------------

// --- 0x08AEC1A4: tears down the sound state block when it is up -----------------------------------------------
// The early exit leaves `v0` = the relocated `lui` base (0x08D41AD0's high half), not a call result.

// --- 0x08B32460: resets a handle field, drains a queued value -------------------------------------------------

// --- 0x08B3252C: shuts down three subsystems when the flag byte is set ----------------------------------------
// On the early exit `v0` is the relocated `lui` base of the flag byte (0x08D70000).

// --- 0x08BC1170 and 0x08BC1240: moves a reference from one slot to another through a virtual -----------------
// (a0 = unused object, a1 = destination slot, a2 = holder of the source slot). The source is opened with the virtual at
// +0xC (a1 = 0), the value moved into the destination, and the object the destination held is released through its
// virtual at +4 as a tail call once the frame is popped.
void move_reference(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[5];
    u32 previous;
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = slot;
        const u32 source = word(rt, ctx.gpr[6]);
        ctx.gpr[4] = source;
        ctx.gpr[5] = 0u;
        u32 value = 0u;
        if (source != 0u) {
            value = call_indirect(rt, ctx, word(rt, word(rt, source) + 0xCu), {source, 0u});
            ctx.gpr[5] = value;
        }
        previous = word(rt, slot);
        put(rt, slot, value);
        ctx.gpr[2] = previous;
        ctx.gpr[4] = previous;
        if (previous == 0u) return;
        ctx.gpr[3] = previous;
    }
    tail_call(ctx, word(rt, word(rt, previous) + 4u), {previous});
}

// --- 0x08C4B0D0: copies consecutive 0x70-byte blocks from a0 up to (not including) a1 into a2 ----------------
// When a2 is zero the copy is skipped but the destination counter still advances; v0 ends at a2 + 0x70 per block.

// --- 0x08879FC8: looks a component up by name and frees it, then finishes with the object and the argument ----

// --- 0x0887E908: base-class initialiser, a released reference at +0x70, then the object's teardown ------------

// --- 0x088E6A9C: stores two words in the object a member lookup returns, then finishes on the member ----------

// --- 0x088E6F94: the same lookup, returning the signed halfword at +0x1C of what it found (0 when nothing) ----

// --- 0x089BF71C: a member's virtual, between two locks of the block at +0x2B0 ---------------------------------

// --- 0x089E63F0: three calls on a temporary, then two state words -------------------------------------------

// --- 0x08A39B70: locks a block, clears three members of the object the accessor answers ----------------------

// --- 0x08AAC738: stores a virtual's byte answer at the entry a property bag holds -----------------------------
// (a1 = the bag: its word +0x1C, or +0x18 and then +0xC, is the target; a2 = holder whose object's virtual at +0x30
// is asked). Same shape as 0x08A5A28C with the slot at 0x30.

// --- 0x08AAD510: tears down 26 sub-objects of a block at +0x68 ------------------------------------------------
void func_08AAD510(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[17] = self;
    call(rt, ctx, 0x08AACE40u, {self, 0u});
    const u32 member = self + 0x68u;
    ctx.gpr[16] = member;
    call(rt, ctx, 0x08B28DC4u, {self + 0x84u});
    call(rt, ctx, 0x08C345A8u, {member, word(rt, member + 8u)});
    if (self == 0u || self == member) return;
    u32 cursor = member - 4u;
    for (u32 remaining = 0x1Au; remaining != 0u; --remaining) {
        call(rt, ctx, 0x08A69D68u, {cursor});
        cursor -= 4u;
    }
}

// --- 0x08AC77B0: clears a flag when a float member is zero, then drops the held block at +0x56C ---------------

// --- 0x08ACE96C: builds a rendering object and keeps it at +0xE4 of a1 ----------------------------------------

// --- 0x08B0D510 and 0x08B0D790: sums (a virtual's 64-bit size >> 10) over a linked list -----------------------
// The virtual answers in v0:v1 (a 64-bit byte count); the page count is its value + 0x3FF split into a carry into v1
// and the low 10 bits shifted right by 10.
u32 sum_pages_of_list(Runtime &rt, AllegrexContext &ctx, u32 member_offset) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, 0x08D7734Cu);
    u32 total = 0u;
    while (node != 0u) {
        const u32 object = word(rt, node + 4u);
        ctx.gpr[3] = word(rt, object);  // v1 = the class, the high word when the callee sets none
        const u32 size = call_indirect(rt, ctx, word(rt, ctx.gpr[3] + member_offset), {object});
        const u32 high = ctx.gpr[3];
        const u32 rounded = size + 0x3FFu;
        const u32 carry = rounded < size ? 1u : 0u;
        node = word(rt, node);
        total += ((carry + high) << 22) | (rounded >> 10);
    }
    return total;
}

// --- 0x08B10CC4 and 0x08B11434: locks two blocks, copies one member pair across, then the same teardown -------
void relink_members(Runtime &rt, AllegrexContext &ctx, u32 member_offset) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[16] = other;
        ctx.gpr[17] = self;
        ctx.gpr[18] = other + 4u;
        ctx.gpr[19] = self + 0x14u;
        call(rt, ctx, 0x08B34888u, {self + 0x14u});
        call(rt, ctx, 0x08B34888u, {other + 4u});
        call(rt, ctx, 0x08B1FCD4u, {self + member_offset, other + 0x3Cu});
        put(rt, other + 0xA4u, 0u);
        call(rt, ctx, 0x08B34B24u, {other + 4u});
    }
    tail_call(ctx, 0x08B34B24u, {self + 0x14u});
}

// --- 0x08B40080: three handler registrations on the object held at +0xB0, the last one as a tail call ----------

// --- 0x0886F268: two base-class initialisers, a released reference at +0x70, then the teardown ----------------
void func_0886F268(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        ctx.gpr[17] = self + 0x70u;
        put(rt, self, 0x08CBF7D8u);
        call(rt, ctx, 0x0886AA0Cu, {self, 5u});
        call(rt, ctx, 0x0886AA0Cu, {self, 2u});
        const u32 link = self + 0x70u;
        const u32 held = word(rt, link + 4u);
        ctx.gpr[2] = held;
        if (held != 0u) {
            call_indirect(rt, ctx, word(rt, word(rt, held)), {held, word(rt, link)});
            put(rt, link + 4u, 0u);
            put(rt, link, 0u);
        }
    }
    tail_call(ctx, 0x0886A858u, {self});
}

// --- 0x088741E4: releases the reference at +0xC, then the second vtable word and the teardown ------------------

// --- 0x0887F9E0: passes a float on to four members, the last one as a tail call --------------------------------

// --- 0x088A24D0: swaps the placeholders of two slots through a table at +0xC -----------------------------------

// --- 0x088ECF3C: flags an offset's byte as consumed and clears it ----------------------------------------------

// --- 0x08927278: calls the virtual at +0x10 of 13 objects in a row, then parks the counter at -1 ---------------

// --- 0x089C12F4: hands an argument to the member at +0x230, then lets the held object see +0x22C ---------------

} // namespace
} // namespace new_batch_main_527
} // namespace gt::game

#define MAIN527(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_527::name, gt::ReturnKind::kind)
MAIN527(0x08AAD510u, func_08AAD510, Word);
MAIN527(0x0886F268u, func_0886F268, Word);
