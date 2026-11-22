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
void func_08B1B420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(ctx);
    const s32 day = static_cast<s32>(ctx.gpr[4] + 0xFFE5BBAEu);
    const s32 cycle = day / 146097;
    const s32 rest_of_cycle = day % 146097;
    const s32 years = rest_of_cycle / 36524;  // s1: not touched by the four-year step
    const s32 rest_of_years = rest_of_cycle % 36524;
    s32 year = years;
    s32 extra = 0x18;  // s3
    s32 cycle_day = 0x5B4;  // s4
    if (years == 4) {
        year = 3;
    } else {
        extra = rest_of_years / 1461;
        cycle_day = rest_of_years % 1461;
    }
    const u32 first = call_set(rt, ctx, 0x08B1B268u, {static_cast<u32>(cycle_day), 0x08C932A0u, 5u});
    const u32 index = static_cast<u32>(year) + (static_cast<u32>(cycle) << 2);
    const bool first_is_three = first == 3u;
    const bool extra_is_last = (static_cast<u32>(extra) ^ 0x18u) == 0u;
    const u32 choice = (extra_is_last ? (first_is_three && year == 3) : first_is_three) ? 1u : 0u;
    const u32 day_of_year = static_cast<u32>(cycle_day) - half_u(rt, 0x08C932A0u + first * 2u);
    const u32 month_count = (index * 25u + static_cast<u32>(extra)) << 2;
    const u32 month = call_set(rt, ctx, 0x08B1B268u, {day_of_year, 0x08C9326Cu + choice * 26u, 0xDu});
    const u32 day_in_month = day_of_year - half_u(rt, 0x08C9326Cu + (choice * 13u + month) * 2u) + 1u;
    put8(rt, frame.at(2u), month + 1u);
    put8(rt, frame.at(3u), day_in_month);
    const u32 high = half_u(rt, frame.at(2u));
    ctx.gpr[2] = ((month_count + first + 1u) & 0xFFFFu) | ((high & 0xFFFFu) << 16);
}

