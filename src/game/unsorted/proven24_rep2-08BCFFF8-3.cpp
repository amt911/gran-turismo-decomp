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
namespace new_batch_21_p24 {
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

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 byte_s(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 half_s(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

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
// 0x1E4, frees the blocks behind 0x1E0, 0x1D4, 0x1BC and 0x120 (each a reference-counted block with a 0xC-byte header,
// released through 0x08B60804 / 0x08B8542C unless it is the shared empty block), then destroys the sub-objects at 0xF0
// and `this`.
void destroy_with_members(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[17] = self;
    const u32 empty = 0x08D74FD0u;
    ctx.gpr[19] = empty;
    put(rt, self, 0x08CCCAB8u);
    put(rt, self + 0x38u, 0x08CCCCF4u);
    call(rt, ctx, 0x08A5B9ECu, {self + 0x1F8u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x1F4u});
    call(rt, ctx, 0x08BEEE28u, {self + 0x1E4u});
    u32 block = word(rt, self + 0x1E0u);
    if (block - 0xCu != empty) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {block - 0xCu, frame.at(3u)});
        }
    }
    put(rt, self + 0xF0u, 0x08CCE158u);
    ctx.gpr[18] = self + 0xF0u;
    call(rt, ctx, 0x08BEEA84u, {word(rt, self + 0x1D4u), word(rt, self + 0x1D8u), frame.at(2u)});
    u32 count = word(rt, self + 0x1DCu) - word(rt, self + 0x1D4u);
    if (word(rt, self + 0x1D4u) != 0u) {
        call(rt, ctx, 0x08A5BC54u, {word(rt, self + 0x1D4u), (count >> 2u) << 2u, 4u});
    }
    call(rt, ctx, 0x08BEEA84u, {word(rt, self + 0x1BCu), word(rt, self + 0x1C0u), frame.at(1u)});
    count = word(rt, self + 0x1C4u) - word(rt, self + 0x1BCu);
    if (word(rt, self + 0x1BCu) != 0u) {
        call(rt, ctx, 0x08A5BC54u, {word(rt, self + 0x1BCu), (count >> 2u) << 2u, 4u});
    }
    block = word(rt, self + 0x120u);
    if (block - 0xCu != empty) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {block - 0xCu, frame.at(0u)});
        }
    }
    call(rt, ctx, 0x0897D548u, {self + 0xF0u});
    call(rt, ctx, 0x0896BC0Cu, {self});
}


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
// (or the table entry it selects through +0x28/+0x34) with the key at +0x28, releases the member at +8 when the state
// says so, then drops the two references (the last release is a tail call).
void release_with_virtual_call(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 state = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[18] = state;
    u32 reference = word(rt, self + 0x2Cu);
    ctx.gpr[17] = reference;
    if (reference != 0u) {
        const u32 counter = reference + 4u;
        put(rt, counter, word(rt, counter) + 1u);
    }
    ctx.gpr[16] = self;
    const u32 selector = word(rt, self + 0x34u);
    ctx.gpr[2] = 1u;
    put_byte(rt, self + 0xCu, 1u);
    const u32 key = word(rt, self + 0x28u);
    put_byte(rt, self + 0xEu, 0u);
    u32 target;
    if ((selector & 1u) == 0u) {
        target = word(rt, self + 0x30u);
    } else {
        const u32 entry = key + static_cast<u32>(static_cast<s32>(selector) >> 1);
        target = word(rt, word(rt, entry) + word(rt, self + 0x30u));
    }
    call_indirect(rt, ctx, target, {key + static_cast<u32>(static_cast<s32>(selector) >> 1)});
    ctx.gpr[2] = word(rt, state + 0xA8u);
    if (ctx.gpr[2] == 0u) ctx.gpr[2] = byte_u(rt, self + 0xDu);
    if (ctx.gpr[2] == 0u) ctx.gpr[2] = byte_u(rt, self + 0xEu);
    if (ctx.gpr[2] == 0u) {
        call_indirect(rt, ctx, word(rt, word(rt, word(rt, self + 8u)) + 0xCu), {word(rt, self + 8u), 0u});
        call(rt, ctx, 0x08AC05F4u, {self});
        put(rt, self + 8u, 0u);
    }
    if (reference == 0u) return;
    {
        const u32 counter = reference + 4u;
        const u32 old = word(rt, counter);
        put(rt, counter, old - 1u);
        ctx.gpr[2] = 1u;
        if (old != 1u) return;
    }
    call_indirect(rt, ctx, word(rt, word(rt, reference) + 8u), {reference});
    {
        const u32 counter = reference + 8u;
        const u32 old = word(rt, counter);
        put(rt, counter, old - 1u);
        ctx.gpr[2] = 1u;
        if (old != 1u) return;
    }
    tail_call(ctx, word(rt, word(rt, reference) + 0xCu), {reference});
}

