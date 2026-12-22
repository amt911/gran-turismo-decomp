// Hot batch 203: thirty-eight-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_203 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// `ins value, source, position, 1`: the bit at `position` replaced by source's lowest bit.
constexpr std::uint32_t ins(std::uint32_t value, std::uint32_t source, unsigned position) {
    return (value & ~(1u << position)) | ((source & 1u) << position);
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}
// `div`: lo the quotient, hi the remainder, both toward zero; INT_MIN / -1 gives INT_MIN and 0 (no host trap), and a
// zero divisor leaves hi = the dividend and lo = -1 (dividend >= 0) or 1, as Allegrex does.
void divide(psprecomp::AllegrexContext &ctx, std::uint32_t dividend, std::uint32_t divisor) {
    const auto a = static_cast<std::int32_t>(dividend);
    const auto b = static_cast<std::int32_t>(divisor);
    if (b == 0) { ctx.lo = a >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = dividend; return; }
    if (b == -1) { ctx.lo = static_cast<std::uint32_t>(0u - dividend); ctx.hi = 0u; return; }
    ctx.lo = static_cast<std::uint32_t>(a / b);
    ctx.hi = static_cast<std::uint32_t>(a % b);
}
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// The same inside a frame of `bytes` (`addiu sp, sp, -bytes; sw ra; jal; ...; jr ra`).
void call_with(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t bytes) {
    GuestFrame frame(ctx, bytes);
    call_here(rt, ctx, target);
}

using u32 = std::uint32_t;
using s32 = std::int32_t;
// A `jal` with a0.. loaded from `arguments` first (the registers the original sets before it); v0 / v1 / f0 as the callee left them.
u32 call_args(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// A `lw v0, slot(vtable); jalr v0` call: v0 holds the target when the callee starts.
u32 call_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = target;
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}

