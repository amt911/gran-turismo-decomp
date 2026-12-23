// Main-session batch 931: functions that skipped twice ("too hard") or mismatched in an earlier draft. Every body below was
// re-read against `tools.disasm` (relocations applied, branches resolved). Delay slots are read as "before the branch / call";
// `v0` is left as the asm leaves it on every exit path (a `lw v1, ...` never overwrites it, an `addu a0, ...` in a delay slot
// does not change it); callee-saved registers are not touched at all, so they keep the caller's values exactly as the original's
// save/restore pair does. Guest memory goes through word()/put()/rt.memory(), guest calls through call()/call_indirect() with every
// argument register the callee reads, and a `j target` after the frame pop ends in tail_call(). No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_931 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// A guest call with float arguments (f12, f13, ...): afterwards v0 / v1 / f0 are the callee's, as after the `jal`.
GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The value `lui` leaves for an address built by a relocated lui/lo pair: the high half, rounded up when the low half is negative.
inline constexpr u32 lui_of(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }

// The VFPU scalar numbers the helpers take (S<m><c><r> = m * 4 + c + r * 0x20); 0x08B56270 reads f12..f14 into S000..S002.
constexpr u32 kScalarS000 = 0x00u, kScalarS001 = 0x20u, kScalarS002 = 0x40u;

// --- 0x08ACB548: hands a value to a member, resets a counter and flags a byte, then finishes on the member -----------------

// --- 0x08AD2108: rotates two bytes of every entry of a 124-byte-strided chain hanging off +0x2A4 -------------------------
// The entry index is the signed half at +0x2AA; the loop head checks the entry pointer (not the index), and the `bltz`/`bgez`
// delays leave v0 = index << 7 (first) and v0 = next << 2 (inside) — the value v0 has on both ways out.

// --- 0x08AEC1A4: tears down the sound state block when it is up -----------------------------------------------------------

// --- 0x08B32460: resets a handle field, drains a queued value -------------------------------------------------------------

// --- 0x08B3252C: shuts down three subsystems when the flag byte is set ----------------------------------------------------
// The flag is read through the relocated `lui` base of 0x08D6916C (lo = -0x3394 rounds the high half up); that base is v0
// on the early exit.

// --- 0x08BC1170 and 0x08BC1240: moves a reference from one slot to another through a virtual -------------------------------
// a0 = unused object, a1 = destination slot, a2 = holder of the source slot. The source is opened with the virtual at +0xC
// (a1 = 0), the value moved into the destination, and the object the destination held is released through its virtual at +4.
void move_reference(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 source = word(rt, ctx.gpr[6]);
    ctx.gpr[4] = source;
    ctx.gpr[5] = 0u;  // the `beqz` delay
    u32 value = 0u;
    if (source != 0u) {
        call_indirect(rt, ctx, word(rt, word(rt, source) + 0xCu), {source});
        value = ctx.gpr[2];
        ctx.gpr[5] = value;
    }
    const u32 previous = word(rt, destination);
    put(rt, destination, value);
    ctx.gpr[2] = previous;
    if (previous == 0u) return;
    ctx.gpr[4] = previous;
    tail_call(ctx, word(rt, word(rt, previous) + 4u), {previous});
}

// --- 0x08C4B0D0: copies 0x70-byte blocks in 16-byte chunks; a null destination skips the copy, not the step ----------------
u32 copy_blocks_in_chunks(Runtime &rt, u32 source, u32 limit, u32 destination) {
    if (source == limit) return destination;
    u32 source_cursor = source;
    u32 destination_cursor = destination;
    for (;;) {
        if (destination_cursor != 0u) {
            u32 chunk[4];
            for (u32 offset = 0u; offset < 0x70u; offset += 0x10u) {
                for (u32 i = 0u; i < 4u; ++i) chunk[i] = word(rt, source_cursor + offset + 4u * i);
                for (u32 i = 0u; i < 4u; ++i) put(rt, destination_cursor + offset + 4u * i, chunk[i]);
            }
        }
        source_cursor += 0x70u;
        destination_cursor += 0x70u;
        if (source_cursor == limit) return destination_cursor;
    }
}

// --- 0x08879FC8: looks a component up by name and frees it, then finishes with the object and the argument ----------------

// --- 0x0887E908: a base-class initialiser, a released reference at +0x70, then the object's teardown ---------------------