// --- 08BCFFF8: the release of 08BAF270 with its own v0 chain. Asm: v0 = state+0xA8; when it is non-zero the `bnel` is taken
// and its delay slot loads v0 = byte +0xE, otherwise v0 = byte +0xD and, if that is zero, v0 = byte +0xE. The release call
// (through +8's virtual and 0x08AC05F4) runs only when v0 is zero; v0 is left as the asm leaves it on every path.
// The prologue saves $s2, $s0, $ra and $s1 into its own frame, and every exit reloads $ra, $s2, $s1 and $s0 from there
// (08BD0138 for the plain exits, and the `jr $t9` path, whose $ra load sits in the bne delay slot at 08BD0110). $a1 is
// caller-saved and carries the callee's value into the next call, as the original does.
void func_08BCFFF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 state = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(8u), ctx.gpr[18]);    // sw $s2, 0x8($sp)
    ctx.gpr[18] = state;                   // move $s2, $a1
    put(rt, frame.at(0u), ctx.gpr[16]);    // sw $s0, 0x0($sp)
    put(rt, frame.at(0xCu), ctx.gpr[31]);  // sw $ra, 0xC($sp)
    put(rt, frame.at(4u), ctx.gpr[17]);    // sw $s1, 0x4($sp)
    const u32 reference = word(rt, self + 0x2Cu);
    ctx.gpr[17] = reference;
    ctx.gpr[16] = self;
    if (reference != 0u) {
        const u32 counter = reference + 4u;
        put(rt, counter, word(rt, counter) + 1u);
    }
    const u32 selector = word(rt, self + 0x34u);
    ctx.gpr[5] = selector;
    ctx.gpr[2] = 1u;
    put_byte(rt, self + 0xCu, 1u);
    put_byte(rt, self + 0xEu, 0u);
    const u32 key = word(rt, self + 0x28u);
    ctx.gpr[6] = key;
    const u32 offset = static_cast<u32>(static_cast<s32>(selector) >> 1);
    u32 target;
    if ((selector & 1u) == 0u) {
        target = word(rt, self + 0x30u);  // v0 still holds 1 at the jalr
    } else {
        ctx.gpr[2] = key + offset;  // v0 = $a2 + ($a1 >> 1), the value it has at the jalr
        target = word(rt, word(rt, key + offset) + word(rt, self + 0x30u));
    }
    ctx.gpr[3] = target;
    GuestResult result = call_guest(rt, ctx, target, {key + offset, selector, key}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    ctx.gpr[2] = word(rt, state + 0xA8u);
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[2] = byte_u(rt, self + 0xEu);
    } else {
        ctx.gpr[2] = byte_u(rt, self + 0xDu);
        if (ctx.gpr[2] == 0u) ctx.gpr[2] = byte_u(rt, self + 0xEu);
    }
    if (ctx.gpr[2] == 0u) {
        const u32 object = word(rt, self + 8u);
        ctx.gpr[3] = word(rt, object);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xCu);
        ctx.gpr[5] = 0u;
        result = call_guest(rt, ctx, ctx.gpr[2], {object, 0u}, {});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.fpr[0] = result.f0;
        ctx.gpr[5] = result.a1;
        result = call_guest(rt, ctx, 0x08AC05F4u, {self, ctx.gpr[5]}, {});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.fpr[0] = result.f0;
        ctx.gpr[5] = result.a1;
        put(rt, self + 8u, 0u);
    }
    // 08BD0138: $ra and the saves come back from the frame.
    const auto restore = [&] {
        ctx.gpr[31] = word(rt, frame.at(0xCu));
        ctx.gpr[18] = word(rt, frame.at(8u));
        ctx.gpr[17] = word(rt, frame.at(4u));
        ctx.gpr[16] = word(rt, frame.at(0u));
    };
    if (reference == 0u) {
        restore();
        return;
    }
    // 08BD00C4: $v1 = $s1 + 4 for the decrement, which leaves $v0 = 1 on both of its exits.
    ctx.gpr[3] = reference + 4u;
    {
        const u32 counter = reference + 4u;
        const u32 old = word(rt, counter);
        put(rt, counter, old - 1u);
        ctx.gpr[4] = old;
        ctx.gpr[2] = 1u;
        if (old != 1u) {
            restore();
            return;
        }
    }
    // 08BD00E4: the last reference releases through the virtual at +8, with $a0 = $s1 and $a1 as the callee left it.
    ctx.gpr[3] = word(rt, reference);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 8u);
    ctx.gpr[4] = reference;
    result = call_guest(rt, ctx, ctx.gpr[2], {reference, ctx.gpr[5]}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    ctx.gpr[3] = reference + 8u;
    {
        const u32 counter = reference + 8u;
        const u32 old = word(rt, counter);
        put(rt, counter, old - 1u);
        ctx.gpr[4] = old;
        ctx.gpr[2] = 1u;
        if (old != 1u) {
            restore();
            return;
        }
    }
    // 08BD0114: the `jr $t9` reads the virtual out of $s1 (v0 = that table, a0 = $s1), then $ra and the saves come back
    // from the frame and the virtual at +0xC runs as a tail call.
    const u32 virtual_table = word(rt, reference);
    ctx.gpr[2] = virtual_table;
    ctx.gpr[4] = reference;
    const u32 next = word(rt, virtual_table + 0xCu);
    restore();
    tail_call(ctx, next, {reference, ctx.gpr[5], ctx.gpr[6]});
}