// The scaled twin of a bound member call: the first {function +0x14, adjustment +0x18} pair is called on a1 (+ the adjustment; an
// odd one marks a virtual slot) with f12 untouched, its result is the object the second pair (+0x24 / +0x28) is resolved on and
// that one is tail called with (this', result) and f12 = the original scale.
void call_member_scaled_then_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 base = ctx.gpr[5];
    const float scale = ctx.fpr[12];
    u32 target = 0u;
    u32 second_this = 0u;
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 adjust = word(rt, self + 0x18u);
        const u32 adjusted = base + static_cast<u32>(static_cast<s32>(adjust) >> 1);
        const u32 function = word(rt, self + 0x14u);
        u32 callee = function;
        if ((adjust & 1u) != 0u) callee = word(rt, word(rt, adjusted) + function);
        result = call_virtual(rt, ctx, callee, {adjusted, base, function});
        const u32 second_adjust = word(rt, self + 0x28u);
        const u32 shifted = static_cast<u32>(static_cast<s32>(second_adjust) >> 1);
        second_this = result + shifted;
        if ((second_adjust & 1u) != 0u) {
            const u32 second_function = word(rt, self + 0x24u);
            ctx.gpr[3] = second_function;
            ctx.gpr[2] = word(rt, second_this) + second_function;
            target = word(rt, ctx.gpr[2]);
        } else {
            target = word(rt, self + 0x24u);
            ctx.gpr[3] = shifted;
            ctx.gpr[2] = 0u;
        }
        ctx.gpr[25] = target;
        ctx.fpr[12] = scale;
    }
    tail_call(ctx, target, {second_this, result});
}
// Finds the record of 0xA4 bytes (count at +0x1480) whose name (the record's first bytes) equals a1 (0x08B35FD8 answers 0 for
// equal) and answers the address of its member at `field`; 0 when none matches.
void find_record_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 field) {
    const u32 table = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const s32 count = static_cast<s32>(word(rt, table + 0x1480u));
    ctx.gpr[2] = 0u;
    // (the original also tests the index < 0, which cannot happen: it counts up from 0 and stops at `count`.)
    for (s32 index = 0; index < count; ++index) {
        const u32 offset = static_cast<u32>(index) * 0xA4u;
        if (call_args(rt, ctx, 0x08B35FD8u, {table + offset, key}) == 0u) {
            ctx.gpr[2] = table + offset + field;
            return;
        }
        ctx.gpr[2] = 0u;
    }
}
// For each of the object's entries (virtual +0x1C8 gives the count, asked again every round, so it runs `count` rounds) the
// 0x60-byte record at (*(self + 0xA8) + index * 0x60 + `member`) is assigned from a1 (0x089641C4, plus the word at +0x10)
// unless it is a1 itself.
void assign_records(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 member) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    u32 offset = 0u;
    s32 index = 0;
    for (;;) {
        const s32 count = static_cast<s32>(call_virtual(rt, ctx, word(rt, word(rt, self) + 0x1C8u), {self}));
        const bool more = index < count;
        ++index;
        ctx.gpr[2] = more ? 1u : 0u;
        if (!more) break;
        const u32 slot = word(rt, self + 0xA8u) + offset + member;
        ctx.gpr[4] = slot;
        ctx.gpr[5] = source;
        offset += 0x60u;
        if (source != slot) {
            call_args(rt, ctx, 0x089641C4u, {slot, source});
            put(rt, slot + 0x10u, word(rt, source + 0x10u));
        }
    }
}
// `a2 > 0`: 0x088435A8(frame +0, a1) fills a scratch handle, 0x08843404(handle) finds a record, and the virtual `slot` of the object
// at *a3 (a null one is reported by 0x08A5BB7C, as the handle is) is stored in it at `offset` (a word, or a byte); scratch released.
void store_answer_in_record(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot, u32 offset, bool as_byte) {
    const u32 count = ctx.gpr[6];
    const u32 list = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[4] = frame.at(0u);
    if (static_cast<s32>(count) <= 0) return;
    call_args(rt, ctx, 0x088435A8u, {frame.at(0u)});
    const u32 handle = word(rt, frame.at(0u));
    ctx.gpr[4] = 0x08C9C7CCu;
    if (handle == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 record = call_args(rt, ctx, 0x08843404u, {handle});
    const u32 object = word(rt, list);
    ctx.gpr[4] = 0x08C9C7C4u;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 answer = call_virtual(rt, ctx, word(rt, word(rt, object) + slot), {object});
    if (as_byte) rt.memory().store8(record + offset, static_cast<std::uint8_t>(answer));
    else put(rt, record + offset, answer);
    call_args(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// Copies the scratch string `temp` into `destination` (0x08A5BAD8) unless it is the same one, then releases it (0x08A5B9EC).
void assign_string_and_release(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 destination, u32 temp) {
    ctx.gpr[4] = destination;
    if (destination != temp) call_args(rt, ctx, 0x08A5BAD8u, {destination, word(rt, temp)});
    call_args(rt, ctx, 0x08A5B9ECu, {temp});
}

using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them where the asm
// does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives
// the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

u32 signed_byte(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
}
u32 signed_half(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Shared body of 0x08841D04, 0x08841D9C, 0x08841E34, 0x08841F80, 0x088420B0, 0x08842908 (they differ only in `field`): a scratch
// word at sp+4 is filled by 0x088418B4 and read as a handle (0x08A5BB7C with 0x08C9C584 if none), the record is 0x0884177C(handle),
// and the byte-swapped word at +field of 0x0888EB9C(record) is assigned to the string at `destination` through the frame's
// temporary (0x08A85B1C formats it; 0x08A5BAD8 copies unless it is the same one); the scratch and the temporary are released.
void record_field_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 destination, u32 field) {
    const u32 scratch = frame.at(4u);
    const u32 result_slot = frame.at(0u);
    ctx.gpr[4] = scratch;
    call_here(rt, ctx, 0x088418B4u);
    const u32 handle = word(rt, scratch);
    ctx.gpr[4] = 0x08C9C584u;
    if (handle == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = handle;
    call_here(rt, ctx, 0x0884177Cu);
    const u32 record = ctx.gpr[2];
    ctx.gpr[4] = scratch;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = record;
    call_here(rt, ctx, 0x0888EB9Cu);
    ctx.gpr[5] = __builtin_bswap32(word(rt, ctx.gpr[2] + field));
    ctx.gpr[4] = result_slot;
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[4] = destination;
    if (destination != result_slot) {
        ctx.gpr[5] = word(rt, result_slot);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = result_slot;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Shared body of 0x08A0255C, 0x08A025F4 and 0x089C7090: a handle from `open` (a0 = sp+8), its object (0x08CA8B14-style `fallback`
// when the handle is null, 0x08A5BB7C reports it), `record` of the object gives the value that `store` (a1 = sp) writes to the
// frame's string at `destination` unless it is the same temporary (0x08A5BAD8), and the handle and the temporary are released.
void record_string_and_release(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 destination,
                              u32 open, u32 fallback, u32 record, u32 store) {
    const u32 handle_slot = frame.at(8u);
    const u32 temp = frame.at(4u);
    const u32 result_slot = frame.at(0u);
    ctx.gpr[4] = handle_slot;
    call_here(rt, ctx, open);
    const u32 object = word(rt, handle_slot);
    ctx.gpr[4] = fallback;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = object;
    call_here(rt, ctx, record);
    ctx.gpr[4] = temp;
    ctx.gpr[5] = result_slot;
    put(rt, result_slot, ctx.gpr[2]);
    call_here(rt, ctx, store);
    ctx.gpr[4] = destination;
    if (destination != temp) {
        ctx.gpr[5] = word(rt, temp);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = handle_slot;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Shared body of 0x0882F708 and 0x0883916C: a handle from `open` (a0 = sp+4; `fallback` reported by 0x08A5BB7C when null), the record
// from `record(object)`, then the pair from `pair(record)` gives a2 = v0 and a3 = v1 of 0x08A5DEE8, which formats the frame's string;
// it is assigned to `destination` (0x08A5BAD8 unless it is the same one) and released.
void record_pair_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 destination,
                        u32 open, u32 fallback, u32 record, u32 pair) {
    const u32 scratch = frame.at(4u);
    const u32 result_slot = frame.at(0u);
    ctx.gpr[4] = scratch;
    call_here(rt, ctx, open);
    const u32 object = word(rt, scratch);
    ctx.gpr[4] = fallback;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = object;
    call_here(rt, ctx, record);
    const u32 rec = ctx.gpr[2];
    ctx.gpr[4] = scratch;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = rec;
    call_here(rt, ctx, pair);
    ctx.gpr[6] = ctx.gpr[2];
    ctx.gpr[7] = ctx.gpr[3];
    ctx.gpr[4] = result_slot;
    call_here(rt, ctx, 0x08A5DEE8u);
    ctx.gpr[4] = destination;
    if (destination != result_slot) {
        ctx.gpr[5] = word(rt, result_slot);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = result_slot;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Shared body of 0x08C70314 and 0x08C703AC: stores 0 in the byte flag at a0 and the source a1 at +4 of the flag's object, then finds
// the subobject at a1 + (its vtable's offset -0xC); when that subobject has a hook (+0x70) and no entry (+0x14), 0x08C70238 runs first.
// The link of the subobject (+0x14) decides: non-zero is tail called at 0x08C54CFC with (subobject, link | 4), zero stores 1 in the flag.
void object_flag_and_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 flag = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        u32 vtable = word(rt, source);
        store8(flag, static_cast<std::uint8_t>(0u));
        const u32 displaced = source + word(rt, vtable - 0xCu);
        put(rt, flag + 4u, source);
        if (word(rt, displaced + 0x70u) != 0u && word(rt, displaced + 0x14u) == 0u) {
            ctx.gpr[4] = word(rt, displaced + 0x70u);
            ctx.gpr[2] = 0u;
            call_here(rt, ctx, 0x08C70238u);
            vtable = word(rt, source);
        }
        const u32 object = source + word(rt, vtable - 0xCu);
        const u32 link = word(rt, object + 0x14u);
        ctx.gpr[2] = object;
        ctx.gpr[3] = link;
        ctx.gpr[4] = object;
        ctx.gpr[5] = link | 4u;
        if (link != 0u) {
            tail = true;
        } else {
            ctx.gpr[2] = 1u;
            store8(flag, static_cast<std::uint8_t>(1u));
        }
    }
    if (tail) jump(ctx, 0x08C54CFCu);
}
// Shared body of 0x08C5DCF8 and 0x08C5DDD8: a0 is an object whose flag (a3 != 0) is stored at +4, its vtable is 0x08CDB7F0 and +8 is
// cleared; then 0x08B35F60(a2) gives n, 0x08B6461C(n + 1) gives the slot, 0x08B79A88(slot, a2, n + 1) and the slot at +0x10, and
// 0x08B610C0(object, a1) finishes it.
void build_chain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 first_arg = ctx.gpr[5];
    const u32 second_arg = ctx.gpr[6];
    const u32 flag = ctx.gpr[7] != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}});
    ctx.gpr[7] = flag;
    put(rt, object + 4u, flag);
    put(rt, object, 0x08CDB7F0u);
    put(rt, object + 8u, 0u);
    ctx.gpr[4] = second_arg;
    call_here(rt, ctx, 0x08B35F60u);
    const u32 count = ctx.gpr[2] + 1u;
    ctx.gpr[4] = count;
    call_here(rt, ctx, 0x08B6461Cu);
    const u32 slot = ctx.gpr[2];
    ctx.gpr[4] = slot;
    ctx.gpr[5] = second_arg;
    ctx.gpr[6] = count;
    call_here(rt, ctx, 0x08B79A88u);
    put(rt, object + 0x10u, slot);
    ctx.gpr[5] = first_arg;
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08B610C0u);
}
// Shared body of 0x08BDDAD8 and 0x08BDDBA0 (the callee differs): copies the source a2 into the destination a1 two bytes at a time, as
// many pairs as (word(a0+4) - a2) / 2 (signed), then `callee(word(a0+4), frame)` runs, and word(a0+4) drops by (a2 - a1) rounded down
// to even; a1 is returned.
void copy_pairs_and_trim(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 callee) {
    const u32 object = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 source_start = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}});
    const s32 pairs = static_cast<s32>(word(rt, object + 4u) - source_start) >> 1;
    ctx.gpr[8] = static_cast<u32>(pairs);
    u32 source = source_start;
    u32 out = destination;
    if (pairs > 0) {
        for (s32 i = 0; i < pairs; ++i) {
            store8(out, load8(source));
            store8(out + 1u, load8(source + 1u));
            source += 2u;
            out += 2u;
        }
        ctx.gpr[7] = static_cast<u32>(pairs);
    }
    ctx.gpr[5] = word(rt, object + 4u);
    ctx.gpr[6] = frame.at(0u);
    ctx.gpr[4] = out;
    call_here(rt, ctx, callee);
    const u32 remaining = word(rt, object + 4u) - ((source_start - destination) & ~1u);
    put(rt, object + 4u, remaining);
    ctx.gpr[3] = remaining;
    ctx.gpr[2] = destination;
}
// Stores the named field 0x10 of the record of the string handle in a0 (see record_field_string).
void func_08841D04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088418B4u); G[4] = 0x08C9C584u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884177Cu); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0888EB9Cu); G[5] = word(rt, G[2] + 0x10u); G[4] = frame.at(0u); G[5] = __builtin_bswap32(G[5]); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B8C4A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_scaled_then_tail(rt, ctx);
}
// func_08B8C4A8 with other constants:
void func_08BFC708(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_scaled_then_tail(rt, ctx);
}
// func_08B8C4A8 with other constants:
void func_08BEB1D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_scaled_then_tail(rt, ctx);
}
void func_08BF0418(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_scaled_then_tail(rt, ctx);
}
void func_08BF2794(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_scaled_then_tail(rt, ctx);
}
void func_08C03D38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_scaled_then_tail(rt, ctx);
}
void func_08C05A68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_scaled_then_tail(rt, ctx);
}
void func_08C0780C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_scaled_then_tail(rt, ctx);
}
void func_08C08A9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_scaled_then_tail(rt, ctx);
}
void func_08C0A2FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_scaled_then_tail(rt, ctx);
}
void func_08C13590(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_scaled_then_tail(rt, ctx);
}
// Stores a value from the object returned by 0x089C5850 into the string at a0 (see record_string_and_release).
void func_089C7090(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(8u); G[18] = G[4]; G[4] = G[19]; G[17] = frame.at(4u); call_here(rt, ctx, 0x089C5850u); G[4] = 0x08CA63A0u; G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089C4FD4u); G[4] = G[17]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08977AE4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Flags a subobject of a1 into the byte at a0 and tail calls 0x08C54CFC when it has a link (see object_flag_and_tail).
void func_08C70314(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[3] = word(rt, G[5]); store8(G[4], 0u); G[2] = word(rt, G[3] - 0xCu); put(rt, G[17] + 4u, G[5]); G[2] = G[5] + G[2]; G[4] = word(rt, G[2] + 0x70u); G[16] = G[5]; if (G[4] != 0u) { G[2] = word(rt, G[2] + 0x14u); if (G[2] == 0u) { call_here(rt, ctx, 0x08C70238u); G[3] = word(rt, G[16]); } } G[2] = word(rt, G[3] - 0xCu); G[2] = G[16] + G[2]; G[3] = word(rt, G[2] + 0x14u); G[4] = G[2]; G[5] = G[3] | 4u; if (G[3] != 0u) tail = true; else { G[2] = 1u; store8(G[17], G[2]); } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08C54CFCu); }
// Builds the chain of objects at a0 (see build_chain).
void func_08C5DCF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    build_chain(rt, ctx);
}
// Copies the source a2 into a1 two bytes at a time and trims the length at a0 (see copy_pairs_and_trim), callee 0x08B8CF98.
void func_08BDDAD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_pairs_and_trim(rt, ctx, 0x08B8CF98u);
}
void func_08AB7EC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    find_record_member(rt, ctx, 0x80u);
}
// As 0x08841D04, reading the field at +0x14.
void func_08841D9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088418B4u); G[4] = 0x08C9C584u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884177Cu); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0888EB9Cu); G[5] = word(rt, G[2] + 0x14u); G[4] = frame.at(0u); G[5] = __builtin_bswap32(G[5]); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// As 0x08841D04, reading the field at +0x68.
void func_08841E34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088418B4u); G[4] = 0x08C9C584u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884177Cu); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0888EB9Cu); G[5] = word(rt, G[2] + 0x68u); G[4] = frame.at(0u); G[5] = __builtin_bswap32(G[5]); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// As 0x08841D04, reading the field at +0xD8.
void func_08841F80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088418B4u); G[4] = 0x08C9C584u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884177Cu); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0888EB9Cu); G[5] = word(rt, G[2] + 0xD8u); G[4] = frame.at(0u); G[5] = __builtin_bswap32(G[5]); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// As 0x08841D04, reading the field at +0x64.
void func_088420B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088418B4u); G[4] = 0x08C9C584u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884177Cu); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0888EB9Cu); G[5] = word(rt, G[2] + 0x64u); G[4] = frame.at(0u); G[5] = __builtin_bswap32(G[5]); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// As 0x08841D04, reading the field at +0x6C.
void func_08842908(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088418B4u); G[4] = 0x08C9C584u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884177Cu); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0888EB9Cu); G[5] = word(rt, G[2] + 0x6Cu); G[4] = frame.at(0u); G[5] = __builtin_bswap32(G[5]); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scaled member call then tail call (see call_member_scaled_then_tail).
void func_08BFFE28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_scaled_then_tail(rt, ctx);
}
// Scaled member call then tail call, as 0x08BFFE28 (see call_member_scaled_then_tail).
void func_08C0B5DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_scaled_then_tail(rt, ctx);
}
void func_08C1015C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_scaled_then_tail(rt, ctx);
}
// Stores the value of the object at the handle into the string at a0 (see record_string_and_release).
void func_08A0255C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(8u); G[18] = G[4]; G[4] = G[19]; G[17] = frame.at(4u); call_here(rt, ctx, 0x08A01338u); G[4] = 0x08CA8B14u; G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A00B0Cu); G[4] = G[17]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// As 0x08A0255C with 0x08A0095C as the record function.
void func_08A025F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(8u); G[18] = G[4]; G[4] = G[19]; G[17] = frame.at(4u); call_here(rt, ctx, 0x08A01338u); G[4] = 0x08CA8B14u; G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A0095Cu); G[4] = G[17]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// As 0x08C70314 (same code, another copy in the binary).
void func_08C703AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[3] = word(rt, G[5]); store8(G[4], 0u); G[2] = word(rt, G[3] - 0xCu); put(rt, G[17] + 4u, G[5]); G[2] = G[5] + G[2]; G[4] = word(rt, G[2] + 0x70u); G[16] = G[5]; if (G[4] != 0u) { G[2] = word(rt, G[2] + 0x14u); if (G[2] == 0u) { call_here(rt, ctx, 0x08C70238u); G[3] = word(rt, G[16]); } } G[2] = word(rt, G[3] - 0xCu); G[2] = G[16] + G[2]; G[3] = word(rt, G[2] + 0x14u); G[4] = G[2]; G[5] = G[3] | 4u; if (G[3] != 0u) tail = true; else { G[2] = 1u; store8(G[17], G[2]); } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08C54CFCu); }
// As 0x08C5DCF8 (same code, another copy in the binary).
void func_08C5DDD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    build_chain(rt, ctx);
}
// As 0x08BDDAD8, callee 0x08B8CFE0.
void func_08BDDBA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_pairs_and_trim(rt, ctx, 0x08B8CFE0u);
}
void func_08AB7F5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    find_record_member(rt, ctx, 0xA0u);
}
void func_08843708(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    store_answer_in_record(rt, ctx, 0x30u, 0x81u, true);
}
void func_088435E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    store_answer_in_record(rt, ctx, 0x3Cu, 0x84u, false);
}
void func_08A05490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    assign_records(rt, ctx, 0x20u);
}
void func_089CD7EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x14Cu); ctx.fpr[2] = ctx.fpr[13]; ctx.fpr[1] = std::fabs(ctx.fpr[14]); G[2] &= 0x20u; ctx.fpr[13] = ctx.fpr[12] - ctx.fpr[13]; bool slow = false; if (G[2] != 0u) { ctx.fpr[0] = std::fabs(ctx.fpr[13]); const bool big = ctx.fpr[1] < ctx.fpr[0]; ctx.fpr[0] = 0.0f; if (!big) slow = true; } if (slow) { const bool up = ctx.fpr[0] < ctx.fpr[13]; ctx.fpr[15] = ctx.fpr[1] * ctx.fpr[15]; if (up) ctx.fpr[13] = ctx.fpr[2] + ctx.fpr[15]; else ctx.fpr[13] = ctx.fpr[2] - ctx.fpr[15]; ctx.fpr[0] = ctx.fpr[12] - ctx.fpr[13]; ctx.fpr[0] = std::fabs(ctx.fpr[0]); if (ctx.fpr[0] <= ctx.fpr[15]) ctx.fpr[13] = ctx.fpr[12]; ctx.fpr[0] = ctx.fpr[13]; return; } G[1] = 0x3C23D70Au; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[13] = ctx.fpr[13] * ctx.fpr[15]; ctx.fpr[1] = std::fabs(ctx.fpr[13]); if (ctx.fpr[1] < ctx.fpr[0]) ctx.fpr[13] = ctx.fpr[12]; else ctx.fpr[13] = ctx.fpr[2] + ctx.fpr[13]; ctx.fpr[0] = ctx.fpr[13]; }
// Stores a value from the record of a handle into the string at a0 (see record_pair_string).
void func_0882F708(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EBD0u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A5DEE8u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Reads the name at a0's +4 from a1 (a '/' separator is skipped), looks up the record of the name and
// 0x089A33F0 gives the result; when the record is not the 0x08D74FD0 sentinel, 0x08B60804 and maybe 0x08B8542C run on it.
// Returns the result of 0x089A33F0.
void func_0880D148(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = G[5]; G[6] = frame.at(1u); G[16] = frame.at(4u); G[5] = sext(load8(G[5]), 8); G[17] = word(rt, G[4] + 4u); G[4] = G[16]; G[5] ^= 0x2Fu; G[5] = G[5] < 1u ? 1u : 0u; G[5] = G[2] + G[5]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[17]; G[5] = G[16]; call_here(rt, ctx, 0x089A33F0u); G[3] = word(rt, frame.at(4u)); G[17] = G[2]; G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08A05640(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    assign_records(rt, ctx, 0x40u);
}
void func_089E5B5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x150u); ctx.fpr[2] = ctx.fpr[13]; ctx.fpr[1] = std::fabs(ctx.fpr[14]); G[2] &= 0x10u; ctx.fpr[13] = ctx.fpr[12] - ctx.fpr[13]; bool slow = false; if (G[2] != 0u) { ctx.fpr[0] = std::fabs(ctx.fpr[13]); const bool big = ctx.fpr[1] < ctx.fpr[0]; ctx.fpr[0] = 0.0f; if (!big) slow = true; } if (slow) { const bool up = ctx.fpr[0] < ctx.fpr[13]; ctx.fpr[15] = ctx.fpr[1] * ctx.fpr[15]; if (up) ctx.fpr[13] = ctx.fpr[2] + ctx.fpr[15]; else ctx.fpr[13] = ctx.fpr[2] - ctx.fpr[15]; ctx.fpr[0] = ctx.fpr[12] - ctx.fpr[13]; ctx.fpr[0] = std::fabs(ctx.fpr[0]); if (ctx.fpr[0] <= ctx.fpr[15]) ctx.fpr[13] = ctx.fpr[12]; ctx.fpr[0] = ctx.fpr[13]; return; } G[1] = 0x3C23D70Au; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[13] = ctx.fpr[13] * ctx.fpr[15]; ctx.fpr[1] = std::fabs(ctx.fpr[13]); if (ctx.fpr[1] < ctx.fpr[0]) ctx.fpr[13] = ctx.fpr[12]; else ctx.fpr[13] = ctx.fpr[2] + ctx.fpr[13]; ctx.fpr[0] = ctx.fpr[13]; }
// As 0x0882F708 with the other lookup functions (see record_pair_string).
void func_0883916C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08838FBCu); G[4] = 0x08C9BBF8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08838DC4u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08931970u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A5DEE8u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0880D1E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = G[5]; G[6] = frame.at(1u); G[16] = frame.at(4u); G[5] = sext(load8(G[5]), 8); G[17] = word(rt, G[4] + 4u); G[4] = G[16]; G[5] ^= 0x2Fu; G[5] = G[5] < 1u ? 1u : 0u; G[5] = G[2] + G[5]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[17]; G[5] = G[16]; call_here(rt, ctx, 0x089A32C4u); G[3] = word(rt, frame.at(4u)); G[17] = G[2]; G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_0880B938(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; G[2] = 0x08D00000u; G[3] = word(rt, 0x08CFFAACu); { GuestFrame frame(ctx, 0x20u); G[1] = 0x3C888889u; ctx.fpr[2] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(0x10u), ctx.fpr[20]); G[1] = 0x3D4CCCCEu; ctx.fpr[20] = std::bit_cast<float>(G[1]); ctx.fpr[0] = float_at(rt, G[3] + 0xF0u); ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[0]))); G[1] = 0x358637BDu; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[1] = ctx.fpr[1] * ctx.fpr[0]; G[16] = G[4]; if (ctx.fpr[1] < ctx.fpr[2]) ctx.fpr[20] = ctx.fpr[2]; else { const bool lt = ctx.fpr[1] < ctx.fpr[20]; ctx.fpr[2] = ctx.fpr[1]; if (lt) ctx.fpr[20] = ctx.fpr[2]; } call_here(rt, ctx, 0x08B344E0u); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[16] + 0x30u; call_here(rt, ctx, 0x08869444u); G[4] = G[16]; ctx.fpr[20] = float_at(rt, frame.at(0x10u)); } G[16] = s0; jump(ctx, 0x08B3457Cu); }
void func_08824DA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {18u, 0x18u}});
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[17] = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        call_here(rt, ctx, 0x088248E4u);
        const u32 handle = word(rt, frame.at(0u));
        ctx.gpr[16] = handle;
        ctx.gpr[4] = 0x08C99B4Cu;
        if (handle == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[18] = word(rt, handle + 0x14u);
        call_here(rt, ctx, 0x08A5B9ECu);
        const u32 object = word(rt, ctx.gpr[17]);
        ctx.gpr[16] = object;
        ctx.gpr[4] = 0x08C99B24u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[3] = word(rt, object);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x30u);
        ctx.gpr[4] = object;
        const u32 slot = ctx.gpr[2];
        call_here(rt, ctx, slot);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = ctx.gpr[18];
        call_here(rt, ctx, 0x0885BE34u);
    }
}
void func_08833CAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[4] = G[2]; call_here(rt, ctx, 0x0885EDF8u); G[4] = G[2]; call_here(rt, ctx, 0x088DE9CCu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088437A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    store_answer_in_record(rt, ctx, 0x30u, 0x80u, true);
}
void func_08843838(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    store_answer_in_record(rt, ctx, 0x3Cu, 0x7Cu, false);
}
// Calls 0x08891124(first, last) and, when that answers nonzero, 0x08864A74(object), 0x08891C54 and 0x08891798 on
// word(object) + 0x3F80 (0x08891798 also gets first and last), and 0x088916C0 on the same pointer when 0x08891798 answered 0.
// Returns 1 when 0x08891798 answered nonzero, else 0.
void func_08864AC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t object = G[4];
        const std::uint32_t first = G[5];
        const std::uint32_t last = G[6];
        G[18] = first;
        G[16] = last;
        G[17] = object;
        G[4] = first;
        G[5] = last;
        call_here(rt, ctx, 0x08891124u);
        G[4] = object;
        G[3] = 0u;
        if (G[2] != 0u) {
            call_here(rt, ctx, 0x08864A74u);
            G[4] = word(rt, object);
            G[5] = last;
            G[4] += 0x3F80u;
            call_here(rt, ctx, 0x08891C54u);
            G[4] = word(rt, object);
            G[5] = first;
            G[6] = last;
            G[4] += 0x3F80u;
            call_here(rt, ctx, 0x08891798u);
            G[3] = 1u;
            if (G[2] == 0u) {
                G[4] = word(rt, object) + 0x3F80u;
                call_here(rt, ctx, 0x088916C0u);
                G[3] = 0u;
            }
        }
        G[2] = G[3];
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Clears the flag byte at +0x20, calls vtable slot 8 of the object for indexes 0..2 (a1 = index, a2 = 0), then releases
// the pointer at +0x1C through 0x0886B2F4 (and 0x0886B2E8 when that answer equals the object), and tail-calls 0x0886B5A4 on +4.
void func_0886AB7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        G[16] = self;
        store8(self + 0x20u, 0u);
        for (std::uint32_t index = 0u; index != 3u; ++index) {
            const std::uint32_t vtable = word(rt, self);
            G[2] = vtable;
            G[3] = word(rt, vtable + 8u);
            G[4] = self;
            G[5] = index;
            G[6] = 0u;
            call_here(rt, ctx, G[3]);
        }
        G[17] = self + 4u;
        G[4] = word(rt, self + 0x1Cu);
        if (G[4] != 0u) {
            call_here(rt, ctx, 0x0886B2F4u);
            G[4] = word(rt, self + 0x1Cu);
            if (self == G[2]) {
                G[5] = 0u;
                call_here(rt, ctx, 0x0886B2E8u);
                G[4] = word(rt, self + 0x1Cu);
            }
            G[5] = G[17];
            call_here(rt, ctx, 0x0886BD00u);
        }
        G[4] = G[17];
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    jump(ctx, 0x0886B5A4u);
}
// Calls 0x08AB85F0 and 0x08AB856C on a temporary at sp+4, then 0x08875584(object, that answer), 0x0886AFA8 on the word
// at the object and 0x0887CB3C on its answer. Then, unless the record's vtable word is the sentinel 0x08D75298, calls
// 0x08B60804 and, when it answers <= 0, 0x08B93554 on the same record.
void func_08877CCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08875584u); G[4] = word(rt, G[17]); G[16] = G[2]; call_here(rt, ctx, 0x0886AFA8u); G[4] = G[2] + 4u; G[5] = G[16]; call_here(rt, ctx, 0x0887CB3Cu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; }
void func_088CF414(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float t = ctx.fpr[12];
    const float low = float_at(rt, ctx.gpr[4] + 0x14u);
    float result = 0.0f;
    if (!(t <= low)) {
        const float high = float_at(rt, ctx.gpr[4] + 0x24u);
        if (!(high <= t)) {
            const float start = float_at(rt, ctx.gpr[4] + 0x20u);
            if (start < t) {
                const float span = high - start;
                const float along = t - start;
                const float slope = -1.0f / span;
                result = along * slope + 1.0f;
            } else {
                const float end = float_at(rt, ctx.gpr[4] + 0x1Cu);
                if (end <= t) {
                    result = 1.0f;
                } else {
                    const float base = float_at(rt, ctx.gpr[4] + 0x18u);
                    const float width = end - low;
                    const float along = t - low;
                    const float share = (1.0f - base) / width;
                    result = base + along * share;
                }
            }
        }
    }
    ctx.fpr[0] = result;
}
// Loops over the count from 0x088D9F80 (index s2, record offset s3 = index * 0x2F8): calls 0x088D636C(self + 4), keeps its
// answer, then 0x088E85E8(word(self + 0xC0) + s3), then 0x088DD144(self, index, first answer, second answer, 0).
// Tail-calls 0x088E96F4 on self when the loop ends.
void func_088DD7D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    const std::uint32_t s3 = G[19];
    {
        GuestFrame frame(ctx, 0x20u);
        const std::uint32_t self = G[4];
        G[17] = self;
        G[18] = 0u;
        G[19] = 0u;
        for (;;) {
            G[4] = self;
            call_here(rt, ctx, 0x088D9F80u);
            const bool more = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]);
            G[5] = G[18];
            G[4] = self + 4u;
            if (!more) break;
            call_here(rt, ctx, 0x088D636Cu);
            G[16] = G[2];
            G[4] = word(rt, self + 0xC0u) + G[19];
            call_here(rt, ctx, 0x088E85E8u);
            G[7] = G[2];
            G[5] = G[18];
            G[4] = self;
            G[6] = G[16];
            G[8] = 0u;
            call_here(rt, ctx, 0x088DD144u);
            G[18] += 1u;
            G[19] += 0x2F8u;
        }
        G[4] = self;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
    jump(ctx, 0x088E96F4u);
}
void func_088E5234(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[8];
    const u32 fifth = ctx.gpr[9];
    u32 target = 0u;
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        ctx.gpr[20] = object;
        ctx.gpr[19] = third;
        ctx.gpr[18] = second;
        ctx.gpr[17] = fifth;
        ctx.gpr[16] = fourth;
        call_here(rt, ctx, 0x088E511Cu);
        ctx.gpr[5] = second;
        ctx.gpr[6] = fourth;
        ctx.gpr[7] = fifth;
        ctx.gpr[9] = third;
        ctx.gpr[8] = 1u;
        // A non-zero answer tail calls the object's virtual slot +0x7C with the same arguments.
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[4] = word(rt, object);
            ctx.gpr[2] = word(rt, ctx.gpr[4]);
            target = word(rt, ctx.gpr[2] + 0x7Cu);
            ctx.gpr[25] = target;
            tail = true;
        }
    }
    if (tail) jump(ctx, target);
}
// Calls 0x08B344E0 on word(object) + 0xEC, then for indexes 0..3 calls vtable slot 0x50 of word(object) with a1 = index,
// and sets the byte at word(object) + index + 0x4AC to 1 when that answers nonzero. Then sets the byte at
// word(object) + 0x52B to 1 and tail-calls 0x08B3457C on word(object) + 0xEC.
void func_088E6548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 1u; G[18] = 4u; G[17] = G[4]; G[16] = 0u; G[4] = word(rt, G[4]); G[4] += 0xECu; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17]); for (;;) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = G[16]; call_here(rt, ctx, G[2]); if (G[2] != 0u) { G[2] = word(rt, G[17]); G[2] = G[16] + G[2]; store8(G[2] + 0x4ACu, G[19]); } G[16] += 1u; if (G[16] == G[18]) break; G[4] = word(rt, G[17]); } G[2] = word(rt, G[17]); G[3] = 1u; store8(G[2] + 0x52Bu, G[3]); G[4] = word(rt, G[17]); G[4] += 0xECu; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
// When the object's ring at +0x11C is set: calls 0x08B344E0(self + 0xC4), then, if the ring's byte +0x1A is 0, stores
// the value at ring + 0x10 + (index << 1) and advances the index at +0x19 (mod 4) unless it equals the byte at +0x18.
// Tail-calls 0x08B3457C on self + 0xC4 whenever the ring is set.
void func_088EE154(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        const std::uint32_t value = G[5];
        G[18] = value;
        G[17] = self + 0xC4u;
        G[16] = self;
        G[2] = word(rt, self + 0x11Cu);
        G[4] = G[17];
        if (G[2] != 0u) {
            call_here(rt, ctx, 0x08B344E0u);
            const std::uint32_t ring = word(rt, self + 0x11Cu);
            G[6] = ring;
            G[2] = load8(ring + 0x1Au);
            G[4] = G[17];
            if (G[2] == 0u) {
                G[2] = load8(ring + 0x19u);
                G[5] = load8(ring + 0x18u);
                G[3] = G[2] << 1;
                G[2] += 1u;
                G[2] &= 3u;
                G[3] += ring;
                if (G[2] != G[5]) {
                    store16(G[3] + 0x10u, G[18]);
                    store8(ring + 0x19u, G[2]);
                }
            }
            tail = true;
        }
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    if (tail) jump(ctx, 0x08B3457Cu);
}
void func_088F1000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 extra = ctx.gpr[6];
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x80u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x60u}, {17u, 0x64u}, {18u, 0x68u}, {52u, 0x70u}});
        ctx.gpr[16] = object;
        ctx.gpr[17] = extra;
        ctx.gpr[18] = self;
        ctx.fpr[20] = ctx.fpr[12];
        // First virtual slot +0x1C of the object, called on it; its answer is the handle for the second.
        ctx.gpr[3] = word(rt, object);
        const u32 first_slot = word(rt, ctx.gpr[3] + 0x1Cu);
        ctx.gpr[2] = first_slot;
        ctx.gpr[4] = object;
        call_here(rt, ctx, first_slot);
        const u32 handle = ctx.gpr[2];
        put(rt, frame.at(0x0u), 0x44u);
        put(rt, frame.at(0x4u), 0u);
        put(rt, frame.at(0x8u), extra);
        put(rt, frame.at(0xCu), self);
        put_float(rt, frame.at(0x10u), ctx.fpr[20]);
        put(rt, frame.at(0x14u), 0u);
        ctx.gpr[3] = word(rt, handle);
        const u32 second_slot = word(rt, ctx.gpr[3] + 0x8u);
        ctx.gpr[2] = second_slot;
        ctx.gpr[4] = handle;
        ctx.gpr[5] = object;
        ctx.gpr[6] = frame.at(0u);
        call_here(rt, ctx, second_slot);
        // The struct the callee filled: its floats at +0x34 and +0x38, the first negated, go to the last call.
        ctx.fpr[12] = -float_at(rt, frame.at(0x34u));
        ctx.fpr[13] = float_at(rt, frame.at(0x38u));
        call_here(rt, ctx, 0x08B4A430u);
    }
}
void func_088FC6FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4] + 0x28u); G[16] = word(rt, G[2] + 4u); put(rt, G[2], 0u); put(rt, G[2] + 4u, 0u); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[16]); G[4] = G[16]; G[25] = word(rt, G[2] + 0xCu); target = G[25]; } } } } G[16] = s0; if (target != 0u) jump(ctx, target); }
void func_089107A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    u32 level = 0x7Fu;
    u32 address = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        ctx.gpr[17] = index;
        ctx.gpr[16] = self;
        call_here(rt, ctx, 0x08B664A0u);
        const float value = ctx.fpr[0];
        // Clamp the float to -128..127 (truncate toward zero, then sign-extend the low byte).
        if (value < -128.0f) level = sext(static_cast<u32>(trunc_w_s(-128.0f)), 8);
        else if (value < 127.0f) level = sext(static_cast<u32>(trunc_w_s(value)), 8);
        address = self * 24u + 0x08CDD81Cu + index;
        store8(address, level);
        ctx.gpr[2] = address;
        ctx.gpr[3] = 0x08CDD81Cu;
        ctx.gpr[5] = level;
    }
}
void func_089341A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[2] = 0xFFFFFFFFu; G[18] = G[4]; G[3] = 1u; G[16] = word(rt, G[4] + 0xF0u); G[17] = word(rt, G[4] + 0xF4u); if (G[16] != G[2] || G[17] != G[2]) { call_here(rt, ctx, 0x089363FCu); G[4] = G[2]; G[6] = G[16]; G[7] = G[17]; call_here(rt, ctx, 0x089368DCu); G[3] = 0u; if (G[2] != 0u) { call_here(rt, ctx, 0x089363FCu); G[4] = G[2]; G[6] = G[16]; G[7] = G[17]; G[8] = frame.at(0u); call_here(rt, ctx, 0x08936584u); G[2] = load8(frame.at(5u)); G[3] = 1u; store8(G[18] + 0x15Du, G[2]); } } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08938770(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x089386DCu); G[6] = G[2]; G[2] = 0xFFFFFFFFu; G[7] = 0xFFFFFFFFu; if (G[6] != G[2]) { G[7] = 1u; for (;;) { G[5] = G[6] + 1u; G[3] = G[5] << 3; bool have = false; if (static_cast<std::int32_t>(G[5]) >= 0) { G[4] = word(rt, G[16] + 4u); G[2] = word(rt, G[4] + 8u); G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[3] += G[4]; if (G[2] != 0u) { G[3] = word(rt, G[3] + 0x10u); have = true; } } if (!have) G[3] = 0xFFFFFFFFu; if (G[3] != G[17]) break; G[3] = word(rt, G[16] + 4u); G[2] = word(rt, G[3] + 8u); G[2] = static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[6] = G[5]; if (G[2] == 0u) break; G[7] += 1u; } } G[2] = G[7]; } G[16] = s0; G[17] = s1; }
// Binary search over the count at word(word(object + 4) + 0x14): 0x089398DC(object, mid) gives the answer at mid, compared
// with the key (a1). Returns the index whose answer equals the key, or -1 when none does.
void func_08939920(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    const std::uint32_t s3 = G[19];
    const std::uint32_t s4 = G[20];
    {
        GuestFrame frame(ctx, 0x20u);
        const std::uint32_t object = G[4];
        const std::uint32_t key = G[5];
        G[20] = object;
        G[2] = word(rt, object + 4u);
        G[17] = word(rt, G[2] + 0x14u);
        G[19] = key;
        G[2] = 0xFFFFFFFFu;
        if (static_cast<std::int32_t>(G[17]) > 0) {
            G[18] = 0xFFFFFFFFu;
            G[2] = G[18] + G[17];
            for (;;) {
                G[16] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1);
                G[4] = object;
                G[5] = G[16];
                call_here(rt, ctx, 0x089398DCu);
                G[3] = G[2] < G[19] ? 1u : 0u;
                if (G[2] == G[19]) {
                    G[2] = G[16];
                    break;
                }
                if (G[3] == 0u) G[17] = G[16];
                else G[18] = G[16];
                const bool more = static_cast<std::int32_t>(G[18] + 1u) < static_cast<std::int32_t>(G[17]);
                G[2] = G[18] + G[17];
                if (!more) {
                    G[2] = 0xFFFFFFFFu;
                    break;
                }
            }
        }
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
    G[20] = s4;
}
// Calls 0x08939920(object, key) for the last index with that answer; then walks down from it: while 0x089398DC(object,
// index - 1) equals the key, takes that index, at most once per index up to the found one. Returns the lowest index reached,
// or -1 when 0x08939920 finds none.
void func_089399B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    const std::uint32_t s3 = G[19];
    const std::uint32_t s4 = G[20];
    const std::uint32_t s5 = G[21];
    {
        GuestFrame frame(ctx, 0x20u);
        const std::uint32_t object = G[4];
        const std::uint32_t key = G[5];
        G[21] = object;
        G[20] = key;
        G[18] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08939920u);
        G[3] = G[2];
        G[2] = 0xFFFFFFFFu;
        G[17] = 0u;
        if (G[3] != G[2]) {
            G[18] = G[3];
            G[19] = G[3] + 1u;
            for (;;) {
                G[16] = G[18] - 1u;
                G[4] = object;
                G[5] = G[16];
                call_here(rt, ctx, 0x089398DCu);
                G[17] += 1u;
                if (G[20] != G[2]) break;
                if (G[19] == G[17]) break;
                G[18] = G[16];
            }
        }
        G[2] = G[18];
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
    G[20] = s4;
    G[21] = s5;
}
// Calls 0x08939F4C on the object, then 0x0893A174(object, key) for an index. When that index is not -1, calls 0x0893A3DC
// (object, index), 0x08B79A88(value, that answer, word(object + 4)) and 0x0893A13C(object, index); then calls 0x08939F54
// on the object. Returns 1 when the middle part ran, else 0.
void func_0893A414(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[16] = G[5]; G[19] = G[6]; call_here(rt, ctx, 0x08939F4Cu); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x0893A174u); G[16] = G[2]; G[5] = G[2]; G[2] = 0xFFFFFFFFu; G[4] = G[17]; G[18] = 0u; if (G[16] != G[2]) { G[18] = 1u; call_here(rt, ctx, 0x0893A3DCu); G[6] = word(rt, G[17] + 4u); G[4] = G[19]; G[5] = G[2]; call_here(rt, ctx, 0x08B79A88u); G[4] = G[17]; G[5] = G[16]; call_here(rt, ctx, 0x0893A13Cu); } G[4] = G[17]; call_here(rt, ctx, 0x08939F54u); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Record copy: the object at word(a0+8) takes the byte at a1+8 (+8), a state byte (+9) and a mode byte (+6) from a1+5; the call
// 0x0894D050 on its first word decides the state (0 answers: the signed index at a1+0xA, or the old byte when the index is -1).
void func_08940290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 source = ctx.gpr[5];
    const u32 owner = word(rt, ctx.gpr[4] + 8u);
    store8(owner + 8u, load8(source + 8u));
    const s32 index = static_cast<s32>(sext(load8(source + 0xAu), 8));
    ctx.gpr[4] = word(rt, ctx.gpr[4]);
    call_here(rt, ctx, 0x0894D050u);
    u32 state = 0u;
    if (ctx.gpr[2] == 0u) {
        state = static_cast<u32>(index) & 0xFFu;
        if (index == -1) state = load8(owner + 8u);
    }
    store8(owner + 9u, state);
    ctx.gpr[3] = state;
    const u32 mode = sext(load8(source + 5u), 8);
    if (mode == 1u || mode == 3u) {
        ctx.gpr[2] = 3u;
        store8(owner + 6u, mode);
    } else {
        ctx.gpr[2] = 2u;
        store8(owner + 6u, mode != 0u ? 2u : 0u);
    }
}
// Ramp over the record at 0x08CDE508: with its flag byte (+0x102) clear answers 1.0; otherwise, for the input f12 (sign folded),
// answers k + f12 * (1 - k) / m inside the interval m, where k = byte(+0x104) * 0.01 and m = byte(+0x106) * 0.2778, else 1.0.
void func_08949B04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[4] += 0x08CDE508u;
    const u32 record = ctx.gpr[4];
    if (load8(record + 0x102u) == 0u) {
        ctx.fpr[0] = 1.0f;
        return;
    }
    const float k = static_cast<float>(load8(record + 0x104u)) * std::bit_cast<float>(0x3C23D70Au);
    const float m = static_cast<float>(load8(record + 0x106u)) * std::bit_cast<float>(0x3E8E38E4u);
    const float rest = 1.0f - k;
    if (ctx.fpr[12] < 0.0f) ctx.fpr[12] = -ctx.fpr[12];
    if (ctx.fpr[12] < m) {
        ctx.fpr[0] = k + (ctx.fpr[12] * rest) / m;
        return;
    }
    ctx.fpr[0] = 1.0f;
}
// Once only (the flag byte at 0x08CF35EC, set to 1 after): four byte counters times 0.01 become floats at 0x08CDE500, 0x08CDE4FC,
// 0x08CDE4F4 and 0x08CDE4F0 (from the bytes 0x08CDE505, 0x08CDE504, 0x08CDE4F9, 0x08CDE4F8). Answers 1; once set, answers 0x08CE0000.
void func_0895BC94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float scale = std::bit_cast<float>(0x3C23D70Au);
    ctx.gpr[4] = 0x08CF0000u;
    ctx.gpr[2] = load8(0x08CF35ECu);
    ctx.fpr[6] = scale;
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[2] = 0x08CE0000u;
        return;
    }
    put_float(rt, 0x08CDE500u, static_cast<float>(load8(0x08CDE505u)) * scale);
    put_float(rt, 0x08CDE4FCu, static_cast<float>(load8(0x08CDE504u)) * scale);
    put_float(rt, 0x08CDE4F4u, static_cast<float>(load8(0x08CDE4F9u)) * scale);
    put_float(rt, 0x08CDE4F0u, static_cast<float>(load8(0x08CDE4F8u)) * scale);
    ctx.gpr[3] = 0x08CE0000u;
    ctx.gpr[2] = 1u;
    store8(0x08CF35ECu, ctx.gpr[2]);
}
void func_0896444C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = G[4]; G[17] = word(rt, 0x08CFFAACu); G[2] = 0x08D00000u; G[19] = word(rt, G[17] + 0x18u); if (static_cast<std::int32_t>(G[5]) > 0) { G[16] = word(rt, G[6]); G[4] = 0x08CA230Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); put(rt, G[17] + 0x18u, G[2]); } G[4] = frame.at(0u); G[5] = G[19]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Flag at 0x08CF38F0. With a1 == 0: the flag (as 0/1) goes to 0x08A85B1C with the object temporary, then the temporary is released
// (0x08A5BAD8 when the caller's object is not it, and 0x08A5B9EC). With a1 == 1: the object at a2 is asked through its vtable slot
// +0x3C and the flag takes that answer as 0/1. Other a1 answer 1.
void func_089644E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 destination = ctx.gpr[4];
    const u32 temp = frame.at(0u);
    if (ctx.gpr[5] == 0u) {
        ctx.gpr[5] = load8(0x08CF38F0u) != 0u ? 1u : 0u;
        ctx.gpr[4] = temp;
        call_here(rt, ctx, 0x08A85B1Cu);
        ctx.gpr[4] = destination;
        if (destination != temp) {
            ctx.gpr[5] = word(rt, temp);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = temp;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else if (ctx.gpr[5] == 1u) {
        const u32 object = word(rt, ctx.gpr[6]);
        ctx.gpr[4] = 0x08CA230Cu;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[3] = word(rt, object);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x3Cu);
        ctx.gpr[4] = object;
        call_here(rt, ctx, ctx.gpr[2]);
        ctx.gpr[2] = ctx.gpr[2] != 0u ? 1u : 0u;
        ctx.gpr[3] = 0x08CF0000u;
        store8(0x08CF38F0u, ctx.gpr[2]);
    } else {
        ctx.gpr[2] = 1u;
    }
}
// Calls 0x08966174 with the caller's arguments. A nonzero answer stores the float at the object's +0x80 pointer (+0 into a1,
// +4 into a2, each only when non-null) and returns; a zero answer tail-calls 0x0896A35C with a1 = a2 = 0.
void func_0896A860(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 first_out = ctx.gpr[5];
    const u32 second_out = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08966174u);
        ctx.gpr[4] = object;
        ctx.gpr[7] = first_out;
        ctx.gpr[8] = second_out;
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0u;
        if (ctx.gpr[2] != 0u) {
            if (first_out != 0u) {
                ctx.gpr[2] = word(rt, object + 0x80u);
                ctx.fpr[0] = float_at(rt, ctx.gpr[2]);
                put_float(rt, first_out, ctx.fpr[0]);
            }
            if (second_out != 0u) {
                ctx.gpr[2] = word(rt, object + 0x80u);
                ctx.fpr[0] = float_at(rt, ctx.gpr[2] + 4u);
                put_float(rt, second_out, ctx.fpr[0]);
            }
            return;
        }
    }
    jump(ctx, 0x0896A35Cu);
}
// Four 16-bit fields at +0x120, +0x122, +0x124, +0x126 of the record take a1, a2, a3, t0 in turn: a negative value is skipped, an
// unchanged one too; otherwise the field is stored and bit 3 of the flags word at +0xE4 is set.
void func_0899AC9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static constexpr u32 field_offsets[4] = {0x120u, 0x122u, 0x124u, 0x126u};
    const u32 record = ctx.gpr[4];
    const u32 values[4] = {ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], ctx.gpr[8]};
    for (int i = 0; i < 4; ++i) {
        if (static_cast<s32>(values[i]) < 0) continue;
        ctx.gpr[2] = sext(load16(record + field_offsets[i]), 16);
        if (values[i] == ctx.gpr[2]) continue;
        ctx.gpr[2] = word(rt, record + 0xE4u);
        store16(record + field_offsets[i], values[i]);
        ctx.gpr[2] |= 8u;
        put(rt, record + 0xE4u, ctx.gpr[2]);
    }
}
// Transforms the box at a2 (x0, y0, x1, y1 as floats) through 0x08B4AD64 twice (the second on the first result, with the same a1) and
// stores at a0 the origin (x, y) and the extent (w - x, h - y) of the result.
void func_089B30F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const u32 transform = ctx.gpr[5];
    const u32 corners = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(0u);
    const float x0 = float_at(rt, corners);
    const float y0 = float_at(rt, corners + 4u);
    const float x1 = float_at(rt, corners + 8u);
    const float y1 = float_at(rt, corners + 0xCu);
    put_float(rt, temp, x0);
    put_float(rt, temp + 4u, y0);
    put_float(rt, temp + 8u, x0 + x1);
    put_float(rt, temp + 0xCu, y0 + y1);
    ctx.gpr[4] = temp;
    ctx.gpr[6] = temp;
    call_here(rt, ctx, 0x08B4AD64u);
    ctx.gpr[4] = temp + 8u;
    ctx.gpr[5] = transform;
    ctx.gpr[6] = ctx.gpr[4];
    call_here(rt, ctx, 0x08B4AD64u);
    const float x = float_at(rt, temp);
    const float y = float_at(rt, temp + 4u);
    const float w = float_at(rt, temp + 8u);
    const float h = float_at(rt, temp + 0xCu);
    put_float(rt, destination, x);
    put_float(rt, destination + 4u, y);
    put_float(rt, destination + 8u, w - x);
    put_float(rt, destination + 0xCu, h - y);
}
void func_089C83A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = word(rt, G[4] + 0x2Cu); G[4] = G[16] + 0x18u; if (G[16] != 0u) { G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08C00FECu); G[5] = word(rt, G[16] + 8u); G[4] = G[16]; call_here(rt, ctx, 0x08C012FCu); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[2] = word(rt, G[17] + 0x30u); G[4] = G[17] + 0x30u; if (G[2] == G[4]) { put(rt, G[17] + 0x2Cu, 0u); G[16] = s0; G[17] = s1; return; } G[2] = word(rt, G[4] + 4u); G[3] = word(rt, G[2] + 8u); G[16] = G[2]; G[4] = G[2]; put(rt, G[17] + 0x2Cu, G[3]); call_here(rt, ctx, 0x08B5C094u); G[4] = G[16]; G[5] = 0xCu; G[6] = 4u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A5BC54u); }
void func_089FD040(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC7808u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CC79A4u; G[4] = G[4] + 0x68u; put(rt, G[16] + 0x38u, G[2]); call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, G[16] + 0x64u); G[2] = 0x08D74FD0u; G[5] = 0xFFFFFFFFu; G[17] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x089BBAC8u); G[4] = G[16]; G[5] = 0x6Cu; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); } G[16] = s0; G[17] = s1; }
void func_089FD794(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CCFD88u; G[19] = G[4] + 4u; G[17] = G[4] + 8u; put(rt, G[4], G[2]); G[2] = word(rt, G[19] + 0xCu); G[18] = G[4]; if (G[2] != G[17]) { G[16] = G[2]; G[2] = word(rt, G[2] + 0x14u); for (;;) { G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } G[4] = G[16]; call_here(rt, ctx, 0x08B5F100u); G[16] = G[2]; if (G[17] == G[16]) break; G[2] = word(rt, G[2] + 0x14u); } } G[5] = word(rt, G[19] + 8u); G[4] = G[19]; call_here(rt, ctx, 0x08BF913Cu); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B64654u); }
void func_08A028F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CB9A00u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CB9C58u; put(rt, G[16] + 0x38u, G[2]); G[4] = G[4] + 0x10Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x108u; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, G[16] + 0x104u); G[2] = 0x08D74FD0u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16] + 0xE8u; call_here(rt, ctx, 0x089B8884u); G[4] = G[16]; call_here(rt, ctx, 0x0896BC0Cu); } G[16] = s0; G[17] = s1; }
void func_08A25C7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    const u32 list = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 object = word(rt, list);
    ctx.gpr[4] = 0x08CAAFBCu;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    call_virtual(rt, ctx, word(rt, word(rt, object) + 0x54u), {object});
    ctx.fpr[12] = ctx.fpr[0];
    call_args(rt, ctx, 0x08B48F54u, {0x08D6950Cu});
    const float rounded = ctx.fpr[0] + std::bit_cast<float>(0x3F000000u);
    const u32 whole = static_cast<u32>(trunc_w_s(rounded));
    ctx.fpr[0] = std::bit_cast<float>(whole);
    call_args(rt, ctx, 0x08A85B1Cu, {frame.at(0u), whole});
    assign_string_and_release(rt, ctx, destination, frame.at(0u));
}
void func_08A2F3FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 owner = call_args(rt, ctx, 0x08B099C8u, {word(rt, 0x08CF6648u)});
    ctx.gpr[5] = 0x08CF6ED8u;
    if (owner != 0u) {
        call_args(rt, ctx, 0x08A31D60u, {owner});
        call_args(rt, ctx, 0x08A32174u, {frame.at(4u)});
        assign_string_and_release(rt, ctx, destination, frame.at(4u));
    } else {
        call_args(rt, ctx, 0x08A76AACu, {frame.at(0u)});
        assign_string_and_release(rt, ctx, destination, frame.at(0u));
    }
}
// Calls the function at +0x14 of the record a1 with its 16-bit tag (+0x1A) and a2 = 4, then 0x08B85EB8 and 0x08A6D2D4 on a
// temporary pair; the temporary's block is released (0x08B60804, and 0x08B8542C when that answers <= 0) unless it is the static
// sentinel 0x08D74FD0. Answers a0 (the owner).
void func_08A4064C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[16] = frame.at(4u); G[4] = load16(G[5] + 0x1Au); G[2] = word(rt, G[5] + 0x14u); G[5] = G[6]; G[6] = 4u; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[16]; G[6] = frame.at(1u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08A6D2D4u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08A5767C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = G[5]; G[3] = word(rt, G[5]); G[2] = word(rt, G[3] + 0x28u); G[16] = G[5]; call_here(rt, ctx, G[2]); G[5] = G[16]; G[4] = frame.at(0u); if (G[2] != 0u) { call_here(rt, ctx, 0x08A56884u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CAF778u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[17]; G[2] = word(rt, G[3] + 0xCu); G[5] = G[16]; call_here(rt, ctx, G[2]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = G[17]; call_here(rt, ctx, 0x08A78490u); } G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08A5E164(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[5]; G[18] = word(rt, G[7]); G[16] = word(rt, G[4] + 0x18u); G[17] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB0080u; if (G[18] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[18]; call_here(rt, ctx, G[2]); G[6] = G[16] + G[2]; G[4] = G[6] < G[16] ? 1u : 0u; G[7] = G[17] + G[3]; G[7] = G[4] + G[7]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5DEE8u); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A5E1FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[5]; G[18] = word(rt, G[7]); G[16] = word(rt, G[4] + 0x18u); G[17] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB0080u; if (G[18] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[18]; call_here(rt, ctx, G[2]); G[6] = G[16] - G[2]; G[4] = G[16] < G[6] ? 1u : 0u; G[7] = G[17] - G[3]; G[7] = G[7] - G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5DEE8u); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A6AC10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = 0x18u; G[18] = G[5]; G[5] = 4u; G[17] = frame.at(4u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CB6B88u; put(rt, G[16], G[2]); G[5] = G[18] + 0x14u; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A6972Cu); G[4] = G[17]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A76AB4u); G[4] = G[19]; G[5] = G[17]; call_here(rt, ctx, 0x08A76ABCu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A86078(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); ctx.fpr[0] = float_at(rt, G[4] + 0x14u); G[16] = word(rt, G[7]); G[4] = 0x08CB181Cu; ctx.fpr[20] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[0]))); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[0] = std::bit_cast<float>(G[2]); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[13] = static_cast<float>(static_cast<std::int32_t>(G[2])); call_here(rt, ctx, 0x08B67720u); G[5] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[5]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; }
void func_08A8DAB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[18] = G[6]; G[17] = G[4]; G[7] = G[17] + 0x20u; G[16] = G[4] + 0x14u; G[4] = G[16]; G[6] = G[7]; G[3] = word(rt, G[16] + 4u); G[2] = word(rt, G[16] + 8u); G[5] = G[3]; if (G[3] != G[2]) { G[4] = G[3]; G[5] = G[7]; if (G[3] != 0u) { call_here(rt, ctx, 0x08AAE3A8u); G[3] = word(rt, G[16] + 4u); } G[3] += 4u; put(rt, G[16] + 4u, G[3]); } else { call_here(rt, ctx, 0x08C2B298u); } G[4] = G[17]; G[5] = G[19]; G[6] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08A8D574u); }
// Two calls to 0x08A92548 fill the temporaries at sp+4 (from a1) and sp+8 (from a3); whether their words are equal goes to
// 0x08A85B1C with the sp block, then the owner's block (0x08A5BAD8 when it is not sp) and the three temporaries are released.
void func_08A927B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(4u); G[18] = frame.at(8u); G[17] = G[4]; G[4] = G[19]; G[16] = G[7]; call_here(rt, ctx, 0x08A92548u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x08A92548u); G[5] = word(rt, frame.at(4u)); G[2] = word(rt, frame.at(8u)); G[4] = frame.at(0u); G[5] ^= G[2]; G[5] = G[5] == 0u ? 1u : 0u; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Fills two stack temporaries through 0x08A92548 (the second call takes a3 as a1), answers whether they differ to 0x08A85B1C
// with the frame slot at sp, then releases the three slots with 0x08A5B9EC (0x08A5BAD8 first when a0 is not the frame slot).
void func_08A92850(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(4u); G[18] = frame.at(8u); G[17] = G[4]; G[4] = G[19]; G[16] = G[7]; call_here(rt, ctx, 0x08A92548u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x08A92548u); G[5] = word(rt, frame.at(4u)); G[2] = word(rt, frame.at(8u)); G[4] = frame.at(0u); G[5] ^= G[2]; G[5] = G[5] != 0u ? 1u : 0u; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Calls 0x08A87EEC on the frame slot, then 0x08AA0690 with a1..a3. When that answers non-zero and the slot holds an object,
// 0x08A87824 runs on the object and its f0 result is stored at a0 (answer 1); otherwise the answer is 0. 0x08A5B9EC releases the slot.
void func_08AA08B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    ctx.fpr[12] = 0.0f;
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x20u}, {16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}});
    const u32 slot = frame.at(0u);
    ctx.gpr[19] = out;
    ctx.gpr[18] = a3;
    ctx.gpr[17] = a2;
    ctx.gpr[16] = a1;
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A87EECu);
    ctx.gpr[4] = slot;
    ctx.gpr[5] = a1;
    ctx.gpr[6] = a2;
    ctx.gpr[7] = a3;
    call_here(rt, ctx, 0x08AA0690u);
    const bool found = ctx.gpr[2] != 0u;
    const u32 object = word(rt, slot);
    ctx.gpr[16] = found ? 1u : 0u;
    u32 answer = 0u;
    if (found && object != 0u) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08A87824u);
        put_float(rt, out, ctx.fpr[0]);
        answer = 1u;
    }
    ctx.gpr[16] = answer;
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[2] = answer;
}
// Writes the vtable 0x08D74FDC into the object's first word, then calls 0x08AA65E4 on a1 and keeps its answer. When the answer
// is non-zero: 0x08B86674 on the object (a1 = answer, a2 = 0), 0x08B88FF8 on it first when the table word at -4 is not negative,
// then 0x08AA61D8 with the object's table word, a2 = answer. Answers the object.
void func_08AA6908(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; G[18] = G[5]; call_here(rt, ctx, 0x08AA65E4u); G[17] = G[2]; G[5] = G[2]; G[2] = 0x08D74FD0u; G[3] = 0x08D74FDCu; G[4] = G[16]; G[6] = 0u; put(rt, G[16], G[3]); if (G[17] != 0u) { call_here(rt, ctx, 0x08B86674u); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] - 4u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08B88FF8u); G[3] = word(rt, G[16]); } G[4] = G[18]; G[5] = G[3]; G[6] = G[17]; call_here(rt, ctx, 0x08AA61D8u); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Stores the vtable 0x08CD5358 into the object, then tears down its parts: 0x08C2FBF8 on the list at +0x38 (a2 = frame slot),
// 0x08A5BC54 on its begin pointer when set (byte span, element size 4), 0x08C32A04 at +0x20, 0x08C3295C at +8, 0x08A5B9EC at +4,
// and 0x08B64654 on the object.
void func_08AA961C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x18u}, {16u, 0x10u}, {17u, 0x14u}});
    const u32 list = self + 0x38u;
    ctx.gpr[17] = self;
    ctx.gpr[16] = list;
    put(rt, self, 0x08CD5358u);
    ctx.gpr[5] = word(rt, list + 4u);
    ctx.gpr[4] = word(rt, list);
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08C2FBF8u);
    const u32 begin = word(rt, list);
    const u32 span = static_cast<u32>(static_cast<s32>(word(rt, list + 8u) - begin) >> 2) << 2;
    ctx.gpr[4] = begin;
    ctx.gpr[5] = span;
    ctx.gpr[6] = 4u;
    if (begin != 0u) call_here(rt, ctx, 0x08A5BC54u);
    const u32 part = self + 0x20u;
    ctx.gpr[4] = part;
    ctx.gpr[5] = word(rt, part + 8u);
    call_here(rt, ctx, 0x08C32A04u);
    ctx.gpr[4] = self + 8u;
    ctx.gpr[5] = word(rt, self + 0x10u);
    call_here(rt, ctx, 0x08C3295Cu);
    ctx.gpr[4] = self + 4u;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08B64654u);
}
// Walks the list rooted at the word 0x08D7718C (node: object at +4, next at +0): each object's method at vtable +0x38 is called
// with a0 = object, a1 = a0, a2 = a1, a3 = a2, t0 = a3 (the entry values). The first call that answers non-zero ends the walk with
// answer 1. When none does, the byte at a0 is cleared and the answer is 0.
void func_08ABBE60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08D70000u; G[20] = G[5]; G[19] = G[4]; G[18] = G[6]; G[16] = word(rt, 0x08D7718Cu); G[17] = G[7]; bool found = false; while (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); G[5] = G[19]; G[6] = G[20]; G[3] = word(rt, G[4]); G[7] = G[18]; G[2] = word(rt, G[3] + 0x38u); G[8] = G[17]; call_here(rt, ctx, G[2]); if (G[2] != 0u) { G[2] = 1u; found = true; break; } G[16] = word(rt, G[16]); } if (!found) { store8(G[19], 0u); G[2] = 0u; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// Refreshes the cached state at a0 from the table entry picked by the byte at +0x85 (entry = a0 + 0x90 + 16 * byte; its record is
// entry + 0xC). The entry's float (+4) is compared with the cached float at +0xDC; when they match and the cached state at +0xE0,
// +0x84 / +0xE4 / +0xE5 already agrees with the record, nothing is written. Otherwise +0xDC, +0xE0, +0x80, +0xE4 and +0xE5 are set
// from the record and the byte at +0x84 (the record's word is 0x08AD479C at +0x80).
void func_08AD44B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 entry = self + (static_cast<u32>(load8(self + 0x85u)) << 4) + 0x90u;
    const u32 record = entry + 0xCu;
    ctx.gpr[5] = record;
    ctx.fpr[1] = float_at(rt, self + 0xDCu);
    ctx.fpr[0] = float_at(rt, record + 4u);
    ctx.fpr[2] = static_cast<float>(static_cast<s32>(std::bit_cast<u32>(ctx.fpr[0])));
    bool unchanged = false;
    if (ctx.fpr[1] == ctx.fpr[2]) {
        ctx.fpr[1] = float_at(rt, record + 0xCu);
        ctx.fpr[0] = float_at(rt, self + 0xE0u);
        ctx.gpr[6] = static_cast<u32>(load8(self + 0x84u));
        if (ctx.fpr[0] == ctx.fpr[1]) {
            ctx.gpr[3] = word(rt, entry + 0xCu);
            ctx.gpr[2] = static_cast<u32>(load8(self + 0xE4u));
            if (ctx.gpr[2] == ctx.gpr[3]) {
                ctx.gpr[3] = static_cast<u32>(load8(self + 0xE5u));
                ctx.gpr[2] = ctx.gpr[6] & 0xFFu;
                unchanged = ctx.gpr[3] == ctx.gpr[2];
            }
        }
    } else {
        ctx.gpr[6] = static_cast<u32>(load8(self + 0x84u));
    }
    if (unchanged) return;
    put_float(rt, self + 0xDCu, ctx.fpr[2]);
    ctx.gpr[2] = 0x08AD479Cu;
    ctx.fpr[0] = float_at(rt, record + 0xCu);
    put_float(rt, self + 0xE0u, ctx.fpr[0]);
    ctx.gpr[3] = word(rt, record);
    put(rt, self + 0x80u, ctx.gpr[2]);
    store8(self + 0xE4u, ctx.gpr[3]);
    store8(self + 0xE5u, ctx.gpr[6]);
}
void func_08AE006C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const s32 x = static_cast<s32>(ctx.gpr[5]);
    const s32 y = static_cast<s32>(ctx.gpr[6]);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call_args(rt, ctx, 0x08ADDCD4u, {owner, 0x08C9114Cu});
    ctx.gpr[6] = object;
    ctx.gpr[2] = 0x1000u;
    const u32 clamped_x = static_cast<u32>(x < -0x1000 ? -0x1000 : (x < 0x1000 ? x : 0x1000));
    const u32 clamped_y = static_cast<u32>(y < -0x1000 ? -0x1000 : (y < 0x1000 ? y : 0x1000));
    if (object != 0u) {
        ctx.gpr[4] = object;
        ctx.gpr[5] = 1u;
        ctx.gpr[2] = sext(load16(object + 0x24u), 16);
        bool same = false;
        if (ctx.gpr[2] == clamped_x) {
            ctx.gpr[2] = sext(load16(object + 0x26u), 16);
            same = ctx.gpr[2] == clamped_y;
        }
        if (!same) {
            store16(object + 0x24u, clamped_x);
            store16(object + 0x26u, clamped_y);
            call_args(rt, ctx, 0x08ADDF88u, {object, 1u});
        }
    }
}
// Sets bit 2 of the object's word +0xC when a1's word +4 is non-zero (clears it otherwise) and, when that changes the word, walks the
// list from the object's +0x18 node: each node whose word +8 is not negative gets a call to 0x08AE85E8 with its halfword +0x1A,
// a1 = a frame slot holding 0x15 and the flag, and the walk moves on to the next node.
void func_08AE3B24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4Cu}, {18u, 0x48u}, {17u, 0x44u}, {16u, 0x40u}});
    const u32 flag = word(rt, source + 4u);
    ctx.gpr[17] = flag;
    ctx.gpr[2] = word(rt, object + 0xCu);
    ctx.gpr[5] = flag != 0u ? (ctx.gpr[2] | 4u) : (ctx.gpr[2] & ~4u);
    ctx.gpr[16] = 0u;
    if (ctx.gpr[2] != ctx.gpr[5]) {
        ctx.gpr[3] = word(rt, object + 0x18u);
        put(rt, object + 0xCu, ctx.gpr[5]);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 8u);
        ctx.gpr[2] = static_cast<s32>(ctx.gpr[2]) < 0 ? 1u : 0u;
        if (ctx.gpr[2] == 0u) ctx.gpr[16] = ctx.gpr[3];
        ctx.gpr[18] = 0x15u;
        while (ctx.gpr[16] != 0u) {
            put(rt, frame.at(0u), 0x15u);
            ctx.gpr[5] = frame.at(0u);
            put(rt, frame.at(4u), flag);
            ctx.gpr[4] = sext(load16(ctx.gpr[16] + 0x1Au), 16);
            call_here(rt, ctx, 0x08AE85E8u);
            ctx.gpr[3] = word(rt, ctx.gpr[16] + 4u);
            ctx.gpr[2] = word(rt, ctx.gpr[3] + 8u);
            ctx.gpr[2] = static_cast<s32>(ctx.gpr[2]) < 0 ? 1u : 0u;
            if (ctx.gpr[2] != 0u) ctx.gpr[3] = 0u;
            ctx.gpr[16] = ctx.gpr[3];
        }
    }
}
// Looks up the record of 0x08AEDA20 (called with a1 = 0x08C92358, a2 forwarded) and, when it has flag 0x80 at +0xC, scales the two
// inputs by 0x16A2 / 4096 (arithmetic shift), clamps each to +-0x1000 and stores them as halfwords at +0x40 (x) and +0x42 (y).
void func_08AEDB60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
    ctx.gpr[17] = ctx.gpr[5];
    ctx.gpr[16] = ctx.gpr[6];
    ctx.gpr[5] = 0x08C92358u;
    call_here(rt, ctx, 0x08AEDA20u);
    const u32 record = ctx.gpr[2];
    ctx.gpr[7] = record;
    if (record != 0u) {
        ctx.gpr[2] = word(rt, record + 0xCu) & 0x80u;
        ctx.gpr[3] = 0x16A2u;
        if (ctx.gpr[2] != 0u) {
            const std::int64_t y_product = static_cast<std::int64_t>(static_cast<s32>(ctx.gpr[16])) * static_cast<s32>(ctx.gpr[3]);
            const std::int64_t x_product = static_cast<std::int64_t>(static_cast<s32>(ctx.gpr[17])) * static_cast<s32>(ctx.gpr[3]);
            ctx.gpr[16] = static_cast<u32>(static_cast<s32>(static_cast<u32>(y_product)) >> 12);
            ctx.gpr[3] = static_cast<u32>(x_product);
            ctx.gpr[17] = static_cast<u32>(static_cast<s32>(ctx.gpr[3]) >> 12);
        }
        const u32 x = ctx.gpr[17];
        const u32 y = ctx.gpr[16];
        ctx.gpr[4] = 0x1000u;
        ctx.gpr[2] = static_cast<s32>(x) < -0x1000 ? 1u : 0u;
        ctx.gpr[8] = static_cast<s32>(y) < -0x1000 ? 1u : 0u;
        ctx.gpr[3] = static_cast<s32>(x) < 0x1000 ? x : 0x1000u;
        ctx.gpr[6] = static_cast<s32>(y) < 0x1000 ? y : 0x1000u;
        if (ctx.gpr[2] != 0u) ctx.gpr[3] = 0xFFFFF000u;
        if (ctx.gpr[8] != 0u) ctx.gpr[6] = 0xFFFFF000u;
        store16(record + 0x42u, ctx.gpr[6]);
        store16(record + 0x40u, ctx.gpr[3]);
    }
}
void func_08AEFD90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const s32 index = static_cast<s32>(ctx.gpr[4]);
    const u32 report = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    if (index >= 0) {
        const s32 last = static_cast<s32>(word(rt, 0x08D41AD0u + 0x544u) - 1u);
        if (!(last < index)) {
            const u32 record = word(rt, 0x08D41AD0u + 0x540u) + (static_cast<u32>(index) << 6);
            if ((word(rt, record + 0xCu) & 1u) != 0u) {
                ctx.gpr[2] = record;
                return;
            }
        }
    }
    if (report != 0u && (word(rt, 0x08CDFB3Cu) & 1u) != 0u)
        call_args(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0xF1Fu, 0x08C925B8u, report, static_cast<u32>(index)});
    ctx.gpr[2] = 0u;
}
// 0x08AF61A4 (a0 = the object, a1 and a2 forwarded unchanged as t0 and t1, a3 = an optional vector x/y/z/w at +0/+4/+8/+0xC, t0 = an
// optional vector x/y/z at +0/+4/+8): only when the object's word +0x9C is set, the first vector (default 0/0/0/1) lands at sp + 0xC and
// the second (default 0/0/0) at sp, and 0x08AF5D60(object, halfword +0x8C, sp + 0xC, sp, a1, a2) runs with them as its a2 / a3. v0 is
// the object's word +0x9C (0) when it is clear, else that call's result.
void func_08AF61A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 forwarded_1 = ctx.gpr[5];
    const u32 forwarded_2 = ctx.gpr[6];
    const u32 whole_source = ctx.gpr[7];
    const u32 part_source = ctx.gpr[8];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x20u}});
    const u32 flag = word(rt, object + 0x9Cu);
    ctx.gpr[2] = flag;
    if (flag == 0u) return;
    float whole[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    if (whole_source != 0u) {
        whole[0] = float_at(rt, whole_source);
        whole[1] = float_at(rt, whole_source + 0x4u);
        whole[2] = float_at(rt, whole_source + 0x8u);
        whole[3] = float_at(rt, whole_source + 0xCu);
    }
    float part[3] = {0.0f, 0.0f, 0.0f};
    if (part_source != 0u) {
        part[0] = float_at(rt, part_source);
        part[1] = float_at(rt, part_source + 0x4u);
        part[2] = float_at(rt, part_source + 0x8u);
    }
    for (unsigned i = 0u; i < 4u; ++i) put_float(rt, frame.at(0xCu + 0x4u * i), whole[i]);
    for (unsigned i = 0u; i < 3u; ++i) put_float(rt, frame.at(0x4u * i), part[i]);
    call_set(rt, ctx, 0x08AF5D60u, {object, load16(object + 0x8Cu), frame.at(0xCu), frame.at(0u), forwarded_1, forwarded_2});
}
// Calls 0x08B344E0 on the table 0x08D473C0 (a1 and a2 forwarded), then reads the record at [a0] + 0xD4. When its byte +0x29 is set
// and 0x08B09530 on the record answers a1, 0x08B09298 runs on it with a2 (answer 1). Calls 0x08B3457C on the table and answers
// whether the record matched.
void func_08B09B5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 extra = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}, {16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}});
    ctx.gpr[17] = 0x08D40000u;
    ctx.gpr[16] = object;
    ctx.gpr[4] = 0x08D473C0u;
    ctx.gpr[19] = key;
    ctx.gpr[18] = extra;
    call_here(rt, ctx, 0x08B344E0u);
    const u32 record = word(rt, object) + 0xD4u;
    ctx.gpr[16] = record;
    ctx.gpr[3] = static_cast<u32>(load8(record + 0x29u));
    ctx.gpr[4] = record;
    bool matched = false;
    if (ctx.gpr[3] != 0u) {
        call_here(rt, ctx, 0x08B09530u);
        ctx.gpr[4] = ctx.gpr[18];
        ctx.gpr[5] = record;
        if (ctx.gpr[2] == ctx.gpr[19]) {
            call_here(rt, ctx, 0x08B09298u);
            matched = true;
        }
    }
    ctx.gpr[4] = 0x08D473C0u;
    call_here(rt, ctx, 0x08B3457Cu);
    ctx.gpr[2] = matched ? 1u : 0u;
}
// Calls 0x08B0F264 on a local 0x30-byte scratch at sp+0x10 (its first two words zeroed; a0 = scratch, a1 and a2 forwarded, a3 = sp,
// t0 = a3, t1 = t0 & 0xFF), then copies the scratch's 0x30 bytes to the destination at a0 (the 3 words after the first 0x10 are copied in
// 16-byte steps and the tail words directly). Answers a0.
void func_08B0F448(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dest = ctx.gpr[4];
    const u32 arg3 = ctx.gpr[7];
    const u32 arg4 = ctx.gpr[8] & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x58u}, {16u, 0x50u}, {17u, 0x54u}});
    const u32 scratch = frame.at(0x10u);
    const u32 stack_base = frame.at(0u);
    const u32 scratch_end = frame.at(0x40u);
    ctx.gpr[16] = scratch;
    ctx.gpr[17] = dest;
    ctx.gpr[9] = arg4;
    ctx.gpr[8] = arg3;
    ctx.gpr[7] = stack_base;
    ctx.gpr[4] = scratch;
    put(rt, stack_base, 0u);
    put(rt, frame.at(4u), 0u);
    call_here(rt, ctx, 0x08B0F264u);
    ctx.gpr[6] = dest;
    ctx.gpr[7] = scratch_end;
    u32 source = scratch;
    u32 target = dest;
    do {
        const u32 w0 = word(rt, source);
        const u32 w1 = word(rt, source + 4u);
        const u32 w2 = word(rt, source + 8u);
        const u32 w3 = word(rt, source + 0xCu);
        ctx.gpr[2] = w0;
        ctx.gpr[3] = w1;
        ctx.gpr[4] = w2;
        ctx.gpr[5] = w3;
        put(rt, target, w0);
        source += 0x10u;
        target += 0x10u;
        put(rt, target - 0xCu, w1);
        put(rt, target - 8u, w2);
        put(rt, target - 4u, w3);
        ctx.gpr[16] = source;
        ctx.gpr[6] = target;
    } while (source != scratch_end);
    const u32 tail_a = word(rt, source + 8u);
    const u32 tail_b = word(rt, source);
    const u32 tail_c = word(rt, source + 4u);
    ctx.gpr[2] = tail_a;
    ctx.gpr[3] = tail_b;
    ctx.gpr[4] = tail_c;
    put(rt, target + 8u, tail_a);
    ctx.gpr[2] = dest;
    put(rt, target, tail_b);
    put(rt, target + 4u, tail_c);
    ctx.gpr[2] = dest;
}
// Same as 0x08B0F448 with 0x08B0F4E0 as the callee: calls it on the local scratch at sp+0x10 (a0 = scratch, a1 forwarded, a2 = sp,
// a3 = a2, t0 = a3 & 0xFF), then copies the scratch's 0x30 bytes to the destination at a0. Answers a0.
void func_08B0F570(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x60u); G[16] = frame.at(0x10u); G[8] = G[7] & 0xFFu; G[7] = G[6]; G[6] = frame.at(0u); G[17] = G[4]; G[4] = G[16]; put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); call_here(rt, ctx, 0x08B0F4E0u); G[6] = G[17]; G[7] = frame.at(0x40u); do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[2] = word(rt, G[16] + 8u); G[3] = word(rt, G[16]); G[4] = word(rt, G[16] + 4u); put(rt, G[6] + 8u, G[2]); G[2] = G[17]; put(rt, G[6], G[3]); put(rt, G[6] + 4u, G[4]); } G[16] = s0; G[17] = s1; }
// When the byte at 0x08D47494 is set, calls 0x08B34888 on the table 0x08D47468, finds the first node of the list at 0x08D4745C
// (node +4 is the head, +8 the next; the key is the object's word +0x10) whose word +0x10 is not below that key, and calls 0x08B1FC10
// with the list head, a2 = object + 4. Then tail-calls 0x08B34B24 with a0 = 0x08D47468. Answers 0x08D40000 when the byte is clear.
void func_08B10E58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
        ctx.gpr[2] = 0x08D40000u;
        ctx.gpr[16] = object;
        ctx.gpr[3] = static_cast<u32>(load8(0x08D47494u));
        if (ctx.gpr[3] == 0u) return;
        ctx.gpr[17] = 0x08D40000u;
        ctx.gpr[4] = 0x08D47468u;
        call_here(rt, ctx, 0x08B34888u);
        ctx.gpr[4] = 0x08D40000u;
        ctx.gpr[2] = 0x08D4745Cu;
        ctx.gpr[5] = word(rt, ctx.gpr[2] + 4u);
        ctx.gpr[6] = word(rt, object + 0x10u);
        while (ctx.gpr[5] != 0u) {
            ctx.gpr[3] = word(rt, ctx.gpr[5]);
            ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x10u);
            ctx.gpr[2] = static_cast<s32>(ctx.gpr[6]) < static_cast<s32>(ctx.gpr[2]) ? 1u : 0u;
            if (ctx.gpr[2] != 0u) break;
            ctx.gpr[5] = word(rt, ctx.gpr[5] + 8u);
        }
        ctx.gpr[4] = 0x08D4745Cu;
        ctx.gpr[6] = object + 4u;
        call_here(rt, ctx, 0x08B1FC10u);
        ctx.gpr[4] = 0x08D47468u;
    }
    jump(ctx, 0x08B34B24u);
}
// When the byte at 0x08D47494 is clear, tail-calls 0x08B2E064 (answer 0x08D40000). Otherwise it calls 0x08B105D0 on the
// first word of each node of the list at 0x08D47460 (next at +8), then 0x08B10F7C on the first word of each node of the list at
// 0x08D77350 (next at +0), then 0x08B174D4, and clears the byte.
void func_08B10FE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = 0x08D40000u; G[2] = load8(0x08D47494u); if (G[2] == 0u) { G[2] = 0x08D40000u; G[16] = s0; G[17] = s1; jump(ctx, 0x08B2E064u); return; } G[16] = word(rt, 0x08D47460u); G[2] = 0x08D70000u; while (G[16] != 0u) { G[4] = word(rt, G[16]); call_here(rt, ctx, 0x08B105D0u); G[2] = word(rt, G[16] + 8u); G[16] = G[2]; } G[2] = 0x08D70000u; G[16] = word(rt, 0x08D77350u); while (G[16] != 0u) { G[4] = word(rt, G[16] + 4u); call_here(rt, ctx, 0x08B10F7Cu); G[16] = word(rt, G[16]); } call_here(rt, ctx, 0x08B174D4u); store8(0x08D47494u, 0u); } G[16] = s0; G[17] = s1; }
// Splits a0 (seconds) into three byte fields: hours = a0 / 3600, minutes = (a0 mod 3600) / 60, seconds = the rest (signed divisions done
// by multiply-high and shift). Answers hours | minutes << 8 | seconds << 16 (the top byte is 0).
void func_08B1B6A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    (void)rt;
    const u32 total = ctx.gpr[4];
    const std::int64_t product = static_cast<std::int64_t>(static_cast<std::int32_t>(total)) * static_cast<std::int32_t>(0x91A2B3C5u);
    const u32 sign = static_cast<u32>(static_cast<std::int32_t>(total) >> 31);
    const u32 high = static_cast<u32>(static_cast<std::uint64_t>(product) >> 32);
    const u32 hours = static_cast<u32>(static_cast<std::int32_t>(high + total) >> 11) - sign;
    const u32 rest = total - hours * 3600u;
    const std::int64_t product2 = static_cast<std::int64_t>(static_cast<std::int32_t>(rest)) * static_cast<std::int32_t>(0x88888889u);
    const u32 sign2 = static_cast<u32>(static_cast<std::int32_t>(rest) >> 31);
    const u32 high2 = static_cast<u32>(static_cast<std::uint64_t>(product2) >> 32);
    const u32 minutes = static_cast<u32>(static_cast<std::int32_t>(high2 + rest) >> 5) - sign2;
    const u32 seconds = rest - minutes * 60u;
    ctx.gpr[3] = minutes & 0xFFu;
    ctx.gpr[4] = seconds & 0xFFu;
    ctx.gpr[2] = ((hours & 0xFFu) | ((minutes & 0xFFu) << 8) | ((seconds & 0xFFu) << 16)) & 0x00FFFFFFu;
}
// Waits while the byte at 0x08D68D4C is set (calling 0x08C7A988 with 100), calls 0x08C7A820 with the table 0x08CB542C and 0x03415002
// (a2 = 0x08D68D48, a3 = 4, t0 = t1 = 0), calls 0x08B2D45C, then 0x08B2EE2C and 0x08B64654 on the word at 0x08D68D44 when set.
// Tail-calls 0x08C7AA00 with a0 = the word at 0x08D68D48.
void func_08B2D584(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = 0x08D70000u; G[2] = load8(0x08D68D4Cu); G[17] = 0x08D70000u; if (G[2] != 0u) { do { G[4] = 0x64u; call_here(rt, ctx, 0x08C7A988u); G[3] = load8(0x08D68D4Cu); G[17] = 0x08D70000u; } while (G[3] != 0u); } G[4] = 0x08CB542Cu; G[5] = 0x03415002u; G[6] = 0x08D68D48u; G[7] = 4u; G[8] = 0u; G[9] = 0u; G[16] = 0x08D70000u; call_here(rt, ctx, 0x08C7A820u); call_here(rt, ctx, 0x08B2D45Cu); G[4] = word(rt, 0x08D68D44u); if (G[4] != 0u) { call_here(rt, ctx, 0x08B2EE2Cu); G[4] = word(rt, 0x08D68D44u); call_here(rt, ctx, 0x08B64654u); } G[4] = word(rt, 0x08D68D48u); } G[16] = s0; G[17] = s1; jump(ctx, 0x08C7AA00u); }
// Calls 0x08B344E0 on a0 + 0x12C, then calls the object's method at vtable +0xBC on the object; when that answers non-zero, the
// method at +0x48. Then the method at +0xA4 on the object; when that answers non-zero and the pointer at +0xB0 is set, the method at
// vtable +0x4C of that pointee runs on it. Clears the byte +0xB7 and tail-calls 0x08B3457C on a0 + 0x12C.
void func_08B40718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 inner = self + 0x12Cu;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
        ctx.gpr[17] = inner;
        ctx.gpr[16] = self;
        ctx.gpr[4] = inner;
        call_here(rt, ctx, 0x08B344E0u);
        const u32 method_bc = word(rt, word(rt, self) + 0xBCu);
        ctx.gpr[3] = word(rt, self);
        ctx.gpr[2] = method_bc;
        ctx.gpr[4] = self;
        call_here(rt, ctx, method_bc);
        if (ctx.gpr[2] != 0u) {
            const u32 method_48 = word(rt, word(rt, self) + 0x48u);
            ctx.gpr[3] = word(rt, self);
            ctx.gpr[2] = method_48;
            ctx.gpr[4] = self;
            call_here(rt, ctx, method_48);
        }
        const u32 method_a4 = word(rt, word(rt, self) + 0xA4u);
        ctx.gpr[3] = word(rt, self);
        ctx.gpr[2] = method_a4;
        ctx.gpr[4] = self;
        call_here(rt, ctx, method_a4);
        if (ctx.gpr[2] != 0u) {
            const u32 pointee = word(rt, self + 0xB0u);
            ctx.gpr[2] = pointee;
            ctx.gpr[4] = pointee;
            if (pointee != 0u) {
                ctx.gpr[2] = word(rt, pointee);
                ctx.gpr[3] = word(rt, ctx.gpr[2] + 0x4Cu);
                call_here(rt, ctx, ctx.gpr[3]);
            }
        }
        store8(self + 0xB7u, 0u);
        ctx.gpr[4] = inner;
    }
    jump(ctx, 0x08B3457Cu);
}
// Reads the record at a1 (word 0), runs 0x08B09F98 on a frame scratch with a1, then 0x08B0979C, 0x08B09528 (scratch) and 0x08B09298
// on the record +0x10. Calls 0x08B089A8 on the record (size 0x100) and the object's method at vtable +0x98 on the object, stores its
// byte answer at the record +0x38, then 0x08B08998 and 0x08B3F7CC (object +0xBB8), and 0x08B09290 on the scratch.
void func_08B41288(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x38u}, {16u, 0x30u}, {17u, 0x34u}});
    const u32 scratch = frame.at(0u);
    const u32 record = word(rt, ctx.gpr[5]);
    ctx.gpr[17] = record;
    ctx.gpr[16] = self;
    ctx.gpr[4] = scratch;
    call_here(rt, ctx, 0x08B09F98u);
    call_here(rt, ctx, 0x08B0979Cu);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = scratch;
    call_here(rt, ctx, 0x08B09528u);
    ctx.gpr[5] = scratch;
    ctx.gpr[4] = record + 0x10u;
    call_here(rt, ctx, 0x08B09298u);
    ctx.gpr[6] = static_cast<u32>(load8(self + 0xACu));
    ctx.gpr[4] = record;
    ctx.gpr[5] = 0x100u;
    call_here(rt, ctx, 0x08B089A8u);
    const u32 method_98 = word(rt, word(rt, self) + 0x98u);
    ctx.gpr[2] = method_98;
    ctx.gpr[4] = self;
    call_here(rt, ctx, method_98);
    store8(record + 0x38u, ctx.gpr[2]);
    ctx.gpr[4] = record;
    ctx.gpr[5] = static_cast<u32>(load8(self + 0xACu));
    call_here(rt, ctx, 0x08B08998u);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = self + 0xBB8u;
    call_here(rt, ctx, 0x08B3F7CCu);
    ctx.gpr[4] = scratch;
    call_here(rt, ctx, 0x08B09290u);
}
// When the word at a0 is the tag 0x33305452, subtracts the word +4 from a1 and stores the difference at +4. When that is non-zero
// and the count at +0xC is positive, calls 0x08B48944 on each entry (from a0 + 0x10, 0x10 bytes apart, a1 = the difference) in turn.
void func_08B489D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 amount = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[2] = 0x33305452u;
    ctx.gpr[3] = word(rt, self);
    ctx.gpr[17] = self;
    if (ctx.gpr[3] != ctx.gpr[2]) return;
    ctx.gpr[2] = word(rt, self + 4u);
    const u32 difference = amount - ctx.gpr[2];
    ctx.gpr[18] = difference;
    put(rt, self + 4u, difference);
    if (difference == 0u) return;
    ctx.gpr[2] = word(rt, self + 0xCu);
    ctx.gpr[19] = 0u;
    if (static_cast<s32>(ctx.gpr[2]) > 0) {
        u32 entry = self + 0x10u;
        do {
            ctx.gpr[16] = entry;
            ctx.gpr[4] = entry;
            ctx.gpr[5] = difference;
            call_here(rt, ctx, 0x08B48944u);
            ctx.gpr[2] = word(rt, self + 0xCu);
            ctx.gpr[19] += 1u;
            ctx.gpr[2] = static_cast<s32>(ctx.gpr[19]) < static_cast<s32>(ctx.gpr[2]) ? 1u : 0u;
            entry += 0x10u;
        } while (ctx.gpr[2] != 0u);
    }
}
void func_08B55860(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[9] = 0x08D6CE00u; G[10] = 0xB1000000u; G[2] = G[4] >> 24; G[11] = 0xB0000000u; G[10] = (G[10] & ~0x00FF0000u) | ((G[2] & 0xFFu) << 16); G[2] = 3u; G[3] = G[6]; G[8] = G[5]; G[11] = (G[11] & 0xFF000000u) | (G[4] & 0x00FFFFFFu); G[12] = 3u; G[6] = 8u; if (G[5] != G[2]) { G[12] = 4u; G[6] = 0x10u; } G[4] = word(rt, G[9] + 0x27Cu); G[5] = word(rt, G[9] + 0x278u); G[7] = word(rt, G[9] + 0x5Cu); G[2] = G[3] + G[6]; G[3] = word(rt, G[9] + 0x25Cu); G[6] = word(rt, G[9] + 0x6Cu); G[2] -= 1u; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> (G[12] & 31u)); G[3] = (G[3] & ~3u) | (G[8] & 3u); G[2] &= 0x3Fu; G[4] |= 0x30u; G[5] |= 0x30u; G[6] |= 0x80u; G[8] = G[7] + 8u; store8(G[9] + 0x258u, G[2]); put(rt, G[9] + 0x25Cu, G[3]); put(rt, G[9] + 0x27Cu, G[4]); put(rt, G[9] + 0x278u, G[5]); put(rt, G[9] + 0x6Cu, G[6]); put(rt, G[7], G[11]); put(rt, G[7] + 4u, G[10]); put(rt, G[9] + 0x5Cu, G[8]); }
// Calls 0x08B7E89C(a0, a1 = cursor, a2 = remaining) and advances the cursor by its answer until the remaining count reaches 0. When
// the answer is -1 it calls 0x08B77D40 and continues while the word at its result is 4. Answers the total minus what remains.
void func_08B61484(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = 4u; G[20] = G[6]; G[19] = 0xFFFFFFFFu; G[18] = G[4]; G[17] = G[5]; G[16] = G[6]; G[5] = G[17]; for (;;) { G[6] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x08B7E89Cu); if (G[2] != G[19]) { G[16] -= G[2]; G[17] += G[2]; if (G[16] == 0u) break; G[5] = G[17]; continue; } call_here(rt, ctx, 0x08B77D40u); G[3] = word(rt, G[2]); G[5] = G[17]; if (G[3] != G[21]) break; } G[2] = G[20] - G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08B639D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[16] = G[5]; G[4] = G[16]; G[3] = word(rt, G[5]); G[5] = word(rt, G[6]); G[2] = word(rt, G[3] + 8u); put(rt, frame.at(0u), G[5]); call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = G[16]; G[6] = frame.at(0u); G[7] = 1u; if (G[2] != 0u) { G[2] = word(rt, frame.at(0u)); G[3] = word(rt, G[2]); put(rt, frame.at(0u), G[3]); } G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x10u); call_here(rt, ctx, G[2]); G[3] = 0u; if (G[2] != 0u) { G[2] = word(rt, frame.at(0u)); G[3] = 1u; put(rt, G[18], G[2]); } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08B7748C (a0 = ?, a1 = a flag word, a2-a3 and t0-t3 = a variadic tail): the flag word's low two bits pick a mode (0 -> 1, 1 -> 2, 2 -> 3,
// 3 -> 0) and its bits 8, 0x200, 0x400 and 0x800 are or-ed in, bit 3 adding 0x100 and bit 0x4000 a 4; the tail is spilled at sp + 0x18 and
// 0x08C7A870 is called with (a0, flags, 0x1A4, flags | 4, t0, t1, t2, t3).
void func_08B7748C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], input = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    put(rt, frame.at(0x18u), ctx.gpr[6]);
    put(rt, frame.at(0x1Cu), ctx.gpr[7]);
    put(rt, frame.at(0x20u), ctx.gpr[8]);
    put(rt, frame.at(0x24u), ctx.gpr[9]);
    put(rt, frame.at(0x28u), ctx.gpr[10]);
    put(rt, frame.at(0x2Cu), ctx.gpr[11]);
    u32 mode = 0u;
    switch (input & 0x3u) {
    case 0u: mode = 0x1u; break;
    case 0x1u: mode = 0x2u; break;
    case 0x2u: mode = 0x3u; break;
    default: break;
    }
    if ((input & 0x8u) != 0u) mode |= 0x100u;
    mode |= input & 0x200u;
    mode |= input & 0x400u;
    mode |= input & 0x800u;
    const u32 with_bit2 = mode | 0x4u;
    if ((input & 0x4000u) != 0u) mode = with_bit2;
    call_set(rt, ctx, 0x08C7A870u, {object, mode, 0x1A4u, with_bit2, ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
}
void func_08B7BBF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B796C4u); G[4] = G[2]; G[5] = G[16]; } G[16] = s0; jump(ctx, 0x08B7BC20u); }
// The 8-byte twin of 08C4B174: copies (object +4 end - a2) / 8 word pairs from a2 to a1, calls 08B90DA0 on the copy end
// with a frame scratch slot, and trims the object's +4 end by the consumed bytes rounded down to 8. Returns a1.
void func_08B90DB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = G[4];
    const u32 dst_start = G[5];
    const u32 src_start = G[6];
    const s32 pairs = static_cast<s32>(word(rt, object + 4u) - src_start) >> 3;
    u32 dst = dst_start;
    u32 src = src_start;
    for (s32 i = 0; i < pairs; ++i) {
        const u32 lo = word(rt, src);
        const u32 hi = word(rt, src + 4u);
        put(rt, dst, lo);
        src += 8u;
        put(rt, dst + 4u, hi);
        dst += 8u;
    }
    const u32 top = word(rt, object + 4u);
    G[4] = dst;
    G[5] = top;
    G[6] = frame.at(0u);
    call_here(rt, ctx, 0x08B90DA0u);
    const u32 trimmed = word(rt, object + 4u) - ((src_start - dst_start) & ~7u);
    put(rt, object + 4u, trimmed);
    G[2] = dst_start;
    G[3] = trimmed;
}
// One-time setup of the static block at 0x08D75F5C: while the flag byte at 0x08D75F50 is zero and 08B6441C returns non-zero,
// it fills the block (type 0x1001, name at 0x08D75F68, the rest zero), calls 08B64494 and then 08B77B1C. Returns the block.
void func_08BB1544(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 flag = 0x08D75F50u;
    const u32 block = 0x08D75F5Cu;
    const u32 name = 0x08D75F68u;
    if (sext(load8(flag), 8) == 0u) {
        G[4] = flag;
        call_here(rt, ctx, 0x08B6441Cu);
        G[5] = name;
        G[4] = flag;
        if (G[2] != 0u) {
            put(rt, block + 0x18u, 0x1001u);
            put(rt, block + 0xCu, name);
            put(rt, block + 0x10u, 0u);
            put(rt, block + 4u, 0u);
            put(rt, block + 8u, 0u);
            put(rt, block + 0x14u, name);
            put(rt, block + 0x1Cu, 0u);
            put(rt, block + 0x20u, 0u);
            put(rt, block + 0x24u, 0u);
            put(rt, block, 0u);
            call_here(rt, ctx, 0x08B64494u);
            G[4] = 0x088B276Cu;
            call_here(rt, ctx, 0x08B77B1Cu);
        }
    }
    G[2] = block;
}
// Sets the object at a0 to the 0x08CD5E58 vtable, takes the header at (object +0x14) and, unless it is the 0x08D74FD0
// sentinel, calls 08B60804 and (when that returns <= 0) 08B8542C on it; then sets the 0x08CD5E30 vtable and runs three
// member finishers (08A5B9EC on +0xC, 08A5BB5C, 08A5BC54 with 0x18 / 4). Returns no value of its own.
void func_08C3BE94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = G[4];
    const u32 header = word(rt, object + 0x14u);
    const u32 node = header - 0xCu;
    put(rt, object, 0x08CD5E58u);
    if (node != 0x08D74FD0u) {
        G[4] = header - 4u;
        G[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        G[4] = node;
        G[5] = frame.at(0u);
        if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    put(rt, object, 0x08CD5E30u);
    G[4] = object + 0xCu;
    call_here(rt, ctx, 0x08A5B9ECu);
    G[4] = object;
    call_here(rt, ctx, 0x08A5BB5Cu);
    G[4] = object;
    G[5] = 0x18u;
    G[6] = 4u;
    call_here(rt, ctx, 0x08A5BC54u);
}
// Moves the block [a0, a1) up to its end in 8-byte steps while at least 0x10 bytes remain: each step copies the first
// eight bytes of the source to the slot just below the cursor and calls 08C3E380 with the step count.
void func_08C3E450(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[6] = G[5] - G[4]; G[2] = static_cast<std::int32_t>(G[6]) < 0x10 ? 1u : 0u; G[19] = G[4]; if (G[2] == 0u) { G[2] = G[4] - G[5]; G[2] += G[6]; G[16] = G[5]; G[18] = G[6] + G[2]; G[17] = G[6] - 8u; do { G[16] -= 8u; G[2] = word(rt, G[19]); G[3] = word(rt, G[19] + 4u); G[8] = word(rt, G[16]); G[9] = word(rt, G[16] + 4u); put(rt, G[16], G[2]); G[6] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 3); G[18] -= 8u; put(rt, G[16] + 4u, G[3]); G[4] = G[19]; G[5] = 0u; G[10] = G[16]; call_here(rt, ctx, 0x08C3E380u); G[2] = static_cast<std::int32_t>(G[18]) < 0x10 ? 1u : 0u; G[17] -= 8u; } while (G[2] == 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Copies the halfword pairs from a2 to a1, count = (object +4 end - a2) / 4 pairs, then calls 08C4B164 on the copy end
// with a frame scratch slot and trims the object's +4 end by the consumed bytes rounded down to 4. Returns a1.
void func_08C4B174(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = G[4];
    const u32 dst_start = G[5];
    const u32 src_start = G[6];
    const s32 pairs = static_cast<s32>(word(rt, object + 4u) - src_start) >> 2;
    u32 dst = dst_start;
    u32 src = src_start;
    for (s32 i = 0; i < pairs; ++i) {
        const u32 first = load16(src);
        const u32 second = load16(src + 2u);
        store16(dst, first);
        src += 4u;
        store16(dst + 2u, second);
        dst += 4u;
    }
    const u32 top = word(rt, object + 4u);
    G[4] = dst;
    G[5] = top;
    G[6] = frame.at(0u);
    call_here(rt, ctx, 0x08C4B164u);
    const u32 trimmed = word(rt, object + 4u) - ((src_start - dst_start) & ~3u);
    put(rt, object + 4u, trimmed);
    G[2] = dst_start;
    G[3] = trimmed;
}
// Makes the object at a0 from a fresh 0x24-byte block (08B62344) and the sub-object built from a1..a3 (08B38C78): it stores
// the vtable, the owner pointer, bumps the owner's +4 count when there is one, then stores the second vtable.
void func_08C50DA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[4]; G[4] = 0x24u; G[18] = G[7]; G[17] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08B62344u); G[4] = G[2]; G[5] = G[16]; G[6] = G[17]; G[7] = G[18]; G[19] = G[2]; call_here(rt, ctx, 0x08B38C78u); G[2] = 0x08CDA8F8u; put(rt, G[20], G[2]); put(rt, G[20] + 4u, G[19]); if (G[19] != 0u) { G[2] = word(rt, G[19] + 4u) + 1u; put(rt, G[19] + 4u, G[2]); } G[2] = 0x08CDA908u; put(rt, G[20], G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08C733EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 8u); G[2] = word(rt, G[4] + 0xCu); G[2] = G[3] < G[2] ? 1u : 0u; G[5] = G[3] + 1u; if (G[2] != 0u) { G[2] = load8(G[3]); put(rt, G[4] + 8u, G[5]); G[2] += 1u; } else { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x28u); call_here(rt, ctx, G[2]); G[2] += 1u; } G[3] = 0xFFFFFFFFu; if (G[2] == 0u) { G[2] = G[3]; G[16] = s0; return; } G[3] = word(rt, G[16] + 8u); G[2] = word(rt, G[16] + 0xCu); G[2] = G[3] < G[2] ? 1u : 0u; G[4] = G[16]; if (G[2] != 0u) { G[3] = load8(G[3]); G[2] = G[3]; G[16] = s0; return; } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x24u); G[25] = G[2]; } G[16] = s0; jump(ctx, G[25]); }
// Builds the object at a0 from a1 (first) and a2 (record): resolves a base through 08B35F60, sets the vtable word,
// then runs three helpers on the object (08C75840, 08C75AF8, 08C75D90). Returns the object in v0.
void func_08C763A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 object = G[4];
    const u32 first = G[5];
    const u32 record = G[6];
    G[4] = first;
    call_here(rt, ctx, 0x08B35F60u);
    const u32 resolved = G[2];
    put(rt, object, 0x08D77498u + 0xCu);
    const u32 record_off = word(rt, word(rt, record) - 0xCu);
    G[4] = object;
    G[5] = resolved + record_off;
    call_here(rt, ctx, 0x08C75840u);
    G[4] = object;
    G[5] = first;
    G[6] = resolved;
    call_here(rt, ctx, 0x08C75AF8u);
    G[4] = object;
    G[5] = record;
    call_here(rt, ctx, 0x08C75D90u);
    G[2] = object;
}
// Copies the record at a1 into the object at a0: it clears the object's +4 word, stores the vtable word and the two
// base-offset fields, calls 08C771D4 with the inner pointer (a0 + 8), then tail-calls 08C54A7C on the object.
void func_08C792EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5] + 4u; G[18] = G[5] + 8u; G[17] = G[4] + 8u; G[16] = G[4]; G[3] = word(rt, G[5] + 4u); G[7] = word(rt, G[5]); G[6] = word(rt, G[5] + 0xCu); G[2] = word(rt, G[3] - 0xCu); put(rt, G[4] + 4u, 0u); G[2] = G[4] + G[2]; G[3] = word(rt, G[7] - 0xCu); G[4] = word(rt, G[5] + 8u); G[3] = G[16] + G[3]; put(rt, G[2], G[4]); G[4] = G[17]; put(rt, G[16], G[7]); put(rt, G[3], G[6]); call_here(rt, ctx, 0x08C771D4u); G[2] = word(rt, G[16]); G[5] = G[17]; G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; call_here(rt, ctx, 0x08C54A7Cu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_203
} // namespace gt::game

