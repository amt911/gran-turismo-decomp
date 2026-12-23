// Hot batch 202: thirty-seven-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_202 {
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
// A bound call through two {function, adjustment} pairs of the object at a0: the first (+0x14 / +0x18, an odd adjustment marks a
// virtual slot, the signed rest shifts `this`) is called on the object a2 points to, its result is the object the second pair
// (+0x1C / +0x20) is resolved on, and that one is tail called with (this', result).
void call_member_then_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 target = 0u;
    u32 second_this = 0u;
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 adjust = word(rt, self + 0x18u);
        const u32 function = word(rt, self + 0x14u);
        const u32 object = word(rt, ctx.gpr[6]);
        const u32 adjusted = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
        u32 callee = function;
        if ((adjust & 1u) != 0u) callee = word(rt, word(rt, adjusted) + function);
        ctx.gpr[3] = adjust & 1u;
        ctx.gpr[5] = adjust;
        ctx.gpr[6] = object;
        ctx.gpr[7] = function;
        ctx.gpr[8] = callee;
        ctx.gpr[4] = adjusted;
        call_here(rt, ctx, callee);
        result = ctx.gpr[2];
        const u32 second_adjust = word(rt, self + 0x20u);
        const u32 shifted = static_cast<u32>(static_cast<s32>(second_adjust) >> 1);
        second_this = result + shifted;
        if ((second_adjust & 1u) != 0u) {
            const u32 second_function = word(rt, self + 0x1Cu);
            ctx.gpr[3] = second_function;
            ctx.gpr[2] = word(rt, second_this) + second_function;
            target = word(rt, ctx.gpr[2]);
        } else {
            target = word(rt, self + 0x1Cu);
            ctx.gpr[3] = shifted;
            ctx.gpr[2] = 0u;
        }
        ctx.gpr[25] = target;
    }
    tail_call(ctx, target, {second_this, result});
}
// Releases the string whose body pointer is `string` (the empty shared body 0x08D75298 is never released): one reference dropped
// (0x08B60804), the body freed (0x08B93554) when none is left.
void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 string, u32 frame_slot) {
    const u32 body = string - 0xCu;
    ctx.gpr[2] = 0x08D75298u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = string - 4u;
    if (body == 0x08D75298u) return;
    const u32 references = call_args(rt, ctx, 0x08B60804u, {string - 4u, 0xFFFFFFFFu});
    ctx.gpr[4] = body;
    ctx.gpr[5] = frame_slot;
    if (static_cast<s32>(references) <= 0) call_args(rt, ctx, 0x08B93554u, {body, frame_slot});
}
// A temporary string is built (0x08AB85F0 / 0x08AB856C), `0x088755B4(self, text)` answers, and 0x0886B47C(*self, kind, !answer)
// takes the verdict; the string is released.
void apply_string_verdict(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 kind) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    call_args(rt, ctx, 0x08AB85F0u, {text});
    const u32 name = call_args(rt, ctx, 0x08AB856Cu, {text});
    const u32 found = call_args(rt, ctx, 0x088755B4u, {self, name});
    call_args(rt, ctx, 0x0886B47Cu, {word(rt, self), kind, (found ^ 1u) & 0xFFu});
    release_string(rt, ctx, word(rt, text), frame.at(0u));
}
// `count == 1`: `0x089DB3B4(frame +0, a1)` fills a scratch slot with a handle; the handle takes `receive(handle, a3)`, the slot is
// read again and `0x089DB14C(handle, a, b, c)` finishes; each null handle is reported (0x08A5BB7C) as it is dereferenced; the scratch
// is released (0x08A5B9EC).
void handle_two_steps(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 receive, u32 flag_a, u32 flag_b, u32 flag_c) {
    const u32 key = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 list = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = frame.at(0u);
    if (count != 1u) return;
    call_args(rt, ctx, 0x089DB3B4u, {frame.at(0u), key});
    u32 handle = word(rt, frame.at(0u));
    ctx.gpr[4] = 0x08CA752Cu;
    if (handle == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    call_args(rt, ctx, receive, {handle, list});
    handle = word(rt, frame.at(0u));
    ctx.gpr[4] = 0x08CA752Cu;
    if (handle == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    call_args(rt, ctx, 0x089DB14Cu, {handle, flag_a, flag_b, flag_c});
    call_args(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// In place over [a1, a2): each byte goes through the virtual `slot` of the object a0 (a char conversion); v0 = a2.
void convert_bytes(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot) {
    const u32 facet = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 last = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[2] = first < last ? 1u : 0u;
    if (first < last) {
        for (u32 at = first; at != last; ++at) {
            const u32 character = sext(rt.memory().load8(at), 8);
            const u32 converted = call_virtual(rt, ctx, word(rt, word(rt, facet) + slot), {facet, character});
            rt.memory().store8(at, static_cast<std::uint8_t>(converted));
        }
    }
    ctx.gpr[2] = last;
}
// A vector of words at self + `offset` (begin / end pointers) resized to a1 elements: 0x08B85798 trims the tail when it is longer,
// 0x08B85F30 appends the difference, filling with a temporary built at frame +0 (0x08A76AA0, released after).
void resize_word_vector(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 vector = self + offset;
    call_args(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
    const u32 begin = word(rt, self + offset);
    const u32 end = word(rt, vector + 4u);
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (count < size) {
        call_args(rt, ctx, 0x08B85798u, {vector, begin + count * 4u, end, frame.at(0u), size});
    } else {
        call_args(rt, ctx, 0x08B85F30u, {vector, end, count - size, frame.at(0u), size});
    }
    call_args(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// A flag byte at (*a0) + a1 + 0x4B4 that is `expected`: 0x08B344E0 on the sub-object at +0xEC, the owner's virtual +0x50 finds the
// slot, the flag and its mirror become `value`; then 0x08B3457C is tail called on the sub-object. v0 stays index + *a0 otherwise.
void toggle_flag(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 expected, u32 value) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 base = word(rt, self);
        ctx.gpr[2] = index + base;
        if (static_cast<u32>(rt.memory().load8(index + base + 0x4B4u)) == expected) {
            call_args(rt, ctx, 0x08B344E0u, {base + 0xECu});
            const u32 owner = word(rt, self);
            const u32 slot = call_virtual(rt, ctx, word(rt, word(rt, owner) + 0x50u), {owner, 0xFFFFFFFFu});
            if (slot != 0u) {
                rt.memory().store8(slot + index, static_cast<std::uint8_t>(value));
                ctx.gpr[2] = index + word(rt, self);
                rt.memory().store8(ctx.gpr[2] + 0x4B4u, static_cast<std::uint8_t>(value));
            }
            ctx.gpr[4] = word(rt, self) + 0xECu;
            tail = true;
        }
    }
    if (tail) tail_call(ctx, 0x08B3457Cu, {ctx.gpr[4]});
}
// Drops one strong reference of the counted object (count +4, weak count +8; virtual +8 disposes, virtual +0xC destroys). Returns
// the destroy target when both counts hit zero (0 otherwise); v0 as the original leaves it.
u32 release_counted(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 counted) {
    if (counted == 0u) return 0u;
    const u32 uses = word(rt, counted + 4u);
    put(rt, counted + 4u, uses - 1u);
    ctx.gpr[2] = 1u;
    if (uses != 1u) return 0u;
    call_virtual(rt, ctx, word(rt, word(rt, counted) + 8u), {counted});
    const u32 weak = word(rt, counted + 8u);
    put(rt, counted + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak != 1u) return 0u;
    ctx.gpr[2] = word(rt, counted);
    const u32 destroy = word(rt, ctx.gpr[2] + 0xCu);
    ctx.gpr[25] = destroy;
    return destroy;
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

void func_08BEAF2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_then_tail(rt, ctx);
}
// Copies 0x30-byte records from a0 up to a1 into the array at a2: each gets the vtable word 0x08CCDE00 at +0, words at +4 and
// +8 and floats at +0xC..+0x2C. Returns the advanced destination in v0; v1 is the last word read.
void func_08BE65E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = ctx.gpr[5];
    u32 src = ctx.gpr[4];
    u32 dst = ctx.gpr[6];
    if (src == end) {
        ctx.gpr[2] = dst;
        return;
    }
    u32 last_word = ctx.gpr[3];
    do {
        if (dst != 0u) {
            ctx.fpr[0] = float_at(rt, src + 0xCu);
            ctx.fpr[1] = float_at(rt, src + 0x10u);
            const u32 word4 = word(rt, src + 4u);
            last_word = word(rt, src + 8u);
            ctx.fpr[2] = float_at(rt, src + 0x14u);
            ctx.fpr[3] = float_at(rt, src + 0x18u);
            ctx.fpr[4] = float_at(rt, src + 0x1Cu);
            put(rt, dst + 4u, word4);
            put(rt, dst + 8u, last_word);
            put_float(rt, dst + 0xCu, ctx.fpr[0]);
            put_float(rt, dst + 0x10u, ctx.fpr[1]);
            put_float(rt, dst + 0x14u, ctx.fpr[2]);
            put_float(rt, dst + 0x18u, ctx.fpr[3]);
            put_float(rt, dst + 0x1Cu, ctx.fpr[4]);
            put(rt, dst, 0x08CCDE00u);
            ctx.fpr[0] = float_at(rt, src + 0x20u);
            put_float(rt, dst + 0x20u, ctx.fpr[0]);
            ctx.fpr[1] = float_at(rt, src + 0x24u);
            put_float(rt, dst + 0x24u, ctx.fpr[1]);
            ctx.fpr[0] = float_at(rt, src + 0x28u);
            put_float(rt, dst + 0x28u, ctx.fpr[0]);
            ctx.fpr[1] = float_at(rt, src + 0x2Cu);
            put_float(rt, dst + 0x2Cu, ctx.fpr[1]);
        }
        src += 0x30u;
        dst += 0x30u;
    } while (src != end);
    ctx.gpr[3] = last_word;
    ctx.gpr[2] = dst;
}
void func_08B64DB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_bytes(rt, ctx, 0x8u);
}
// Calls the method at vtable +0xA0 of a0, then 0x08B17A98 on its result. The record a1 picks the second method by its +0x7C
// field (0xA: vtable +0xC0, else +0xC4), called with that result; the result is stored at record +0xA8. Tail calls 0x08B17AA8.
void func_08B16824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, word(rt, word(rt, self) + 0xA0u));
        const u32 first = ctx.gpr[2];
        ctx.gpr[4] = first;
        call_here(rt, ctx, 0x08B17A98u);
        const u32 second = ctx.gpr[2];
        const u32 kind = word(rt, record + 0x7Cu);
        ctx.gpr[5] = second;
        ctx.gpr[6] = second;
        ctx.gpr[4] = self;
        if (kind == 0xAu) {
            call_here(rt, ctx, word(rt, word(rt, self) + 0xC0u));
        } else {
            call_here(rt, ctx, word(rt, word(rt, self) + 0xC4u));
        }
        put(rt, record + 0xA8u, ctx.gpr[2]);
        ctx.gpr[4] = first;
    }
    jump(ctx, 0x08B17AA8u);
}
// With a2 == 1: 0x08A5DCF8 fills the scratch slot (frame +0) with a handle; the object the cell in a3 points to gets its method
// at vtable +0x50 called, then 0x08A5D8D4(handle, result, vtable). The scratch is released (0x08A5B9EC). Otherwise v0 = 1.
void func_08A5DD38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 scratch = frame.at(0u);
        const u32 cell = ctx.gpr[7];
        ctx.gpr[2] = 1u;
        ctx.gpr[4] = scratch;
        if (ctx.gpr[6] == 1u) {
            call_here(rt, ctx, 0x08A5DCF8u);
            const u32 handle = word(rt, scratch);
            ctx.gpr[4] = 0x08CB00B4u;
            if (handle == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            const u32 inner = word(rt, cell);
            ctx.gpr[4] = 0x08CB0080u;
            if (inner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            const u32 vtable = word(rt, inner);
            ctx.gpr[4] = inner;
            call_here(rt, ctx, word(rt, vtable + 0x50u));
            ctx.gpr[6] = ctx.gpr[2];
            ctx.gpr[4] = handle;
            ctx.gpr[7] = vtable;
            call_here(rt, ctx, 0x08A5D8D4u);
            ctx.gpr[4] = scratch;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}
// a0 = begin, a1 = item count: 0x08A76AA0(scratch) first; the records at begin+0x20 are split at records = (end - first) >> 2:
// 0x08B85798 when count < records, else 0x08B85F30 on the rest (count - records). The scratch is released (0x08A5B9EC).
// a0 = list owner (list at +0x20), a1 = count: 0x08A76AA0 fills the scratch first. records = (end - first) >> 2 with first and
// end the list's ends; when count < records, 0x08B85798(list, first + 4 * count, end, scratch), else 0x08B85F30(list, end,
// count - records, scratch). The scratch is released (0x08A5B9EC) last.
void func_089F1550(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 0x20u; G[16] = G[4]; G[4] = frame.at(0u); G[17] = G[5]; call_here(rt, ctx, 0x08A76AA0u); G[5] = G[17] << 2; G[2] = word(rt, G[16] + 0x20u); G[3] = word(rt, G[18] + 4u); G[4] = G[18]; G[5] = G[2] + G[5]; G[2] = G[3] - G[2]; G[8] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 2); G[2] = G[17] < G[8] ? 1u : 0u; G[6] = G[3]; G[7] = frame.at(0u); if (G[2] != 0u) call_here(rt, ctx, 0x08B85798u); else { G[6] = G[17] - G[8]; G[4] = G[18]; G[5] = G[3]; call_here(rt, ctx, 0x08B85F30u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x089B9660(slot c) first; the handle in slot c gets its field +0x70 stored in slot a and 0x08A76AAC(slot b, slot a) runs.
// The owner is compared with slot b (0x08A5BAD8 with slot b's word when they differ); slots b and c are released (0x08A5B9EC).
void func_089B9794(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(8u); G[18] = G[4]; G[4] = G[19]; G[17] = frame.at(4u); call_here(rt, ctx, 0x089B9660u); G[4] = 0x08CA5B6Cu; G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16] + 0x70u); G[4] = G[17]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08877964(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    apply_string_verdict(rt, ctx, 3u);
}
// 0x08847008(slot a) first; the handle in slot a goes to 0x08846E50, its result to 0x088D47F4, and that result pair (v0, v1)
// feeds 0x08A5DEE8(slot b, ...). The owner is compared with slot b (0x08A5BAD8 when they differ); slots b and a are released.
void func_0884BA94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08847008u); G[4] = 0x08C9CBBCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[2]; call_here(rt, ctx, 0x088D47F4u); G[6] = G[2]; G[4] = G[17]; G[7] = G[3]; call_here(rt, ctx, 0x08A5DEE8u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C0F7E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_then_tail(rt, ctx);
}
void func_08C2DCF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_then_tail(rt, ctx);
}
// Same record copy as 08BE65E0 (vtable 0x08CCDE00, +0..+0x2C); returns the advanced destination in v0, v1 the last word read.
void func_08BECEAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 end = ctx.gpr[5];
    u32 src = ctx.gpr[4];
    u32 dst = ctx.gpr[6];
    if (src == end) {
        ctx.gpr[2] = dst;
        return;
    }
    u32 last_word = ctx.gpr[3];
    do {
        if (dst != 0u) {
            ctx.fpr[0] = float_at(rt, src + 0xCu);
            ctx.fpr[1] = float_at(rt, src + 0x10u);
            const u32 word4 = word(rt, src + 4u);
            last_word = word(rt, src + 8u);
            ctx.fpr[2] = float_at(rt, src + 0x14u);
            ctx.fpr[3] = float_at(rt, src + 0x18u);
            ctx.fpr[4] = float_at(rt, src + 0x1Cu);
            put(rt, dst + 4u, word4);
            put(rt, dst + 8u, last_word);
            put_float(rt, dst + 0xCu, ctx.fpr[0]);
            put_float(rt, dst + 0x10u, ctx.fpr[1]);
            put_float(rt, dst + 0x14u, ctx.fpr[2]);
            put_float(rt, dst + 0x18u, ctx.fpr[3]);
            put_float(rt, dst + 0x1Cu, ctx.fpr[4]);
            put(rt, dst, 0x08CCDE00u);
            ctx.fpr[0] = float_at(rt, src + 0x20u);
            put_float(rt, dst + 0x20u, ctx.fpr[0]);
            ctx.fpr[1] = float_at(rt, src + 0x24u);
            put_float(rt, dst + 0x24u, ctx.fpr[1]);
            ctx.fpr[0] = float_at(rt, src + 0x28u);
            put_float(rt, dst + 0x28u, ctx.fpr[0]);
            ctx.fpr[1] = float_at(rt, src + 0x2Cu);
            put_float(rt, dst + 0x2Cu, ctx.fpr[1]);
        }
        src += 0x30u;
        dst += 0x30u;
    } while (src != end);
    ctx.gpr[3] = last_word;
    ctx.gpr[2] = dst;
}
void func_08B64E74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_bytes(rt, ctx, 0x10u);
}
// As 08B16824 with the field test 0x8 (vtable +0xB8, else +0xBC). Calls the method at vtable +0xA0 of a0, then 0x08B17A98 on
// its result; the result is stored at record a1 +0xA8. Tail calls 0x08B17AA8.
void func_08B16B1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, word(rt, word(rt, self) + 0xA0u));
        const u32 first = ctx.gpr[2];
        ctx.gpr[4] = first;
        call_here(rt, ctx, 0x08B17A98u);
        const u32 second = ctx.gpr[2];
        const u32 kind = word(rt, record + 0x7Cu);
        ctx.gpr[5] = second;
        ctx.gpr[6] = second;
        ctx.gpr[4] = self;
        if (kind == 0x8u) {
            call_here(rt, ctx, word(rt, word(rt, self) + 0xB8u));
        } else {
            call_here(rt, ctx, word(rt, word(rt, self) + 0xBCu));
        }
        put(rt, record + 0xA8u, ctx.gpr[2]);
        ctx.gpr[4] = first;
    }
    jump(ctx, 0x08B17AA8u);
}
// With a2 == 1: 0x08A82F70 fills the scratch slot (frame +0) with a handle; the object the cell in a3 points to gets its method
// at vtable +0x40 called, then 0x08A82C24(handle, result, vtable). The scratch is released (0x08A5B9EC). Otherwise v0 = 1.
void func_08A82FB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 scratch = frame.at(0u);
        const u32 cell = ctx.gpr[7];
        ctx.gpr[2] = 1u;
        ctx.gpr[4] = scratch;
        if (ctx.gpr[6] == 1u) {
            call_here(rt, ctx, 0x08A82F70u);
            const u32 handle = word(rt, scratch);
            ctx.gpr[4] = 0x08CB16C0u;
            if (handle == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            const u32 inner = word(rt, cell);
            ctx.gpr[4] = 0x08CB168Cu;
            if (inner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            const u32 vtable = word(rt, inner);
            ctx.gpr[4] = inner;
            call_here(rt, ctx, word(rt, vtable + 0x40u));
            ctx.gpr[6] = ctx.gpr[2];
            ctx.gpr[4] = handle;
            ctx.gpr[7] = vtable;
            call_here(rt, ctx, 0x08A82C24u);
            ctx.gpr[4] = scratch;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}
void func_08B861C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    resize_word_vector(rt, ctx, 0x14u);
}
// 0x08A01338(slot c) first; the handle in slot c gets its field +0xF8 stored in slot a and 0x08A76AAC(slot b, slot a) runs.
// The owner is compared with slot b (0x08A5BAD8 with slot b's word when they differ); slots b and c are released (0x08A5B9EC).
void func_08A024C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(8u); G[18] = G[4]; G[4] = G[19]; G[17] = frame.at(4u); call_here(rt, ctx, 0x08A01338u); G[4] = 0x08CA8B14u; G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16] + 0xF8u); G[4] = G[17]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_088781B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    apply_string_verdict(rt, ctx, 4u);
}
// 0x08847008(slot a) first; the handle in slot a goes to 0x08846E50, its result to 0x088D4810, and that result pair (v0, v1)
// feeds 0x08A5DEE8(slot b, ...). The owner is compared with slot b (0x08A5BAD8 when they differ); slots b and a are released.
void func_0884BB28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08847008u); G[4] = 0x08C9CBBCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[2]; call_here(rt, ctx, 0x088D4810u); G[6] = G[2]; G[4] = G[17]; G[7] = G[3]; call_here(rt, ctx, 0x08A5DEE8u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// With a0 == 1: v0 = 0xFFFF; when a1 == 0xFFFF two 0x08B2095C calls (strings 0x08C87DD0 / 0x08C87DA8) run, then the tail target
// 0x08A92114 is jumped to with a0 = 0x08CE2A80, a1 = 0x08C98D3C, a2 = 0x1C, a3..t1 = 0x08817A1C / 0x08818C2C / 0x08817A40.
void func_08817A68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 1u;
        const u32 arg1 = ctx.gpr[5];
        ctx.gpr[3] = arg1;
        if (ctx.gpr[4] == 1u) {
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[5] = 0x08C87DD0u;
            ctx.gpr[4] = 0x08CE2AA4u;
            ctx.gpr[6] = 5u;
            if (arg1 == 0xFFFFu) {
                call_here(rt, ctx, 0x08B2095Cu);
                ctx.gpr[4] = 0x08CE2A9Cu;
                ctx.gpr[5] = 0x08C87DA8u;
                ctx.gpr[6] = 5u;
                call_here(rt, ctx, 0x08B2095Cu);
                ctx.gpr[4] = 0x08CE2A80u;
                ctx.gpr[5] = 0x08C98D3Cu;
                ctx.gpr[7] = 0x08817A1Cu;
                ctx.gpr[8] = 0x08818C2Cu;
                ctx.gpr[9] = 0x08817A40u;
                ctx.gpr[6] = 0x1Cu;
                target = 0x08A92114u;
            }
        }
    }
    if (target != 0u) jump(ctx, target);
}
// Initialises the object at a0 (sentinels at +0x10/+0x14, a 0x190-element table at +0x34 and at +0x1C4) and allocates a block of
// 34 * a1 bytes (0x08B2B4D8(0x10, size)), storing it at +0x30; then tail calls 0x08B36018(block, 0, 0x34 * a1).
void func_0881A7AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 size_arg = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, owner + 0x14u, 0xFFFFFFFFu);
        put(rt, owner, size_arg);
        put(rt, owner + 0x10u, 0xFFFFFFFFu);
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0x190u;
        ctx.gpr[4] = owner + 0x34u;
        put(rt, owner + 4u, 0u);
        put(rt, owner + 8u, 0u);
        put(rt, owner + 0xCu, 0u);
        call_here(rt, ctx, 0x08B36018u);
        ctx.gpr[6] = 0x190u;
        ctx.gpr[4] = owner + 0x1C4u;
        ctx.gpr[5] = 0u;
        call_here(rt, ctx, 0x08B36018u);
        const u32 total = (size_arg << 1) + (size_arg << 5);
        ctx.gpr[5] = total;
        ctx.gpr[4] = 0x10u;
        call_here(rt, ctx, 0x08B2B4D8u);
        put(rt, owner + 0x30u, ctx.gpr[2]);
        ctx.gpr[6] = total;
        ctx.gpr[4] = ctx.gpr[2];
        ctx.gpr[5] = 0u;
    }
    jump(ctx, 0x08B36018u);
}
// 0x088297A8(slot b) first; the handle in slot b goes through 0x088294D0 and 0x0885EDF8 to an object whose byte +0x5BA goes to
// 0x08A97A6C(slot a, byte). The owner is compared with slot a (0x08A5BAD8 when they differ); slots b and a are released.
void func_0882FB48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[4] = G[2]; call_here(rt, ctx, 0x0885EDF8u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = load8(G[16] + 0x5BAu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088297A8(slot b) first; the handle in slot b goes through 0x088294D0 and 0x08A5B9EC; the result goes to 0x0885EDF8, and
// 0x08848DB8(slot a, result + 0xC). The owner is compared with slot a (0x08A5BAD8 when they differ); slots a and b are released.
void func_088333C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EDF8u); G[5] = G[2] + 0xCu; G[4] = frame.at(0u); call_here(rt, ctx, 0x08848DB8u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088547C4(slot b) first; the handle in slot b goes through 0x08854678, 0x088A5AE4 (its f0 result goes to f12) and
// 0x08A87EEC(slot a). The owner is compared with slot a (0x08A5BAD8 when they differ); slots b and a are released.
void func_088512FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9D3BCu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088A5AE4u); ctx.fpr[12] = ctx.fpr[0]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A87EECu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// With a1 > 0: 0x0893600C(slot c), 0x0883B848(a2) gives a value that goes to 0x08935B10(slot c, ...) and 0x08932988(slot c),
// the flag of that result goes to 0x08A85B1C(slot a). The owner is compared with slot a (0x08A5BAD8 when they differ); slot a
// is released, then 0x08932448(slot c).
void func_0883C758(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 extra = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x1A0u);
        const u32 slot_a = frame.at(0u);
        const u32 slot_c = frame.at(8u);
        ctx.gpr[4] = slot_c;
        if (static_cast<s32>(ctx.gpr[5]) > 0) {
            call_here(rt, ctx, 0x0893600Cu);
            ctx.gpr[4] = extra;
            call_here(rt, ctx, 0x0883B848u);
            ctx.gpr[6] = ctx.gpr[2];
            ctx.gpr[7] = ctx.gpr[3];
            ctx.gpr[4] = slot_c;
            call_here(rt, ctx, 0x08935B10u);
            ctx.gpr[4] = slot_c;
            call_here(rt, ctx, 0x08932988u);
            ctx.gpr[5] = ctx.gpr[2] != 0u ? 1u : 0u;
            ctx.gpr[4] = slot_a;
            call_here(rt, ctx, 0x08A85B1Cu);
            ctx.gpr[4] = owner;
            if (owner != slot_a) {
                ctx.gpr[5] = word(rt, slot_a);
                call_here(rt, ctx, 0x08A5BAD8u);
            }
            ctx.gpr[4] = slot_a;
            call_here(rt, ctx, 0x08A5B9ECu);
            ctx.gpr[4] = slot_c;
            call_here(rt, ctx, 0x08932448u);
        }
    }
}
// For each record of the table at *a0 with a nonzero flag at +0x16 and a field at +0x1C other than -1: 0x0885EC98(*(owner+4), field).
// Loops over the count at *a0+4; v0 is 0 after a loop and the count when there is none.
void func_0885C2C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        const s32 count = static_cast<s32>(word(rt, word(rt, owner) + 4u));
        u32 result = static_cast<u32>(count);
        if (count > 0) {
            s32 index = 0;
            u32 offset = 0u;
            u32 table = word(rt, word(rt, owner));
            for (;;) {
                index += 1;
                const u32 record = table + offset;
                ctx.gpr[3] = static_cast<u32>(load8(record + 0x16u));
                offset += 0x188u;
                if (ctx.gpr[3] != 0u) {
                    const u32 field = word(rt, record + 0x1Cu);
                    ctx.gpr[5] = field;
                    if (field != 0xFFFFFFFFu) {
                        ctx.gpr[4] = word(rt, owner + 4u);
                        call_here(rt, ctx, 0x0885EC98u);
                    }
                }
                const s32 total = static_cast<s32>(word(rt, word(rt, owner) + 4u));
                if (index >= total) break;
                table = word(rt, word(rt, owner));
            }
            result = 0u;
        }
        ctx.gpr[2] = result;
    }
}
// For each record of the table at *a0 with a nonzero flag at +0x16: when its field at +0x1C is not -1, 0x0885EA04(*(owner+4),
// field, the field at +0x20 unless that is -1, then field). Loops over the count at *a0+4; v0 is 0 after a loop, the count otherwise.
void func_0885D07C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[6] = word(rt, G[4]); G[2] = word(rt, G[6] + 4u); G[18] = G[4]; if (static_cast<std::int32_t>(G[2]) > 0) { G[17] = 0u; G[16] = 0u; G[2] = word(rt, G[6]); for (;;) { G[17] += 1u; G[4] = G[2] + G[16]; G[3] = load8(G[4] + 0x16u); G[16] += 0x188u; if (G[3] != 0u) { G[3] = word(rt, G[4] + 0x1Cu); G[2] = 0xFFFFFFFFu; G[5] = G[3]; if (G[3] != G[2]) { G[6] = word(rt, G[4] + 0x20u); G[4] = word(rt, G[18] + 4u); G[2] = ~(0u | G[6]); if (G[2] == 0u) G[6] = G[3]; call_here(rt, ctx, 0x0885EA04u); } } G[6] = word(rt, G[18]); G[2] = word(rt, G[6] + 4u); G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) break; G[2] = word(rt, G[6]); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Two 0x08ABF3CC(0x08C9F618 / 0x08C9F628, 0x100) allocations stored at owner +0x1BC and +0x1C0; the vtable methods at +0xC of
// the second, +0x0C of the first's object and +0x30 of the first are called, then the +0x30 method of the second is tail called.
void func_08869254(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owner = ctx.gpr[4];
        ctx.gpr[4] = 0x08C9F618u;
        ctx.gpr[5] = 0x100u;
        call_here(rt, ctx, 0x08ABF3CCu);
        ctx.gpr[4] = 0x08C9F628u;
        put(rt, owner + 0x1BCu, ctx.gpr[2]);
        ctx.gpr[5] = 0x100u;
        call_here(rt, ctx, 0x08ABF3CCu);
        const u32 first_obj = word(rt, owner + 0x1BCu);
        put(rt, owner + 0x1C0u, ctx.gpr[2]);
        ctx.gpr[5] = first_obj;
        ctx.gpr[2] = word(rt, first_obj);
        ctx.gpr[3] = word(rt, ctx.gpr[2] + 0xCu);
        ctx.gpr[4] = first_obj;
        call_here(rt, ctx, ctx.gpr[3]);
        ctx.gpr[4] = word(rt, owner + 0x1C0u);
        ctx.gpr[3] = word(rt, ctx.gpr[4]);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xCu);
        call_here(rt, ctx, ctx.gpr[2]);
        ctx.gpr[4] = word(rt, owner + 0x1BCu);
        ctx.gpr[3] = word(rt, ctx.gpr[4]);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x30u);
        ctx.gpr[5] = 0u;
        call_here(rt, ctx, ctx.gpr[2]);
        ctx.gpr[4] = word(rt, owner + 0x1C0u);
        ctx.gpr[2] = word(rt, ctx.gpr[4]);
        ctx.gpr[5] = 0u;
        target = word(rt, ctx.gpr[2] + 0x30u);
        ctx.gpr[25] = target;
    }
    jump(ctx, target);
}
// 0x08B344E0(self) first, then a fresh object is asked for by 0x0886A020(self + 0x1B0, a1, a2); a non-null answer goes through
// 0x0886A9A0(found, 4) and 0x08B93734, and a non-null second answer through 0x0887051C(object, 0.0f, f20, 0.0f). Then
// 0x08B3457C(self) is tail called with the saved f20 back.
void func_08869BB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[17] = G[5]; G[16] = G[6]; put_float(rt, frame.at(0x10u), ctx.fpr[20]); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x08B344E0u); G[5] = G[17]; G[4] = G[18] + 0x1B0u; G[6] = G[16]; call_here(rt, ctx, 0x0886A020u); G[4] = G[2]; G[5] = 4u; if (G[2] != 0u) { call_here(rt, ctx, 0x0886A9A0u); G[4] = G[2]; call_here(rt, ctx, 0x08B93734u); ctx.fpr[12] = 0.0f; ctx.fpr[13] = ctx.fpr[20]; G[4] = G[2]; ctx.fpr[14] = ctx.fpr[12]; if (G[2] != 0u) call_here(rt, ctx, 0x0887051Cu); } G[4] = G[18]; ctx.fpr[20] = float_at(rt, frame.at(0x10u)); } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
// Inserts `value` into the sorted tree *(self + 4) + 0x1DC: 0x08B93AE8(tree, &value) answers the node the key belongs next
// to, and 0x08B940D8(tree, node, &flag, node) builds it; `kind` is stored at the node's +0x14. A node equal to the end marker
// (base + 0x1E0) or a key below the node's +0x10 takes the key as it is and still builds the node; anything else stores the
// kind on the node 0x08B93AE8 answered and skips the build.
void func_0886CB54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[18] = G[6]; put(rt, frame.at(0x10u), G[5]); G[5] = frame.at(0x10u); G[16] = word(rt, G[4] + 4u); G[17] = G[16] + 0x1DCu; G[4] = G[17]; call_here(rt, ctx, 0x08B93AE8u); G[16] += 0x1E0u; G[7] = G[2]; G[4] = G[17]; G[5] = G[2]; G[6] = frame.at(0u); bool ins = true; if (G[16] != G[2]) { G[2] = word(rt, G[2] + 0x10u); G[3] = word(rt, frame.at(0x10u)); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] != 0u) put(rt, frame.at(0u), G[3]); else ins = false; } else { G[3] = word(rt, frame.at(0x10u)); put(rt, frame.at(0u), G[3]); } if (ins) { store8(frame.at(4u), 0u); call_here(rt, ctx, 0x08B940D8u); G[7] = G[2]; } store8(G[7] + 0x14u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Destroys the holder at a0: the object at *(self + 0xC) + 0x80 is released through its virtual +0x2C and the slot cleared, the
// object at *(self + 0xC) + 4 is released through its virtual +0 with *(self + 0xC) as a1 and both slots cleared, the base
// vtable becomes 0x08CBF428, and 0x08B64654(self) is tail called.
void func_08870218(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        const u32 holder = self + 0xCu;
        put(rt, self, 0x08CBF948u);
        const u32 first = word(rt, word(rt, holder) + 0x80u);
        if (first != 0u) {
            const u32 vtable = word(rt, first);
            ctx.gpr[2] = vtable;
            ctx.gpr[4] = first;
            call_here(rt, ctx, word(rt, vtable + 0x2Cu));
            put(rt, word(rt, self + 0xCu) + 0x80u, 0u);
        }
        const u32 second = word(rt, holder + 4u);
        if (second != 0u) {
            const u32 vtable = word(rt, second);
            const u32 slot = word(rt, vtable);
            ctx.gpr[2] = slot;
            ctx.gpr[4] = second;
            ctx.gpr[5] = word(rt, self + 0xCu);
            call_here(rt, ctx, slot);
            put(rt, holder + 4u, 0u);
            put(rt, self + 0xCu, 0u);
        }
        put(rt, self, 0x08CBF428u);
        ctx.gpr[4] = self;
    }
    tail_call(ctx, 0x08B64654u, {self});
}
void func_08876D70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    call_args(rt, ctx, 0x08AB85F0u, {text});
    const u32 name = call_args(rt, ctx, 0x08AB856Cu, {text});
    const u32 resolved = call_args(rt, ctx, 0x08B77BFCu, {name});
    const u32 object = call_args(rt, ctx, 0x0886AFA8u, {word(rt, self)});
    call_args(rt, ctx, 0x0887C968u, {object + 4u, resolved != 0u ? 1u : 0u});
    release_string(rt, ctx, word(rt, text), frame.at(0u));
}
// Fills the 0x20-byte block at a0 with a fixed header: zero words at +0 and +4, zero bytes at +8..+0xB and +0x1C..+0x1F,
// the byte pattern 'd' (0x64) +0xC, "0011" +0xD, 'm' (0x6D) +0x10, "001b0012" +0x11 (0x30 '0', 0x31 '1', 0x32 '2', 0x62 'b');
// then 0x08896D7C runs with a0 = block + 0x20.
void func_08896D94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 block = ctx.gpr[4];
    put(rt, block, 0u);
    put(rt, block + 4u, 0u);
    store8(block + 0x8u, 0u);
    store8(block + 0x9u, 0u);
    store8(block + 0xAu, 0u);
    store8(block + 0xBu, 0u);
    store8(block + 0xCu, 0x64u);
    store8(block + 0xDu, 0x30u);
    store8(block + 0xEu, 0x30u);
    store8(block + 0xFu, 0x31u);
    store8(block + 0x10u, 0x6Du);
    store8(block + 0x11u, 0x30u);
    store8(block + 0x12u, 0x30u);
    store8(block + 0x13u, 0x31u);
    store8(block + 0x14u, 0x62u);
    store8(block + 0x15u, 0x30u);
    store8(block + 0x16u, 0x30u);
    store8(block + 0x17u, 0x31u);
    store8(block + 0x18u, 0x62u);
    store8(block + 0x19u, 0x30u);
    store8(block + 0x1Au, 0x30u);
    store8(block + 0x1Bu, 0x32u);
    store8(block + 0x1Cu, 0u);
    store8(block + 0x1Du, 0u);
    store8(block + 0x1Eu, 0u);
    store8(block + 0x1Fu, 0u);
    tail_call(ctx, 0x08896D7Cu, {block + 0x20u});
}
// When the owner at self + 0x640 is absent, or 0x088E5218(owner) is non-zero: 0x088D4988(self + 4, a1), then
// 0x088DC974(self, 0x088D4CDC(self + 4)), and 0x088D5028(self + 4, *(self + 0x130) + 0x5C) is tail called; otherwise it
// returns with the owner test's own v0.
void func_088D6B6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    u32 list = 0u;
    u32 item = 0u;
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        const u32 owner = word(rt, self + 0x640u);
        if (owner == 0u || call_args(rt, ctx, 0x088E5218u, {owner}) != 0u) {
            list = self + 4u;
            call_args(rt, ctx, 0x088D4988u, {list, value});
            call_args(rt, ctx, 0x088DC974u, {self, call_args(rt, ctx, 0x088D4CDCu, {list})});
            item = word(rt, self + 0x130u) + 0x5Cu;
            tail = true;
        }
    }
    if (tail) tail_call(ctx, 0x088D5028u, {list, item});
}
// The handle at self + 0x640, when present, is resolved by 0x088D9B9C(handle, a1); a node whose +0x1C is 1 makes
// 0x088E46DC(*(self + 0x640), node + 0x2E4, a2, a3, t0) the tail call. The plain return leaves v0 = 1.
// Reads the slot at a0+0x640. Empty: returns 0. Set: 0x088D9B9C runs on the arguments as they came in, and its record's
// +0x1C field decides: not 1, returns 1; equal to 1, tail-calls 0x088E46DC with a0 = the slot and a1 = record+0x2E4
// (a2, a3, t0 as they came in).
void func_088D7658(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[2] = word(rt, self + 0x640u);
        if (ctx.gpr[2] != 0u) {
            call_here(rt, ctx, 0x088D9B9Cu);
            const u32 record = ctx.gpr[2];
            ctx.gpr[5] = record;
            ctx.gpr[6] = a2;
            ctx.gpr[7] = a3;
            ctx.gpr[8] = t0;
            ctx.gpr[2] = 1u;
            if (word(rt, record + 0x1Cu) == 1u) {
                tail = true;
                ctx.gpr[4] = word(rt, self + 0x640u);
                ctx.gpr[5] = word(rt, record + 0x2E4u);
            }
        }
    }
    if (tail) jump(ctx, 0x088E46DCu);
}
// Scans the 0x2F8-byte entries of the table *(self + 0xC0), reading each entry's slot +0x2E4, for the one whose byte +2 equals
// the byte at *(self + 0x130), counting down a1 matches before taking one: v0 is that entry's index, or -1 when the handle at
// self + 0x640 is absent or nothing matched.
void func_088DD984(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 remaining = ctx.gpr[5];
    u32 index = 0xFFFFFFFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        if (word(rt, self + 0x640u) != 0u) {
            const u32 count = call_args(rt, ctx, 0x088D9F80u, {self});
            u32 offset = 0u;
            index = 0u;
            bool found = false;
            while (static_cast<s32>(index) < static_cast<s32>(count)) {
                const u32 entry = word(rt, word(rt, self + 0xC0u) + offset + 0x2E4u);
                offset += 0x2F8u;
                if (entry != 0u && load8(entry + 2u) == load8(word(rt, self + 0x130u))) {
                    const bool last = remaining == 0u;
                    remaining -= 1u;
                    if (last) {
                        found = true;
                        break;
                    }
                }
                index += 1u;
            }
            if (!found) index = 0xFFFFFFFFu;
        }
        ctx.gpr[2] = index;
    }
}
// Tears the object down: the object at *(self + 4) (when present) and the one at *self both get their virtual +0x10 called and
// their +0x530 cleared, then the buffer at *self + 0xA8 is released (0x08B08D54) and reset (0x08B08D84(.., 0)), and virtual
// +0x38 of *self gives v0 = 1 when it answers non-zero.
void func_088E59A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4] + 4u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x10u); call_here(rt, ctx, G[3]); G[2] = word(rt, G[16] + 4u); put(rt, G[2] + 0x530u, 0u); } G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x10u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16]); put(rt, G[3] + 0x530u, 0u); G[2] = word(rt, G[16]); G[4] = word(rt, G[2] + 0xA8u); call_here(rt, ctx, 0x08B08D54u); G[2] = word(rt, G[16]); G[5] = 0u; G[4] = word(rt, G[2] + 0xA8u); call_here(rt, ctx, 0x08B08D84u); G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x38u); call_here(rt, ctx, G[2]); G[2] = G[2] != 0u ? 1u : 0u; } G[16] = s0; }
void func_088E6864(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    toggle_flag(rt, ctx, 0u, 1u);
}
void func_088E68F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    toggle_flag(rt, ctx, 1u, 0u);
}
// Stores a1 at self + 0x18 and a2 at self + 0x20 and runs them through 0x08B70F28, then through the double helpers
// 0x08B71394(.., pi) / 0x08B71720(.., 180.0) / 0x08B71EC8, and leaves 0x08B662C4(angle) at self + 0x24 and
// 0x08B66524(f20 = angle) at self + 0x28.
void func_088F65E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}, {52u, 0x10u}});
        put_float(rt, self + 0x18u, ctx.fpr[12]);
        ctx.fpr[12] = ctx.fpr[13];
        put_float(rt, self + 0x20u, ctx.fpr[13]);
        call_here(rt, ctx, 0x08B70F28u);
        const u32 angle_low = ctx.gpr[2];
        const u32 angle_high = ctx.gpr[3];
        call_args(rt, ctx, 0x08B71394u, {angle_low, angle_high, 0x54442D18u, 0x400921FBu});
        const u32 scaled_low = ctx.gpr[2];
        const u32 scaled_high = ctx.gpr[3];
        call_args(rt, ctx, 0x08B71720u, {scaled_low, scaled_high, 0u, 0x40668000u});
        call_args(rt, ctx, 0x08B71EC8u, {ctx.gpr[2], ctx.gpr[3]});
        ctx.fpr[20] = ctx.fpr[0];
        ctx.fpr[12] = ctx.fpr[0];
        call_here(rt, ctx, 0x08B662C4u);
        ctx.fpr[12] = ctx.fpr[20];
        put_float(rt, self + 0x24u, ctx.fpr[0]);
        call_here(rt, ctx, 0x08B66524u);
        put_float(rt, self + 0x28u, ctx.fpr[0]);
    }
}
void func_088FC630(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 target = 0u;
    u32 counted = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        counted = word(rt, self + 0x14u);
        put(rt, self + 0x10u, 0u);
        put(rt, self + 0x14u, 0u);
        target = release_counted(rt, ctx, counted);
    }
    if (target != 0u) tail_call(ctx, target, {counted});
}
// 0x088FB8F8(self + 0x20, &frame[0], &frame[0xC], a2, a3) prepares the query over the inner object at self + 0x20; when it
// answers non-zero, 0x089041C8(self, a1, self + 0x20, &frame[0], &frame[0xC], 0, u16(self + 0x4C) - 1, 0) runs it and that v0
// is returned (0 otherwise).
void func_08904970(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x40u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {31u, 0x30u}});
        const u32 inner = self + 0x20u;
        const u32 input = frame.at(0u);
        const u32 spare = frame.at(0xCu);
        if (call_args(rt, ctx, 0x088FB8F8u, {inner, input, spare, third, fourth}) != 0u) {
            ctx.gpr[4] = self;
            ctx.gpr[5] = first;
            ctx.gpr[6] = inner;
            ctx.gpr[7] = input;
            ctx.gpr[8] = spare;
            ctx.gpr[9] = 0u;
            ctx.gpr[10] = load16(self + 0x4Cu) - 1u;
            ctx.gpr[11] = 0u;
            call_here(rt, ctx, 0x089041C8u);
            result = ctx.gpr[2];
        }
        ctx.gpr[2] = result;
    }
}
// A cached float triple at self + 4 / + 8 / + 0xC: when it differs from (f12, f13, f14) the three are stored and the key
// 0x08909B60(*self) caches at self + 0x10 (0 when nothing answered, and 0 when *self is null). v0 = 0 unless a key was read.
// The record at a0 holds a child pointer at +0 and three floats at +4/+8/+C. When the child is set and the floats differ from
// f12/f13/f14, they are stored and 0x08909B60(child) runs; its word result is stored at +0x10. Returns 0 when the floats match.
void func_08909A5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const float x = ctx.fpr[12];
        const float y = ctx.fpr[13];
        const float z = ctx.fpr[14];
        const u32 child = word(rt, self);
        if (child != 0u) {
            ctx.gpr[2] = 0u;
            const bool same = float_at(rt, self + 4u) == x && float_at(rt, self + 8u) == y && float_at(rt, self + 0xCu) == z;
            if (!same) {
                put_float(rt, self + 4u, x);
                put_float(rt, self + 8u, y);
                put_float(rt, self + 0xCu, z);
                ctx.gpr[4] = child;
                call_here(rt, ctx, 0x08909B60u);
                ctx.gpr[2] = word(rt, ctx.gpr[2]);
                put(rt, self + 0x10u, ctx.gpr[2]);
            }
        }
    }
}
// 0x0890EFC0() and then one reference of *(self + 4) is dropped: the count at +4 is decremented and virtual +8 called when it
// was the last, the count at +8 is decremented and virtual +0xC tail called when that was the last too.
void func_0890F10C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x0890EFC0u); G[16] = word(rt, G[16] + 4u); G[3] = G[16] + 4u; if (G[16] != 0u) { G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[16]); G[4] = G[16]; G[25] = word(rt, G[2] + 0xCu); target = G[25]; } } } } G[16] = s0; if (target != 0u) jump(ctx, target); }
// 0x08938684(self) answers a starting index; from the one before it backwards, the elements of *(self + 4) (0x8-byte stride,
// key at +0x10, count at +8) are compared with a1 and the scan stops at the first one that differs, when the index leaves the
// table, or after start + 1 steps. v0 = the index it stopped on, or -1 when nothing started the scan.
void func_089386DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 wanted = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        const u32 start = call_args(rt, ctx, 0x08938684u, {self});
        u32 index = 0xFFFFFFFFu;
        if (start != 0xFFFFFFFFu) {
            index = start;
            const u32 limit = start + 1u;
            for (u32 step = 0u;;) {
                const u32 next = index - 1u;
                u32 value = 0xFFFFFFFFu;
                if (static_cast<s32>(next) >= 0) {
                    const u32 table = word(rt, self + 4u);
                    if (static_cast<s32>(next) < static_cast<s32>(word(rt, table + 8u))) value = word(rt, table + (next << 3) + 0x10u);
                }
                step += 1u;
                if (value != wanted) break;
                if (limit == step) break;
                index = next;
            }
        }
        ctx.gpr[2] = index;
    }
}
// Interpolates between the two floats at self + (a1 >> 1) * 4 + 0x136C / + 0x1374 by f13 (an extra term from the scale at
// self + 0x1394 scaled by f12, signed by a1, when a1 < 2), and answers it in f0; v0 keeps the address that was indexed.
void func_0893D0F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 base = self + (static_cast<u32>(static_cast<s32>(index) >> 1) << 2);
    const float origin = float_at(rt, base + 0x136Cu);
    const float step = float_at(rt, base + 0x1374u) * ctx.fpr[13];
    float value = origin + step;
    if (static_cast<s32>(index) < 2) {
        const float scale = float_at(rt, self + 0x1394u);
        const float zero = 0.0f;
        ctx.fpr[12] = scale * ctx.fpr[12];
        if (scale != zero) {
            const bool above = zero <= ctx.fpr[12];
            const u32 offset = (above == (index != 0u)) ? 0x13Cu : 0x138u;
            const float term = ctx.fpr[12] * float_at(rt, self + offset);
            value += index != 0u ? -term : term;
        }
    }
    ctx.fpr[0] = value;
    ctx.gpr[2] = base;
}
// Builds a temporary pair at frame +0 / frame +8 with 0x089BA1E4(&frame[0]) and reads frame[0] as a handle (a null one is
// reported by 0x08A5BB7C with 0x08CA5C04); its virtual +0x114 goes into frame[4] and both are handed to
// 0x08A76AAC(&frame[8], &frame[4]). The caller's slot is released when it is not &frame[8] (0x08A5BAD8) and both temporaries
// are freed (0x08A5B9EC).
void func_089BA264(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x089BA1E4u); G[4] = 0x08CA5C04u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x114u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x089BA9B4(self) builds a string at frame[4]; when it answered, 0x089BCE20(&frame[4], self, answer, 0x08CA5DA4) sets it,
// 0x089BAF40(self, &frame[4]) consumes it, and the string it left is released when it is not the shared empty body 0x08D74FD0
// (one reference dropped by 0x08B60804, the body freed by 0x08B8542C when that was the last).
void func_089BCF5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
        const u32 built = call_args(rt, ctx, 0x089BA9B4u, {self});
        if (built != 0u) {
            call_args(rt, ctx, 0x089BCE20u, {frame.at(4u), self, built, 0x08CA5DA4u});
            call_args(rt, ctx, 0x089BAF40u, {self, frame.at(4u)});
            const u32 value = word(rt, frame.at(4u));
            const u32 body = value - 0xCu;
            if (body != 0x08D74FD0u) {
                const u32 references = call_args(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu});
                if (static_cast<s32>(references) <= 0) call_args(rt, ctx, 0x08B8542Cu, {body, frame.at(0u)});
            }
        }
    }
}
// An object's virtual +0x3C decides a byte when a2 > 0 (the object at *(a3) is reported by 0x08A5BB7C when null, default 1);
// 0x089BEE4C(&frame[0], a1) then builds a temporary whose handle (reported with 0x08CA5EB4 when null) takes that byte at
// +0x2AC, and the temporary is freed (0x08A5B9EC).
void func_089BEE8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = 1u; G[17] = G[5]; if (static_cast<std::int32_t>(G[6]) > 0) { G[16] = word(rt, G[7]); G[4] = 0x08CA5E6Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[18] = G[2] != 0u ? 1u : 0u; } G[4] = frame.at(0u); G[5] = G[17]; call_here(rt, ctx, 0x089BEE4Cu); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA5EB4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); store8(G[16] + 0x2ACu, G[18]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// A constructor: 0x08A0D658(self), the vtables 0x08CC9FD8 at *self and 0x08CCA230 at self + 0x38, the constant 2 at
// self + 0x120, and self + 0x124 .. self + 0x160 zeroed (the four three-word groups at +0x12C, +0x138, +0x144 and +0x150
// among them).
void func_089CBAB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        call_here(rt, ctx, 0x08A0D658u);
        const u32 triple_a = self + 0x12Cu;
        const u32 triple_b = self + 0x138u;
        const u32 triple_c = self + 0x144u;
        const u32 triple_d = self + 0x150u;
        put(rt, self, 0x08CC9FD8u);
        put(rt, self + 0x38u, 0x08CCA230u);
        put(rt, self + 0x120u, 2u);
        put(rt, self + 0x124u, 0u);
        put(rt, self + 0x128u, 0u);
        put(rt, triple_a, 0u);
        put(rt, triple_a + 8u, 0u);
        put(rt, triple_a + 4u, 0u);
        put(rt, triple_b + 8u, 0u);
        put(rt, triple_b + 4u, 0u);
        put(rt, self + 0x138u, 0u);
        put(rt, self + 0x144u, 0u);
        put(rt, triple_c + 8u, 0u);
        put(rt, triple_c + 4u, 0u);
        put(rt, triple_d + 8u, 0u);
        put(rt, triple_d + 4u, 0u);
        put(rt, self + 0x150u, 0u);
        put(rt, self + 0x160u, 0u);
        put(rt, self + 0x15Cu, 0u);
        ctx.gpr[2] = 2u;
    }
}
void func_089DD4EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    handle_two_steps(rt, ctx, 0x089DCE68u, 0u, 0u, 1u);
}
void func_089DEF28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    handle_two_steps(rt, ctx, 0x089DEBD4u, 0u, 1u, 0u);
}
void func_089DEFBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    handle_two_steps(rt, ctx, 0x089DEBD4u, 1u, 0u, 0u);
}
// A constructor: 0x0896BDF8(self), the vtables 0x08CB9A00 at *self and 0x08CB9C58 at self + 0x38, 0x089B883C(self + 0xE8, self),
// 0x08D74FDC at self + 0x104, 0x089E4C14(self + 0x108 / +0x10C, 0x08CF6ED8), and self + 0x114 cleared while self + 0x110 keeps
// its bit 0 clear, bits 1-2 set and bit 3 clear.
void func_08A02A24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        call_here(rt, ctx, 0x0896BDF8u);
        put(rt, self, 0x08CB9A00u);
        put(rt, self + 0x38u, 0x08CB9C58u);
        call_args(rt, ctx, 0x089B883Cu, {self + 0xE8u, self});
        put(rt, self + 0x104u, 0x08D74FD0u + 0xCu);
        call_args(rt, ctx, 0x089E4C14u, {self + 0x108u, 0x08CF6ED8u});
        call_args(rt, ctx, 0x089E4C14u, {self + 0x10Cu, 0x08CF6ED8u});
        const u32 flags = word(rt, self + 0x110u);
        put(rt, self + 0x114u, 0u);
        const u32 updated = ((flags & ~1u) | 6u) & ~8u;
        put(rt, self + 0x110u, updated);
        ctx.gpr[2] = updated;
    }
}
// With a0 == 1 and a1 == 0xFFFF: 0x08A92114(0x08CF64A8, 0x08CAAA50, 0x18, 0x08A21E3C, 0x08A2310C, 0x08A21E60), then
// 0x08B2095C(0x08CF64CC, 0x08C8E518, 0xA), and 0x08B2095C(0x08CF64C4, 0x08C8E4D8, 8) is tail called. v0 = 1 for another a0,
// 0xFFFF for another a1.
void func_08A21EE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[4];
    const u32 kind = ctx.gpr[5];
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
        if (mode != 1u) {
            ctx.gpr[2] = 1u;
        } else {
            ctx.gpr[2] = 0xFFFFu;
            if (kind == 0xFFFFu) {
                ctx.gpr[4] = 0x08CF64A8u;
                ctx.gpr[5] = 0x08CAAA50u;
                ctx.gpr[6] = 0x18u;
                ctx.gpr[7] = 0x08A21E3Cu;
                ctx.gpr[8] = 0x08A2310Cu;
                ctx.gpr[9] = 0x08A21E60u;
                call_here(rt, ctx, 0x08A92114u);
                call_args(rt, ctx, 0x08B2095Cu, {0x08CF64CCu, 0x08C8E518u, 0xAu});
                target = 0x08B2095Cu;
            }
        }
    }
    if (target != 0u) tail_call(ctx, target, {0x08CF64C4u, 0x08C8E4D8u, 8u});
}
void func_08A322A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = load8(G[4]); G[7] = G[4]; G[3] = 1u; if (G[2] == 0u) { G[2] = G[3]; return; } if (static_cast<std::int32_t>(G[6]) <= 0) { G[4] = word(rt, G[7] + 4u); G[2] = G[7] + G[4]; G[3] = 1u; store8(G[2] + 8u, 0u); G[2] = G[3]; return; } G[4] = word(rt, G[4] + 4u); G[2] = static_cast<std::int32_t>(G[4]) < 0x3FF ? 1u : 0u; G[3] = 0u; if (G[2] == 0u) { store8(G[7] + 0x407u, 0u); G[2] = G[3]; return; } G[9] = 0u; G[2] = G[9] + G[5]; for (;;) { G[3] = load8(G[2]); G[9] += 1u; G[2] = G[7] + G[4]; G[4] += 1u; G[8] = static_cast<std::int32_t>(G[4]) < 0x3FF ? 1u : 0u; store8(G[2] + 8u, G[3]); put(rt, G[7] + 4u, G[4]); if (G[6] == G[9]) { G[2] = G[7] + G[4]; G[3] = 1u; store8(G[2] + 8u, 0u); G[2] = G[3]; return; } if (G[8] == 0u) { G[3] = 0u; store8(G[7] + 0x407u, 0u); G[2] = G[3]; return; } G[2] = G[9] + G[5]; } }
// With a2 = 1: the object at the pointer a3 gets its vtable slot +0x30 called (its low byte becomes the second value), 0x08A354EC
// runs on a frame cell with the caller's a1; then 0x08A352F4 and 0x08A5B9EC finish on the object the cell now holds.
void func_08A356E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[2] = 1u;
    if (ctx.gpr[6] == 1u) {
        const u32 owner_arg = ctx.gpr[5];
        u32 object = word(rt, ctx.gpr[7]);
        ctx.gpr[4] = 0x08CACEB8u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[3] = word(rt, object);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x30u);
        ctx.gpr[4] = object;
        call_here(rt, ctx, ctx.gpr[2]);
        const u32 low_byte = ctx.gpr[2] & 0xFFu;
        ctx.gpr[5] = owner_arg;
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A354ECu);
        object = word(rt, frame.at(0u));
        ctx.gpr[4] = 0x08CACF04u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[4] = object;
        ctx.gpr[5] = low_byte;
        call_here(rt, ctx, 0x08A352F4u);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Walks a count (a1) of list entries from the pointer a2: while the count is positive, the first entry's vtable slot +0xC is