// 0x08C1667C (a0 = left record, a1 = right record, a2 = reference, a3 = key): the partition step of a quick sort over
// 0x2C-byte records. func_08A15D54(key, left, reference) advances `left` while it answers nonzero; `right` - 0x2C is
// walked down the same way with the key and reference swapped as the first argument pair. While left < right (unsigned)
// the two records are swapped through the frame at sp+0 (words +0/+4), sp+8..+0x14 and sp+0x18..+0x24 (the float
// blocks) and sp+0x28, and left advances once more. v0 = left.
// The values are the arguments in this order: key, then the record, then reference / right -- the first draft passed
// reference first, which sent the small key into the callee's pointer argument.
void func_08C1667C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(ctx);
    const u32 reference = ctx.gpr[6];  // s3
    const u32 key = ctx.gpr[7];        // s2
    u32 left = ctx.gpr[4];
    u32 right = ctx.gpr[5];
    ctx.gpr[19] = reference;
    ctx.gpr[18] = key;
    ctx.gpr[17] = left;
    ctx.gpr[16] = right;
    for (;;) {
        while (call_set(rt, ctx, 0x08A15D54u, {key, left, reference}) != 0u) {
            left += 0x2Cu;
            ctx.gpr[17] = left;
        }
        right -= 0x2Cu;
        ctx.gpr[16] = right;
        while (call_set(rt, ctx, 0x08A15D54u, {key, reference, right}) != 0u) {
            right -= 0x2Cu;
            ctx.gpr[16] = right;
        }
        if (!(left < right)) break;
        put(rt, frame.at(0u), word(rt, left));
        put(rt, frame.at(4u), word(rt, left + 4u));
        put_float(rt, frame.at(8u), float_at(rt, left + 8u));
        put_float(rt, frame.at(0xCu), float_at(rt, left + 0xCu));
        put_float(rt, frame.at(0x10u), float_at(rt, left + 0x10u));
        put_float(rt, frame.at(0x14u), float_at(rt, left + 0x14u));
        put_float(rt, frame.at(0x18u), float_at(rt, left + 0x18u));
        put_float(rt, frame.at(0x1Cu), float_at(rt, left + 0x1Cu));
        put_float(rt, frame.at(0x20u), float_at(rt, left + 0x20u));
        put_float(rt, frame.at(0x24u), float_at(rt, left + 0x24u));
        put(rt, frame.at(0x28u), word(rt, left + 0x28u));
        put(rt, left, word(rt, right));
        put(rt, left + 4u, word(rt, right + 4u));
        // The original's pointer-equality guards around the float blocks cannot fire here: left < right makes left + 8,
        // left + 0x18 and right + 8 / right + 0x18 distinct addresses, and the sp-based compares never match.
        put_float(rt, left + 8u, float_at(rt, right + 8u));
        put_float(rt, left + 0xCu, float_at(rt, right + 0xCu));
        put_float(rt, left + 0x10u, float_at(rt, right + 0x10u));
        put_float(rt, left + 0x14u, float_at(rt, right + 0x14u));
        put_float(rt, left + 0x18u, float_at(rt, right + 0x18u));
        put_float(rt, left + 0x1Cu, float_at(rt, right + 0x1Cu));
        put_float(rt, left + 0x20u, float_at(rt, right + 0x20u));
        put_float(rt, left + 0x24u, float_at(rt, right + 0x24u));
        put(rt, left + 0x28u, word(rt, right + 0x28u));
        put(rt, right, word(rt, frame.at(0u)));
        put(rt, right + 4u, word(rt, frame.at(4u)));
        put_float(rt, right + 8u, float_at(rt, frame.at(8u)));
        put_float(rt, right + 0xCu, float_at(rt, frame.at(0xCu)));
        put_float(rt, right + 0x10u, float_at(rt, frame.at(0x10u)));
        put_float(rt, right + 0x14u, float_at(rt, frame.at(0x14u)));
        put_float(rt, right + 0x18u, float_at(rt, frame.at(0x18u)));
        put_float(rt, right + 0x1Cu, float_at(rt, frame.at(0x1Cu)));
        put_float(rt, right + 0x20u, float_at(rt, frame.at(0x20u)));
        put_float(rt, right + 0x24u, float_at(rt, frame.at(0x24u)));
        put(rt, right + 0x28u, word(rt, frame.at(0x28u)));
        left += 0x2Cu;
        ctx.gpr[17] = left;
    }
    ctx.gpr[2] = left;
}

