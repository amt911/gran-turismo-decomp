// New batch 15: small functions written by hand from `tools.disasm` (relocations applied, branches resolved). Delay slots are
// read as "before the branch / call"; the callee-saved registers the original keeps values in are set where the asm sets them
// (a callee may read them) and put back at the end; `v0` ends as the asm leaves it on every exit path. Guest memory goes
// through word()/put()/rt.memory(), calls through call()/call_guest with every argument register the callee gets, and a
// function that ends with `j target` pops its frame and finishes with tail_call(). No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_15_p9 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call whose result the caller reads in both `v0` and `v1`.
GuestResult call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result;
}
// A guest call with float arguments ($f12, $f13, ... in order).
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
               std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
s32 signed_half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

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

// --- 0x08ACB548: hands a value to a member, resets a counter and flags a byte, then finishes on the member ------------------
void func_08ACB548(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 member = self + 0x60u;
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        ctx.gpr[17] = value;
        ctx.gpr[18] = member;
        call_set(rt, ctx, 0x08B34888u, {member});
        call_set(rt, ctx, 0x08ACB484u, {self});
        const u32 vtable = word(rt, self);
        put(rt, self + 0x94u, value);
        put(rt, self + 0x90u, 0u);
        ctx.gpr[3] = vtable;
        call_indirect(rt, ctx, word(rt, vtable + 0x1Cu), {self});
        rt.memory().store8(self + 0x8Cu, 1u);
    }
    tail_call(ctx, 0x08B34B24u, {member});
}

// --- 0x08AD2108: rotates two bytes of every entry of a 124-byte-strided chain of a table --------------------------------------

// --- 0x08ADC27C: looks an object up by a name, then runs a member while the object still has entries ------------------------

// --- 0x08AEC1A4: tears down the sound state block when it is up ---------------------------------------------------------------

// --- 0x08B2E98C: creates a singleton once (`0x08D690F8` keeps the handle) -----------------------------------------------------

// --- 0x08B32460: resets a handle field, drains a queued value -----------------------------------------------------------------

// --- 0x08B3252C: shuts down three subsystems when the flag byte is set --------------------------------------------------------

// --- 0x08B48CFC: a name string chosen by a state word -------------------------------------------------------------------------

// --- 0x08BAC354 and 0x08C4B0D0: copies 0x70-byte blocks, the second in 16-byte chunks (same shape, different code) ------------
u32 copy_blocks_of_0x70_in_16_byte_chunks(Runtime &rt, u32 source, u32 limit, u32 destination) {
    if (source == limit) return destination;
    u32 source_cursor = source;
    u32 destination_cursor = destination;
    for (;;) {
        if (destination_cursor != 0u) {
            for (u32 offset = 0u; offset < 0x70u; offset += 0x10u) {
                u32 chunk[4];
                for (u32 word_index = 0u; word_index < 4u; ++word_index)
                    chunk[word_index] = word(rt, source_cursor + offset + 4u * word_index);
                for (u32 word_index = 0u; word_index < 4u; ++word_index)
                    put(rt, destination_cursor + offset + 4u * word_index, chunk[word_index]);
            }
        }
        source_cursor += 0x70u;
        const bool done = source_cursor == limit;
        destination_cursor += 0x70u;
        if (done) return destination_cursor;
    }
}


// --- 0x08BAC354: the same copy, 0x20 bytes per step ---------------------------------------------------------------------------

// --- 0x08BC1170 and 0x08BC1240: moves a reference from one slot to another through a virtual ---------------------------------
// (a0 = unused object, a1 = destination slot, a2 = holder of the source slot). The source is opened with the virtual at +0xC,
// the value moved into the destination, and the held object the destination had is released through its virtual at +4.
void move_reference(Runtime &rt, AllegrexContext &ctx) {
    u32 previous;
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = ctx.gpr[5];
        const u32 source = word(rt, ctx.gpr[6]);
        ctx.gpr[4] = source;
        ctx.gpr[5] = 0u;  // the `beqz` delay slot
        u32 value = 0u;
        if (source != 0u) {
            value = call_indirect(rt, ctx, word(rt, word(rt, source) + 0xCu), {source});
            ctx.gpr[5] = value;
        }
        previous = word(rt, ctx.gpr[16]);
        put(rt, ctx.gpr[16], value);
        ctx.gpr[2] = previous;
        ctx.gpr[4] = previous;
        if (previous == 0u) return;
        ctx.gpr[3] = previous;
    }
    tail_call(ctx, word(rt, word(rt, previous) + 4u), {previous});
}


