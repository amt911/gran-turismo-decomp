// ---- from main-session batch 446 (draft 2baecfda9d0b5474c756f6c169b83e74fab5cd52) ----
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

// ---- from main-session batch 447 (draft b26961f780585b64ec67d6c96b0e0fc88b548140) ----
// Batch main-447: seven functions written by hand from `tools.disasm` as structured C (main session). Six are the ones
// draft 24 lost in the gate; the fix each needed is in its comment (a wrong call argument order, a copy that ran past its
// region, an argument offset one step too high, an unset v0, `slt` read as an unsigned compare); 0x08B57F2C is a fresh one.
// 0x08B57F2C (the VFPU 4x4 matrix inverse) is NOT drafted here: it would have to reproduce every VFPU register and prefix
// bit for bit, which the harness compares, so it stays recompiled for now and is left to a session that can iterate on the
// VFPU helpers.
// Delay slots are read as "before the branch / call". The callee-saved registers the original keeps values in are set
// where the asm sets them (a callee may read them) and put back at the end; `v0` ends as the asm leaves it on every exit
// path. Calls go through `call_set` / `call_keep`, which write the argument registers like the original sets them before
// the `jal` (so `tools.arg_reads` can check them). The `GuestFrame` sits on the signature line on purpose:
// `tools.frame_audit` reads a body's declared frame only from there. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_447 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The registers a callee's results stay in after a call, as the original's `jal` leaves them.
void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call with a0-a3 / t0-t3 set like the original sets them before the `jal`; v0 / v1 / f0 afterwards are the
// callee's, and a callee that sets no v0 hands the caller's previous one on (call_guest starts it with the caller's).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    take(ctx, result);
    return result;
}
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    u32 reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}
// A virtual call `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original (the callee starts
// with v0 = its own address).
GuestResult call_virtual_keep(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                              std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    const u32 target = ctx.gpr[2];
    u32 reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments);
}
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    return call_virtual_keep(rt, ctx, object, slot, arguments).v0;
}

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }

// s0-s7 and $fp are callee-saved: the body sets them like the original and the caller's values come back.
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

// 0x08B1B420 (a0 = a day count): a packed date. The count minus 0x1A4452 is split by 146097 (a 400-year cycle), 36524
// (100 years) and 1461 (four years) through the original's signed `mult`/`mfhi`/`msub`/`mflo` division pattern (each one
// is C's truncating division); a quotient of 4 in the 100-year step means the fourth century and keeps the 1460-day and
// 24-four-year values. func_08B1B268 is a binary search over a halfword table (0x08C932A0: the 5 four-year boundaries,
// 0x08C9326C: two 13-entry month tables), so v0 is an index. Three tests pick which month table and add the leap-month
// adjustment, so the result packs the month and day bytes at sp+2 / sp+3 (read back as one halfword) above the
// ((cycle * 4 + years) * 25 + extra) * 4 + first month offset; the `seh`/`andi 0xFFFF` pair on the low half is a plain
// mask. Note the `movz`: the combined month-table/leap choice is only taken when the four-year step answered 0x18.

// 0x08C1667C (a0 = left record, a1 = right record, a2 = reference, a3 = key): the partition step of a quick sort over
// 0x2C-byte records. func_08A15D54(key, left, reference) advances `left` while it answers nonzero; `right` - 0x2C is
// walked down the same way with the key and reference swapped as the first argument pair. While left < right (unsigned)
// the two records are swapped through the frame at sp+0 (words +0/+4), sp+8..+0x14 and sp+0x18..+0x24 (the float
// blocks) and sp+0x28, and left advances once more. v0 = left.
// The values are the arguments in this order: key, then the record, then reference / right -- the first draft passed
// reference first, which sent the small key into the callee's pointer argument.

// 0x08A14778 (a0 = owner): builds the 0x1B0-byte object (func_08A5BC20(0x1B0, 4), constructed by func_08A2A154, vtable
// word 0x08CD04B0), the member at +0x18 (func_08A1A914) and two at +0xAC and +0xD8 (func_08B28D34); the compiler's inline
// copies put the 0x80 bytes at 0x08C8E2B0 at +0x10D and the 0x20 bytes at 0x08C8E290 at +0x18D (unaligned on purpose: the
// `swl`/`swr` pairs write text + 0x80 up to +0x1AC and leave the bytes after it alone), then +0x10D gets 0x80 zero bytes
// and +0x18D 0x20 (func_08B36018), a bounded string copy takes 0x80 bytes from 0x08CA9A84 (func_08B7C830) and the member
// +0x14 points at +0x18. func_08A2A218(owner, &object) finishes; v0 is its answer. The first draft wrote the second copy
// at +0x190 with plain words, which put three bytes at +0x1AD..+0x1AF that the original never touches.

// 0x088A48C8 (a0 = self): the destructor that follows func_088A3750: the vtable words 0x08CC29A8 (self), 0x08CC2C30 /
// 0x08CC2C4C (self + 0x318 / +0x31C) and func_088A8420(self + 0x318), the blocks at +0x338 (func_08BAE078(+0x338,
// +0x33C, frame +1), then func_08B35254) and +0x32C (func_08BAC238(+0x32C, +0x330, frame), then func_08B35254), the vtable
// words 0x08CC2A98 / 0x08CC2AB0, the object at self + 0x274 through its first virtual (and cleared), 0x08CC2CB8 /
// 0x08CC2DDC at self + 0x20, four objects ending at self + 0x158 (steps of 0xC, first virtual, the slot itself as the
// argument) and four ending at self + 0x118 (steps of 0x1C, the argument 0x1C below the slot too), 0x08CBF428 /
// 0x08CC16A0 at self + 0x20, 0x08CC2AD8 at self + 0x10, func_088A7548(self + 8), 0x08CC2AE8 at self and
// func_08B64654(self). v0 = its result. The first draft passed self + 0x134 - 0x1C * i to the second loop's virtuals
// (one slot too high: the asm decrements the 0x134 base before the first call, so it is self + 0x118 - 0x1C * i).