// called (a0 = a frame cell, a1 = the entry), the cell's record goes to 0x08B49814, and unless the record is the end marker
// 0x08D74FD0 its header is released with 0x08B60804; when that returns <= 0, 0x08B8542C finishes it.
void func_08A3D588(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<s32>(ctx.gpr[5]) > 0) {
        const u32 entry = word(rt, ctx.gpr[6]);
        ctx.gpr[4] = 0x08CAD7CCu;
        if (entry == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 cell = frame.at(4u);
        ctx.gpr[3] = word(rt, entry);
        ctx.gpr[5] = entry;
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0xCu);
        ctx.gpr[4] = cell;
        call_here(rt, ctx, ctx.gpr[2]);
        ctx.gpr[5] = word(rt, cell);
        ctx.gpr[4] = 0x08D69524u;
        call_here(rt, ctx, 0x08B49814u);
        const u32 record = word(rt, cell);
        const u32 header = record - 0xCu;
        ctx.gpr[3] = record;
        ctx.gpr[2] = 0x08D74FD0u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        ctx.gpr[4] = record - 4u;
        if (header != 0x08D74FD0u) {
            call_here(rt, ctx, 0x08B60804u);
            ctx.gpr[4] = header;
            ctx.gpr[5] = frame.at(0u);
            if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
        }
    }
}
// With a0 = 1 and a1 = 0xFFFF: 0x08A92114 is called with the first table set (a0 0x08CF6864, a1 0x08CADB58, a2 0x48,
// a3 0x08A40AF0, t0 0x08A42210, t1 0x08A40B14) and then tail called with the second set (0x08CF684C, 0x08CADB64, 0x20,
// 0x08A40B28, 0x08A42364, 0x08A40B4C). Otherwise it returns with v0 = 1 and v1 = a1.
void func_08A40B58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 1u;
        ctx.gpr[3] = ctx.gpr[5];
        if (ctx.gpr[4] == 1u) {
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[4] = 0x08CF6864u;
            ctx.gpr[5] = 0x08CADB58u;
            ctx.gpr[7] = 0x08A40AF0u;
            ctx.gpr[8] = 0x08A42210u;
            ctx.gpr[9] = 0x08A40B14u;
            ctx.gpr[6] = 0x48u;
            if (ctx.gpr[3] == ctx.gpr[2]) {
                call_here(rt, ctx, 0x08A92114u);
                ctx.gpr[4] = 0x08CF684Cu;
                ctx.gpr[5] = 0x08CADB64u;
                ctx.gpr[7] = 0x08A40B28u;
                ctx.gpr[8] = 0x08A42364u;
                ctx.gpr[9] = 0x08A40B4Cu;
                ctx.gpr[6] = 0x20u;
                target = 0x08A92114u;
            }
        }
    }
    if (target != 0u) jump(ctx, target);
}
// Makes a 0x118-byte object with 0x08B62344, initialises it with 0x08B0CC04 and 0x08B0C99C (a1 as owner, 0 and 0 extra).
// A result >= 0 stores 0 to *a2 and returns the object; otherwise *a2 = 0x80460005, the object is released through its
// vtable slot +4 when there is one, and the result is 0.
void func_08A50104(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    ctx.gpr[4] = 0x118u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 object = ctx.gpr[2];
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08B0CC04u);
    ctx.gpr[4] = object;
    ctx.gpr[5] = owner;
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0u;
    call_here(rt, ctx, 0x08B0C99Cu);
    u32 result = object;
    if (static_cast<s32>(ctx.gpr[2]) >= 0) {
        put(rt, out, 0u);
    } else {
        ctx.gpr[2] = 0x80460005u;
        ctx.gpr[4] = object;
        put(rt, out, ctx.gpr[2]);
        if (object != 0u) {
            ctx.gpr[3] = word(rt, object);
            ctx.gpr[2] = word(rt, ctx.gpr[3] + 4u);
            call_here(rt, ctx, ctx.gpr[2]);
        }
        result = 0u;
    }
    ctx.gpr[2] = result;
}
// Calls vtable slot +0x28 on the object at a0 (f20 kept in the frame). A zero answer passes the object to 0x08A76DF8; otherwise
// 0x08A56884 fills a record that gets its slot +0x54 called, then 0x08A5B9EC releases it. The float result (f0) is that value.
void func_08A57548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put_float(rt, frame.at(0x20u), ctx.fpr[20]);
    const u32 object = ctx.gpr[4];
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x28u);
    call_here(rt, ctx, ctx.gpr[2]);
    ctx.gpr[5] = object;
    ctx.gpr[4] = frame.at(0u);
    if (ctx.gpr[2] == 0u) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08A76DF8u);
        ctx.fpr[20] = ctx.fpr[0];
    } else {
        call_here(rt, ctx, 0x08A56884u);
        const u32 record = word(rt, frame.at(0u));
        ctx.gpr[4] = 0x08CAF778u;
        if (record == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[3] = word(rt, record);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x54u);
        ctx.gpr[4] = record;
        call_here(rt, ctx, ctx.gpr[2]);
        ctx.fpr[20] = ctx.fpr[0];
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    ctx.fpr[0] = ctx.fpr[20];
    ctx.fpr[20] = float_at(rt, frame.at(0x20u));
}
// The 64-bit value in the record at a0 (low word +0x18, high word +0x1C) goes to 0x08B6EE4C; when its answer is > 0,
// 0x08B6EE80 is called on the value, otherwise on the value halved (logical shift, the high word's low bit carried into the
// low word), and 0x08B71328 is then called with that result twice.
void func_08A5D9D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 value_hi = word(rt, ctx.gpr[4] + 0x1Cu);
    const u32 value_lo = word(rt, ctx.gpr[4] + 0x18u);
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0u;
    ctx.gpr[5] = value_hi;
    ctx.gpr[4] = value_lo;
    call_here(rt, ctx, 0x08B6EE4Cu);
    const s32 answer = static_cast<s32>(ctx.gpr[2]);
    const u32 carry = value_hi << 31;
    ctx.gpr[3] = carry;
    ctx.gpr[4] = value_lo;
    ctx.gpr[5] = value_hi;
    if (answer > 0) {
        call_here(rt, ctx, 0x08B6EE80u);
    } else {
        ctx.gpr[6] = (value_lo >> 1) | carry;
        ctx.gpr[7] = value_hi >> 1;
        ctx.gpr[8] = value_lo & 1u;
        ctx.gpr[9] = 0u;
        ctx.gpr[4] = ctx.gpr[8] | ctx.gpr[6];
        ctx.gpr[5] = ctx.gpr[9] | ctx.gpr[7];
        call_here(rt, ctx, 0x08B6EE80u);
        ctx.gpr[4] = ctx.gpr[2];
        ctx.gpr[5] = ctx.gpr[3];
        ctx.gpr[6] = ctx.gpr[2];
        ctx.gpr[7] = ctx.gpr[3];
        call_here(rt, ctx, 0x08B71328u);
    }
}
// 0x08A818A0 fills the 4-byte slot at frame+4 from self (a1 = self, a2 = the original a1). A non-zero slot: 0x08C2973C runs on
// self+0x14; when self+0x28 is clear, 0x08A76AA0 fills the scratch at frame+0, 0x08A5BAD8(self+0x30, word(scratch)) runs
// unless self+0x30 is the scratch, and the scratch is released (0x08A5B9EC). The slot is released last.
void func_08A81F80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 scratch = frame.at(0u);
        const u32 slot = frame.at(4u);
        ctx.gpr[6] = a1;
        ctx.gpr[4] = slot;
        ctx.gpr[5] = self;
        call_here(rt, ctx, 0x08A818A0u);
        ctx.gpr[5] = slot;
        ctx.gpr[2] = word(rt, slot);
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[4] = self + 0x14u;
            call_here(rt, ctx, 0x08C2973Cu);
            if (word(rt, self + 0x28u) == 0u) {
                ctx.gpr[4] = scratch;
                call_here(rt, ctx, 0x08A76AA0u);
                const u32 tail = self + 0x30u;
                ctx.gpr[4] = tail;
                if (tail != scratch) {
                    ctx.gpr[5] = word(rt, scratch);
                    call_here(rt, ctx, 0x08A5BAD8u);
                }
                ctx.gpr[4] = scratch;
                call_here(rt, ctx, 0x08A5B9ECu);
            }
        }
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// When the vector at a0 (begin +0x14, end +0x18) is not empty: 0x08C2EF40 is called on (begin, end, a1) with a
// log2-style count of the element span as a2, then 0x08C2E8F4 is tail called on (begin, end, a1).
void func_08A997D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = word(rt, G[4] + 0x18u); G[16] = word(rt, G[4] + 0x14u); G[18] = G[5]; if (G[16] != G[17]) { G[2] = G[17] - G[16]; G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 2); G[2] = 1u; G[6] = 0u; if (G[3] != G[2]) { do { G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[6] += 1u; } while (G[3] != G[2]); G[6] <<= 1; } G[4] = G[16]; G[5] = G[17]; G[7] = G[18]; call_here(rt, ctx, 0x08C2EF40u); G[4] = G[16]; G[5] = G[17]; G[6] = G[18]; tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; if (tail) jump(ctx, 0x08C2E8F4u); }
// 0x08AA0690 on a scratch record (with a1..a3 as they came in, after 0x08A85C88 fills the scratch): when it succeeds and the
// scratch holds a value, 0x08A855E8 turns that value into the result stored at a0's first word, and the function returns 1;
// otherwise returns 0. The scratch is released (0x08A5B9EC) on every path.
void func_08AA0984(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    u32 ok = 0u;
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 scratch = frame.at(0u);
        ctx.gpr[4] = scratch;
        call_here(rt, ctx, 0x08A85C88u);
        ctx.gpr[4] = scratch;
        ctx.gpr[5] = a1;
        ctx.gpr[6] = a2;
        ctx.gpr[7] = a3;
        call_here(rt, ctx, 0x08AA0690u);
        if (ctx.gpr[2] != 0u) {
            const u32 value = word(rt, scratch);
            if (value != 0u) {
                ok = 1u;
                ctx.gpr[4] = value;
                call_here(rt, ctx, 0x08A855E8u);
                put(rt, out, ctx.gpr[2]);
            }
        }
        ctx.gpr[4] = scratch;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    ctx.gpr[2] = ok;
}
void func_08AAE994(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CD5618u; G[17] = G[4]; G[6] = frame.at(0u); G[16] = G[4] + 0x3Cu; put(rt, G[4], G[2]); G[5] = word(rt, G[16] + 4u); G[4] = word(rt, G[4] + 0x3Cu); call_here(rt, ctx, 0x08C2ADCCu); G[2] = word(rt, G[17] + 0x3Cu); G[5] = word(rt, G[16] + 8u); G[6] = 4u; G[4] = G[2]; G[5] = G[5] - G[2]; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = G[17] + 0x24u; G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08C2AE10u); G[4] = G[17]; call_here(rt, ctx, 0x08AAE904u); G[4] = G[17]; G[5] = 0x48u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); } G[16] = s0; G[17] = s1; }
void func_08ABFDD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0xCu; G[16] = G[4]; G[4] = G[18]; G[17] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[5] = word(rt, G[16] + 4u); if (G[5] != 0u) { G[3] = word(rt, G[17] + 0x10u); for (;;) { G[2] = word(rt, G[5] + 0x10u); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[4] = G[16]; if (G[2] != 0u) break; G[5] = word(rt, G[5] + 8u); if (G[5] == 0u) break; } } G[4] = G[16]; G[6] = G[17]; call_here(rt, ctx, 0x08B1FA04u); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
// 0x08AC1AB4 (a0 = the object, a1 = a key; v0 = 1 when an entry matched, else 0): with bit 0 of +0x3E set the base object at +0x38 goes to
// 0x08AC22EC(base, 0) and the answer is 0. Otherwise the count at +0x3C (halfword) bounds a search over the 0x2C-byte entries at the base: the
// first entry's key is at base + 8, entry i's at base + 0x2C * i + 8; a match calls 0x08AC22EC(entry, 0) and answers 1.
void func_08AC1AB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    if ((load16(object + 0x3Eu) & 0x1u) != 0u) {
        call_set(rt, ctx, 0x08AC22ECu, {word(rt, object + 0x38u), 0u});
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 count = load16(object + 0x3Cu);
    if (count == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 base = word(rt, object + 0x38u);
    if (word(rt, base + 0x8u) == key) {
        call_set(rt, ctx, 0x08AC22ECu, {base, 0u});
        ctx.gpr[2] = 0x1u;
        return;
    }
    for (u32 index = 0x1u; index < count; ++index) {
        const u32 entry = base + 0x2Cu * index;
        if (word(rt, entry + 0x8u) == key) {
            call_set(rt, ctx, 0x08AC22ECu, {entry, 0u});
            ctx.gpr[2] = 0x1u;
            return;
        }
    }
    ctx.gpr[2] = 0u;
}
void func_08AC1EAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD6530u; G[17] = G[5]; G[16] = G[4]; put(rt, G[4], G[2]); G[4] = G[4] + 4u; call_here(rt, ctx, 0x08AC263Cu); store16(G[16] + 0x3Cu, 0u); G[2] = word(rt, G[16] + 0x3Cu); put(rt, G[16] + 0x30u, G[17]); G[2] &= ~(1u << 16); put(rt, G[16] + 0x3Cu, G[2]); G[2] = 0x45565346u; put(rt, G[16] + 0x38u, 0u); put(rt, G[16] + 0x40u, 0u); G[3] = word(rt, G[17]); bool clear = true; if (G[3] == G[2]) { G[3] = load16(G[17] + 8u); G[2] = 0xFFFEu; if (G[3] == G[2]) { G[2] = word(rt, G[17] + 0xCu); G[2] = G[17] + G[2]; put(rt, G[16] + 0x34u, G[2]); clear = false; } } if (clear) { put(rt, G[16] + 0x34u, 0u); put(rt, G[16] + 0x30u, 0u); } } G[16] = s0; G[17] = s1; }
// 0x08AC38AC(self+0x9DC) gives a count. Count <= 0: self+0xC98 = -1, returns 0. Otherwise self+0xC98 becomes the cursor:
// with the byte at +0xCA8 clear, (old cursor + 1) mod count (0 while the old cursor is negative); when set, the count at
// +0xC9C is refreshed (+0xCA0/+0xCA4 cleared on change) and 0x08AC30B4(self, 0) gives it. Returns 1.
void func_08AC391C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = self + 0x9DCu;
        call_here(rt, ctx, 0x08AC38ACu);
        const s32 count = static_cast<s32>(ctx.gpr[2]);
        if (count <= 0) {
            put(rt, self + 0xC98u, 0xFFFFFFFFu);
            ctx.gpr[2] = 0u;
        } else {
            u32 cursor = 0u;
            if (load8(self + 0xCA8u) == 0u) {
                const s32 last = static_cast<s32>(word(rt, self + 0xC98u));
                if (last >= 0) cursor = static_cast<u32>((last + 1) % count);
            } else {
                if (word(rt, self + 0xC9Cu) != static_cast<u32>(count)) {
                    put(rt, self + 0xC9Cu, static_cast<u32>(count));
                    put(rt, self + 0xCA0u, 0u);
                    put(rt, self + 0xCA4u, 0u);
                }
                ctx.gpr[4] = self;
                ctx.gpr[5] = 0u;
                call_here(rt, ctx, 0x08AC30B4u);
                cursor = ctx.gpr[2];
            }
            put(rt, self + 0xC98u, cursor);
            ctx.gpr[2] = 1u;
        }
    }
}
void func_08AF8590(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; std::uint32_t target = 0x08B567F4u; { GuestFrame frame(ctx, 0x10u); G[18] = 0x08D40000u; G[2] = 0x08D472ACu; G[16] = G[5]; G[3] = load8(G[2] + 0x50u); G[2] = G[4]; G[4] = G[5]; if (G[3] != 0u) { G[3] = G[6] << 7; G[17] = 0xFFFFFFFFu; if (static_cast<std::int32_t>(G[6]) >= 0) { G[2] = word(rt, G[2] + 0x9Cu); G[2] += G[3]; G[17] = sext(load16(G[2] + 0xAu), 16); } call_here(rt, ctx, 0x08B569A0u); G[4] = 0x08D472ACu; G[5] = G[17]; call_here(rt, ctx, 0x08AFBD3Cu); G[4] = G[16]; call_here(rt, ctx, 0x08B567F4u); target = 0x08B56940u; } } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, target); }
// Under the lock 0x08D473C0 (0x08B344E0 takes it, 0x08B3457C releases it): with the record at word(self)+0xD4 and its byte
// +0x29 set, 0x08B096DC(record, a1) must pass; then 0x08B09264(record) runs, +0x28 and +0x29 clear, and the function returns 1.
// Otherwise returns 0.
void func_08B09D50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = 0x08D473C0u;
        call_here(rt, ctx, 0x08B344E0u);
        ctx.gpr[5] = a1;
        const u32 record = word(rt, self) + 0xD4u;
        bool done = false;
        if (load8(record + 0x29u) != 0u) {
            ctx.gpr[4] = record;
            call_here(rt, ctx, 0x08B096DCu);
            if (ctx.gpr[2] != 0u) {
                ctx.gpr[4] = record;
                call_here(rt, ctx, 0x08B09264u);
                store8(record + 0x28u, 0u);
                done = true;
            }
        }
        if (done) store8(record + 0x29u, 0u);
        ctx.gpr[4] = 0x08D473C0u;
        call_here(rt, ctx, 0x08B3457Cu);
        result = done ? 1u : 0u;
    }
    ctx.gpr[2] = result;
}
void func_08B09FA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x60u); G[2] = 0x08D40000u; G[18] = frame.at(0x20u); G[17] = G[4]; G[4] = G[18]; G[3] = word(rt, 0x08D47348u); G[16] = G[5]; if (G[3] != 0u) { call_here(rt, ctx, 0x08B09F98u); G[4] = G[17]; G[5] = G[16]; G[6] = G[18]; call_here(rt, ctx, 0x08B09B5Cu); G[2] = 3u; G[3] = 0xFFFFFFFFu; put(rt, frame.at(0u), G[2]); G[4] = frame.at(0u); G[2] = 0x28u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x14u), G[18]); put(rt, frame.at(0x18u), G[2]); put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x1Cu), 0u); call_here(rt, ctx, 0x08B09538u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B0B508(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[17] = 0u; G[16] = G[4] + 0x20u; G[3] = word(rt, G[4] + 0xCu); for (;;) { G[2] = __builtin_bswap32(G[3]); G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[17] += 1u; if (G[2] == 0u) break; G[2] = word(rt, G[16] + 0xCu); G[2] = __builtin_bswap32(G[2]); G[4] = 0x10u; if (G[2] == 0u) { G[2] = word(rt, G[16] + 4u); G[5] = word(rt, G[16] + 8u); G[2] = __builtin_bswap32(G[2]); G[5] = __builtin_bswap32(G[5]); G[2] = __builtin_bswap32(G[2]); G[5] += 0xFu; put(rt, G[16] + 0xCu, G[2]); G[5] &= ~0xFu; call_here(rt, ctx, 0x08B2B4D8u); G[2] = __builtin_bswap32(G[2]); put(rt, G[16] + 4u, G[2]); G[3] = word(rt, G[18] + 0xCu); } G[16] += 0x10u; } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B0B59C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[17] = 0u; G[19] = 0u; G[16] = G[4] + 0x20u; G[3] = word(rt, G[4] + 0xCu); for (;;) { G[2] = __builtin_bswap32(G[3]); G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[17] += 1u; if (G[2] == 0u) break; G[2] = word(rt, G[16] + 0xCu); G[2] = __builtin_bswap32(G[2]); if (G[2] == 0u) { G[16] += 0x10u; continue; } G[4] = word(rt, G[16] + 4u); G[4] = __builtin_bswap32(G[4]); call_here(rt, ctx, 0x08B35254u); G[2] = word(rt, G[16] + 0xCu); put(rt, G[16] + 0xCu, G[19]); G[2] = __builtin_bswap32(__builtin_bswap32(G[2])); put(rt, G[16] + 4u, G[2]); G[3] = word(rt, G[18] + 0xCu); G[16] += 0x10u; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B10DC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[4] + 0x14u; G[18] = G[5] + 0x3Cu; G[17] = G[4]; G[4] = G[20]; G[16] = G[5]; call_here(rt, ctx, 0x08B34888u); G[19] = G[16] + 4u; G[5] = G[18]; G[4] = G[17] + 0x40u; call_here(rt, ctx, 0x08B1FCD4u); G[4] = G[19]; call_here(rt, ctx, 0x08B34888u); G[2] = 1u; put(rt, G[16] + 0xA4u, G[2]); G[5] = G[18]; G[4] = G[17] + 0x4Cu; call_here(rt, ctx, 0x08B1FBECu); G[4] = G[19]; call_here(rt, ctx, 0x08B34B24u); G[4] = G[17] + 0x64u; call_here(rt, ctx, 0x08B28C74u); G[4] = G[20]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08B34B24u); }
// Resets the object at a0: releases the sub-objects at +0x1B4 (08B33A24), +0x23C, +0x248, +0x24C, +0x270 (08B154C0),
// +0x268, +0x26C (08B35254) and 08B3377C, then clears the state fields (-1 or 0). v0 ends as -1.
void func_08B12C14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_args(rt, ctx, 0x08B33A24u, {word(rt, self + 0x1B4u)});
    call_args(rt, ctx, 0x08B154C0u, {word(rt, self + 0x23Cu)});
    call_args(rt, ctx, 0x08B154C0u, {word(rt, self + 0x248u)});
    call_args(rt, ctx, 0x08B154C0u, {word(rt, self + 0x24Cu)});
    call_args(rt, ctx, 0x08B35254u, {word(rt, self + 0x268u)});
    call_args(rt, ctx, 0x08B35254u, {word(rt, self + 0x26Cu)});
    call_args(rt, ctx, 0x08B154C0u, {word(rt, self + 0x270u)});
    call_args(rt, ctx, 0x08B3377Cu, {});
    ctx.gpr[2] = 0xFFFFFFFFu;
    put(rt, self + 0x260u, 0xFFFFFFFFu);
    put(rt, self + 0x4D4u, 0u);
    put(rt, self + 0x1B4u, 0xFFFFFFFFu);
    put(rt, self + 0x238u, 0xFFFFFFFFu);
    put(rt, self + 0x248u, 0u);
    put(rt, self + 0x24Cu, 0u);
    store8(self + 0x258u, 0u);
    put(rt, self + 0x25Cu, 0xFFFFFFFFu);
    put(rt, self + 0x264u, 0u);
    put(rt, self + 0x268u, 0u);
    put(rt, self + 0x26Cu, 0u);
    put(rt, self + 0x2D0u, 0u);
}
// Initialises the object at a0: a 2-word descriptor {0x08D59100, 0x8000} is passed to 08B18264 with a0, the vtable is set
// to 0x08CD91A0, six sub-objects (+0x18D4, +0x1900, +0x192C, +0x1958, +0x1984, +0x19B0) are set up by 08B28D34, then the
// flags and words +0x19DC..+0x19F0 are cleared. v0 is the last callee's.
void func_08B17604(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 descriptor = frame.at(0u);
    put(rt, descriptor, 0x08D59100u);
    put(rt, descriptor + 4u, 0x8000u);
    call_args(rt, ctx, 0x08B18264u, {self, descriptor});
    put(rt, self, 0x08CD91A0u);
    call_args(rt, ctx, 0x08B28D34u, {self + 0x18D4u});
    call_args(rt, ctx, 0x08B28D34u, {self + 0x1900u});
    call_args(rt, ctx, 0x08B28D34u, {self + 0x192Cu});
    call_args(rt, ctx, 0x08B28D34u, {self + 0x1958u});
    call_args(rt, ctx, 0x08B28D34u, {self + 0x1984u});
    call_args(rt, ctx, 0x08B28D34u, {self + 0x19B0u});
    put(rt, self + 0x19FCu, 0u);
    store8(self + 0x19DCu, 0u);
    store8(self + 0x19DDu, 0u);
    put(rt, self + 0x19E4u, 0u);
    put(rt, self + 0x19E8u, 0u);
    put(rt, self + 0x19ECu, 0u);
    put(rt, self + 0x19F0u, 0u);
}
void func_08B17698(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; G[3] = G[5]; if (G[4] == G[2]) { G[2] = 0xFFFFu; G[4] = 0x08D62B2Cu; G[5] = 0x08B17044u; G[6] = 0u; if (G[3] == G[2]) { call_here(rt, ctx, 0x08B1A8E4u); G[4] = 0x08D6112Cu; call_here(rt, ctx, 0x08B17604u); G[4] = 0x08D61100u; target = 0x08B28D34u; } } else { const bool zero = G[4] == 0u; G[4] = 0x08D60000u; if (zero) { G[2] = 0xFFFFu; G[4] = 0x08D61100u; if (G[5] == G[2]) { call_here(rt, ctx, 0x08B28BE0u); G[4] = 0x08D6112Cu; target = 0x08B17178u; } } } } if (target != 0u) jump(ctx, target); }
void func_08B1AC90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[9] = G[5]; G[3] = G[5] < 0x800u ? 1u : 0u; G[13] = 3u; G[3] = G[13] - G[3]; G[8] = G[5] & 0x3Fu; G[2] = 0xFFFFFFC0u; G[5] = G[5] < 0x80u ? 1u : 0u; G[7] = (G[9] >> 6) & 0x1Fu; G[11] = G[3] - G[5]; G[7] |= G[2]; G[3] = 0xFFFFFF80u; G[2] = 2u; G[8] |= G[3]; G[10] = G[4]; G[12] = G[6] & 0xFFu; if (G[11] == G[2]) { store8(G[4], G[7]); store8(G[4] + 1u, G[8]); G[2] = G[10] + G[11]; } else { G[4] = 0xFFFFFF80u; G[3] = (G[9] >> 12) & 0xFu; G[5] = (G[9] >> 6) & 0x3Fu; G[2] = 0xFFFFFFE0u; G[3] |= G[2]; G[5] |= G[4]; if (G[11] == G[13]) { store8(G[10], G[3]); store8(G[10] + 1u, G[5]); store8(G[10] + 2u, G[8]); G[2] = G[10] + G[11]; } else { G[2] = 1u; if (G[11] == G[2]) store8(G[10], G[9]); G[2] = G[10] + G[11]; } } if (G[12] == 0u) G[2] = G[10]; }
// Calls 08C7A888 and 08C7A8A8 (the second on the first's result, a0), stores the mask a1 at 0x08D68D5C and counts it in
// 0x08D68D60 when bits 16..19 are set. Then every entry of the list at 0x08D773F8 whose callback (+8) is set is called with
// (a0 = mask, a1 = entry+0xC). Returns 0.
void func_08B2DC98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mask = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x08C7A888u);
    ctx.gpr[4] = ctx.gpr[2];
    put(rt, 0x08D68D5Cu, mask);
    if ((mask & 0xF0000u) != 0u) put(rt, 0x08D68D60u, word(rt, 0x08D68D60u) + 1u);
    call_here(rt, ctx, 0x08C7A8A8u);
    u32 entry = word(rt, 0x08D773F8u);
    while (entry != 0u) {
        ctx.gpr[3] = word(rt, entry + 4u);
        const u32 callback = word(rt, ctx.gpr[3] + 8u);
        ctx.gpr[4] = mask;
        if (callback != 0u) call_virtual(rt, ctx, callback, {mask, word(rt, ctx.gpr[3] + 0xCu)});
        entry = word(rt, entry);
    }
    ctx.gpr[2] = 0u;
}
// Reads a 4-word result of 08C7A820 (called with the key 0x02425818 on class 0x08CB5504) into the object at a0 (+0, +4, +8,
// +0xC) when the call returns 0; the 0x30-byte frame holds the out-slots (v0 = sp+4 on entry, the rest zeroed).
void func_08B3433C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x30u); G[5] = 0x02425818u; G[16] = G[4]; G[2] = frame.at(4u); put(rt, G[4], 0u); G[4] = 0x08CB5504u; put(rt, G[16] + 4u, 0u); G[6] = frame.at(0u); G[7] = 4u; put(rt, G[16] + 8u, 0u); G[8] = 0u; G[9] = 0u; put(rt, G[16] + 0xCu, 0u); put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); put(rt, frame.at(0xCu), 0u); put(rt, frame.at(0x10u), 0u); put(rt, frame.at(0x14u), 0u); call_here(rt, ctx, 0x08C7A820u); G[5] = word(rt, frame.at(8u)); if (G[2] == 0u) { G[6] = word(rt, frame.at(0x10u)); G[4] = word(rt, frame.at(0x14u)); G[3] = word(rt, frame.at(4u)); put(rt, G[16] + 4u, G[5]); put(rt, G[16], G[3]); put(rt, G[16] + 0xCu, G[4]); put(rt, G[16] + 8u, G[6]); } } G[16] = s0; }
// Looks up the first free slot of the 32-entry table at a0 (0x18-byte entries, the word at +0 zero when free). The key
// word at a1 must be nonzero and below 0x4FD; otherwise, or when slot 31 is the free one, returns -1. Else calls 08B3E744
// on the entry at a0 + 0x18 * slot (a full table uses slot 32) and returns the slot.
void func_08B3ED84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const u32 key = word(rt, ctx.gpr[5]);
    ctx.gpr[3] = table;
    if (key == 0u || key >= 0x4FDu) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    u32 slot = 0u;
    while (slot < 0x20u && word(rt, table + 0x18u * slot) != 0u) ++slot;
    if (slot == 0x1Fu) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    call_args(rt, ctx, 0x08B3E744u, {table + 0x18u * slot});
    ctx.gpr[2] = slot;
}
// Only when a0 is an object with t0 == 0xC: 08B3F098 on its +0x8DC member; when that returns nonzero, the object's virtual
// slot +0x8C is called (this, 0), its result and v1 are stored at the returned record (+0x30, +0x34), and 08B40950 runs on
// (this, record, 0x2711, a zeroed 3-word out-block, 0xC, 1). Otherwise v0 = 0 (or 0xC for the early exit).
void func_08B4135C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[4] = self + 0x8DCu;
    if (ctx.gpr[8] != 0xCu) {
        ctx.gpr[2] = 0xCu;
        ctx.gpr[6] = ctx.gpr[10];
        ctx.gpr[7] = ctx.gpr[11];
        return;
    }
    GuestFrame frame(ctx, 0x20u);
    const u32 record = call_args(rt, ctx, 0x08B3F098u, {});
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0u;
    if (record != 0u) {
        const u32 vtable = word(rt, self);
        const u32 target = word(rt, vtable + 0x8Cu);
        ctx.gpr[3] = vtable;  // a virtual that sets no v1 leaves the vtable there, and it is stored
        const u32 result = call_virtual(rt, ctx, target, {self, 0u});
        put(rt, record + 0x30u, result);
        put(rt, record + 0x34u, ctx.gpr[3]);
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        put(rt, frame.at(8u), 0u);
        call_args(rt, ctx, 0x08B40950u, {self, record, 0x2711u, frame.at(0u), 0xCu, 1u});
    }
}
void func_08B439A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[4] + 0x8DCu; G[17] = 0u; call_here(rt, ctx, 0x08B3F3C8u); G[3] = G[2]; if (G[2] != 0u) { G[6] = 0u; G[7] = 0u; G[5] = word(rt, G[3]); for (;;) { G[4] = load16(G[5] + 2u); G[2] = G[6] < G[4] ? 1u : 0u; G[3] = word(rt, G[3] + 8u); if (G[2] != 0u) { G[7] = load16(G[5]); G[6] = G[4]; } if (G[3] == 0u) break; G[5] = word(rt, G[3]); } G[17] = G[7]; } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x90u); G[4] = G[16]; call_here(rt, ctx, G[2]); if (G[2] == G[17]) { G[4] = G[16]; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B437C0u); }
void func_08B4AB04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[3] = float_at(rt, G[6]); ctx.fpr[4] = float_at(rt, G[6] + 4u); ctx.fpr[1] = float_at(rt, G[5] + 0x0u); ctx.fpr[2] = float_at(rt, G[5] + 0xCu); ctx.fpr[0] = float_at(rt, G[5] + 0x18u); ctx.fpr[1] = ctx.fpr[1] * ctx.fpr[3]; ctx.fpr[2] = ctx.fpr[2] * ctx.fpr[4]; ctx.fpr[3] = float_at(rt, G[6] + 8u); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[2]; ctx.fpr[0] = ctx.fpr[0] * ctx.fpr[3]; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; put_float(rt, G[4] + 0x0u, ctx.fpr[1]); ctx.fpr[3] = float_at(rt, G[6]); ctx.fpr[4] = float_at(rt, G[6] + 4u); ctx.fpr[0] = float_at(rt, G[5] + 0x4u); ctx.fpr[2] = float_at(rt, G[5] + 0x10u); ctx.fpr[1] = float_at(rt, G[5] + 0x1Cu); ctx.fpr[0] = ctx.fpr[0] * ctx.fpr[3]; ctx.fpr[2] = ctx.fpr[2] * ctx.fpr[4]; ctx.fpr[3] = float_at(rt, G[6] + 8u); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[2]; ctx.fpr[1] = ctx.fpr[1] * ctx.fpr[3]; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; put_float(rt, G[4] + 0x4u, ctx.fpr[0]); ctx.fpr[3] = float_at(rt, G[6]); ctx.fpr[4] = float_at(rt, G[6] + 4u); ctx.fpr[1] = float_at(rt, G[5] + 0x8u); ctx.fpr[2] = float_at(rt, G[5] + 0x14u); ctx.fpr[0] = float_at(rt, G[5] + 0x20u); ctx.fpr[1] = ctx.fpr[1] * ctx.fpr[3]; ctx.fpr[2] = ctx.fpr[2] * ctx.fpr[4]; ctx.fpr[3] = float_at(rt, G[6] + 8u); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[2]; ctx.fpr[0] = ctx.fpr[0] * ctx.fpr[3]; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; put_float(rt, G[4] + 0x8u, ctx.fpr[1]); }
void func_08B52A64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; G[17] = G[5]; call_here(rt, ctx, 0x08B54808u); G[6] = word(rt, G[16] + 4u); G[3] = word(rt, G[16] + 8u); G[2] = 2u; G[4] = G[6] ^ 3u; G[3] += 0x3Fu; G[11] = 4u; if (G[4] != 0u) G[11] = G[2]; G[3] &= ~0x3Fu; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[11])) * static_cast<std::int32_t>(G[3]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[9] = word(rt, G[16] + 0x1Cu); G[5] = word(rt, G[16]); G[8] = word(rt, G[16] + 0x18u); G[4] = G[17]; G[11] = ctx.lo; G[7] = 0u; G[10] = 0u; call_here(rt, ctx, 0x08B5236Cu); G[4] = G[17]; G[5] = 5u; G[6] = 1u; call_here(rt, ctx, 0x08B52560u); G[4] = G[17]; G[5] = 6u; G[6] = 1u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B52560u); }
void func_08B61674(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B61534u); const bool busy = G[2] != 0u; G[2] = 0u; if (busy) { G[2] = load8(G[16] + 4u); G[17] = 0u; if (G[2] != 0u) { G[18] = 4u; call_here(rt, ctx, 0x08B77D40u); for (;;) { put(rt, G[2], 0u); G[4] = word(rt, G[16]); call_here(rt, ctx, 0x08B77E28u); G[17] = G[2]; if (G[2] == 0u) break; call_here(rt, ctx, 0x08B77D40u); G[3] = word(rt, G[2]); if (G[3] != G[18]) break; } } put(rt, G[16], 0u); G[2] = G[17] == 0u ? G[16] : 0u; } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Links the object at a0 to the pair (a1, a2) when a2 is set: a1 and a2 are stored at +0x30 and +0x34, unless the second check
// (0x08B35FD8 on a2 with 0x08C96E5C) answers nonzero after the first (0x08B35FD8 on a2 with 0x08CB5E98) did too, which stores
// nothing and returns 0. Otherwise v0 is 0x08CB5E98.
void func_08B796E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kDefault = 0x08CB5E98u;
    const u32 self = ctx.gpr[4];
    const u32 a1_value = ctx.gpr[5];
    const u32 a2_value = ctx.gpr[6];
    u32 result = kDefault;
    GuestFrame frame(ctx, 0x20u);
    if (a2_value != 0u) {
        const u32 first = call_args(rt, ctx, 0x08B35FD8u, {a2_value, kDefault});
        bool store = true;
        if (first != 0u) {
            const u32 second = call_args(rt, ctx, 0x08B35FD8u, {a2_value, 0x08C96E5Cu});
            if (second != 0u) {
                store = false;
                result = 0u;
            }
        }
        if (store) {
            put(rt, self + 0x34u, a2_value);
            put(rt, self + 0x30u, a1_value);
        }
    }
    ctx.gpr[2] = result;
}
// Removes the key the object at a0 keeps at +0x37C from the 32-bucket table at 0x08D72D1C (its chain is followed while the
// key is not in the bucket), clears that bucket's two words, and passes the owner from 0x08C7A888 to 0x08C7A8A8. v0 is the key,
// or -1 when no bucket on the chain holds it (the owner is then still passed to 0x08C7A8A8).
void func_08B7A0A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 key = word(rt, ctx.gpr[4] + 0x37Cu);
    call_here(rt, ctx, 0x08C7A888u);
    const u32 owner = ctx.gpr[2];
    const u32 sign_bias = static_cast<u32>(static_cast<s32>(key) >> 31) >> 27;
    const u32 offset = (((key + sign_bias) & 0x1Fu) - sign_bias) << 2;
    u32 chain = 0x08D72D1Cu;
    u32 bucket = chain + offset;
    u32 result = key;
    for (;;) {
        if (word(rt, bucket + 0x84u) == key) {
            put(rt, bucket + 0x84u, 0u);
            ctx.gpr[5] = bucket;
            put(rt, bucket + 4u, 0u);
            call_args(rt, ctx, 0x08C7A8A8u, {owner});
            break;
        }
        chain = word(rt, chain);
        bucket = offset + chain;
        if (chain == 0u) {
            result = 0xFFFFFFFFu;
            ctx.gpr[5] = bucket;
            call_args(rt, ctx, 0x08C7A8A8u, {owner});
            break;
        }
    }
    ctx.gpr[2] = result;
}
// Calls 0x08B796C4 on the object at a0 (a0 and a1 as given), then 0x08B807FC on its result with a1 = the signed halfword at +0xE,
// a2 = the caller's a1 and a3 = the caller's a2. A result of -1 clears flag bit 12 of the halfword at +0xC; any other result is
// stored at +0x50 and sets that bit. v0 is the result of 0x08B807FC.
void func_08B7B804(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 a1_value = ctx.gpr[5];
    const u32 a2_value = ctx.gpr[6];
    call_here(rt, ctx, 0x08B796C4u);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = sext(load16(self + 0xEu), 16);
    ctx.gpr[6] = a1_value;
    ctx.gpr[7] = a2_value;
    call_here(rt, ctx, 0x08B807FCu);
    const u32 result = ctx.gpr[2];
    u32 flags = load16(self + 0xCu);
    if (result == 0xFFFFFFFFu) {
        flags &= ~(1u << 12);
    } else {
        put(rt, self + 0x50u, result);
        flags |= 0x1000u;
    }
    store16(self + 0xCu, flags);
    ctx.gpr[2] = result;
}
// Calls 0x08A5BC20 with (0x18, 4), then 0x08A80214 on its result with a1 = the caller's a1. The new record gets 0x08CD45C8 as its
// first word and the caller's a3 at +0x14; 0x08A5D414 gets (sp+4, sp+0 holding the record), then 0x08A7C5C8 gets (the caller's
// a0, sp+4) and 0x08A5B9EC gets sp+4. v0 is the result of 0x08A5B9EC.
void func_08B89F70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = 0x18u; G[17] = G[5]; G[5] = 4u; G[18] = G[7]; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08A80214u); G[2] = 0x08CD45C8u; G[17] = frame.at(4u); put(rt, G[16], G[2]); G[4] = G[17]; G[5] = frame.at(0u); put(rt, G[16] + 0x14u, G[18]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[19]; G[5] = G[17]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Compares the u16 ranges [a0, a1) and [a2, a3) lexicographically: v0 = 1 when the first is smaller (a shorter prefix counts as
// smaller), 0 when it is equal or larger.
void func_08B8A72C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 first = ctx.gpr[4];
    const u32 first_end = ctx.gpr[5];
    u32 second = ctx.gpr[6];
    const u32 second_end = ctx.gpr[7];
    u32 result = 0u;
    if (first == first_end) {
        result = second == second_end ? 0u : 1u;
    } else if (second == second_end) {
        result = 0u;
    } else {
        for (;;) {
            const u32 a = load16(first);
            const u32 b = load16(second);
            if (a < b) {
                result = 1u;
                break;
            }
            if (b < a) {
                result = 0u;
                break;
            }
            first += 2u;
            second += 2u;
            if (first == first_end) {
                result = second == second_end ? 0u : 1u;
                break;
            }
            if (second == second_end) {
                result = 0u;
                break;
            }
        }
    }
    ctx.gpr[2] = result;
}
// Walks the 8-byte entries of [a0, a1). Fewer than 17 entries: tail call 0x08B92C28 on the same range. Otherwise 0x08B92C28 on
// [a0, a0 + 0x80), then each entry from a0 + 0x80 to the end is copied into the frame and passed to 0x08B92A3C with its address.
// v0 is the result of the last call.
void func_08B92D1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x20u);
        const s32 entries = static_cast<s32>(end - begin) >> 3;
        ctx.gpr[2] = entries < 0x11 ? 1u : 0u; // the sort leaves v0 alone for an empty range
        if (entries < 0x11) {
            ctx.gpr[5] = end;
            tail = true;
        } else {
            const u32 middle = begin + 0x80u;
            ctx.gpr[5] = middle;
            call_here(rt, ctx, 0x08B92C28u);
            u32 cursor = middle;
            while (end != cursor) {
                const u32 low = word(rt, cursor);
                const u32 high = word(rt, cursor + 4u);
                ctx.gpr[4] = cursor;
                ctx.gpr[5] = frame.at(0u);
                cursor += 8u;
                put(rt, frame.at(0u), low);
                put(rt, frame.at(4u), high);
                ctx.gpr[2] = low;  // the entry is loaded into v0 / v1, which the insert can leave
                ctx.gpr[3] = high;
                call_here(rt, ctx, 0x08B92A3Cu);
                ctx.gpr[5] = cursor;
            }
        }
    }
    if (tail) jump(ctx, 0x08B92C28u);
}
// Reads the word at +4 of the object at a0; when it is nonzero, calls 0x08B93CD8 (a0 = frame slot sp+4, a1 = the word at +8,
// a2 = sp+1), then 0x08BC1CB4 on the word with the slot as a1. The slot's pointer minus 0xC is released unless it is the empty
// string 0x08D75298: 0x08B60804 on it (slot - 4, -1), and 0x08B93554 when that result is not positive. Then +4 is cleared.
void func_08BC1DFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 slot = frame.at(4u);
    const u32 value = word(rt, self + 4u);
    if (value != 0u) {
        ctx.gpr[4] = slot;
        ctx.gpr[5] = word(rt, self + 8u);
        ctx.gpr[6] = frame.at(1u);
        call_here(rt, ctx, 0x08B93CD8u);
        call_args(rt, ctx, 0x08BC1CB4u, {value, slot});
        const u32 handle = word(rt, slot);
        const u32 body = handle - 0xCu;
        ctx.gpr[2] = 0x08D75298u;
        if (body != 0x08D75298u) {
            const u32 refs = call_args(rt, ctx, 0x08B60804u, {handle - 4u, 0xFFFFFFFFu});
            ctx.gpr[4] = body;
            ctx.gpr[5] = frame.at(0u);
            if (static_cast<s32>(refs) <= 0) call_here(rt, ctx, 0x08B93554u);
        }
        put(rt, self + 4u, 0u);
    }
}
void func_08BD3088(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = G[6]; G[20] = G[4]; G[16] = G[5]; G[17] = word(rt, G[7] + 4u); G[18] = load8(G[7] + 8u); G[19] = word(rt, G[7]); if (G[5] != G[6]) { G[7] = load16(G[16]); for (;;) { G[4] = word(rt, G[17]); G[16] += 2u; G[5] = G[19]; G[6] = G[18]; G[8] = G[17]; call_here(rt, ctx, 0x08AFA208u); if (G[21] == G[16]) break; G[7] = load16(G[16]); } } store8(G[20] + 8u, G[18]); G[2] = G[20]; put(rt, G[20], G[19]); put(rt, G[20] + 4u, G[17]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
// Heap build over the 8-byte records from a0 to a1 (length = a1 - a0). From 16 bytes up: count = length / 8, and for index
// (count - 2) / 2 down to 0 it calls 08BDB668(a0, index, count) with the record at a0 + 8 * index loaded into t0:t1.
// Under 16 bytes it does nothing and returns v0 = 1.
void func_08BDB740(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 start = ctx.gpr[4];
    const s32 length = static_cast<s32>(ctx.gpr[5] - start);
    ctx.gpr[5] = static_cast<u32>(length);
    {
        GuestFrame frame(ctx, 0x20u);
        if (length < 0x10) {
            ctx.gpr[2] = 1u;
        } else {
            const u32 count = static_cast<u32>(length >> 3);
            const s32 top = (static_cast<s32>(count) - 2) / 2;
            u32 record = start + static_cast<u32>(top) * 8u;
            for (s32 index = top;; --index) {
                ctx.gpr[8] = word(rt, record);
                ctx.gpr[9] = word(rt, record + 4u);
                ctx.gpr[4] = start;
                ctx.gpr[5] = static_cast<u32>(index);
                ctx.gpr[6] = count;
                call_here(rt, ctx, 0x08BDB668u);
                record -= 8u;
                if (index == 0) break;
            }
        }
    }
}
// Heap-sort step over the 8-byte records from a0 to a1 (length = a1 - a0). From 16 bytes up: the first record is copied over
// the record at the top of the range (which moves down 8 bytes per step), the pair it overwrote goes to t0:t1, and
// 08BDB668(a0, 0, left / 8) runs, `left` being the bytes below that record. It repeats while 16 bytes or more are left.
// Ends with v0 = 1.
void func_08BDB9EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 start = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    const u32 length = end - start;
    ctx.gpr[6] = length;
    {
        GuestFrame frame(ctx, 0x20u);
        if (static_cast<s32>(length) < 0x10) {
            ctx.gpr[2] = 1u;
        } else {
            u32 record = end;
            s32 left = static_cast<s32>(length);
            do {
                record -= 8u;
                left -= 8;
                const u32 first = word(rt, start);
                const u32 second = word(rt, start + 4u);
                ctx.gpr[8] = word(rt, record);
                ctx.gpr[9] = word(rt, record + 4u);
                put(rt, record, first);
                put(rt, record + 4u, second);
                ctx.gpr[6] = static_cast<u32>(left >> 3);
                ctx.gpr[4] = start;
                ctx.gpr[5] = 0u;
                call_here(rt, ctx, 0x08BDB668u);
            } while (left >= 0x10);
            ctx.gpr[2] = 1u;
        }
    }
}
// Copies `count` (a1) records of 0x30 bytes from a2 to the cursor a0, one after the other (the cursor steps 0x30 and a null
// cursor skips the copy). Each copy takes every word and float of the source except the first word, which becomes the
// vtable 0x08CCDE00. v0 = 0x08CD0000 when count is 0.
void func_08BE654C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CD0000u;
    if (ctx.gpr[5] == 0u) return;
    const u32 vtable = 0x08CCDE00u;
    const u32 source = ctx.gpr[6];
    ctx.gpr[11] = vtable;
    ctx.gpr[10] = source + 0x20u;
    ctx.gpr[9] = source + 0x28u;
    u32 cursor = ctx.gpr[4];
    u32 dest = ctx.gpr[4];
    u32 count = 0u;
    do {
        count += 1u;
        if (cursor != 0u) {
            ctx.fpr[0] = float_at(rt, source + 0xCu);
            ctx.fpr[1] = float_at(rt, source + 0x10u);
            ctx.gpr[2] = word(rt, source + 4u);
            ctx.gpr[3] = word(rt, source + 8u);
            ctx.fpr[2] = float_at(rt, source + 0x14u);
            ctx.fpr[3] = float_at(rt, source + 0x18u);
            ctx.fpr[4] = float_at(rt, source + 0x1Cu);
            put(rt, dest + 4u, ctx.gpr[2]);
            put(rt, dest + 8u, ctx.gpr[3]);
            put_float(rt, dest + 0xCu, ctx.fpr[0]);
            put_float(rt, dest + 0x10u, ctx.fpr[1]);
            put_float(rt, dest + 0x14u, ctx.fpr[2]);
            put_float(rt, dest + 0x18u, ctx.fpr[3]);
            put_float(rt, dest + 0x1Cu, ctx.fpr[4]);
            put(rt, dest, vtable);
            ctx.fpr[0] = float_at(rt, source + 0x20u);
            put_float(rt, dest + 0x20u, ctx.fpr[0]);
            ctx.fpr[1] = float_at(rt, ctx.gpr[10] + 4u);
            put_float(rt, dest + 0x24u, ctx.fpr[1]);
            ctx.fpr[0] = float_at(rt, source + 0x28u);
            put_float(rt, dest + 0x28u, ctx.fpr[0]);
            ctx.fpr[1] = float_at(rt, ctx.gpr[9] + 4u);
            put_float(rt, dest + 0x2Cu, ctx.fpr[1]);
        }
        cursor += 0x30u;
        dest += 0x30u;
    } while (ctx.gpr[5] != count);
    ctx.gpr[4] = cursor;
    ctx.gpr[7] = dest;
    ctx.gpr[8] = count;
}
// Appends the byte in a1 (sign-extended from 8 bits) to the string object at a0. When the capacity is below length + 1 or the
// buffer is shared (refcount > 0), 08C75840(this, length + 1) makes room first. The byte goes at the old length, the length
// becomes length + 1, the refcount 0, and the terminator byte from 0x08CDBE28 follows it. v0 = this.
void func_08C75E68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 character = sext(ctx.gpr[5] & 0xFFu, 8);
    u32 data = word(rt, self);
    u32 length = word(rt, data - 0xCu);
    const u32 capacity = word(rt, data - 8u);
    const u32 new_length = length + 1u;
    ctx.gpr[5] = new_length;
    bool grow = capacity < new_length;
    if (!grow) grow = static_cast<s32>(word(rt, data - 4u)) > 0;
    if (grow) {
        call_here(rt, ctx, 0x08C75840u);
        data = word(rt, self);
        length = word(rt, data - 0xCu);
    }
    ctx.gpr[6] = data;
    store8(data + length, character);
    ctx.gpr[3] = 0x08CE0000u;
    const u32 buffer = word(rt, self);
    put(rt, buffer - 4u, 0u);
    ctx.gpr[5] = buffer + new_length;
    put(rt, buffer - 0xCu, new_length);
    ctx.gpr[4] = load8(0x08CDBE28u);
    store8(ctx.gpr[5], ctx.gpr[4]);
    ctx.gpr[2] = self;
}
// Copies the two-pointer record at a1 into the object at a0: the value at +0xC goes to the first pointer's slot (a0 + the offset
// word at that pointer's -0xC), the value at +8 to the second pointer's slot (the same way), and the first pointer is stored at
// a0. Then 08C771D4(a0 + 4) and 08C54A7C(a0 + offset of the vtable at a0) run.
void func_08C799C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5] + 4u; G[18] = G[5] + 8u; G[17] = G[4] + 4u; G[16] = G[4]; G[8] = word(rt, G[5]); G[3] = word(rt, G[5] + 4u); G[9] = word(rt, G[5] + 0xCu); G[6] = word(rt, G[8] - 0xCu); G[2] = word(rt, G[3] - 0xCu); G[7] = word(rt, G[5] + 8u); G[6] = G[4] + G[6]; G[2] = G[4] + G[2]; put(rt, G[2], G[7]); put(rt, G[4], G[8]); G[4] = G[17]; put(rt, G[6], G[9]); call_here(rt, ctx, 0x08C771D4u); G[2] = word(rt, G[16]); G[5] = G[17]; G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; call_here(rt, ctx, 0x08C54A7Cu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_202
} // namespace gt::game

