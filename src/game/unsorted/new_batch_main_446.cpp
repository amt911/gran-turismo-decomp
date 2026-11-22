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
void func_0893B160(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kCurve = 0x08CF2990u;
    constexpr u32 kFlat = 0x08CF29D8u;
    const float kLowerEdge = std::bit_cast<float>(0x3E0A3D71u);   // 0.135
    const float kUpperEdge = std::bit_cast<float>(0x3EB5C290u);   // 0.355
    const float kEdgeSpan = std::bit_cast<float>(0x3E6147AFu);    // 0.22
    const float kHundred = std::bit_cast<float>(0x42C80000u);     // 200.0
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 out_scale = ctx.gpr[6];
    const u32 out_value = ctx.gpr[7];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    const u32 table = word(rt, self + 0xCu);  // `lw s1, 0xC(a0)` in the call's delay slot
    ctx.gpr[16] = index;   // s0 = a1
    ctx.gpr[17] = table;   // s1
    ctx.gpr[18] = out_value;  // s2 = a3
    ctx.gpr[19] = out_scale;  // s3 = a2
    const u32 entry = call(rt, ctx, 0x08955300u, {self, index}).v0;
    ctx.gpr[3] = entry;
    if (rt.memory().load8(entry + 0x10Cu) == 0u) {
        put_float(rt, out_value, float_at(rt, kFlat));
        put(rt, out_scale, 0u);
        ctx.gpr[2] = 0x08CF0000u;  // the `lui` half of kFlat, left in v0 by `lwc1` (relocated value)
        return;
    }
    // `sra v0, s0, 1; sll v0, v0, 2` in the entry branch's delay slot and at its target: the entry index is a1 >> 1.
    const float input = float_at(rt, table + ((index >> 1u) << 2u) + 0x328u);
    const float low = float_at(rt, kCurve + 0x34u);
    const float high = float_at(rt, kCurve + 0x38u);
    float axis;
    if (input < kLowerEdge) {
        axis = low;
    } else if (kUpperEdge < input) {
        axis = high;
    } else {
        axis = low + ((input - kLowerEdge) * (high - low)) / kEdgeSpan;
    }
    float distance = float_at(rt, entry + 0x34u);
    if (distance < 0.0f) distance = -distance;  // `c.lt.s f4, $zero` + `neg.s` (fabs keeps -0.0's sign)
    const float normalized = distance / kHundred;
    float scale = axis * ((normalized * normalized) * float_at(rt, kCurve + 0x3Cu));
    const float upper = float_at(rt, kCurve + 0x40u);
    float value;
    if (distance < upper) {
        value = float_at(rt, kCurve + 0x48u);
    } else if (float_at(rt, kCurve + 0x44u) < distance) {
        value = float_at(rt, kCurve + 0x4Cu);
    } else {
        const float start = float_at(rt, kCurve + 0x48u);
        const float end = float_at(rt, kCurve + 0x4Cu);
        value = start + ((distance - upper) * (end - start)) / (float_at(rt, kCurve + 0x44u) - upper);
    }
    const float cap = float_at(rt, kCurve + 0x50u);
    if (cap < scale) scale = cap;
    put_float(rt, out_value, value);
    put_float(rt, out_scale, scale);
    ctx.gpr[2] = kCurve;
}