// --- 0x088E6A9C: stores two words in the object a member lookup returns, then finishes on the member ---------------------

// --- 0x088E6F94: the same lookup, returning the signed halfword at +0x1C of what it found (0 when nothing) ---------------

// --- 0x089BF71C: a member's virtual, between two locks of the block at +0x2B0 --------------------------------------------

// --- 0x089E63F0: three calls on a temporary, then two state words -------------------------------------------------------

// --- 0x08A1D6B8: releases the reference at +0x14 through its virtual, resets the base, then frees -------------------------

// --- 0x08A39B70: locks a block, clears three members of the object the accessor answers ----------------------------------

// --- 0x08AAC738: stores a virtual's byte answer at the entry a property bag holds -----------------------------------------
// a1 = the bag (its word +0x1C, or +0x18 and then +0xC, is the target; v0 keeps the first read), a2 = holder whose object's
// virtual at +0x30 is asked.

// --- 0x08AAD510: tears down 26 sub-objects of a block at +0x68 ------------------------------------------------------------

// --- 0x08AC77B0: clears a flag when a float member is zero, then drops the held block at +0x56C ---------------------------

// --- 0x08ACE96C: builds a rendering object and keeps it at +0xE4 ----------------------------------------------------------

// --- 0x08B0D510 and 0x08B0D790: sums (a virtual's 64-bit size >> 10) over a linked list -----------------------------------
// The virtual answers in v0:v1 (a 64-bit byte count); the page count is (value + 0x3FF) >> 10 plus the carry into bit 22.
u32 sum_pages_of_list(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, 0x08D7734Cu);
    u32 total = 0u;
    while (node != 0u) {
        const u32 object = word(rt, node + 4u);
        ctx.gpr[3] = word(rt, object);  // v1 = the class, the high word when the callee sets none
        const u32 size = call_indirect(rt, ctx, word(rt, ctx.gpr[3] + slot), {object});
        const u32 high = ctx.gpr[3];
        const u32 rounded = size + 0x3FFu;
        const u32 carry = rounded < size ? 1u : 0u;
        node = word(rt, node);
        total += ((carry + high) << 22) | (rounded >> 10);
    }
    return total;
}

// --- 0x08B10CC4 and 0x08B11434: locks two blocks, copies one member pair across, then the same teardown (0x58 vs 0x4C) -----
void relink_members(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B34888u, {self + 0x14u});
    call(rt, ctx, 0x08B34888u, {other + 4u});
    call(rt, ctx, 0x08B1FCD4u, {self + offset, other + 0x3Cu});
    put(rt, other + 0xA4u, 0u);  // the `jal`'s delay slot
    call(rt, ctx, 0x08B34B24u, {other + 4u});
    tail_call(ctx, 0x08B34B24u, {self + 0x14u});
}

// --- 0x08B40080: three handler registrations on the object held at +0xB0, the last one as a tail call ---------------------

// --- 0x08B56270: scales the three columns of a 3x4 matrix by three floats and sets its dirty words ------------------------
// S000..S002 = f12..f14; C020 (matrix + 0) by S000, C030 (+0x10) by S001, C010 (+0x20) by S002, all stored back.

// --- 0x0886F268: two base-class initialisers, a released reference at +0x70, then the teardown ----------------------------

// --- 0x088741E4: releases the reference at +0xC, then the second vtable word and the teardown -----------------------------
void func_088741E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 reference = word(rt, self + 0x0Cu);
    put(rt, self, 0x08CBFA98u);  // the `jal`'s delay slot
    call(rt, ctx, 0x088740A8u, {reference});
    const u32 held = word(rt, self + 0x10u);
    if (held != 0u) {
        ctx.gpr[4] = held;
        call_indirect(rt, ctx, word(rt, word(rt, held)), {held, word(rt, self + 0x0Cu)});
        put(rt, self + 0x10u, 0u);
        put(rt, self + 0x0Cu, 0u);
    }
    put(rt, self, 0x08CBF428u);
    tail_call(ctx, 0x08B64654u, {self});
}

// --- 0x0887F9E0: passes a float on to four members, the last one as a tail call ------------------------------------------

// --- 0x088A24D0: swaps the placeholders of two slots through a table at +0xC ---------------------------------------------

} // namespace
} // namespace new_batch_main_931
} // namespace gt::game

#define NEW931(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_931::name, gt::ReturnKind::kind)
NEW931(0x088741E4u, func_088741E4, Word);
