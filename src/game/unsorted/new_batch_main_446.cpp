// Main-session batch 446: redrafts of functions whose earlier drafts mismatched the gate, plus two nobody drafted.
// Written by hand from `tools/disasm`; every body is structured C (named typed locals, `G[n]` only at the call boundary).
// Skipped: 0x08B75710 and the 0x08C71544 / 0x08C717C8 / 0x08C71A7C family — see the note at the end of the file.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_446 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call. Afterwards v0 / v1 / f0 hold the callee's, as after the original's `jal` (v1 and f0 are compared
// for the DoubleWord / Float return kinds, and a callee that leaves them alone hands back what it was called with).
GuestResult call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// s0-s7 and fp are callee-saved: the body sets them like the original (a callee may read them) and the caller's
// values come back.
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
class SavedFloats {
public:
    SavedFloats(AllegrexContext &ctx, unsigned first, unsigned count) : ctx_(ctx), first_(first), count_(count) {
        for (unsigned i = 0u; i < count_; ++i) saved_[i] = ctx.fpr[first_ + i];
    }
    ~SavedFloats() {
        for (unsigned i = 0u; i < count_; ++i) ctx_.fpr[first_ + i] = saved_[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned first_;
    unsigned count_;
    float saved_[4] = {};
};

// --- a curved value and its scale from a table entry (a0 = this, a1 = an index, a2, a3 = two output floats) --------
// 0x0893B160 looks the entry up (0x08955300), takes the float at table[0x328 + 4 * (byte at +0x10C)] and interpolates the
// words at +0x34..+0x38 of 0x08CF2990 over the edges 0.135 / 0.355, then builds a scale from the entry's |+0x34| (relative
// to 100, squared, times +0x3C) interpolated over +0x44..+0x4C above +0x40 and capped at +0x50. A byte at +0x10C of
// zero stores the word at 0x08CF29D8 into a3 and 0 into a2; that path ends with v0 = the `lui` half 0x08CF0000, every
// other one with v0 = the address the curve table was built into (0x08CF2990). v1 = the entry on both.

// --- a 4x4 rotation matrix built from four axis floats (a0 = this, a1 = the 4 floats) ----------------------------------
// 0x08AD17C4 fills four identical local rows with the caller's four floats, hands each row to 0x08B4A6A0 together with
// its component scaled by -2 (kept in f20), adds 1 to the three diagonal terms, zeroes the three top-right terms and the
// bottom row's first three, and gives that matrix with the record at this + 0x80 + this[0x1C0] * 80 to 0x08B4E994.
// v0 = the word this[0x1C0] << 6 as the last call is made (the callee 0x08B4E994 leaves it alone).

// --- a placement object rebuilt in place (a0 = this) ------------------------------------------------------------------
// 0x08A4037C asks 0x08B85EB8 for the item named 0x08CADA50 (a record at sp + 4, a byte at sp + 1) and calls the virtual
// at word(vptr + 0x108) with (this, the record's address). The block that came back is released (0x08B60804, skipping the
// sentinel 0x08D74FD0; on a non-positive answer 0x08B8542C), a replacement from 0x08A76A94 takes the place of the object
// held at +0x38 (releasing it through 0x08A5B930 first) and eight handlers are registered on it.

// --- an orientation record and its companion vector (a0 = this, a1, a2 = its two callers' arguments) ------------------
// 0x08AD45F4 picks the record this + 0x90 + 16 * byte(this + 0x85), evaluates a cubic ease curve of the record's s16 at
// +4 (over 2*pi*9.07e-5) into this+0x34 and its complement scaled by the record's float at +0xC into this+0x38, builds
// the 4x4 matrix in the local frame with 0x08AD7334 and 0x08AD791C, negates its second column, writes it to this+0x60 and
// this+0x70, clears this+0x40..0x5F, and calls the table entry 0x08C907F8[4 * selection] with (this, a1, a2), keeping that
// entry at this+0x80. The selection is 2 when the record's word +0xC is 1 and byte(this+0x84) keeps it >= 4, else 0.

// --- a record read through a five-argument virtual (a0 = this) ---------------------------------------------------------
// 0x08C76B7C: when the word at +0x10 is below +0x14 it first asks the virtual at word(vptr + 0x34) with (-1) and keeps
// whether it answered (-1 means "no"); the byte at +0x82 then decides whether the read loop runs at all (0 returns that
// flag). A missing object at +0x90 reports through 0x08B5A9FC; one whose virtual +0x18 answers non-zero also returns the
// flag. The loop asks word(object vptr + 0xC) with (self + 0x48, a 4-byte count at sp + 4, a record at sp + 0x84, and sp)
// and follows its answer: 0 hands the bytes it produced (word(sp) - (sp + 4)) to 0x08B617A8(self + 0x24, …) when there
// are any; 2 clears the flag. A call that went through and produced nothing leaves through the virtual at +0x34, whose
// (-1) answers 0 and anything else 1; a still-set flag loops.

} // namespace
} // namespace new_batch_main_446
} // namespace gt::game

// Not drafted here:
//   0x08B75710 is the longjmp half of the setjmp/shared-frame pair 0x08B7470C fills (it copies the 0x4E8-byte record,
//     then returns to the record's ra word 0x4D0 and moves sp by the result of 0x08B73D9C): the task's setjmp/longjmp
//     exclusion.
//   0x08C71544, 0x08C717C8 and 0x08C71A7C are the cleanup/abort half of the C++ exception machinery (0x08B5A9FC
//     constructs an exception-like object, 0x08B62198 / 0x08B62260 / 0x08B6250C test and report it, 0x08B75710 throws).
//     The recompiler's unit is larger than the 416-byte disassembly view: it continues past the `jal 0x08B5A9FC` at
//     0x08C716DC into cross-jumped code at 0x08C716E4..0x08C717C4 (and the same at 0x08C71960.. for the second), which
//     the reference run executes. Without the gate to check a rewrite of those paths, they stay recompiled.
#define NEW446(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_446::name, gt::ReturnKind::kind)