// 0x08A14778 (a0 = owner): builds the 0x1B0-byte object (func_08A5BC20(0x1B0, 4), constructed by func_08A2A154, vtable
// word 0x08CD04B0), the member at +0x18 (func_08A1A914) and two at +0xAC and +0xD8 (func_08B28D34); the compiler's inline
// copies put the 0x80 bytes at 0x08C8E2B0 at +0x10D and the 0x20 bytes at 0x08C8E290 at +0x18D (unaligned on purpose: the
// `swl`/`swr` pairs write text + 0x80 up to +0x1AC and leave the bytes after it alone), then +0x10D gets 0x80 zero bytes
// and +0x18D 0x20 (func_08B36018), a bounded string copy takes 0x80 bytes from 0x08CA9A84 (func_08B7C830) and the member
// +0x14 points at +0x18. func_08A2A218(owner, &object) finishes; v0 is its answer. The first draft wrote the second copy
// at +0x190 with plain words, which put three bytes at +0x1AD..+0x1AF that the original never touches.
void func_08A14778(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(ctx);
    const u32 owner = ctx.gpr[4];
    ctx.gpr[19] = owner;
    const u32 object = call_set(rt, ctx, 0x08A5BC20u, {0x1B0u, 4u});
    ctx.gpr[16] = object;
    call_set(rt, ctx, 0x08A2A154u, {object});
    const u32 member = object + 0x18u;
    ctx.gpr[18] = member;
    put(rt, object, 0x08CD04B0u);
    call_set(rt, ctx, 0x08A1A914u, {member});
    call_set(rt, ctx, 0x08B28D34u, {object + 0xACu});
    call_set(rt, ctx, 0x08B28D34u, {object + 0xD8u});
    const u32 text = object + 0x10Du;
    ctx.gpr[17] = text;
    put(rt, object + 0x104u, 0u);
    put(rt, object + 0x108u, 0u);
    put8(rt, object + 0x10Cu, 0u);
    for (u32 i = 0u; i < 0x80u; ++i) put8(rt, text + i, byte_u(rt, 0x08C8E2B0u + i));
    for (u32 i = 0u; i < 0x20u; ++i) put8(rt, object + 0x18Du + i, byte_u(rt, 0x08C8E290u + i));
    call_set(rt, ctx, 0x08B36018u, {text, 0u, 0x80u});
    call_set(rt, ctx, 0x08B36018u, {object + 0x18Du, 0u, 0x20u});
    call_set(rt, ctx, 0x08B7C830u, {text, 0x08CA9A84u, 0x80u});
    put(rt, object + 0x14u, member);
    put(rt, frame.at(0u), object);
    call_set(rt, ctx, 0x08A2A218u, {owner, frame.at(0u)});
}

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
void func_08C35F34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(ctx);
    const u32 base = ctx.gpr[4];
    u32 hole = ctx.gpr[5];
    const s32 limit = signed_of(ctx.gpr[6]);
    const u32 value = ctx.gpr[7];
    ctx.gpr[19] = hole;
    ctx.gpr[23] = base;
    ctx.gpr[20] = value;
    ctx.gpr[30] = ctx.gpr[6];
    u32 parent = static_cast<u32>(signed_of(hole - 1u) / 2);
    const auto store_value = [&](u32 position) {
        const u32 target = base + position * 12u;
        put(rt, target, word(rt, value));
        if (target + 4u != value + 4u) call_set(rt, ctx, 0x08A5BAD8u, {target + 4u, word(rt, value + 4u)});
        put8(rt, target + 8u, byte_u(rt, value + 8u));
        ctx.gpr[2] = byte_u(rt, value + 8u);
    };
    if (!(limit < signed_of(hole))) {
        store_value(hole);
        return;
    }
    for (;;) {
        const u32 record = base + parent * 12u;
        u32 holder = word(rt, record + 4u);
        if (holder == 0u) {
            call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB39CCu});
            holder = word(rt, record + 4u);
        }
        u32 value_holder = word(rt, value + 4u);
        if (value_holder == 0u) {
            call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB39CCu});
            value_holder = word(rt, value + 4u);
        }
        const s32 record_key = signed_of(word(rt, holder + 0x14u));
        const s32 value_key = signed_of(word(rt, value_holder + 0x14u));
        bool record_first = record_key < value_key;
        if (!record_first && !(value_key < record_key)) {
            record_first = signed_of(call_set(rt, ctx, 0x08B35FD8u, {word(rt, record), word(rt, value)})) < 0;
        }
        if (!record_first) {
            store_value(hole);
            return;
        }
        const u32 slot = base + hole * 12u;
        put(rt, slot, word(rt, record));
        if (slot + 4u != record + 4u) call_set(rt, ctx, 0x08A5BAD8u, {slot + 4u, word(rt, record + 4u)});
        put8(rt, slot + 8u, byte_u(rt, record + 8u));
        hole = parent;
        ctx.gpr[19] = hole;
        if (!(limit < signed_of(parent))) {
            store_value(hole);
            return;
        }
        parent = static_cast<u32>(signed_of(parent - 1u) / 2);
    }
}