// --- 0x0881AF30: the index of the first member whose two words are both -1, or 0x1E -----------------------------
// a0 = a base object, a1 ignored: member i sits at base + 0x354 + 8*i and is handed to 0x088A5EE0, which answers in v0/v1.

// --- 0x088390FC and 0x08A1D6B8: releases the reference at +0x14 through its virtual, resets the base, then frees ------------
void destroy_with_vtable(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        ctx.gpr[17] = self + 0x14u;
        put(rt, self, vtable);
        ctx.gpr[2] = vtable;
        const u32 held = word(rt, self + 0x18u);
        ctx.gpr[2] = held;
        if (held != 0u) {
            call_indirect(rt, ctx, word(rt, word(rt, held)), {held, word(rt, self + 0x14u)});
            put(rt, self + 0x18u, 0u);
            put(rt, self + 0x14u, 0u);
        }
        call_set(rt, ctx, 0x08A780B0u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x1Cu, 4u});
}

// --- 0x08879FC8: looks a component up by name and frees it, then finishes with the object and the argument ------------------

// --- 0x0887E908: two base-class initialisers, a released reference at +0x70, then the object's teardown ---------------------

// --- 0x088DD870: how many of the first N entries have a type word of 1 and a field at +0x1FC that is not below -1 -----------

// --- 0x088E6A9C: stores two words in the object a member lookup returns, then finishes on the member ----------------------

// --- 0x088E6F94: the same lookup, returning the signed halfword at +0x1C of what it found (0 when nothing) ------------------
void func_088E6F94(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = argument;
    ctx.gpr[17] = self;
    u32 result = 0u;
    call_set(rt, ctx, 0x08B344E0u, {word(rt, self) + 0xECu});
    const u32 object = word(rt, self);
    const u32 found = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x50u), {object, argument});
    if (found != 0u) {
        const s32 value = signed_half_at(rt, found + 0x1Cu);
        result = static_cast<u32>(value);
    }
    ctx.gpr[18] = result;
    call_set(rt, ctx, 0x08B3457Cu, {word(rt, self) + 0xECu});
    ctx.gpr[2] = result;
}

// --- 0x088F1CC0: two vtable words around a released reference at +8 -----------------------------------------------------------

// --- 0x08909928: calls a sink for each of up to three members, the last one as a tail call ---------------------------------

// --- 0x0886F268: two base-class initialisers, a released reference at +0x70, then the teardown --------------------------------

// --- 0x088741E4: releases the reference at +0xC, then the second vtable word and the teardown --------------------------------

// --- 0x088757EC: resolves two names in turn and releases the result ----------------------------------------------------------

// --- 0x0887F9E0: passes a float on to four members, the last one as a tail call ----------------------------------------------

// --- 0x088A24D0: swaps the placeholders of two slots through a table at +0xC -------------------------------------------------

// --- 0x088ECF3C: flags an offset's byte as consumed and clears it -------------------------------------------------------------
void func_088ECF3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 target = self + argument;
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[16] = argument;
        ctx.gpr[17] = self;
        ctx.gpr[18] = target;
        ctx.gpr[19] = self + 0x1C8u;
        call_set(rt, ctx, 0x08B344E0u, {self + 0x1C8u});
        if (rt.memory().load8(target + 0x210u) != 0u) {
            call_indirect(rt, ctx, word(rt, word(rt, self) + 0x74u), {self, argument});
            rt.memory().store8(target + 0x210u, 0u);
        }
    }
    tail_call(ctx, 0x08B3457Cu, {self + 0x1C8u});
}

// --- 0x088EF034: releases two members, then the tail at +8 ---------------------------------------------------------------------

// --- 0x08947A30: a float member of the display list, by the object's type byte (returns in f0) --------------------------------

// --- 0x089BF71C: a member's virtual, between two locks of the block at +0x2B0 -------------------------------------------------

// --- 0x089E63F0: three calls on a temporary, then two state words ----------------------------------------------------------

// --- 0x08A39B70: locks a block, clears three members of the object the accessor answers --------------------------------------

// --- 0x08A5A28C and 0x08AAC738: stores a virtual's byte answer at the entry a property bag holds -------------------------------
// (a1 = the bag: its word +0x1C, or +0x18 and then +0xC, is the target; a2 = holder whose object's virtual is asked).
void store_byte_from_virtual(Runtime &rt, AllegrexContext &ctx, u32 member_offset, u32 assert_message) {
    const u32 bag = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[17] = holder;
    u32 target = word(rt, bag + 0x1Cu);
    ctx.gpr[16] = target;
    if (target == 0u) {
        target = word(rt, bag + 0x18u);
        ctx.gpr[16] = target;
        if (target == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {assert_message});
        target = word(rt, target + 0xCu);
        ctx.gpr[16] = target;
    }
    const u32 object = word(rt, holder);
    ctx.gpr[2] = object;
    if (object != 0u) {
        const u32 value = call_indirect(rt, ctx, word(rt, word(rt, object) + member_offset), {object});
        rt.memory().store8(target, static_cast<u8>(value));
    }
}

