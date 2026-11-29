// New batch, main session 555: seventeen first-pass drafts (340-348 bytes each) that were never verified because the gate could
// not run them with useful inputs. Structured C written by hand from `tools.disasm`, v0 left as the original leaves it on every
// path (including the jump-table address the switch in 0x08AF56D8 keeps in v0, and the two different leftovers of 0x08A3EC10's
// two memcpy shapes), every argument register a callee reads passed explicitly, and signed/unsigned shifts and compares exactly
// as the asm. No names: none of them has evidence.
//
// Shapes (config/synth_shapes.txt): the container/object the asm dereferences is declared; fields the asm loads and dereferences
// are `ptr`, the small discriminators it compares are `int` ranges. Two entries are worth reading:
//  * 0x08929ADC takes only enums (a0 = 1/0, a1 = 0xFFFF) and touches only globals, so it has no shape.
//  * 0x08BAAD9C's record count is `(word(a0+4) - a2) >> 2` times the constant 0x2FA0BE83 taken from the LOW word of the
//    multiply (mult + mflo, not mfhi): a scrambled bound, reproduced as the asm computes it, not a division by 0xAC.
//  * 0x08A95220's two `lw $s1, 0x0($sp)` (0x08A95294 / 0x08A952DC) are the smart-pointer reloads of tools.sp_loads, not register
//    restores: they are the `word(rt, frame.at(0))` reads below.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_555 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
         std::initializer_list<float> floats = {}) {
    return call_full(rt, ctx, target, arguments, floats).v0;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// MIPS `wsbh`: swap the bytes inside each halfword.
u32 swap_bytes_in_half(u32 value) { return ((value & 0x00FF00FFu) << 8u) | ((value & 0xFF00FF00u) >> 8u); }

// s0-s7, fp and ra are callee-saved: the asm saves all of them and the callees can read the values it leaves, so the rewrite
// sets them and gives the caller's back at the end.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// f20-f31, the float half of the callee-saved set (0x088BC0C4 keeps f20-f25 live).
class SavedFloats {
public:
    explicit SavedFloats(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 12u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFloats() {
        for (unsigned i = 0u; i < 12u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[12];
};

// The byte-wise state copies of 0x08A3EC10: the original has an aligned and an unaligned shape that write the same bytes.
void copy_bytes(Runtime &rt, u32 destination, u32 from, u32 count) {
    for (u32 i = 0u; i < count; ++i) put_byte(rt, destination + i, byte_at(rt, from + i));
}

// --- 0x08BAAD9C (340 bytes): copies `records` blocks of 0xAC bytes from a2 to a1 (the first 0xA4 bytes and the word at +0xA8;
// the word at +0xA4 is skipped), then hands the advanced cursor and the container's end word to 0x08BAAD78 with sp as a third
// argument, shrinks the container's size by (a2 - a1) rounded down to 4 and returns the destination a1.
// The record count is `((word(a0+4) - a2) >> 2)` times 0x2FA0BE83 taken from the LOW word of the multiply (`mult` + `mflo`).

// --- 0x08BAF270 / 0x08BC0190 / 0x08BCFFF8 (340 bytes, identical bodies): keeps the reference at +0x2C alive, invokes the
// function at +0x30 (or, when the selector at +0x34 is odd, the table entry it picks through +0x28) with the key at +0x28,
// drops the object at +8 when the state object's +0xA8 and the object's own bytes +0xD / +0xE all say so, then releases the
// reference (the last release is a tail call).
void release_with_virtual_call(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 state = ctx.gpr[5];
    u32 reference;
    u32 tail_target = 0u;
    bool tailed = false;
    {
        SavedRegisters saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[18] = state;  // s2
        reference = word(rt, self + 0x2Cu);
        ctx.gpr[17] = reference;  // s1
        if (reference != 0u) put(rt, reference + 4u, word(rt, reference + 4u) + 1u);  // the asm's ll/sc pair
        ctx.gpr[16] = self;  // s0
        const u32 selector = word(rt, self + 0x34u);
        ctx.gpr[2] = 1u;
        put_byte(rt, self + 0xCu, 1u);
        const u32 key = word(rt, self + 0x28u);
        put_byte(rt, self + 0xEu, 0u);
        const u32 entry = key + static_cast<u32>(static_cast<s32>(selector) >> 1);
        u32 target;
        if ((selector & 1u) == 0u) {
            target = word(rt, self + 0x30u);
        } else {
            target = word(rt, word(rt, entry) + word(rt, self + 0x30u));
        }
        call_indirect(rt, ctx, target, {entry, selector});
        u32 v0 = word(rt, state + 0xA8u);
        if (v0 != 0u) {
            v0 = byte_at(rt, self + 0xEu);
        } else {
            v0 = byte_at(rt, self + 0xDu);
            if (v0 == 0u) v0 = byte_at(rt, self + 0xEu);
        }
        ctx.gpr[2] = v0;
        if (v0 == 0u) {
            const u32 object = word(rt, self + 8u);
            call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object, 0u});
            ctx.gpr[2] = call(rt, ctx, 0x08AC05F4u, {self});
            put(rt, self + 8u, 0u);
        }
        if (reference != 0u) {
            const u32 old = word(rt, reference + 4u);
            put(rt, reference + 4u, old - 1u);
            ctx.gpr[2] = 1u;
            if (old == 1u) {
                call_indirect(rt, ctx, word(rt, word(rt, reference) + 8u), {reference});
                const u32 old2 = word(rt, reference + 8u);
                put(rt, reference + 8u, old2 - 1u);
                ctx.gpr[2] = 1u;
                if (old2 == 1u) {
                    ctx.gpr[2] = word(rt, reference);
                    tail_target = word(rt, word(rt, reference) + 0xCu);
                    tailed = true;
                }
            }
        }
    }
    if (tailed) tail_call(ctx, tail_target, {reference});
}


// --- 0x08BC0DFC (340 bytes): assigns the reference in a1 to the member at +0x28 / +0x2C, incrementing the new one and
// releasing the previous one; a null a1 releases the current reference instead (the last release is a tail call).

// --- 0x08C2EB94 (340 bytes): sifts the value at sp+0x10 down the binary heap a0 between a1 and a2 using the comparator object
// at t0 (its slot +8 picks the larger child, 0x08A5BAD8 moves it up), then builds the frame value through 0x08A76ABC and
// inserts it with 0x08C2EA68 (t0 kept in its fifth argument), and releases it.

// --- 0x08847B38 (340 bytes): builds a 16-bit id table on the stack from the collection the constructor 0x08A98674 fills at
// fp+4 (each element's virtual +0x3C, byte-swapped inside halfwords), packs the source list through 0x08847008 / 0x08846E50
// and hands both to 0x088D4D48. Returns nothing meaningful (v0 is the last release's).

// --- 0x088BC0C4 (340 bytes): finds the point on the curve at vtable+0x1C nearest to (a2, f12) by sampling its slot +8 with a
// parameter that grows by 0.5 (at most 10 samples, stopping when 0.04 <= the squared move), stores the best sample to a3 and
// reports the remaining distance through 0x08B4A430 (-dx in f12).

// --- 0x08939DB8 (340 bytes): copies one element of the collection behind a0 into the output at a2, picking the strategy from
// the descriptor's type at +8 and tag at +0xC: tag 1 uses the 0x0893A61C / 0x0893A4AC pair with the size at +0x18, type 2 the
// 0x08938EF0 value, anything else a plain 0x08B79A88 copy of the descriptor's +0x18 bytes. Returns the size.

// --- 0x08A7481C (340 bytes): formats `self` from the object at a1 through the builder at sp+8 (0x08AAB5DC / 0x08AABA8C /
// 0x08AAB710) with the shared strings at 0x08CB0C40, 0x08CB0C50, 0x08CB0C54 and 0x08CB0C5C, stores the result through
// 0x08B88F44 and releases the two temporary strings. Returns `self`.

// --- 0x08A95220 (340 bytes): combines the object at *a3 with this (each object's size from its slot +0xD8) through 0x08A951B8,
// then swaps the two states through the slot +0xE0 of each temporary with the values from slot +0xDC; finally assigns the
// temporary to a1 and releases it.

// --- 0x08AF56D8 (340 bytes): copies the 16-byte vector at a1 into a0 and dispatches on a3 (0..5, 1 when it fits in v0) to one
// of six transform helpers, each a tail call with the vector's components in f12-f14 (case 0 first runs two other helpers and
// then jumps with only f12). The jump table leaves the case's own address in v0, so it is set before each tail call.

// --- 0x08B819B4 (340 bytes): grows the bitset behind a0 to hold a2 bits (the pool size doubling in a1's +8 with the extra
// count at +4), shifts the words of the source bitset at a1 in by (a2 & 31) with a carry word, stores the new count through
// 0x08B82318 and returns the new bitset.

// --- 0x08BDE70C (340 bytes): copies the array of 0x1C-byte records from a0 up to a1 into a2, rebuilding each record's two
// 16-bit vectors at +4 and +0x10 through 0x08B35DA0 and 0x08BDD8D8 / 0x08BDD910 (the capacity word at +0xC / +0x18 is the
// begin plus twice the element count, the end word at +8 / +0x14 is the copy's result). Returns the advanced destination.

// --- 0x08885CEC (348 bytes): a destructor: releases the two objects at +0x190 and +0x194 through their slot +0x2C, runs
// 0x08884B98, frees the strings behind +0x188 and +0x184 (0x08B60804 / 0x08B93554), drops the reference at +0x6C and finally
// destroys the sub-object at +0x50 (vtable 0x08CC1798, 0x08AF86DC).

// --- 0x08929ADC (348 bytes): the one-time registration (a0 = 1) or release (a0 = 0) of the shared objects at 0x08CF28D0..
// 0x08CF28F0, gated on a1 = 0xFFFF; a0 and a1 are plain enums, everything it touches is a global.

// --- 0x08A3EC10 (348 bytes): copies the 0xED-byte state of the object at this+0x14 (read through its slot +8 into the frame)
// into this+0x18; with no such object it clears the destination through 0x08B215B8. v0 is the byte at the state's +0xEC when
// the destination is word-aligned and the word at +0xE8 when it is not (the two copies the original compiles).

// FUNCTIONS

} // namespace
} // namespace new_batch_main_555
} // namespace gt::game

#define NEW555(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_555::name, gt::ReturnKind::kind)