#define HOT203(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_203::name, gt::ReturnKind::kind)
// HOT203(0x08841D04u, func_08841D04, Word);  // no comparable synthetic case yet
HOT203(0x08B8C4A8u, func_08B8C4A8, Word);
HOT203(0x08BFC708u, func_08BFC708, Word);
HOT203(0x08BEB1D0u, func_08BEB1D0, Word);
HOT203(0x08BF0418u, func_08BF0418, Word);
HOT203(0x08BF2794u, func_08BF2794, Word);
HOT203(0x08C03D38u, func_08C03D38, Word);
HOT203(0x08C05A68u, func_08C05A68, Word);
HOT203(0x08C0780Cu, func_08C0780C, Word);
HOT203(0x08C08A9Cu, func_08C08A9C, Word);
HOT203(0x08C0A2FCu, func_08C0A2FC, Word);
HOT203(0x08C13590u, func_08C13590, Word);
// HOT203(0x089C7090u, func_089C7090, Word);  // no comparable synthetic case yet
HOT203(0x08C70314u, func_08C70314, Word);
HOT203(0x08C5DCF8u, func_08C5DCF8, Word);
HOT203(0x08BDDAD8u, func_08BDDAD8, Word);
HOT203(0x08AB7EC4u, func_08AB7EC4, Word);
// HOT203(0x08841D9Cu, func_08841D9C, Word);  // no comparable synthetic case yet
// HOT203(0x08841E34u, func_08841E34, Word);  // no comparable synthetic case yet
// HOT203(0x08841F80u, func_08841F80, Word);  // no comparable synthetic case yet
// HOT203(0x088420B0u, func_088420B0, Word);  // no comparable synthetic case yet
// HOT203(0x08842908u, func_08842908, Word);  // no comparable synthetic case yet
HOT203(0x08BFFE28u, func_08BFFE28, Word);
HOT203(0x08C0B5DCu, func_08C0B5DC, Word);
HOT203(0x08C1015Cu, func_08C1015C, Word);
HOT203(0x08A0255Cu, func_08A0255C, Word);
// HOT203(0x08A025F4u, func_08A025F4, Word);  // no comparable synthetic case yet
HOT203(0x08C703ACu, func_08C703AC, Word);
HOT203(0x08C5DDD8u, func_08C5DDD8, Word);
HOT203(0x08BDDBA0u, func_08BDDBA0, Word);
HOT203(0x08AB7F5Cu, func_08AB7F5C, Word);
HOT203(0x08843708u, func_08843708, Word);
HOT203(0x088435E8u, func_088435E8, Word);
HOT203(0x08A05490u, func_08A05490, Word);
HOT203(0x089CD7ECu, func_089CD7EC, Float);
// HOT203(0x0882F708u, func_0882F708, Word);  // no comparable synthetic case yet
// HOT203(0x0880D148u, func_0880D148, Word);  // no comparable synthetic case yet
HOT203(0x08A05640u, func_08A05640, Word);
HOT203(0x089E5B5Cu, func_089E5B5C, Float);
// HOT203(0x0883916Cu, func_0883916C, Word);  // no comparable synthetic case yet
// HOT203(0x0880D1E0u, func_0880D1E0, Word);  // no comparable synthetic case yet
// HOT203(0x0880B938u, func_0880B938, Word);  // no comparable synthetic case yet
HOT203(0x08824DA0u, func_08824DA0, Word);
// HOT203(0x08833CACu, func_08833CAC, Word);  // no comparable synthetic case yet
HOT203(0x088437A0u, func_088437A0, Word);
HOT203(0x08843838u, func_08843838, Word);
HOT203(0x08864AC8u, func_08864AC8, Word);
HOT203(0x0886AB7Cu, func_0886AB7C, Word);
// HOT203(0x08877CCCu, func_08877CCC, Word);  // no comparable synthetic case yet
HOT203(0x088CF414u, func_088CF414, Float);
HOT203(0x088DD7D8u, func_088DD7D8, Word);
HOT203(0x088E5234u, func_088E5234, Word);
// HOT203(0x088E6548u, func_088E6548, Word);  // no comparable synthetic case yet
HOT203(0x088EE154u, func_088EE154, Word);
HOT203(0x088F1000u, func_088F1000, Word);
HOT203(0x088FC6FCu, func_088FC6FC, Word);
HOT203(0x089107A0u, func_089107A0, Word);
HOT203(0x089341A0u, func_089341A0, Word);
HOT203(0x08938770u, func_08938770, Word);
HOT203(0x08939920u, func_08939920, Word);
HOT203(0x089399B8u, func_089399B8, Word);
HOT203(0x0893A414u, func_0893A414, Word);
HOT203(0x08940290u, func_08940290, Word);
HOT203(0x08949B04u, func_08949B04, Float);
HOT203(0x0895BC94u, func_0895BC94, Word);
HOT203(0x0896444Cu, func_0896444C, Word);
HOT203(0x089644E4u, func_089644E4, Word);
HOT203(0x0896A860u, func_0896A860, Word);
HOT203(0x0899AC9Cu, func_0899AC9C, Word);
HOT203(0x089B30F8u, func_089B30F8, Word);
// HOT203(0x089C83A4u, func_089C83A4, Word);  // no comparable synthetic case yet
// HOT203(0x089FD040u, func_089FD040, Word);  // no comparable synthetic case yet
// HOT203(0x089FD794u, func_089FD794, Word);  // no comparable synthetic case yet
// HOT203(0x08A028F4u, func_08A028F4, Word);  // no comparable synthetic case yet
HOT203(0x08A25C7Cu, func_08A25C7C, Word);
HOT203(0x08A2F3FCu, func_08A2F3FC, Word);
// HOT203(0x08A4064Cu, func_08A4064C, Word);  // no comparable synthetic case yet
// HOT203(0x08A5767Cu, func_08A5767C, Word);  // no comparable synthetic case yet
// HOT203(0x08A5E164u, func_08A5E164, Word);  // no comparable synthetic case yet
// HOT203(0x08A5E1FCu, func_08A5E1FC, Word);  // no comparable synthetic case yet
HOT203(0x08A6AC10u, func_08A6AC10, Word);
// HOT203(0x08A86078u, func_08A86078, Word);  // no comparable synthetic case yet
// HOT203(0x08A8DAB4u, func_08A8DAB4, Word);  // no comparable synthetic case yet
// HOT203(0x08A927B8u, func_08A927B8, Word);  // no comparable synthetic case yet
// HOT203(0x08A92850u, func_08A92850, Word);  // no comparable synthetic case yet
HOT203(0x08AA08B8u, func_08AA08B8, Word);
// HOT203(0x08AA6908u, func_08AA6908, Word);  // no comparable synthetic case yet
HOT203(0x08AA961Cu, func_08AA961C, Word);
// HOT203(0x08ABBE60u, func_08ABBE60, Word);  // no comparable synthetic case yet
HOT203(0x08AD44B4u, func_08AD44B4, Word);
HOT203(0x08AE006Cu, func_08AE006C, Word);
HOT203(0x08AE3B24u, func_08AE3B24, Word);
HOT203(0x08AEDB60u, func_08AEDB60, Word);
HOT203(0x08AEFD90u, func_08AEFD90, Word);
HOT203(0x08AF61A4u, func_08AF61A4, Word);
HOT203(0x08B09B5Cu, func_08B09B5C, Word);
HOT203(0x08B0F448u, func_08B0F448, Word);
HOT203(0x08B0F570u, func_08B0F570, Word);
HOT203(0x08B10E58u, func_08B10E58, Word);
// HOT203(0x08B10FE8u, func_08B10FE8, Word);  // no comparable synthetic case yet
HOT203(0x08B1B6A8u, func_08B1B6A8, Word);
// HOT203(0x08B2D584u, func_08B2D584, Word);  // no comparable synthetic case yet
HOT203(0x08B40718u, func_08B40718, Word);
HOT203(0x08B41288u, func_08B41288, Word);
HOT203(0x08B489D0u, func_08B489D0, Word);
HOT203(0x08B55860u, func_08B55860, Word);
// HOT203(0x08B61484u, func_08B61484, Word);  // no comparable synthetic case yet
HOT203(0x08B639D8u, func_08B639D8, Word);
HOT203(0x08B7748Cu, func_08B7748C, Word);
HOT203(0x08B7BBF4u, func_08B7BBF4, Word);
HOT203(0x08B90DB0u, func_08B90DB0, Word);
HOT203(0x08BB1544u, func_08BB1544, Word);
HOT203(0x08C3BE94u, func_08C3BE94, Word);
HOT203(0x08C3E450u, func_08C3E450, Word);
HOT203(0x08C4B174u, func_08C4B174, Word);
HOT203(0x08C50DA8u, func_08C50DA8, Word);
HOT203(0x08C733ECu, func_08C733EC, Word);
HOT203(0x08C763A4u, func_08C763A4, Word);
// HOT203(0x08C792ECu, func_08C792EC, Word);  // no comparable synthetic case yet