// --- 0x08AAD510: tears down 26 sub-objects of a block at +0x68 ----------------------------------------------------------------

// --- 0x08AC0584: fills a cached id, and answers whether the cached id is nonnegative -----------------------------------------

// --- 0x08AC38AC: releases the block at +0x18C, after a teardown the flag byte at +0x1B4 asks for -------------------------------

// --- 0x08AC77B0: clears a flag when a float member is zero, then drops the held block at +0x56C --------------------------------

// --- 0x08ACE96C: builds a rendering object and keeps it at +0xE4 ---------------------------------------------------------------

// --- 0x08B0D510 and 0x08B0D790: sums (a virtual's 64-bit size >> 10) over a linked list --------------------------------------
// The virtual answers in v0:v1 (a 64-bit byte count); the page count is its value + 0x3FF shifted right by 10.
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

// --- 0x08B10CC4 and 0x08B11434: locks two blocks, copies one member pair across, then the same teardown (0x58 vs 0x4C) --------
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
        call_set(rt, ctx, 0x08B34888u, {self + 0x14u});
        call_set(rt, ctx, 0x08B34888u, {other + 4u});
        call_set(rt, ctx, 0x08B1FCD4u, {self + member_offset, other + 0x3Cu});
        put(rt, other + 0xA4u, 0u);
        call_set(rt, ctx, 0x08B34B24u, {other + 4u});
    }
    tail_call(ctx, 0x08B34B24u, {self + 0x14u});
}
void func_08B10CC4(Runtime &rt, AllegrexContext &ctx) { relink_members(rt, ctx, 0x58u); }
void func_08B11434(Runtime &rt, AllegrexContext &ctx) { relink_members(rt, ctx, 0x4Cu); }

// --- 0x08B33688: creates a subsystem once (the handle sits at 0x08D69208) and starts it ---------------------------------------

// --- 0x08B34060: the same for the state at 0x08D69274, plus a registration call -----------------------------------------------

// --- 0x08B40080: three handler registrations on the object held at +0xB0, the last one as a tail call -------------------------

// --- 0x08B56270: scales the three columns of a 3x4 matrix by three floats and sets its dirty words -----------------------------

// --- 0x08C70078: when a virtual's answer differs from the expected one, retries through a flag -------------------------------

// --- 0x08C73368: a setup call, a virtual and a member call, answering a0 ------------------------------------------------------

// --- 0x08927278: calls the virtual at +0x10 of 13 objects in a row, then parks the counter at -1 -------------------------------

// --- 0x089BFB70: tears down a member it may still hold, between two locks of the block at +0x2B0 ------------------------------

// --- 0x089C12F4: hands an argument to the member at +0x230, then lets the held object see +0x22C -------------------------------
void func_089C12F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        ctx.gpr[17] = argument;
        ctx.gpr[18] = self + 0x2B0u;
        call_set(rt, ctx, 0x08B344E0u, {self + 0x2B0u});
        call_set(rt, ctx, 0x08B855E0u, {self + 0x230u, argument});
        const u32 member = word(rt, self + 0x264u);
        ctx.gpr[4] = member;
        if (member != 0u) call_indirect(rt, ctx, word(rt, word(rt, member) + 0x1Cu), {member, self + 0x22Cu});
    }
    tail_call(ctx, 0x08B3457Cu, {self + 0x2B0u});
}

// --- 0x089D8474: stores a float at +0x1C of the entry a virtual answers ------------------------------------------------------

// --- 0x089DA370: whether the entry a virtual answers has a nonzero word at +8 (or, reversed, is empty) --------------------------

// --- 0x08A2B5DC: drains a subsystem into a temporary and clears the flag byte the accessor reports ------------------------------

// --- 0x08A4D508: creates the object kept at 0x08CF68E8 once, then finishes on it with a name -----------------------------------

// --- 0x08A60E5C: resets a list head at +0x18 and links it to itself -----------------------------------------------------------

// --- 0x08A6576C: builds an entry with a type byte of 0xB and two member blocks, the second one as a tail call --------------------