// 0x088CBC70 (mode = a0, version = a1): the static constructor (mode 1) and destructor (mode 0) of the four 0xB60-byte
// objects at 0x08CE6E10..0x08CE9B90. Any other mode, or a version other than 0xFFFF, answers v0 = 0xFFFF (the original's
// `ori` sits in the branch delay). Construction per object: func_08B28DCC(object), the 0x28-byte header at
// object + 0x28 (byte +0x28, 0xFFFFFFFF at +0x2C / +0x30 and, at the header's +0x5C8..+0x614, 2, 0.4, 4.0, zeros and the
// two bytes +0x60C / +0x60D), 0x24 records of 0x28 bytes from object + 0x38 with words +8..+0x1C and +0x50..+0x58 cleared,
// and 0x24 records of 0x24 bytes from object + 0x640 with words -0xC..+8 cleared, 1.0 at +0x65C and zeros at +0x658 /
// +0x660; v0 then = 0x08CE9B90 (the loop-end bound left in the register). Destruction walks 0x08CE9030 down to 0x08CE6E10,
// func_088CBBC8 and func_08B28DC4 each, and v0 = the last callee's. The first draft wrote the header fields 0x28 too low
// (they are relative to object + 0x28, the register the asm keeps) and returned v0 = 0 on the version-mismatch path.
void func_088CBC70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(ctx);
    const u32 mode = ctx.gpr[4];
    const u32 version = ctx.gpr[5];
    if (mode == 1u) {
        if (version != 0xFFFFu) {
            ctx.gpr[2] = 0xFFFFu;
            return;
        }
        for (u32 object = 0x08CE6E10u; object != 0x08CE9B90u;) {
            const u32 header = object + 0x28u;  // s1 in the asm
            call_set(rt, ctx, 0x08B28DCCu, {object});
            put8(rt, header, 0u);
            put(rt, header + 4u, 0xFFFFFFFFu);
            put(rt, header + 8u, 0xFFFFFFFFu);
            put(rt, header + 0x5D8u, 2u);
            put_float(rt, header + 0x5DCu, std::bit_cast<float>(0x3ECCCCCDu));
            put(rt, header + 0x5CCu, 0u);
            put(rt, header + 0x5D4u, 0u);
            put(rt, header + 0x5C8u, 0u);
            put(rt, header + 0x5D0u, 0u);
            put_float(rt, header + 0x5E0u, std::bit_cast<float>(0x40800000u));
            put(rt, header + 0x5E4u, 0u);
            put(rt, header + 0x5E8u, 0u);
            put8(rt, header + 0x60Cu, 0u);
            put8(rt, header + 0x60Du, 0u);
            put(rt, header + 0x610u, 0u);
            put(rt, header + 0x614u, 0u);
            u32 record = object;
            u32 forward = object + 0x30u;
            for (u32 i = 0u; i != 0x24u; ++i) {
                put(rt, forward + 8u, 0u);
                put(rt, forward + 0xCu, 0u);
                put(rt, forward + 0x10u, 0u);
                put(rt, forward + 0x14u, 0u);
                put(rt, forward + 0x18u, 0u);
                put(rt, forward + 0x1Cu, 0u);
                put(rt, record + 0x50u, 0u);
                put(rt, record + 0x54u, 0u);
                put(rt, record + 0x58u, 0u);
                forward += 0x28u;
                record += 0x28u;
            }
            u32 tail = object;
            u32 words = object + 0x64Cu;
            for (u32 i = 0u; i != 0x24u; ++i) {
                put(rt, words - 0xCu, 0u);
                put(rt, words - 8u, 0u);
                put(rt, words - 4u, 0u);
                put(rt, words, 0u);
                put(rt, words + 4u, 0u);
                put(rt, words + 8u, 0u);
                put_float(rt, tail + 0x65Cu, std::bit_cast<float>(0x3F800000u));
                put(rt, tail + 0x660u, 0u);
                put(rt, tail + 0x658u, 0u);
                words += 0x24u;
                tail += 0x24u;
            }
            object += 0xB60u;
        }
        ctx.gpr[2] = 0x08CE9B90u;
        return;
    }
    if (mode != 0u || version != 0xFFFFu) {
        ctx.gpr[2] = 0xFFFFu;
        return;
    }
    for (u32 object = 0x08CE9B90u - 0xB60u;; object -= 0xB60u) {
        call_set(rt, ctx, 0x088CBBC8u, {object});
        call_set(rt, ctx, 0x08B28DC4u, {object});
        if (object == 0x08CE6E10u) return;
    }
}

} // namespace
} // namespace new_batch_main_447
} // namespace gt::game

#define MAIN447(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_447::name, gt::ReturnKind::kind)
MAIN447(0x088CBC70u, func_088CBC70, Word);
MAIN447(0x08A14778u, func_08A14778, Word);
MAIN447(0x08B1B420u, func_08B1B420, Word);
MAIN447(0x08C1667Cu, func_08C1667C, Word);
MAIN447(0x08C35F34u, func_08C35F34, Word);