// --- 08BC0DFC: assigns the reference in a1 to the member at +0x28/+0x2C (incrementing it and releasing the previous
// one); a null a1 releases the current reference.

// --- 08C2EB94: sifts the value at sp+0x10 down the heap a0 between a1 and a2 using the comparator object at t0, moving
// the larger child up (0x08A5BAD8), then builds the value at the frame and inserts it (0x08C2EA68).

// --- 08847B38: builds a 16-bit id table from the objects in the collection at a1, packs the source list through
// 0x08847008 and 0x08846E50 and hands both to 0x088D4D48.

// --- 088BC0C4: finds the point on the object at a0 nearest to (a2, f12) by sampling the virtual at vtable[0x1C]/[8] with
// a growing parameter (0.5 per step, up to 10), stores it to a3 and reports the remaining distance to 0x08B4A430.

// A guest call with float arguments ($f12...) whose result may be a float.
GuestResult call_with_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// --- 0890FAD0: applies a track segment's state: reads the segment's id (virtual at +0x24), resets the state bytes when
// it changed, asks the segment for its kind (+0x60) and sets the default scale/lengths, then hands the two frame vectors
// to the engine calls (0x08AB8A28 / 0x08AB8930 / 0x08AB8A04 / 0x08AB897C).

// --- 08939DB8: copies one element of the collection behind a0 into the output at a2, picking the strategy from the
// element's type tag at descriptor+8: the 0x0893A61C/0x0893A4AC pair for tag 1 (with the value at +0x18 as the size),
// the 0x08938EF0 value for tag 2, and a plain 0x08B79A88 copy otherwise. Returns the size copied.

// --- 08A7481C: formats a label for `self` from the object at a1 (0x08A5D454) plus the shared strings at 0x08CB0C40,
// 0x08CB0C50, 0x08CB0C54 and 0x08CB0C5C, and stores the result through 0x08B88F44. Returns `self`.