#define HOT202(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_202::name, gt::ReturnKind::kind)
HOT202(0x08BEAF2Cu, func_08BEAF2C, Word);
HOT202(0x08BE65E0u, func_08BE65E0, Word);
HOT202(0x08B64DB0u, func_08B64DB0, Word);
HOT202(0x08B16824u, func_08B16824, Word);
HOT202(0x08A5DD38u, func_08A5DD38, Word);
HOT202(0x089F1550u, func_089F1550, Word);
// HOT202(0x089B9794u, func_089B9794, Word);  // no comparable synthetic case yet
HOT202(0x08877964u, func_08877964, Word);
// HOT202(0x0884BA94u, func_0884BA94, Word);  // no comparable synthetic case yet
HOT202(0x08C0F7E8u, func_08C0F7E8, Word);
HOT202(0x08C2DCF8u, func_08C2DCF8, Word);
HOT202(0x08BECEACu, func_08BECEAC, Word);
HOT202(0x08B64E74u, func_08B64E74, Word);
HOT202(0x08B16B1Cu, func_08B16B1C, Word);
HOT202(0x08A82FB0u, func_08A82FB0, Word);
HOT202(0x08B861C0u, func_08B861C0, Word);
// HOT202(0x08A024C8u, func_08A024C8, Word);  // no comparable synthetic case yet
HOT202(0x088781B4u, func_088781B4, Word);
// HOT202(0x0884BB28u, func_0884BB28, Word);  // no comparable synthetic case yet
HOT202(0x08817A68u, func_08817A68, Word);
HOT202(0x0881A7ACu, func_0881A7AC, Word);
// HOT202(0x0882FB48u, func_0882FB48, Word);  // no comparable synthetic case yet
// HOT202(0x088333C0u, func_088333C0, Word);  // no comparable synthetic case yet
// HOT202(0x088512FCu, func_088512FC, Word);  // no comparable synthetic case yet
HOT202(0x0883C758u, func_0883C758, Word);
HOT202(0x0885C2C8u, func_0885C2C8, Word);
// HOT202(0x0885D07Cu, func_0885D07C, Word);  // no comparable synthetic case yet
HOT202(0x08869254u, func_08869254, Word);
// HOT202(0x08869BB4u, func_08869BB4, Word);  // no comparable synthetic case yet
// HOT202(0x0886CB54u, func_0886CB54, Word);  // no comparable synthetic case yet
HOT202(0x08870218u, func_08870218, Word);
HOT202(0x08876D70u, func_08876D70, Word);
HOT202(0x08896D94u, func_08896D94, Word);
HOT202(0x088D6B6Cu, func_088D6B6C, Word);
HOT202(0x088D7658u, func_088D7658, Word);
HOT202(0x088DD984u, func_088DD984, Word);
// HOT202(0x088E59A0u, func_088E59A0, Word);  // no comparable synthetic case yet
HOT202(0x088E6864u, func_088E6864, Word);
HOT202(0x088E68F8u, func_088E68F8, Word);
HOT202(0x088F65E4u, func_088F65E4, Word);
HOT202(0x088FC630u, func_088FC630, Word);
HOT202(0x08904970u, func_08904970, Word);
HOT202(0x08909A5Cu, func_08909A5C, Word);
HOT202(0x0890F10Cu, func_0890F10C, Word);
HOT202(0x089386DCu, func_089386DC, Word);
HOT202(0x0893D0F4u, func_0893D0F4, Word);
// HOT202(0x089BA264u, func_089BA264, Word);  // no comparable synthetic case yet
HOT202(0x089BCF5Cu, func_089BCF5C, Word);
// HOT202(0x089BEE8Cu, func_089BEE8C, Word);  // no comparable synthetic case yet
HOT202(0x089CBAB4u, func_089CBAB4, Word);
HOT202(0x089DD4ECu, func_089DD4EC, Word);
HOT202(0x089DEF28u, func_089DEF28, Word);
HOT202(0x089DEFBCu, func_089DEFBC, Word);
HOT202(0x08A02A24u, func_08A02A24, Word);
HOT202(0x08A21EE4u, func_08A21EE4, Word);
HOT202(0x08A322A8u, func_08A322A8, Word);
HOT202(0x08A356E0u, func_08A356E0, Word);
HOT202(0x08A3D588u, func_08A3D588, Word);
HOT202(0x08A40B58u, func_08A40B58, Word);
HOT202(0x08A50104u, func_08A50104, Word);
HOT202(0x08A57548u, func_08A57548, Float);
HOT202(0x08A5D9D4u, func_08A5D9D4, DoubleWord);
HOT202(0x08A81F80u, func_08A81F80, Word);
// HOT202(0x08A997D0u, func_08A997D0, Word);  // no comparable synthetic case yet
HOT202(0x08AA0984u, func_08AA0984, Word);
// HOT202(0x08AAE994u, func_08AAE994, Word);  // no comparable synthetic case yet
// HOT202(0x08ABFDD0u, func_08ABFDD0, Word);  // no comparable synthetic case yet
HOT202(0x08AC1AB4u, func_08AC1AB4, Word);
HOT202(0x08AC1EACu, func_08AC1EAC, Word);
HOT202(0x08AC391Cu, func_08AC391C, Word);
HOT202(0x08AF8590u, func_08AF8590, Word);
HOT202(0x08B09D50u, func_08B09D50, Word);
HOT202(0x08B09FA0u, func_08B09FA0, Word);
HOT202(0x08B0B508u, func_08B0B508, Word);
HOT202(0x08B0B59Cu, func_08B0B59C, Word);
// HOT202(0x08B10DC4u, func_08B10DC4, Word);  // no comparable synthetic case yet
HOT202(0x08B12C14u, func_08B12C14, Word);
HOT202(0x08B17604u, func_08B17604, Word);
HOT202(0x08B17698u, func_08B17698, Word);
HOT202(0x08B1AC90u, func_08B1AC90, Word);
HOT202(0x08B2DC98u, func_08B2DC98, Word);
// HOT202(0x08B3433Cu, func_08B3433C, Word);  // no comparable synthetic case yet
HOT202(0x08B3ED84u, func_08B3ED84, Word);
HOT202(0x08B4135Cu, func_08B4135C, Word);
HOT202(0x08B439A4u, func_08B439A4, Word);
HOT202(0x08B4AB04u, func_08B4AB04, Word);
HOT202(0x08B52A64u, func_08B52A64, Word);
HOT202(0x08B61674u, func_08B61674, Word);
HOT202(0x08B796E8u, func_08B796E8, Word);
HOT202(0x08B7A0A8u, func_08B7A0A8, Word);
HOT202(0x08B7B804u, func_08B7B804, Word);
HOT202(0x08B89F70u, func_08B89F70, Word);
HOT202(0x08B8A72Cu, func_08B8A72C, Word);
HOT202(0x08B92D1Cu, func_08B92D1C, Word);
HOT202(0x08BC1DFCu, func_08BC1DFC, Word);
// HOT202(0x08BD3088u, func_08BD3088, Word);  // no comparable synthetic case yet
HOT202(0x08BDB740u, func_08BDB740, Word);
HOT202(0x08BDB9ECu, func_08BDB9EC, Word);
HOT202(0x08BE654Cu, func_08BE654C, Word);
HOT202(0x08C75E68u, func_08C75E68, Word);
// HOT202(0x08C799C4u, func_08C799C4, Word);  // no comparable synthetic case yet