// --- a family of wrappers around the property bag -----------------------------------------------------------------------------
// a0 = destination, the holder is a1 (or a2 in the 08A733AC/08A96120/08AB* ones): the holder's object is asked through its
// virtual at `member_offset`, the answer is wrapped into a temporary at sp, applied with 0x08A76ABC, and the temporary
// released. 0x08A76ABC leaves a0 as the answer of the "apply" variant; the "assign" variant starts with `beq a0, sp`, so
// it copies into the caller's reference at a0 when that is not the temporary, and answers what the release returns.
void apply_member_from_holder(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 member_offset, u32 constructor,
                              u32 assert_message) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = self;
    const u32 object = word(rt, holder);
    ctx.gpr[16] = object;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {assert_message});
    const u32 value = call_indirect(rt, ctx, word(rt, word(rt, object) + member_offset), {object});
    call_set(rt, ctx, constructor, {frame.at(0u), value});
    call_set(rt, ctx, 0x08A76ABCu, {self, frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[2] = self;
}
void assign_member_from_holder(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 member_offset, u32 constructor,
                               u32 assert_message) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = self;
    const u32 object = word(rt, holder);
    ctx.gpr[16] = object;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {assert_message});
    const u32 value = call_indirect(rt, ctx, word(rt, word(rt, object) + member_offset), {object});
    call_set(rt, ctx, constructor, {frame.at(0u), value});
    if (self != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// The same "apply" shape, for a virtual that answers in f0 (the temporary's constructor takes $f12).
void apply_float_member_from_holder(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 member_offset, u32 constructor,
                                    u32 assert_message) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = self;
    const u32 object = word(rt, holder);
    ctx.gpr[16] = object;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {assert_message});
    call_indirect(rt, ctx, word(rt, word(rt, object) + member_offset), {object});
    const float value = ctx.fpr[0];
    call_float(rt, ctx, constructor, {frame.at(0u)}, {value});
    call_set(rt, ctx, 0x08A76ABCu, {self, frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[2] = self;
}
void func_08A733AC(Runtime &rt, AllegrexContext &ctx) {
    apply_member_from_holder(rt, ctx, ctx.gpr[6], 0x38u, 0x08A7334Cu, 0x08CB0BA8u);
}
void func_08A96120(Runtime &rt, AllegrexContext &ctx) {
    apply_member_from_holder(rt, ctx, ctx.gpr[6], 0x34u, 0x08A960C0u, 0x08CB21E8u);
}
void func_08AB028C(Runtime &rt, AllegrexContext &ctx) {
    apply_member_from_holder(rt, ctx, ctx.gpr[6], 0x48u, 0x08AB022Cu, 0x08CB3A78u);
}
void func_08AB1A10(Runtime &rt, AllegrexContext &ctx) {
    apply_member_from_holder(rt, ctx, ctx.gpr[6], 0x44u, 0x08AB19B0u, 0x08CB3AF0u);
}

// --- 0x08ABAB9C: links a node into the list at +0x44/+0x48 once, then finishes on the lock at +0x14 ---------------------------

// --- 0x08ACB484 and 0x08ACC640: waits out a flag byte, runs the object's virtual at +0x20, answers its word at +0x90 ---------
void run_while_flag_and_take(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    ctx.gpr[17] = self + 0x60u;
    call_set(rt, ctx, 0x08B34888u, {self + 0x60u});
    while (rt.memory().load8(self + 0x8Du) != 0u) call_set(rt, ctx, 0x08B34B2Cu, {self + 0x60u});
    const u32 vtable = word(rt, self);
    ctx.gpr[2] = vtable;
    call_indirect(rt, ctx, word(rt, vtable + 0x20u), {self});
    const u32 result = word(rt, self + 0x90u);
    ctx.gpr[16] = result;
    call_set(rt, ctx, 0x08B34B24u, {self + 0x60u});
    ctx.gpr[2] = result;
}

// @@APPEND@@

} // namespace
} // namespace new_batch_15_p9
} // namespace gt::game

#define NEW15(address, name, kind) GT_DECOMP(address, gt::game::new_batch_15_p9::name, gt::ReturnKind::kind)
NEW15(0x08ACB548u, func_08ACB548, Word);
NEW15(0x088E6F94u, func_088E6F94, Word);
NEW15(0x088ECF3Cu, func_088ECF3C, Word);
NEW15(0x08B10CC4u, func_08B10CC4, Word);
NEW15(0x08B11434u, func_08B11434, Word);
NEW15(0x089C12F4u, func_089C12F4, Word);
NEW15(0x08A733ACu, func_08A733AC, Word);
NEW15(0x08A96120u, func_08A96120, Word);
NEW15(0x08AB028Cu, func_08AB028C, Word);
NEW15(0x08AB1A10u, func_08AB1A10, Word);