// --- a 4x4 rotation matrix built from four axis floats (a0 = this, a1 = the 4 floats) ----------------------------------
// 0x08AD17C4 fills four identical local rows with the caller's four floats, hands each row to 0x08B4A6A0 together with
// its component scaled by -2 (kept in f20), adds 1 to the three diagonal terms, zeroes the three top-right terms and the
// bottom row's first three, and gives that matrix with the record at this + 0x80 + this[0x1C0] * 80 to 0x08B4E994.
// v0 = the word this[0x1C0] << 6 as the last call is made (the callee 0x08B4E994 leaves it alone).
void func_08AD17C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    SavedRegisters saved(ctx);
    SavedFloats floats(ctx, 20, 1);
    GuestFrame frame(ctx, 0x60u);
    ctx.gpr[18] = self;      // s2 = a0
    ctx.gpr[19] = source;    // s1 = a1
    ctx.gpr[16] = self + 0x40u;  // s0 = this + 0x40
    const float w = float_at(rt, source);
    const float x = float_at(rt, source + 4u);
    const float y = float_at(rt, source + 8u);
    const float z = float_at(rt, source + 0xCu);
    ctx.fpr[20] = -2.0f;
    for (u32 row = 0u; row < 0x40u; row += 0x10u) {
        put_float(rt, frame.at(row), w);
        put_float(rt, frame.at(row + 4u), x);
        put_float(rt, frame.at(row + 8u), y);
        put_float(rt, frame.at(row + 0xCu), z);
    }
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0u)}, {psp_mul(w, ctx.fpr[20])});
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x10u)}, {psp_mul(x, ctx.fpr[20])});
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x20u)}, {psp_mul(y, ctx.fpr[20])});
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x30u)}, {psp_mul(z, ctx.fpr[20])});
    const u32 matrix = self + 0x40u;
    put_float(rt, matrix + 0x00u, float_at(rt, frame.at(0x00u)) + 1.0f);
    put_float(rt, matrix + 0x04u, float_at(rt, frame.at(0x04u)));
    put_float(rt, matrix + 0x08u, float_at(rt, frame.at(0x08u)));
    put_float(rt, matrix + 0x0Cu, 0.0f);
    put_float(rt, matrix + 0x10u, float_at(rt, frame.at(0x10u)));
    put_float(rt, matrix + 0x14u, float_at(rt, frame.at(0x14u)) + 1.0f);
    put_float(rt, matrix + 0x18u, float_at(rt, frame.at(0x18u)));
    put_float(rt, matrix + 0x1Cu, 0.0f);
    put_float(rt, matrix + 0x20u, float_at(rt, frame.at(0x20u)));
    put_float(rt, matrix + 0x24u, float_at(rt, frame.at(0x24u)));
    put_float(rt, matrix + 0x28u, float_at(rt, frame.at(0x28u)) + 1.0f);
    put_float(rt, matrix + 0x2Cu, 0.0f);
    put_float(rt, matrix + 0x30u, float_at(rt, frame.at(0x30u)));
    put_float(rt, matrix + 0x34u, float_at(rt, frame.at(0x34u)));
    put_float(rt, matrix + 0x38u, float_at(rt, frame.at(0x38u)));
    put_float(rt, matrix + 0x3Cu, 1.0f);
    const u32 index = word(rt, self + 0x1C0u);
    ctx.gpr[2] = index << 6u;  // `sll v0, a2, 6`; the callee 0x08B4E994 leaves v0 alone
    call(rt, ctx, 0x08B4E994u, {self, matrix, self + index * 80u + 0x80u, ctx.gpr[7]});
}

