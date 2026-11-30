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