// --- 08A95220: combines the two objects at *a3 and in the frame (0x08A951B8) and swaps their state through the virtuals
// at vtable+0xD8 / +0xDC / +0xE0, then assigns the temporary to a1 and releases it.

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
// +0x10 (sizes from the object headers at -0xC), returning the node and, in v1, whether the entry was found (0) or the
// tree would need a new node (1). `link` is the family's insertion helper.
void tree_lookup(Runtime &rt, AllegrexContext &ctx, u32 link) {
    const u32 self = ctx.gpr[4];
    const u32 key_holder = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[30] = key_holder;
    ctx.gpr[21] = self;
    u32 node = word(rt, self + 8u);
    u32 anchor = self + 4u;
    bool negative = false;
    bool found = false;
    if (node != 0u) {
        for (;;) {
            ctx.gpr[19] = node;
            const u32 key = word(rt, key_holder);
            const u32 key_size = word(rt, key - 0xCu);
            ctx.gpr[16] = key_size;
            const u32 node_key = word(rt, node + 0x10u);
            const u32 node_size = word(rt, node_key - 0xCu);
            ctx.gpr[17] = node_size;
            const u32 compare = call(rt, ctx, 0x08B36170u,
                                     {key, node_key, node_size < key_size ? node_size : key_size});
            ctx.gpr[16] = compare != 0u ? compare : key_size - node_size;
            negative = (ctx.gpr[16] >> 31u) != 0u;
            ctx.gpr[16] = negative ? 1u : 0u;
            const u32 next = negative ? word(rt, node + 8u) : word(rt, node + 0xCu);
            if (next == 0u) break;
            node = next;
            ctx.gpr[18] = node;
        }
        if (negative) {
            if (anchor == word(rt, self + 0xCu)) {
                found = true;
            } else {
                node = call(rt, ctx, 0x08B5F174u, {anchor});
                ctx.gpr[18] = node;
            }
        } else {
            anchor = node;
            ctx.gpr[20] = anchor;
        }
    } else if (anchor == word(rt, self + 0xCu)) {
        found = true;
    } else {
        node = call(rt, ctx, 0x08B5F174u, {anchor});
        ctx.gpr[18] = node;
    }
    if (!found) {
        const u32 node_key = word(rt, node + 0x10u);
        const u32 key = word(rt, key_holder);
        const u32 node_size = word(rt, node_key - 0xCu);
        const u32 key_size = word(rt, key - 0xCu);
        ctx.gpr[16] = node_size;
        ctx.gpr[17] = key_size;
        const u32 compare = call(rt, ctx, 0x08B36170u,
                                 {node_key, key, key_size < node_size ? key_size : node_size});
        ctx.gpr[16] = compare != 0u ? compare : node_size - key_size;
        if (static_cast<s32>(ctx.gpr[16]) >= 0) {
            ctx.gpr[2] = node;
            ctx.gpr[3] = 0u;
            return;
        }
        ctx.gpr[18] = call(rt, ctx, link, {self, 0u, anchor, key_holder});
        ctx.gpr[2] = ctx.gpr[18];
        ctx.gpr[3] = 1u;
        return;
    }
    ctx.gpr[18] = call(rt, ctx, link, {self, 0u, anchor, key_holder});
    ctx.gpr[2] = ctx.gpr[18];
    ctx.gpr[3] = 1u;
}


// --- 08929ADC: the one-time registration of the shared objects at 0x08CF28D0..0x08CF28F0 (mode 1 registers, mode 0
// releases); each step is a constructor/destructor pair from the same family. Returns nothing observable.

// --- 08A3EC10: copies the 0xED-byte state of the object at this+0x14 (read through its virtual at vtable+8 into the
// frame) into this+0x18; with no such object it clears the destination through 0x08B215B8.

// --- 08ABD44C: walks the list at this+0x20 while the word at +0xC is set, accumulating a 3x3 transform into the 0x20
// bytes at sp+0x24 and applying it (0x08B79A88 / 0x08B24A60 / 0x08B3457C / 0x08B24A8C), then runs the deferred
// callbacks stored at sp+0 and releases the scratch object at sp+8.

// FUNCTIONS

} // namespace
} // namespace new_batch_21_p24
} // namespace gt::game

#define NEW21(address, name, kind) GT_DECOMP(address, gt::game::new_batch_21_p24::name, gt::ReturnKind::kind)
NEW21(0x08BCFFF8u, func_08BCFFF8, Void);