// --- a placement object rebuilt in place (a0 = this) ------------------------------------------------------------------
// 0x08A4037C asks 0x08B85EB8 for the item named 0x08CADA50 (a record at sp + 4, a byte at sp + 1) and calls the virtual
// at word(vptr + 0x108) with (this, the record's address). The block that came back is released (0x08B60804, skipping the
// sentinel 0x08D74FD0; on a non-positive answer 0x08B8542C), a replacement from 0x08A76A94 takes the place of the object
// held at +0x38 (releasing it through 0x08A5B930 first) and eight handlers are registered on it.
void func_08A4037C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[18] = self;          // s2 = a0
    ctx.gpr[16] = frame.at(4u);  // s0 = sp + 4
    const u32 vtable = word(rt, self);
    const u32 handler = word(rt, vtable + 0x108u);  // `lw s1, 0x108(v0)` in the call's delay slot
    ctx.gpr[17] = handler;       // s1
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CADA50u, frame.at(1u), ctx.gpr[7]});
    // `jalr s1` (not through v0): v0 keeps the first call's result, so an empty virtual returns that, not the target.
    call(rt, ctx, handler, {self, frame.at(4u)});
    const u32 block = word(rt, frame.at(4u));
    const u32 object = block - 0xCu;
    if (object != 0x08D74FD0u && static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu}).v0) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {object, frame.at(0u)});
    }
    const u32 replacement = call(rt, ctx, 0x08A76A94u).v0;
    if (replacement != 0u) call(rt, ctx, 0x08A5BA08u, {replacement});
    const u32 held = word(rt, self + 0x38u);
    if (held != 0u) call(rt, ctx, 0x08A5B930u, {held});
    put(rt, self + 0x38u, replacement);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A40294u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CADA94u, 0x08A3F7ACu});
    call(rt, ctx, 0x08B878E8u, {self, 0x08CADA9Cu, 0x08A3FC30u, 0x08A40A54u});
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CADAA8u, 0x08A3FCB0u, 0u});
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CADAB0u, 0x08A3FD58u, 0u});
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CADAB8u, 0x08A3FE08u, 0u});
    call(rt, ctx, 0x08B86FB0u, {self, 0x08CADAC0u, 0x08A3F6C4u});
    call(rt, ctx, 0x08B86FB0u, {self, 0x08CADAD8u, 0x08A3F258u});
}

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
void func_08C76B7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0xC0u);
    ctx.gpr[16] = self;  // s0
    u32 again;
    if (word(rt, self + 0x10u) < word(rt, self + 0x14u)) {
        const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x34u), {self, 0xFFFFFFFFu});
        again = answer != 0xFFFFFFFFu ? 1u : 0u;
    } else {
        again = 1u;
    }
    ctx.gpr[18] = again;  // s2
    if (rt.memory().load8(self + 0x82u) == 0u) {
        ctx.gpr[2] = again;
        return;
    }
    const u32 object = word(rt, self + 0x90u);
    if (object == 0u) {
        call(rt, ctx, 0x08B5A9FCu);
        return;
    }
    if (call_indirect(rt, ctx, word(rt, word(rt, object) + 0x18u), {object}) != 0u) {
        ctx.gpr[2] = again;
        return;
    }
    if (again == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    u32 count = 0u;
    ctx.gpr[19] = frame.at(4u);     // s3 = sp + 4
    ctx.gpr[20] = self + 0x48u;     // s4
    ctx.gpr[22] = 1u;               // s6
    ctx.gpr[23] = 2u;               // s7
    ctx.gpr[30] = frame.at(0x84u);  // fp
    ctx.gpr[21] = 0u;               // s5 = 0
    for (;;) {
        const u32 source = word(rt, self + 0x90u);
        const u32 status = call_indirect(rt, ctx, word(rt, word(rt, source) + 0xCu),
                                         {source, self + 0x48u, frame.at(4u), frame.at(0x84u), frame.at(0u)});
        ctx.gpr[17] = status;  // s1
        bool produced;
        if (status > 2u) {
            produced = false;
        } else if (status == 2u) {
            again = 0u;
            ctx.gpr[18] = again;
            produced = true;
        } else {
            count = word(rt, frame.at(0u)) - frame.at(4u);
            ctx.gpr[21] = count;
            bool written = static_cast<s32>(count) <= 0;
            if (!written) written = call(rt, ctx, 0x08B617A8u, {self + 0x24u, frame.at(4u), count}).v0 == count;
            if (written) {
                produced = status == 1u;
            } else if (status == 1u) {
                again = 0u;
                ctx.gpr[18] = again;
                produced = true;
            } else {
                produced = false;
            }
        }
        if (produced) {
            if (static_cast<s32>(count) > 0) {
                if (again != 0u) continue;
                ctx.gpr[2] = 0u;
                return;
            }
        }
        break;
    }
    if (again == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x34u), {self, 0xFFFFFFFFu});
    ctx.gpr[2] = answer != 0xFFFFFFFFu ? 1u : 0u;
}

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
NEW446(0x0893B160u, func_0893B160, Word);
NEW446(0x08A4037Cu, func_08A4037C, Word);
NEW446(0x08AD17C4u, func_08AD17C4, Word);
NEW446(0x08C76B7Cu, func_08C76B7C, Word);
