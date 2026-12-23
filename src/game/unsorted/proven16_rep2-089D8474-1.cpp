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
namespace new_batch_15_p16 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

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

// --- 0x08AD2108: rotates two bytes of every entry of a 124-byte-strided chain of a table --------------------------------------

// --- 0x08ADC27C: looks an object up by a name, then runs a member while the object still has entries ------------------------

// --- 0x08AEC1A4: tears down the sound state block when it is up ---------------------------------------------------------------

// --- 0x08B2E98C: creates a singleton once (`0x08D690F8` keeps the handle) -----------------------------------------------------

// --- 0x08B32460: resets a handle field, drains a queued value -----------------------------------------------------------------

// --- 0x08B3252C: shuts down three subsystems when the flag byte is set --------------------------------------------------------

// --- 0x08B48CFC: a name string chosen by a state word -------------------------------------------------------------------------

// --- 0x08BAC354 and 0x08C4B0D0: copies 0x70-byte blocks, the second in 16-byte chunks (same shape, different code) ------------


// --- 0x08BAC354: the same copy, 0x20 bytes per step ---------------------------------------------------------------------------

// --- 0x08BC1170 and 0x08BC1240: moves a reference from one slot to another through a virtual ---------------------------------


// --- 0x0881AF30: the index of the first member whose two words are both -1, or 0x1E -----------------------------
// a0 = a base object, a1 ignored: member i sits at base + 0x354 + 8*i and is handed to 0x088A5EE0, which answers in v0/v1.

// --- 0x088390FC and 0x08A1D6B8: releases the reference at +0x14 through its virtual, resets the base, then frees ------------

// --- 0x08879FC8: looks a component up by name and frees it, then finishes with the object and the argument ------------------

// --- 0x0887E908: two base-class initialisers, a released reference at +0x70, then the object's teardown ---------------------

// --- 0x088DD870: how many of the first N entries have a type word of 1 and a field at +0x1FC that is not below -1 -----------

// --- 0x088E6A9C: stores two words in the object a member lookup returns, then finishes on the member ----------------------

// --- 0x088E6F94: the same lookup, returning the signed halfword at +0x1C of what it found (0 when nothing) ------------------

// --- 0x088F1CC0: two vtable words around a released reference at +8 -----------------------------------------------------------

// --- 0x08909928: calls a sink for each of up to three members, the last one as a tail call ---------------------------------

// --- 0x0886F268: two base-class initialisers, a released reference at +0x70, then the teardown --------------------------------

// --- 0x088741E4: releases the reference at +0xC, then the second vtable word and the teardown --------------------------------

// --- 0x088757EC: resolves two names in turn and releases the result ----------------------------------------------------------

// --- 0x0887F9E0: passes a float on to four members, the last one as a tail call ----------------------------------------------

// --- 0x088A24D0: swaps the placeholders of two slots through a table at +0xC -------------------------------------------------

// --- 0x088ECF3C: flags an offset's byte as consumed and clears it -------------------------------------------------------------

// --- 0x088EF034: releases two members, then the tail at +8 ---------------------------------------------------------------------

// --- 0x08947A30: a float member of the display list, by the object's type byte (returns in f0) --------------------------------

// --- 0x089BF71C: a member's virtual, between two locks of the block at +0x2B0 -------------------------------------------------

// --- 0x089E63F0: three calls on a temporary, then two state words ----------------------------------------------------------

// --- 0x08A39B70: locks a block, clears three members of the object the accessor answers --------------------------------------

// --- 0x08A5A28C and 0x08AAC738: stores a virtual's byte answer at the entry a property bag holds -------------------------------

// --- 0x08AAD510: tears down 26 sub-objects of a block at +0x68 ----------------------------------------------------------------

// --- 0x08AC0584: fills a cached id, and answers whether the cached id is nonnegative -----------------------------------------

// --- 0x08AC38AC: releases the block at +0x18C, after a teardown the flag byte at +0x1B4 asks for -------------------------------

// --- 0x08AC77B0: clears a flag when a float member is zero, then drops the held block at +0x56C --------------------------------

// --- 0x08ACE96C: builds a rendering object and keeps it at +0xE4 ---------------------------------------------------------------

// --- 0x08B0D510 and 0x08B0D790: sums (a virtual's 64-bit size >> 10) over a linked list --------------------------------------