// 0x0890F664 (first = a0, list = a1, holder = a2): holder's virtual slot 8 and func_08AB8718(list) give two counts; the
// smaller (a signed compare: a negative answer ends the function at once) bounds the loop. Per index: holder's slot 0xC
// selects an object (0 when it answers null), that object's slot 8 decides (above zero goes on, else the object is 0; this
// call keeps reading $a1, which the slot-0xC callee left, exactly as the original does), its slot 0x24 answers the value
// stored at first + 0x80 + 4*index (the previous one kept), its slot 0x10 fills first + sp+8 and func_08AB8A28(list, index,
// sp+8) runs, its slot 0x14 fills sp+0x14 and func_08AB8930(list, index, sp+0x14) runs; when the value did not change its
// slot 0x18 and func_08AB8A04(list, index, sp+8) run, else func_08AB8720(list, index). Each step ends with
// func_08AB897C(list, index, 0, 1.0).

// 0x08C35F34 (base = a0, index = a1, limit = a2, value = a3): the heap step of a 12-byte-record queue. When the signed
// limit is below the index the record goes up from parent (index - 1) / 2: the parent record's word +4 holder's word
// +0x14 against the value's (func_08B35FD8(record word, value word) breaks a tie, all compares signed), each parent copied
// down into the hole (word +0, the word +4 through func_08A5BAD8 unless source and destination are the same, byte +8) and
// the hole moved up while the signed limit stays below the parent; the value is then stored in the hole. Otherwise the
// value goes straight to the index. func_08A5BB7C(0x08CB39CC) reports a null holder first. v0 = the value's byte +8 (the
// trailing `lbu`), which the first draft left to the last call.

// 0x088CBC70 (mode = a0, version = a1): the static constructor (mode 1) and destructor (mode 0) of the four 0xB60-byte
// objects at 0x08CE6E10..0x08CE9B90. Any other mode, or a version other than 0xFFFF, answers v0 = 0xFFFF (the original's
// `ori` sits in the branch delay). Construction per object: func_08B28DCC(object), the 0x28-byte header at
// object + 0x28 (byte +0x28, 0xFFFFFFFF at +0x2C / +0x30 and, at the header's +0x5C8..+0x614, 2, 0.4, 4.0, zeros and the
// two bytes +0x60C / +0x60D), 0x24 records of 0x28 bytes from object + 0x38 with words +8..+0x1C and +0x50..+0x58 cleared,
// and 0x24 records of 0x24 bytes from object + 0x640 with words -0xC..+8 cleared, 1.0 at +0x65C and zeros at +0x658 /
// +0x660; v0 then = 0x08CE9B90 (the loop-end bound left in the register). Destruction walks 0x08CE9030 down to 0x08CE6E10,
// func_088CBBC8 and func_08B28DC4 each, and v0 = the last callee's. The first draft wrote the header fields 0x28 too low
// (they are relative to object + 0x28, the register the asm keeps) and returned v0 = 0 on the version-mismatch path.

} // namespace
} // namespace new_batch_main_447
} // namespace gt::game

#define MAIN447(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_447::name, gt::ReturnKind::kind)

