// New batch 21: functions the extra seeds made emittable, written as structured C from `tools.disasm`. They are container
// teardowns, stream/output helpers, matrix builders and small game-state setters; each body follows the original's order
// (a delay slot runs before its branch or call), keeps v0 as the asm leaves it on every path, and puts the callee-saved
// registers back. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_21_p51 {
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

// The callee-saved general registers: the originals save and restore them, the bodies set them because callees may read
// them (the harness compares them at return).
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[10];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[28];
        saved[9] = c.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[28] = saved[8];
        ctx.gpr[30] = saved[9];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;
};

// $f20 is callee-saved too, and one of these builders keeps 1.0f in it across its calls.
struct SavedFloat20 {
    AllegrexContext &ctx;
    float saved;
    explicit SavedFloat20(AllegrexContext &c) : ctx(c), saved(c.fpr[20]) {}
    ~SavedFloat20() { ctx.fpr[20] = saved; }
    SavedFloat20(const SavedFloat20 &) = delete;
    SavedFloat20 &operator=(const SavedFloat20 &) = delete;
};

// $f20-$f25, which the sampling routine keeps across its virtual calls.
struct SavedFloats {
    AllegrexContext &ctx;
    float saved[6];
    explicit SavedFloats(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 6u; ++i) saved[i] = c.fpr[20u + i];
    }
    ~SavedFloats() {
        for (unsigned i = 0u; i < 6u; ++i) ctx.fpr[20u + i] = saved[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;
};

// A stack pointer the body lowers itself (`subu sp, sp, v0`, an alloca the prologue's size does not cover).
struct ScopedStackPointer {
    AllegrexContext &ctx;
    u32 saved;
    explicit ScopedStackPointer(AllegrexContext &c) : ctx(c), saved(c.gpr[29]) {}
    ~ScopedStackPointer() { ctx.gpr[29] = saved; }
    ScopedStackPointer(const ScopedStackPointer &) = delete;
    ScopedStackPointer &operator=(const ScopedStackPointer &) = delete;
};

// --- 08BC1CB4: a container teardown that searches a list for the entry whose key matches the one in *a1, unlinks it,
// releases the sub-list it owns, then releases the container itself.

// --- 08C72194: an ostream-style `put`: the sentry is built into the frame, a non-zero flag means the character goes
// through the stream buffer (stored when there is room, else written by the buffer's virtual), and unitbuf streams are
// flushed. Returns `this` on every path.

// --- 0883F508: reserves `count` entries (a non-positive count is measured first), fills two alloca arrays through
// 0x089304D0, then for each entry builds a temporary at the frame base, assigns it to the container's element and
// releases it. Returns `this`.

// --- 0889B0B0: builds an orthonormal basis: the first axis is (a2 - a1) normalized into this[0..2], the second is
// (a3 - a1) kept at the frame, the third is their cross product into this[0x20..0x28] (0x088996D8) normalized, then
// this[0x10..0x18] = cross(third, first); the translation is a1 and w = 1.0f.

// --- 08AE22E8: clamps two range bounds to +/-0x1000 for sound category `index` (< 0x20), stores them when they changed,
// then walks the category's active objects and notifies each one (0x08ADDF88). Returns the last value the asm leaves
// in v0.

// --- 088B4178: copies a guest text stream into this's buffer (up to this->length bytes, counting only non-negative
// characters in this->count at +0x10), then moves the collected bit mask into the member at +8 when its length differs.

// --- 0898310C / 0898325C: a destructor: stores two vtable words, releases the members at 0x1F8, 0x1F4 and the object at


// --- 08B20330: initializes a state block: four words at +0xC..+0x18 to zero, two 0x100-byte tables copied in at +0x10
// and +0x114, the 0x20-byte table at +0x214 (then zeroed), and the fields at +0x234..+0x24C. Returns 5.

// --- 08B3265C: starts a subsystem: asks 0x08B321C8 whether it is available, opens 0x08D69110, then copies this's 9-byte
// descriptor at +0xC into a local, allocates a 0x2C00-byte pool (0x08C7AF18) and registers this with 0x08C7AED0.
// Returns 1 on success, 0 otherwise.

// --- 08B57968: a graphics-library command dispatcher on (a1 - 6) with five cases; each forwards to a library helper and
// returns, except the value case, which sets the per-slot flag byte and raises the library's flush bit.

// --- 08BBEA18: walks the intrusive list starting at this and releases every node that is not marked busy and whose
// holder is empty: destroys its sub-list (0x08BBD1B8 + the virtual at +4), drops the reference at +0x10 (atomic
// decrement, virtual at +0xC at zero) and frees the block at +8 (0x08B60804 / 0x08B93554), then frees the node itself.

// --- 0880B184: fills a text table: four words at +0xC..+0x18, three entries built from the strings at 0x08C98400,
// 0x08C98408 and 0x08C98410 through 0x08A69B3C/0x08969160/0x08A7BFD0, each released afterwards, then the ready byte.

// --- 0896275C: releases the two reference-counted members at +0 and +8 (each with the sub-object at +0x6C / +0x40 and a
// pair of counters at +4 / +8 whose last release runs the virtual at +8 / +0xC); the last release is a tail call.

// --- 08ADD8D8: looks `name` (a1) up in the table behind a0 (guarding a negative a0 and an empty a1), optionally
// switching to the entry's alternative text when the first match is not usable; writes the found text to *a2.

// --- 08B666E8: resolves a 64-bit key (a0, a1) through 0x08B67E04 and the global at 0x08C96698; on the slow path it fills
// a request record on the frame, runs 0x08B6E524 and returns the pair it produced. Returns (v0, v1).

// --- 08B78850: copies a0 into a0 (a0 = destination, a1 = block size, a2 = count, a3 = source cursor) block by block,
// refilling the cursor through 0x08B7B0CC while there is room, and returns the number of whole blocks left over.

// --- 08B93734: registers this object's type once: builds the two shared descriptors at 0x08D750F0 and 0x08D75060 when
// they are not built yet, then tail-calls 0x08B93430 with the object, its type id and the descriptor. Returns 0 for a
// null object.

// --- 08BAAD9C: copies `count` (from (a0+4 - a2)/4 with the 0x2FA0BE83 magic) records of 0xAC bytes from a1 to a2 with the
// last word handled separately, then advances the cursor through 0x08BAAD78. Returns the original a1.

// --- 08BAF270: a reference-counted virtual call: keeps the member at +0x2C alive, invokes the function at this+0x30


// --- 08BC0DFC: assigns the reference in a1 to the member at +0x28/+0x2C (incrementing it and releasing the previous
// one); a null a1 releases the current reference.

// --- 08C2EB94: sifts the value at sp+0x10 down the heap a0 between a1 and a2 using the comparator object at t0, moving
// the larger child up (0x08A5BAD8), then builds the value at the frame and inserts it (0x08C2EA68).

// --- 08847B38: builds a 16-bit id table from the objects in the collection at a1, packs the source list through
// 0x08847008 and 0x08846E50 and hands both to 0x088D4D48.

// --- 088BC0C4: finds the point on the object at a0 nearest to (a2, f12) by sampling the virtual at vtable[0x1C]/[8] with
// a growing parameter (0.5 per step, up to 10), stores it to a3 and reports the remaining distance to 0x08B4A430.

// --- 0890FAD0: applies a track segment's state: reads the segment's id (virtual at +0x24), resets the state bytes when
// it changed, asks the segment for its kind (+0x60) and sets the default scale/lengths, then hands the two frame vectors
// to the engine calls (0x08AB8A28 / 0x08AB8930 / 0x08AB8A04 / 0x08AB897C).

// --- 08939DB8: copies one element of the collection behind a0 into the output at a2, picking the strategy from the
// element's type tag at descriptor+8: the 0x0893A61C/0x0893A4AC pair for tag 1 (with the value at +0x18 as the size),
// the 0x08938EF0 value for tag 2, and a plain 0x08B79A88 copy otherwise. Returns the size copied.

// --- 08A7481C: formats a label for `self` from the object at a1 (0x08A5D454) plus the shared strings at 0x08CB0C40,
// 0x08CB0C50, 0x08CB0C54 and 0x08CB0C5C, and stores the result through 0x08B88F44. Returns `self`.

// --- 08A95220: combines the two objects at *a3 and in the frame (0x08A951B8) and swaps their state through the virtuals
// --- 08AF56D8: copies the 16-byte vector at a1 into a0 and dispatches on a3 (0..5) to one of six transform helpers with
// the vector at a2 (0x08B4C030/0x08B4BF18/0x08B4BE00 for case 0, then a tail call for the others).

// --- 08B819B4: grows the bitset at a0 to hold a2 bits, shifts the words of the bitset at a1 in by (a2 & 31) and stores
// the result through 0x08B82318. Returns the new bitset.

// --- 08BDE70C: copies the array of 0x1C-byte records from a0 to a2 (each record is a word plus two vector members at +4
// and +0x10, rebuilt through 0x08B35DA0 + 0x08BDD8D8 / 0x08BDD910). Returns the advanced destination.

// --- 08885CEC: a destructor: releases the two objects at +0x190 and +0x194 through their virtual at +0x2C, runs
// 0x08884B98, frees the blocks behind +0x188 and +0x184, drops the reference at +0x6C and finally destroys the
// sub-object at +0x50 (vtable 0x08CC1798, 0x08AF86DC).

// --- 08B948FC family: a tree lookup of the key object in *a1 through the comparison helper 0x08B36170 on the key bytes at

// --- 08929ADC: the one-time registration of the shared objects at 0x08CF28D0..0x08CF28F0 (mode 1 registers, mode 0
// releases); each step is a constructor/destructor pair from the same family. Returns nothing observable.

// --- 08A3EC10: copies the 0xED-byte state of the object at this+0x14 (read through its virtual at vtable+8 into the
// frame) into this+0x18; with no such object it clears the destination through 0x08B215B8.

// --- 08ABD44C: walks the list at this+0x20 while the word at +0xC is set, accumulating a 3x3 transform into the 0x20
// bytes at sp+0x24 and applying it (0x08B79A88 / 0x08B24A60 / 0x08B3457C / 0x08B24A8C), then runs the deferred
// callbacks stored at sp+0 and releases the scratch object at sp+8.

// FUNCTIONS

// at vtable+0xD8 / +0xDC / +0xE0, then assigns the temporary to a1 and releases it.
void func_08A95220(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 other = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[22] = destination;
    ctx.gpr[20] = other;
    ctx.gpr[18] = self;
    const u32 own = call_indirect(rt, ctx, word(rt, word(rt, self) + 0xD8u), {self});
    ctx.gpr[19] = own;
    const u32 object = word(rt, other);
    ctx.gpr[16] = object;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB211Cu});
    const u32 object_size = call_indirect(rt, ctx, word(rt, word(rt, object) + 0xD8u), {object});
    // The delay slot of `jal 0x08A951B8` copies v0 (object_size) into s5 before the call; the helper's result is
    // never read, so the value passed on below is object_size.
    ctx.gpr[21] = object_size;
    call(rt, ctx, 0x08A951B8u, {frame.at(0u), own + object_size, ctx.gpr[6], other});
    const u32 temporary = word(rt, frame.at(0u));
    ctx.gpr[17] = temporary;
    if (temporary == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2180u, own + object_size, ctx.gpr[6], other});
    const u32 holder = word(rt, temporary);
    const u32 vtable = word(rt, self);
    const u32 swap = word(rt, holder + 0xE0u);
    ctx.gpr[16] = swap;
    const u32 value = call_indirect(rt, ctx, word(rt, vtable + 0xDCu), {self, 0u});
    call_indirect(rt, ctx, swap, {temporary, 0u, value, own});
    const u32 again = word(rt, frame.at(0u));
    ctx.gpr[17] = again;
    if (again == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2180u, 0u, value, own});
    const u32 source = word(rt, word(rt, again) + 0xE0u);
    ctx.gpr[18] = source;
    const u32 target = word(rt, other);
    ctx.gpr[16] = target;
    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB211Cu, 0u, value, own});
    const u32 value2 = call_indirect(rt, ctx, word(rt, word(rt, target) + 0xDCu), {target, 0u, value, own});
    call_indirect(rt, ctx, source, {again, own, value2, object_size});
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u)), value2, object_size});
    const GuestResult released = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0u), word(rt, frame.at(0u)), value2, object_size}, {});
    ctx.gpr[2] = released.v0;
    ctx.gpr[3] = released.v1;
    ctx.fpr[0] = released.f0;
}

} // namespace
} // namespace new_batch_21_p51
} // namespace gt::game

#define NEW21(address, name, kind) GT_DECOMP(address, gt::game::new_batch_21_p51::name, gt::ReturnKind::kind)
NEW21(0x08A95220u, func_08A95220, Word);