// --- 0x08B10CC4 and 0x08B11434: locks two blocks, copies one member pair across, then the same teardown (0x58 vs 0x4C) --------

// --- 0x08B33688: creates a subsystem once (the handle sits at 0x08D69208) and starts it ---------------------------------------

// --- 0x08B34060: the same for the state at 0x08D69274, plus a registration call -----------------------------------------------

// --- 0x08B40080: three handler registrations on the object held at +0xB0, the last one as a tail call -------------------------

// --- 0x08B56270: scales the three columns of a 3x4 matrix by three floats and sets its dirty words -----------------------------

// --- 0x08C70078: when a virtual's answer differs from the expected one, retries through a flag -------------------------------

// --- 0x08C73368: a setup call, a virtual and a member call, answering a0 ------------------------------------------------------

// --- 0x08927278: calls the virtual at +0x10 of 13 objects in a row, then parks the counter at -1 -------------------------------

// --- 0x089BFB70: tears down a member it may still hold, between two locks of the block at +0x2B0 ------------------------------

// --- 0x089C12F4: hands an argument to the member at +0x230, then lets the held object see +0x22C -------------------------------

// --- 0x089D8474: stores a float at +0x1C of the entry a virtual answers ------------------------------------------------------
void func_089D8474(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    // The saves go to the frame before the object is read, and come back from it after the last store: both reads and that
    // store may alias these slots.
    put(rt, frame.at(0x4u), ctx.gpr[17]);
    ctx.gpr[17] = index;
    put(rt, frame.at(0x0u), ctx.gpr[16]);
    ctx.gpr[16] = self;
    put_float(rt, frame.at(0x10u), ctx.fpr[20]);
    ctx.fpr[20] = ctx.fpr[12];
    put(rt, frame.at(0xCu), ctx.gpr[31]);
    put(rt, frame.at(0x8u), ctx.gpr[18]);
    const u32 vtable = word(rt, self);
    const u32 flag = rt.memory().load8(self + 0x8Cu);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = flag;
    ctx.gpr[18] = word(rt, vtable + 0x1D4u);
    if (flag != 0u) {
        const u32 count = call_indirect(rt, ctx, word(rt, vtable + 0x1C8u), {self, index});
        ctx.gpr[2] = count - ctx.gpr[17];
        ctx.gpr[17] = ctx.gpr[2] - 1u;
    }
    const GuestResult entry = call_guest(rt, ctx, ctx.gpr[18], {ctx.gpr[16], ctx.gpr[17]}, {});
    ctx.gpr[2] = entry.v0;
    ctx.gpr[3] = entry.v1;
    ctx.fpr[0] = entry.f0;
    put_float(rt, entry.v0 + 0x1Cu, ctx.fpr[20]);
    ctx.gpr[31] = word(rt, frame.at(0xCu));
    ctx.gpr[18] = word(rt, frame.at(0x8u));
    ctx.gpr[17] = word(rt, frame.at(0x4u));
    ctx.gpr[16] = word(rt, frame.at(0x0u));
    ctx.fpr[20] = std::bit_cast<float>(word(rt, frame.at(0x10u)));
}

// --- 0x089DA370: whether the entry a virtual answers has a nonzero word at +8 (or, reversed, is empty) --------------------------

// --- 0x08A2B5DC: drains a subsystem into a temporary and clears the flag byte the accessor reports ------------------------------

// --- 0x08A4D508: creates the object kept at 0x08CF68E8 once, then finishes on it with a name -----------------------------------

// --- 0x08A60E5C: resets a list head at +0x18 and links it to itself -----------------------------------------------------------

// --- 0x08A6576C: builds an entry with a type byte of 0xB and two member blocks, the second one as a tail call --------------------

// --- a family of wrappers around the property bag -----------------------------------------------------------------------------

// --- 0x08ABAB9C: links a node into the list at +0x44/+0x48 once, then finishes on the lock at +0x14 ---------------------------

// --- 0x08ACB484 and 0x08ACC640: waits out a flag byte, runs the object's virtual at +0x20, answers its word at +0x90 ---------

// @@APPEND@@

} // namespace
} // namespace new_batch_15_p16
} // namespace gt::game

#define NEW15(address, name, kind) GT_DECOMP(address, gt::game::new_batch_15_p16::name, gt::ReturnKind::kind)
NEW15(0x089D8474u, func_089D8474, Word);