// ---- from main-session batch 448 (draft 5b7c892b3a781ad83752b14e3526cbe81178c230) ----
// New batch (main session 448): functions that older drafts took and that the gate then mismatched, plus one the earlier
// batches kept skipping. Each body is written from `tools/disasm` as structured C; the gate defect the older draft hit is
// named above its function and the instruction that caused it.
// Skipped on purpose, with the reason:
//  * 0x08B044C0 reads words of its own frame that nothing writes (`lw v0, 0x20(sp)`, `0x10(sp)`) and hands its callees
//    argument registers (a2, a3, t0-t3) it never sets: no decompiled body can reproduce the caller's leftovers beyond a1.
//  * 0x08C773A4 does the same through two virtual calls (the second one's a1/a2 are the first one's leftovers) and ends a
//    status-2 branch in an assertion stub; the a2 leftover is not observable from `call_guest`.
// Input shapes for the synthetic generator: /tmp/claude-1000/shapes_main448.txt (config/synth_shapes.txt when this lands).
// Static audits on this file: frame_audit 0 wrong (the four GuestFrame sizes match their prologues; 0x088F2D98 has no
// frame), literal_check 0 missing, sp_loads none, arg_reads 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_448 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;
using u8 = std::uint8_t;
using s16 = std::int16_t;
using s8 = std::int8_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`. a1 is the one caller-saved register
// `call_guest` hands back (host/guest_call.hpp), so a later call that does not name a1 sees the leftover the original
// would have seen.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result;
}
// A `lw v0, slot(vtable); jalr v0` call: v0 starts as the target (hot_common's call_indirect rule), v0/v1/f0 afterwards
// are the callee's.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 target = word(rt, word(rt, object) + slot);
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result;
}
u32 call_virtual_v0(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    return call_virtual(rt, ctx, object, slot, arguments).v0;
}

s8 signed_byte_at(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
s16 signed_half_at(Runtime &rt, u32 address) { return static_cast<s16>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }

// MIPS `ins rd, rs, pos, size`: `size` bits of `value` replace the field at `pos` of `target`.
u32 insert_bits(u32 target, u32 value, unsigned pos, unsigned size) {
    const u32 mask = (size >= 32u ? 0xFFFFFFFFu : ((1u << size) - 1u)) << pos;
    return (target & ~mask) | ((value << pos) & mask);
}

// s0-s7 and fp are callee-saved: the harness compares them, so the caller's values come back at the end even though the
// body keeps its state in C++ locals.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx), frame_pointer_(ctx.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = frame_pointer_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 frame_pointer_;
};

// --- 0x088763E8 -----------------------------------------------------------------------------------------------------
// (a0 = the array): *a0 is zeroed and then the five 8-byte slots at a0 + 4 .. a0 + 0x2C. Each round allocates a 0x38-byte
// record and a 0x10-byte control block with 0x08B62344(size):
//  * record: 0x08CBFD38 at +0 (replaced later), +4 / +8 zero, the shared cell 0x08D752A4 at +0xC and +0x10, +0x14..+0x20
//    zero, bytes +0x24 / +0x25 zero, then 0x08CBFCF8 at +0 (the vtable that stays), bit 16 of the word at +0x24 cleared
//    and 0x08D752A4 at +0x30;
//  * control: 0x08CBFD78 at +0, 1 at +4 and +8, the record at +0xC.
// 0x08B8E380 is handed the control (a0 = frame + 4) and the record twice (a1 / a2) as a pair it stores back through +0 and
// +4. The slot's previous pair is released through the control's +4 use count (the word decremented), then the record's
// virtual +8 when the use count was the last one, then the control's +8 weak count the same way with virtual +0xC.
// v0 = 5 (the loop's limit), on every exit.
// The earlier draft wrote 0x08CBFD38 and never put 0x08CBFCF8 back at +0 (the gate saw 0x...FD38 where the original ends
// with 0x...FCF8 at the four 0x38-byte records), so the two stores are here in the asm's order, 0x088764CC last.

// --- 0x08A4D0E8 -----------------------------------------------------------------------------------------------------
// (self = a0, text = a1, a2 = the draw selector, a3 = the line count, t0 / t1 = two flag bytes, f12 = the line step):
// lays out `a3` lines of text. The prologue stores the count at frame +0 and t1's byte at frame +4. Each round cuts the
// line at the cursor up to '\n' or the terminator (the length counts the characters after the first, so a line that
// starts with '\n' or a terminator is empty), lowers the guest stack by (length + 1 + 0x1E) & ~15 and copies
// length + 1 bytes there with 0x08B7C830, terminates the copy, stores a zero float at self + 0x28 and calls
// 0x08A4CFCC(self, copy, selector, t0's byte, 1). Then self + 0x34 rises to self + 0x28 when it was lower, and
// self + 0x28 becomes (self + 0x50 - self + 0x48) - self + 0x28, halved when the low two bits of self + 0x58 are 1 (left
// alone for 0 and 3). With the second flag byte set 0x08A4CFCC(self, copy, selector, t0's byte, 0) runs again, and
// 0x08A4CF24(self) ends the round. The loop runs exactly a3 rounds; the next cursor is text + length + 1.
// v0 = the count the loop's last test loads on the exit path, untouched (the caller's) when a3 <= 0.
// The earlier draft left a1 holding the copy pointer for the closing 0x08A4CF24 call; the original passes whatever the
// previous call left there, which `call` keeps up to date (host/guest_call.hpp's GuestResult::a1).

// --- 0x088C10B0 -----------------------------------------------------------------------------------------------------
// (self = a0: word +8 is a settings block and word +0x24 a state block; a1 = an output block whose words +0xC / +0x10
// are cleared and whose float +8 gets the answer): 0x08B4A430(self, out, -out[0], out[4]) answers a float that
// 0x0893C60C(frame + 4, frame) turns into that answer. With the state's byte +0xF equal to 1 the settings' +0x6C4 picks
// the steering angle in f13: 0.1745 for 0 <= x, 1.0472 for -8.3333 < x < 0, 0.1745 - x * 0.8727 / 8.3333 below that;
// every path stores -1 at out + 0xC. Otherwise f13 is 1.0472 and, when |answer| < 1.0472 or the byte is 2, the magnitude
// of -0.5556 (and 0 <= x, or the settings' byte +0x5F9) decides between out + 0xC and out + 0x10; the remaining branch
// stores -1 at out + 0xC above 0.5556, else 1 at out + 0x10. A non-zero counter at state + 0x6C is decremented, stored
// and answered; otherwise 0x088C0DCC(self, 0, state[0x97] & 1, state[0x97] & 2) with |answer| in f12 and the angle in
// f13 runs, and when its answer differs from state[0xF] both state + 0x6C (-0x4C) and state + 0xF (the answer) change.
// v0 = the decremented counter, or -0x4C.
// The earlier draft stored the settings pointer (its stale v0) at out + 0xC on the measured <= -8.3333 path; the asm's
// v0 there is still -1 from 0x088C1144's delay slot, and the 0x088C120C branch's two stores were the other way round
// (0.5556 < x writes out + 0x10, the rest of that branch -1 at out + 0xC). The gate's case ended with out + 0xC 0 and
// out + 0x10 1 against the original's 1 and 0.

// --- 0x088F2D98 -----------------------------------------------------------------------------------------------------
// (self = a0: the s16 at +8 is the first entry index and is written back, the word at +4 the entry table of 0x40-byte
// entries, the u16 at +0xA an entry index; f12 = the time step): walks the entry chain that the low 13 bits of each
// entry's first word link. Each entry integrates four floats: the travelled distance (+0x14, from step, the slope at
// sub-object +0x5C — negated unless bit 0x20 of the entry's byte +2 is set — and the table float 0x08C8A364[(byte2 &
// 7)] over the max of +8 and 1), the height (+8) by the sub-object's +0x54 and the byte +0x1E over 128, the lateral
// value (+0xC) by +0x60 and the u16 +0x1C over -256, the vertical rate (+0x18) by +0x6C and step * -9.81, and the
// forward rate (+0x24) by step. The travelled value wraps at 360. When the lateral value is above 0 and the forward rate
// plus 1.2071 * height reaches the entry's +0x2C the entry is remembered. Unless this round remembered, the remembered
// entry's first word gets the current next index in its low 13 bits (or self + 8 does when none was), the current
// entry's first word gets self + 0xA and self + 0xA becomes the current index.
// v0 leaves this function as the asm leaves it: untouched when the first index is negative, else the last value the walk
// computed (the u16 at +0x1C of a remembering round, or the word written to the entry's first word). The earlier draft
// only set v0 on the linking path, which the gate did not report (the first value it compares is the RAM one).

// --- 0x08B43FC8 -----------------------------------------------------------------------------------------------------
// (a0 = self: word +0 the vtable, +0x14 a word for the second write, +0x24 a hash state, +0x454 a pointer table with its
// flag bytes at +0x854 and its count at +0x8D4, +0x8DC a registration; a1 = handed to 0x08B40950; a2 = t2, a3 = t3 of
// the caller, t0 = the mode, t1 = unused here): with t0 != 0x10 it answers 0x10. 0x08B3F098(self + 0x8DC) names a
// registry record (its byte +5 set to 1); a null one answers 0. The vtable's slot 0x8C (a0 = self, a1 = 0) answers a
// 64-bit stamp that is stored with the caller's a3 record (words +8 / +0xC) and their difference in the stack block at
// frame + 0x28, which 0x08B40950(self, record, 0x2713, block, 0x28, 1) consumes. The first non-zero flag byte below the
// count at self + 0x854 names an entry of the pointer table; its list nodes (next at +8) are walked: an item at node +0
// that 0x08B3E6E8 accepts is handed to 0x08B42E74 with the item's halves at +0, +0x28, +0x16, the words at +0x18, +0x1C,
// +4, the byte at +8 and the registry's u16 on the stack. Finally a 0x18-byte block {0, 0, the registry's 64-bit +0x38
// copy, its u16 at +0, 0} goes to 0x08B42A90(self, 0x4E26, block, 0x18, 0, 1, high, low), whose answer is v0.
} // namespace
} // namespace new_batch_main_448
} // namespace gt::game

#define MAIN448(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_448::name, gt::ReturnKind::kind)

// ---- from main-session batch 449 (draft b87c533725727b09889529736e5dddb3699835e7) ----
// Main-session batch 449: functions that earlier drafts mismatched (the gate's fix note) or that were skipped twice as
// too hard, written by hand as structured C from `tools.disasm`. Draft only: Claude runs the gate.
//
// Conventions as in new_batch_3 / hot_batch_102: `G[n]` appears only at the call boundary (`ctx.gpr[n]` for the
// decompiled frame, `call`/`call_indirect` for guest calls); every argument register a callee reads is passed; a
// `jal`'s delay slot runs BEFORE the callee (read here as "before the call"); v0 is left as the asm leaves it on every
// exit; the frames the callees read are reproduced (`GuestFrame`, size = the original's `addiu sp, sp, -N`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_449 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
void put8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }

// The callee-saved registers the originals save in their prologue and restore before returning.
struct Saved {
    AllegrexContext &ctx;
    u32 saved[7];
    explicit Saved(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 7u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~Saved() {
        for (unsigned i = 0; i < 7u; ++i) ctx.gpr[16u + i] = saved[i];
    }
};

// Byte-reversed word (`wsbw`): these linker tables hold big-endian values.
u32 swapped(u32 value) { return __builtin_bswap32(value); }

// The `addiu v1, s2, -1; srl v0, v1, 31; addu v0, v0, v1; sra v0, v0, 1` sequence: (value - 1) / 2, truncating toward
// zero, in 32-bit wrapping arithmetic.
s32 halve_parent(s32 hole) {
    const u32 shifted = static_cast<u32>(hole) - 1u;
    const u32 sum = shifted + (shifted >> 31);
    return static_cast<s32>(sum) >> 1;
}

// One byte at +7 of an object with `bit` set, the value left in v0 (the selector table's byte group).
void set_flag_byte(Runtime &rt, AllegrexContext &ctx, u32 object, u32 bit) {
    const u32 byte = rt.memory().load8(object + 7u) | bit;
    put8(rt, object + 7u, byte);
    ctx.gpr[2] = byte;
}
// One word of an object with `bit` set, the value left in v0 (the selector table's +0x20 / +0x24 / +0x28 groups).
void set_flag_word(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, u32 bit) {
    const u32 value = word(rt, object + offset) | bit;
    put(rt, object + offset, value);
    ctx.gpr[2] = value;
}

// --- 0x0892AB78 ---
// a0 = an object, a1 = a selector 0..0x2C, a2 = a gate word. With a2 == 0 nothing happens (v0 keeps the caller's
// value); a selector of 0x2D or more returns 0. Otherwise the jump table at 0x08C8A8E0 dispatches to one setter of
// the object's flags (the selector values below are its indices): the byte groups at +0..+7, the halfwords at
// +4..+0xE, the words at +0x20, +0x24, +0x28 and the bit set at +0x38 selected by the selector itself (0x25..0x2C).
// Every setter leaves the value it wrote in v0 (the byte setters store it too); the entries whose table target is the
// bare `jr ra` leave v0 = 1 (the `sltiu a1, 0x2D` above).

// --- 0x08890068 ---
// a0 = the address of the word that holds the module header address: takes the load delta (the header's address minus its byte-swapped
// link address at +4) and adds it to every byte-swapped pointer the header and its three record tables hold, then
// records the header's own address at +4. Returns 1 when there was work (a non-zero delta) and 0 when the module sits
// where it was linked. The three tables: 0x20-byte records at +0xDC (count +0xD8; four pointers at +4/+8/+0xC and a
// pointer at +0x14 whose 0x10-byte entries +0/+4 are relocated, count +0x10), 0x20-byte records at +0xEC (count
// +0xE8, pointer at +8) and 0x10-byte records at +0xF4 (count +0xF0, pointer at +8).

// --- 0x08C16480 ---
// A heap's sift-up over 44-byte records (two words, eight floats, one word): a0 = the array, a1 = the hole index,
// a2 = the top index, a3 = the record to place, t0 = the context 0x08A15D54 compares with. While the hole is below
// the top and the comparator accepts the hole's parent, the parent is copied into the hole and the hole moves up;
// the record is then copied into the final hole. Signed comparisons, and the parent is (hole - 1) / 2 truncating
// toward zero, as the asm's sign-corrected shift is. v0 = the word at +0x28 of the placed record (the last word the
// copy leaves loaded).

// --- 0x0895F194 ---
// a0 = an object whose word at +8 is a track state, a1 = a segment index, a2 = a three-float output, a3 = a
// one-float output (the blend weight). The state holds a frame count at +0x678, a byte at +0x679, the current frame
// at +0x67A and 12-byte records from +0x610. Four shapes, by the state's frame byte (0x14 = a full lap) and the index:
//  - frame == 0x14: the record at (count - index), wrapping by 5, gives the output's three floats and a3 = 1/3;
//    f0 = (4 - index) * 20 / 80.
//  - frame != 0x14 and index == 0: 0x0895F174(a0, a2) fills the output and a3 = (0x14 - frame) / 60; f0 = 1.
//  - frame != 0x14, 1 <= index <= 4: the record at (count - index + 1), wrapping by 6, and f0 = ((4 - index) * 20 +
//    frame) / 80. a3 = 1/3.
//  - frame != 0x14, index >= 5: the output is the blend of the records (count - index + 2, wrapping by 7) and at the
//    byte +0x679 with weight frame / 20, a3 = frame / 60 and f0 = 0.
// f0 is compared (ReturnKind::Float).

// --- 0x08C7125C ---
// a0 = an object, a2 and a3 = two more arguments for a virtual call: 0x08C70314 fills a temporary at sp+0x20 (its
// byte says whether the object still needs work, its word +4 is the object back). Through the sub-object (a0 +
// word(vtable - 0xC)) the function asks the holder at sub+0x80 through vtable slot 0x14 (slot 0x18 when the
// sub-object's flag word masked with 0x4A is 0x40 or 0x08), handing it the temporary, the sub-object, its selector
// byte from +0x74 and a2/a3; a non-zero low byte of v1 sets bit 0 of the sub-object's word +0x14 through 0x08C54CFC.
// When the sub-object's +0x74 selector byte is not latched yet it is fetched with 0x08C5477C and +0x75 is set.
// The tail: the +0xC word masked with 0x2000 goes through 0x08B62318, and when that answers 0 the object at +0x78 is
// asked through its vtable slot 0x18; an answer of -1 sets the sub-object's +0x14 bit 0 too. v0 = a0.
// A null holder is the original's `throw` path (0x08B5A9FC never returns) and is a tail call.

} // namespace
} // namespace new_batch_main_449
} // namespace gt::game

#define MAIN449(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_449::name, gt::ReturnKind::kind)

// ---- from main-session batch 450 (draft 3bfed30eae4d7465e8baa3a7610ebbc8ed726d75) ----
// New batch, main session 450: eight functions whose earlier drafts mismatched the original, rewritten from
// `tools.disasm` (fresh reads, no emitter). Draft only: the differential gate (fast, sabotage, synthetic) is run by the
// verifier, not here.
//
// The four differences the gate reported, and what the asm says instead:
//  - 0x08C3D12C faulted at 0x00000004: its in-place path copied from the caller's s1 and re-read the end word at
//    `end + 4`; the original memmoves `(((end - 4) - position) & ~3)` bytes from `position` to `end - that` and only
//    advances the container's end (the `lw a3, 4(a0)` reload reads the container, a0, which the `beql` delay slot left
//    alone when end is not zero).
//  - 0x08890554 faulted at 0x8082A910: the three table loops compare their counts with `slt` (signed), so a count whose
//    swapped word has the top bit set is skipped by the original and was run by an unsigned loop.
//  - 0x088800F4 returned 0x089B8884 where the original returned 0x414E494D: the closing 0x08AC26DC writes no v0, so the
//    tag constant the compare chain left in v0 is the result; the body must write each tag constant into v0 as the `lui`
//    / `ori` pairs do, and the "MINA" path leaves the word at sp+0x1C there when its object is null.
//  - 0x088BD6BC returned f0 = 0xFFFFFFFF (never written): a float function, v0 unused, f0 = the pipeline's f22 with
//    the PSP's NaN multiply.
// The other four (0x0892CF9C, 0x0892D1C0, 0x088D57A0, 0x089CA118) were re-read word by word; their bodies match the asm
// and are written here with the callee-saved registers set where the original sets them.
//
// Conventions: a `jal`'s delay slot runs BEFORE the call; a `bnel` / `beql` delay slot only runs when the branch is
// taken and a plain branch's runs on both paths. The argument registers the original sets are passed explicitly, the
// callee-saved registers it keeps values in are set where it sets them (a callee may read them) and restored at the
// end, and v0 (or f0) ends as the asm leaves it on every exit path.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_450 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;

// A guest call; afterwards v0 / v1 / a1 hold the callee's, as after the original's `jal` (a callee that writes no v0 hands
// the caller's on).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_indirect(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}

inline s8 signed_byte_at(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
inline u16 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put_half(Runtime &rt, u32 address, u16 value) { rt.memory().store16(address, value); }
inline void put_byte(Runtime &rt, u32 address, u8 value) { rt.memory().store8(address, value); }
inline float float_bits(u32 bits) { return std::bit_cast<float>(bits); }

// 0x088800F4's four decoder tags, as its `lui` / `ori` pairs build them. 0x534C4F44 is assembled by two `ori`s with a
// `lui` of the other tag in between, so it is a named constant instead of a literal of the body.
constexpr u32 kTagMVar = 0x4D564152u;
constexpr u32 kTagMina = 0x414E494Du;
constexpr u32 kTagSlod = 0x534C4F44u;
constexpr u32 kTagTwlm = 0x54574C4Du;
// `ins v0, 1, 5, 3`: bits 5..7 of the word at sp+0x1C become 1.
constexpr u32 kInsertMask = ~(0x7u << 5);
constexpr u32 kInsertValue = 1u << 5;

// The module format's big-endian words: Allegrex `wsbw` swaps the four bytes.
inline u32 swapped(u32 value) {
    return (value >> 24) | ((value >> 8) & 0xFF00u) | ((value << 8) & 0xFF0000u) | (value << 24);
}

// s0-s7 and fp are callee-saved: the body sets them where the original does (a callee may read them) and the caller's
// values come back at the end.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx), fp_(ctx.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 fp_;
    u32 saved_[8];
};

// The counted block a `word + 8` record carries: the block at `pointer` (its base is pointer - 0xC) is skipped when it is
// the shared empty block 0x08D74FD0, or when 0x08B60804(pointer - 4, -1) answers a positive count; otherwise
// 0x08B8542C(pointer - 0xC, marker) frees it.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 marker) {
    if (pointer - 0xCu == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {pointer - 0xCu, marker});
}

// `mult` + the 0x51EB851F magic: the signed 32-bit product the source halfwords make, divided by 100 and truncated toward
// zero (`sra 31` correction).
u32 hundredth_of(u16 value, u16 factor) {
    const s32 product = std::bit_cast<s32>(static_cast<u32>(value) * static_cast<u32>(factor));
    return static_cast<u32>(product / 100);
}

// ---- 0x0892CF9C / 0x0892D1C0 ----
// a1 = the running sums, a2 = the section: every byte 0xC0..0xCF is raised by a fresh load of the section's byte
// `first_byte`, the byte +0xBD by its byte `second_byte`, and the u16 limits at +0x10A / +0x10C become the low halves of
// (their value times the section's halfword) / 100. v0 = the first quotient (the asm leaves it there; the second one goes
// to t3 and is only stored).
void raise_levels(Runtime &rt, AllegrexContext &ctx, u32 first_byte, u32 second_byte, u32 first_half, u32 second_half) {
    const u32 sums = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    for (u32 offset = 0xC0u; offset < 0xD0u; ++offset) {
        const u32 current = rt.memory().load8(sums + offset);
        const u32 delta = rt.memory().load8(source + first_byte);
        rt.memory().store8(sums + offset, static_cast<u8>(current + delta));
    }
    const u32 flags = rt.memory().load8(sums + 0xBDu);
    rt.memory().store8(sums + 0xBDu, static_cast<u8>(flags + rt.memory().load8(source + second_byte)));
    const u32 first = hundredth_of(half_at(rt, sums + 0x10Au), half_at(rt, source + first_half));
    const u32 second = hundredth_of(half_at(rt, sums + 0x10Cu), half_at(rt, source + second_half));
    put_half(rt, sums + 0x10Au, static_cast<u16>(first));
    put_half(rt, sums + 0x10Cu, static_cast<u16>(second));
    ctx.gpr[2] = first;
}

// ---- 0x08C3D12C ----
// libstdc++ vector<word>::_M_insert_aux with operator new (a0 = begin/end/capacity words at +0/+4/+8, a1 = the insertion
// position, a2 = a pointer to the value).
//   * With the end short of the capacity: the last word moves one slot up (the end's word -4 into the end), the container's
//     end advances, `(((end - 4) - position) & ~3)` bytes are memmoved from `position` to `end - that` and the value is
//     stored at the position. When the end is zero the asm still takes this path, with base = 0 (so the end becomes 4 and
//     the memmove starts at 0 - bytes). v0 = the memmove's answer.
//   * Full: 0x08B5ADDC(0x08CB4918) when the length is already 0x3FFFFFFF, the new word count is twice the old (capped at
//     0x3FFFFFFF when doubling wraps, 0x08B5A9C8 beyond), 0x08B62344 allocates it, the head and the tail are memmoved
//     around the new word, the old block is released (0x08B64654) and begin / end / capacity are updated. When the block is
//     null and the position is the beginning (the slot word is 0) the value is not stored. v0 = the new capacity end.

// ---- 0x088D57A0 ----
// a0 = a pointer to the destination pointer, a1 = the source: 0x60 bytes are copied from the source to the block the
// pointer holds (the asm's lwl/lwr + swl/swr is its unaligned copy, word by word), then 0x20 bytes from source + 0x60 to
// block + 0x60, then the two bytes at source + 0x80; 0x088EF51C(block + 0x82) and 0x088D4800() finish. v0 = the source
// plus 0x088D4800's answer (its length).

// ---- 0x089CA118 ----
// a0 = a destination object, a1 = a key, a2 = a kind, a3 = a holder. 0x089B395C(&first, 0x08CF6ED8) opens the first local;
// a kind of 2 or less takes 0x089C5850(&second, key) and nothing else (a kind below 1 closes both locals), otherwise the
// count is 1 except for kind 2, whose holder word +4 answers it through its vtable slot 0x30; the holder's word +0 (the
// source) is assigned through its slot 0xC into a third local, 0x089C9F24(second, &first, &third, count) runs, the
// assigned block is released (0x08B60804 / 0x08B8542C unless it is the shared empty block), the destination is released
// against the first local unless it is that local, and both locals are closed. v0 = the last close's answer.

// ---- 0x08890554 ----
// a0 = the address of the module header word: undoes the load relocation. The byte-swapped link address at the header's
// +4 is the amount to subtract (0, and v0 = 0, when it is clean); the field is cleared and every pointer field of the
// three section tables and of the header gets it added to its unswapped value and is swapped back. Table one: swapped
// count at +0xF0, records of 0x10 bytes at the swapped base +0xF4, the pointer at +8 of each. Table two: count +0xE8,
// records of 0x20 at +0xEC, pointer +8. Table three: count +0xD8, records of 0x20 at +0xDC — the entry table at +0x14
// holds 0x10-byte records whose +0 and +4 are pointers, and the record's own +4 / +8 / +0xC / +0x14 follow. Then the three
// table bases and the header's +0xA0 / +0xA4 / +0xAC / +0xB4 / +0xBC / +0xCC. The `slt` counts are signed: a swapped count
// whose top bit is set runs no iteration. v0 = 1 (relocated) or 0.
void unswap_subtract(Runtime &rt, u32 address, u32 delta) {
    put(rt, address, swapped(swapped(word(rt, address)) + delta));
}

// ---- 0x088800F4 ----
// a0 = the object (its word +0x74 is the state block), a1 / a2 = the two arguments. Two guarded setup calls first
// (0x08870A38(state + 0x3C), 0x08884788(state + 0x28, a1, a2)) — a non-zero answer is returned and ends it. Otherwise
// 0x08AC26D4(&cursor, 0) opens the cursor, 0x0886A9A0(object, 5) and 0x08BA4A78 answer an object (0x08AC2690(a2) is the tag)
// and the tag picks the decoder: "MVAR" (0x4D564152), "MINA" (0x414E494D), "SLOD" (0x534C4F44) or "TWLM" (0x54574C4D).
// Anything else only closes the cursor. The closing 0x08AC26DC writes no v0, so the tag constant left in v0 is the answer
// (and in the "MINA" case the cursor's word +8, loaded before its object is tested).

// ---- 0x088BD6BC ----
// a0 = an object (the signed byte +0x12 is an index, the floats +0x18 and +0x20 a lerp range), a1 = a record whose float
// +0x2C is read, a2 = a holder (its word +4 answers a signed byte +0x578, its word +0 the object 0x0894268C reads), a3 = a
// record whose float +0x1AC is the fade, t0 = a third argument handed on.
// 0x0894268C(object, 0, index) and 0x0894268C(object, 2, index) answer two arrays indexed by the byte: the pipeline is
// ((1 - f) * (table2[8 + 4i] * table2[0]) + f * f * (table1[8 + 4i] * table1[0])) * object+0x1350, scaled by 0.9 when the
// holder's related object has a non-zero byte +0x578 or the object's +0x13E2 is set (the record's +0x2C is then
// (f + 0.5) * 0.5). A f of +0x18 outside [0, 1) bends the angle (0x08B498AC twice, 9.8 radians), a positive +0x1AC fades
// through 0x08B49D7C and 0x088BB4B8. f0 = the result (v0 is not compared: the last call's).

} // namespace
} // namespace new_batch_main_450
} // namespace gt::game

#define MAIN450(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_450::name, gt::ReturnKind::kind)

// ---- from main-session batch 451 (draft e563ec49de4cc48fdeb4bacf18aeaa77e0855372) ----
// New batch, main session 451: functions the recompiler emitted that no file had decompiled (or that an earlier draft
// mismatched), written by hand as structured C from `tools.disasm`. Draft only: the differential gate (fast, sabotage)
// and the synthetic cases are run by the verifier, not here.
//
// Conventions as in new_batch_3 and hot_batch_102: `call_set` writes the argument registers the original sets before the
// `jal` (a0-a3, t0-t3 in order); a delay slot runs BEFORE the call it belongs to; the delay slot of a `beql` / `bnel`
// only runs when the branch is taken, a plain branch's on both paths. v0 is left as the original leaves it on every exit
// path (including a branch's delay-slot constant). The dead stack is not reproduced; the frames callees read or write
// are (`GuestFrame`, size = the original's `addiu sp, sp, -N`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_451 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next
// instruction sees, and a callee that sets no v0 hands the previous one on (call_guest starts it with the caller's v0).
inline u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result.v0;
}
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline u32 sext8(Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
}
inline u32 sext16(Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }

// A `sw` copy of `bytes` bytes (the original copies them in 0x10-byte groups).
void copy_block(Runtime &rt, u32 source, u32 destination, u32 bytes) {
    for (u32 i = 0u; i != bytes; i += 4u) put(rt, destination + i, word(rt, source + i));
}

// --- 0x08995F54 -------------------------------------------------------------------------------------------------------
// (a0 = request, a1 = id): request 1 with id 0xFFFF runs the module's registration chain (0x08B28DCC, 0x08A92114 with
// six arguments, 0x08B2095C, 0x0897D534 and seven 0x08BF0BD4 entries whose two-word payloads come from the table at
// 0x08C8C220 going down by 8 into the frame at +0x30 going down by 8). Request 0 with id 0xFFFF tail-calls
// 0x08B28DC4(0x08CF4598). Every other combination returns v0 = 0xFFFF (the `ori` in the delay slot of the test runs on
// both paths); after the chain v0 is the last call's result.

// --- 0x08936A00 -------------------------------------------------------------------------------------------------------
// (self, name): index = the first of the nine names at 0x08CDDE0C that 0x08B35FD8(name, name[i]) matches (0 when none
// does); when it differs from self[8] the entry is stored and the list is rebuilt through the string builder in the
// frame: 0x08B7BB6C(sp, self + 0xC), then the entry's two names (0x08CDDE40 + 4 * i and 0x08CDDE0C + 4 * self[8]) and a
// label word, then 0x08938B0C(self + 0x13C + 4 * i, sp, its +4, its +8) for the 0x2C table entries whose 0x08936498(self,
// i) is not zero. When the byte at 0x08CDDEF0 is not ',' the same runs for that byte and then for the characters of the
// string at 0x08CDDEF1 up to the first ',', with the object at self + 0x8C + 4 * index and 0x08937F60. The last entry is
// always self[0x1F0] with 0x08937CA0; v0 = that call's result, or 0 when the index did not change.

// --- 0x0896108C -------------------------------------------------------------------------------------------------------
// (self, element): inserts the 0x30-byte element into the pointer list self (the array pointer at +0, the used count at
// +4, the size at +8) ordered by the float at +0xC of every element. The element's content is copied into an element
// slot the insertion frees, the pointers between the slot and the end move one place; with no free slot (the array full)
// the pointers from the front rotate instead, so the first slot takes the element. v0 is the new size (+1 path) or the
// last word the copy loaded (the rotating paths), and 0 for a front insert into a full array (which writes nothing).

// --- 0x08959C9C -------------------------------------------------------------------------------------------------------
// (a0 = the two words 0x08959180 takes, a1 = the packet whose first word is its id, a2 = the new id): an id of 0 or -1
// is ignored (v0 = 1). 0x08959180(a0[0], byte of a0[8]) gives the record; when the record's id at +4 already is the
// packet's, nothing else happens (v0 = that id). Otherwise the record's blobs move (its +0x38 to +0x70, its +4 block to
// +0x3C with its +0x34 after it), the packet's 0x30-byte block lands at +4 with its +0x30 word at +0x34, +0x38 = the new
// id and a -1 id at +0 is replaced. The state at +0xA0 then selects: 0 returns -1, 3 returns 1, 1 stores 2 and returns
// 2; anything else accumulates the deltas at +0xA4..+0xD0 (the counters past 0x258 / 0x5DC / 0x708 included), stores the
// count + 1 at +0xA4 and the delta at +0xCC, and returns the count + 1.

// --- 0x08860890 -------------------------------------------------------------------------------------------------------
// (self): walks the four slots k = 0..3 of the records at self + 0x4120 (0x50 bytes each, `slot`); nothing happens and
// v0 = 0 when self[0x3F50] is null, v0 = 4 at the end. A slot whose byte at +0x18 is set: `a` = 0x088F8A14(self[0x5B4], k)
// and, unless it is -1 or already the slot's +0x24, 0x08860664(self, k, a). A slot whose byte is clear: the entry
// `entry` = self[0x3F50][0] + 392 * (signed halfword at +0x1E); with its byte +0x1A set, two rounds j = 0, 1 over the
// words entry[0x44 + 4j] — a word that is -1 or k, or whose 0x088DC90C(self[0x5AC], word) is not 3, is skipped; else
// 0x08860740(self, k, 0) for the round the slot's +0x24 names, 0x0885D9C8(entry, j), then the frame's two 0x30-byte
// buffers are built (0x088A79AC(sp, 0), 0x08897B8C on +0x40 and +0x70), 0x08866510(slot[0x44], slot[0x48], sp+8, sp,
// sp+0x40), the byte sp[8 + j + 0x20] = 0xFF, 0x088661B8(..., signed byte sp[0x12], sp+0x40), the buffers are released
// (0x088978B4 on +0x70 and +0x40) and 0x088A7548(sp). Then the halfword self[0x3E84 + 2k] != -1 gives
// 0x088D69D0(self[0x5AC], k, halfword, 1) and the halfword becomes -1, and the byte self[0x3E8C + k] != 0 gives
// 0x088DA550(self[0x5AC], k, word(entry + 4 * slot[0x24] + 0x44), slot[0x24]) and the byte becomes 0.
} // namespace
} // namespace new_batch_main_451
} // namespace gt::game

#define MAIN451(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_451::name, gt::ReturnKind::kind)

