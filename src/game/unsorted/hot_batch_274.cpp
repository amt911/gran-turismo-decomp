// Hot batch 274: sixty-three-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (element copies and fills with nested vectors, a guarded static construction, a resize then
// per-entry setup, a piecewise curve over three ranges, a sinusoidal ease, a table of curve constants and a layout reset).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_274 {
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

// The record copy the three 0x08BE79E4 functions share (0x60-byte records): the header of `from` (words +4 and +8, floats +0xC..+0x1C) goes
// to `to`, then the vtable at +0, the 0x20 block at +0x20 through 0x0896418C, the word at +0x30 (loaded after that call, stored before the
// next), the 0x20 block at +0x40 through 0x0896418C, and the word at +0x50 last.
void copy_record(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 to, u32 from, u32 vtable) {
    ctx.gpr[2] = word(rt, from + 4u);
    ctx.gpr[3] = word(rt, from + 8u);
    for (unsigned i = 0; i < 5; ++i) ctx.fpr[i] = float_at(rt, from + 0xCu + 4u * i);
    put(rt, to + 4u, ctx.gpr[2]);
    put(rt, to + 8u, ctx.gpr[3]);
    for (unsigned i = 0; i < 5; ++i) put_float(rt, to + 0xCu + 4u * i, ctx.fpr[i]);
    put(rt, to, vtable);
    call_set(rt, ctx, 0x0896418Cu, {to + 0x20u, from + 0x20u});
    ctx.gpr[2] = word(rt, from + 0x30u);
    put(rt, to + 0x30u, ctx.gpr[2]);
    call_set(rt, ctx, 0x0896418Cu, {to + 0x40u, from + 0x40u});
    ctx.gpr[2] = word(rt, from + 0x50u);
    put(rt, to + 0x50u, ctx.gpr[2]);
}
// `if (object == 0) 0x08A5BB7C(0x08C9BD48)`, then the object's vtable slot +0x3C called with a0 = object: its v0 is the answer.
u32 answer_of(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 object) {
    if (object == 0u) {
        ctx.gpr[4] = 0x08C9BD48u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = object;
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x3Cu);
    call_here(rt, ctx, ctx.gpr[2]);
    return ctx.gpr[2];
}
} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// 0x08BE79E4 (a0 = source records, a1 = their end, a2 = destination records, 0x60 bytes each): every source record from a0 up to a1 is copied
// to the destination record at the same position (copy_record), a null destination skipped. Returns the destination cursor after the last record.
void func_08BE79E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); auto &F = ctx.fpr; put(rt, frame.at(0x18u), G[22]); G[7] = G[4]; G[22] = G[5]; put(rt, frame.at(0u), G[16]); G[16] = G[6]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[23]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); if (G[4] != G[5]) { G[2] = 0x08CD0000u; G[23] = 0x08CCFF88u; G[21] = G[4]; do { G[18] = G[16] + 0x20u; G[17] = G[7] + 0x20u; G[4] = G[18]; G[5] = G[17]; G[20] = G[7] + 0x40u; G[19] = G[16] + 0x40u; if (G[16] != 0u) { G[2] = word(rt, G[7] + 4u); G[3] = word(rt, G[7] + 8u); F[0] = float_at(rt, G[7] + 0xCu); F[1] = float_at(rt, G[7] + 0x10u); F[2] = float_at(rt, G[7] + 0x14u); F[3] = float_at(rt, G[7] + 0x18u); F[4] = float_at(rt, G[7] + 0x1Cu); put(rt, G[16] + 4u, G[2]); put(rt, G[16] + 8u, G[3]); put_float(rt, G[16] + 0xCu, F[0]); put_float(rt, G[16] + 0x10u, F[1]); put_float(rt, G[16] + 0x14u, F[2]); put_float(rt, G[16] + 0x18u, F[3]); put_float(rt, G[16] + 0x1Cu, F[4]); put(rt, G[16], G[23]); call_here(rt, ctx, 0x0896418Cu); G[4] = G[19]; G[2] = word(rt, G[17] + 0x10u); G[5] = G[20]; put(rt, G[18] + 0x10u, G[2]); call_here(rt, ctx, 0x0896418Cu); G[2] = word(rt, G[20] + 0x10u); put(rt, G[19] + 0x10u, G[2]); } G[7] = G[21] + 0x60u; G[21] = G[7]; G[16] += 0x60u; } while (G[7] != G[22]); } G[2] = G[16]; G[23] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08BE7AE0 (a0 = destination records, a1 = count, a2 = one source record): that record is copied (copy_record) into `count` destination
// records 0x60 bytes apart from a0, a null destination skipped. With count 0 nothing runs and v0 is left as it was.
void func_08BE7AE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); auto &F = ctx.fpr; put(rt, frame.at(0x1Cu), G[23]); G[23] = G[5]; put(rt, frame.at(4u), G[17]); G[17] = G[6]; put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x20u), G[30]); put(rt, frame.at(0x18u), G[22]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(0u), G[16]); if (G[5] != 0u) { G[2] = 0x08CD0000u; G[16] = G[4]; G[30] = 0x08CCFF88u; G[19] = 0u; G[21] = G[6] + 0x20u; G[22] = G[6] + 0x40u; do { G[18] = G[16] + 0x20u; G[4] = G[18]; G[5] = G[21]; G[20] = G[16] + 0x40u; G[19] += 1u; if (G[16] != 0u) { G[2] = word(rt, G[17] + 4u); G[3] = word(rt, G[17] + 8u); F[0] = float_at(rt, G[17] + 0xCu); F[1] = float_at(rt, G[17] + 0x10u); F[2] = float_at(rt, G[17] + 0x14u); F[3] = float_at(rt, G[17] + 0x18u); F[4] = float_at(rt, G[17] + 0x1Cu); put(rt, G[16] + 4u, G[2]); put(rt, G[16] + 8u, G[3]); put_float(rt, G[16] + 0xCu, F[0]); put_float(rt, G[16] + 0x10u, F[1]); put_float(rt, G[16] + 0x14u, F[2]); put_float(rt, G[16] + 0x18u, F[3]); put_float(rt, G[16] + 0x1Cu, F[4]); put(rt, G[16], G[30]); call_here(rt, ctx, 0x0896418Cu); G[4] = G[20]; G[2] = word(rt, G[21] + 0x10u); G[5] = G[22]; put(rt, G[18] + 0x10u, G[2]); call_here(rt, ctx, 0x0896418Cu); G[2] = word(rt, G[22] + 0x10u); put(rt, G[20] + 0x10u, G[2]); } G[16] += 0x60u; } while (G[23] != G[19]); } G[30] = word(rt, frame.at(0x20u)); G[23] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08BE7BDC (a0 = source records, a1 = their end, a2 = destination records, 0x60 bytes each): as 0x08BE79E4 (copy_record per record, null
// destinations skipped), but the source cursor lags one record behind the loop's own cursor. Returns the destination cursor after the last record.
void func_08BE7BDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{22u, 0x18u}, {17u, 0x4u}, {16u, 0u}, {31u, 0x20u}, {23u, 0x1Cu}, {21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}});
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 to = ctx.gpr[6];
    if (begin != end) {
        u32 from = begin;
        u32 cursor = begin;
        do {
            cursor += 0x60u;
            if (to != 0u) copy_record(rt, ctx, to, from, 0x08CCFF88u);
            from = cursor;
            to += 0x60u;
        } while (cursor != end);
    }
    ctx.gpr[2] = to;
}
// Constructor: chain to the base at 0x08A76ACC, install the vtable at +0, allocate the 0x448-byte payload,
// clear its +0x30 word, initialise thirty 8-byte entries through 0x088A79AC, zero the payload's first twelve
// words, hang it at this + 0x14 and install the shared singleton at +0x18 behind a one-time guard byte.
// Constructor: chain to the base at 0x08A76ACC, install the vtable at +0, allocate the 0x448-byte payload,
// clear its +0x30 word, initialise thirty 8-byte entries through 0x088A79AC, zero the payload's first twelve
// words, hang it at this + 0x14 and install the shared singleton at +0x18 behind a one-time guard byte.
void func_0881CBE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[17] = 0x1Eu;
    ctx.gpr[16] = object;
    call_set(rt, ctx, 0x08A76ACCu, {object, argument});
    put(rt, object, 0x08CBE450u);
    const u32 payload = call_set(rt, ctx, 0x08B62344u, {0x448u});
    ctx.gpr[19] = object + 0x14u;
    ctx.gpr[18] = payload;
    put(rt, payload + 0x30u, 0u);
    u32 entry = payload + 0x354u;
    ctx.gpr[16] = entry;
    do {
        call_set(rt, ctx, 0x088A79ACu, {entry, 0u});
        --ctx.gpr[17];
        entry += 0x8u;
    } while (ctx.gpr[17] != 0u);
    for (u32 offset = 0u; offset <= 0x2Cu; offset += 4u) put(rt, payload + offset, 0u);
    put(rt, object + 0x14u, payload);
    // one-time initialisation of the shared holder at 0x08D75130, guarded by the byte at 0x08D75128
    const u32 guard = 0x08D75128u, holder = 0x08D75130u;
    ctx.gpr[17] = guard;
    ctx.gpr[2] = high_half(holder);
    if (signed_byte(rt, guard) == 0) {
        if (call_set(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
            put(rt, holder, 0x08CBE560u);
            call_set(rt, ctx, 0x08B64494u, {guard});
        } else {
            ctx.gpr[2] = high_half(holder); // the `lui` half the tail of the short path leaves in v0
        }
    }
    ctx.gpr[16] = holder;
    put(rt, object + 0x18u, holder);
}
// 0x0883F40C (a0 = the object, a1 = a signed level, a2 = a pair whose objects sit at +4 and +8): nothing below level 3. Otherwise 0x0883B848(a2)
// gives the two words (v0, v1) that stay; each pair object answers through its vtable slot +0x3C (answer_of), and 0x0883A3DC(v0, v1, the first
// answer, the second answer) runs. Unless it returned -1 in both halves, 0x08A5DEE8 fills a stack slot that goes to 0x08A5BAD8 (for the object,
// unless the object is that slot) and then to 0x08A5B9EC.
void func_0883F40C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {17u, 0x14u}, {31u, 0x28u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}});
    ctx.gpr[5] = static_cast<s32>(ctx.gpr[5]) < 3 ? 1u : 0u;
    if (ctx.gpr[5] != 0u) return;
    const u32 object = ctx.gpr[4];
    const u32 pair = ctx.gpr[6];
    ctx.gpr[4] = pair;
    call_here(rt, ctx, 0x0883B848u);
    const u32 lo = ctx.gpr[2];
    const u32 hi = ctx.gpr[3];
    const u32 first_answer = answer_of(rt, ctx, word(rt, pair + 4u));
    const u32 second_answer = answer_of(rt, ctx, word(rt, pair + 8u));
    ctx.gpr[4] = lo;
    ctx.gpr[5] = hi;
    ctx.gpr[6] = first_answer;
    ctx.gpr[7] = second_answer;
    call_here(rt, ctx, 0x0883A3DCu);
    const u32 result = ctx.gpr[2];
    const u32 result_hi = ctx.gpr[3];
    ctx.gpr[6] = result;
    ctx.gpr[4] = 0xFFFFFFFFu;
    if (!(result == 0xFFFFFFFFu && result_hi == 0xFFFFFFFFu)) {
        ctx.gpr[7] = result_hi;
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5DEE8u);
        ctx.gpr[5] = word(rt, frame.at(0u));
        if (object != frame.at(0u)) {
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x08872054 (a0 = the object, f12 = a float): works on the block at +0x24, with the upper end at +0x1C and the lower at +0x14. When lower <= upper,
// +0x18 takes the float at +0x10 and the flag word at +0x20 takes its bit 0 into bit 1 with bit 0 cleared (v0 is the flag word as read). Otherwise
// the ratio upper / lower (minus 0.5 and offset by pi through 0x08B66524, then +1, when flag bit 2 is set) goes through 0x08B67720 with the floats at
// +4 and +8; +0x20 gets flag | 2 and +0x18 or +0x1C takes the result, by bit 0 of the flag word.
void func_08872054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {31u, 8u}, {52u, 0x10u}, {53u, 0x14u}, {54u, 0x18u}});
    const u32 self = ctx.gpr[4] + 0x24u;
    ctx.fpr[21] = float_at(rt, self + 0x1Cu);
    ctx.fpr[0] = float_at(rt, self + 0x14u);
    ctx.fpr[22] = ctx.fpr[12];
    if (ctx.fpr[0] <= ctx.fpr[21]) {
        const u32 flags = word(rt, self + 0x20u);
        ctx.gpr[2] = flags;
        ctx.fpr[0] = float_at(rt, self + 0x10u);
        ctx.gpr[3] = (flags & ~2u) | ((flags & 1u) << 1);
        put_float(rt, self + 0x18u, ctx.fpr[0]);
        ctx.gpr[3] &= ~1u;
        put(rt, self + 0x20u, ctx.gpr[3]);
        return;
    }
    const u32 flags = word(rt, self + 0x20u);
    ctx.fpr[20] = std::bit_cast<float>(0x3F000000u);
    ctx.fpr[12] = ctx.fpr[21] / ctx.fpr[0];
    if (((flags >> 2) & 1u) != 0u) {
        ctx.fpr[0] = ctx.fpr[12] - ctx.fpr[20];
        ctx.fpr[12] = ctx.fpr[0] * std::bit_cast<float>(0x40490FDBu);
        call_here(rt, ctx, 0x08B66524u);
        ctx.fpr[0] = ctx.fpr[0] + std::bit_cast<float>(0x3F800000u);
        ctx.fpr[12] = ctx.fpr[0] * ctx.fpr[20];
    }
    ctx.fpr[13] = float_at(rt, self + 4u);
    ctx.fpr[20] = float_at(rt, self + 8u);
    call_here(rt, ctx, 0x08B67720u);
    const u32 out = flags | 2u;
    ctx.gpr[3] = out;
    ctx.gpr[2] = out & 1u;
    ctx.fpr[1] = float_at(rt, self + 0x10u) - ctx.fpr[20];
    put(rt, self + 0x20u, out);
    ctx.fpr[12] = ctx.fpr[22] + ctx.fpr[21];
    ctx.gpr[3] = out & ~1u;
    ctx.fpr[0] = ctx.fpr[0] * ctx.fpr[1];
    ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[0];
    put_float(rt, self + 0x18u, ctx.fpr[20]);
    if (ctx.gpr[2] != 0u) put(rt, self + 0x20u, ctx.gpr[3]);
    else put_float(rt, self + 0x1Cu, ctx.fpr[12]);
}
// 0x089106A4: fills five rows of 24 floats, 0x60 bytes apart from 0x08CE9FA8 (row r reads the signed bytes from 0x08CDD81C + 0x18 r). An entry is 0
// when its byte is below -99 (v0 then 1), else 0x08B84954(byte * 0.05 * 2.302585) and that call's f0 (v0 is the callee's).
void func_089106A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{30u, 0x20u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {23u, 0x1Cu}, {31u, 0x24u}, {16u, 0u}, {52u, 0x30u}, {53u, 0x34u}});
    ctx.fpr[21] = std::bit_cast<float>(0x3D4CCCCDu);
    ctx.fpr[20] = std::bit_cast<float>(0x40135D8Eu);
    for (u32 row = 0; row < 5; ++row) {
        u32 source = 0x08CDD81Cu + row * 0x18u;
        u32 entry = 0x08CE9FA8u + row * 0x60u;
        for (u32 column = 0; column < 0x18u; ++column) {
            const s32 value = static_cast<s32>(sext(load8(source), 8));
            ++source;
            ctx.gpr[2] = value < -99 ? 1u : 0u;
            ctx.fpr[0] = 0.0f;
            if (value >= -99) {
                ctx.fpr[12] = static_cast<float>(value);
                ctx.fpr[12] = ctx.fpr[12] * ctx.fpr[21];
                ctx.fpr[12] = ctx.fpr[12] * ctx.fpr[20];
                call_here(rt, ctx, 0x08B84954u);
            }
            put_float(rt, entry, ctx.fpr[0]);
            entry += 4u;
        }
    }
}
void func_0890F90C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); auto &F = ctx.fpr; G[3] = word(rt, G[6]); put(rt, frame.at(8u), G[18]); G[18] = G[5]; put(rt, frame.at(4u), G[17]); G[17] = G[4]; G[4] = G[6]; put(rt, frame.at(0u), G[16]); G[16] = G[6]; put_float(rt, frame.at(0x10u), F[20]); put(rt, frame.at(0xCu), G[31]); G[2] = word(rt, G[3] + 0x6Cu); F[20] = F[12]; call_here(rt, ctx, G[2]); G[4] = G[16]; int mode; if (G[2] == 0u) mode = 0; else { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x7Cu); call_here(rt, ctx, G[2]); if (G[2] != 0u) mode = 0; else { G[2] = load8(G[17]); if (G[2] != 0u) mode = 0; else { G[2] = load8(G[17] + 1u); mode = 1; } } } if (mode == 0) { F[2] = 0.0f; G[1] = 0x41200000u; F[1] = std::bit_cast<float>(G[1]); G[16] = G[17] + 0x18u; } else { G[1] = 0x3F000000u; F[1] = std::bit_cast<float>(G[1]); G[1] = 0x3F800000u; F[2] = std::bit_cast<float>(G[1]); G[16] = G[17] + 0x18u; if (G[2] == 0u) { G[1] = 0x3F800000u; F[1] = std::bit_cast<float>(G[1]); F[2] = 0.0f; } } put_float(rt, G[16] + 0xCu, F[1]); G[4] = G[18]; put_float(rt, G[16] + 4u, F[2]); put_float(rt, G[16] + 8u, F[1]); F[0] = float_at(rt, G[17] + 0x18u); F[12] = float_at(rt, G[17] + 4u); F[12] = F[0] * F[12]; F[12] = F[0] * F[12]; call_here(rt, ctx, 0x08AB87B4u); F[12] = F[20]; G[4] = G[17] + 8u; call_here(rt, ctx, 0x08AB8BDCu); F[12] = F[20]; G[4] = G[16]; G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); F[20] = float_at(rt, frame.at(0x10u)); } jump(ctx, 0x08AB8BDCu); } }
void func_0892A698(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x2Cu), G[19]); G[19] = frame.at(4u); put(rt, frame.at(0x28u), G[18]); G[18] = G[4]; G[4] = G[19]; put(rt, frame.at(0x24u), G[17]); G[17] = G[5]; put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x20u), G[16]); G[16] = word(rt, G[5]); call_here(rt, ctx, 0x0892A68Cu); G[4] = word(rt, G[18] + 4u); G[6] = word(rt, G[18]); G[2] = G[4] - G[6]; G[2] = sra(G[2], 4); G[3] = G[16] < G[2] ? 1u : 0u; G[5] = G[4]; if (G[3] != 0u) { G[5] = G[16] << 4; G[5] = G[6] + G[5]; G[6] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08BDFA4Cu); } else { G[6] = G[16] - G[2]; G[7] = G[19]; G[4] = G[18]; call_here(rt, ctx, 0x08BDFB84u); } G[4] = word(rt, frame.at(8u)); G[5] = word(rt, frame.at(0xCu)); G[6] = frame.at(0u); call_here(rt, ctx, 0x08BDD7D8u); G[4] = word(rt, frame.at(8u)); if (G[4] != 0u) call_here(rt, ctx, 0x08B35254u); G[2] = word(rt, G[17]); if (G[2] != 0u) { G[16] = 0u; G[3] = word(rt, G[17] + 4u); while (true) { G[2] = G[16] << 2; G[6] = word(rt, G[18]); G[2] += G[3]; G[5] = word(rt, G[2]); G[4] = G[16] << 4; G[4] = G[6] + G[4]; call_here(rt, ctx, 0x0892A58Cu); G[2] = word(rt, G[17]); G[16] += 1u; G[2] = G[16] < G[2] ? 1u : 0u; if (G[2] == 0u) break; G[3] = word(rt, G[17] + 4u); } } G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// 0x0894C07C (a0 = the table, a1 = a 16-bit level, a2 = a row; f0 = the float): a piecewise curve. The row's signed halfword at +0xD4 is a step (limit) and
// its byte at +0xD8 a mode. Below the step a mode 1 row answers level * (level * [row + 0xF4]); mode 0 answers [row + 0xE4] - ((level - limit) * ((level -
// limit) * [row + 0xF4])); mode 2 answers ([row + 0xE4] * level) / limit; any other mode 0.0. From the step to three steps the answer is [row + 0xE4] +
// (((level - limit) * ((level - limit) * [row + 0xF4])) * -0.25); beyond that it is 0.0.
void func_0894C07C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 level = sext(ctx.gpr[5], 16);
    const u32 index = ctx.gpr[6];
    const u32 limit = sext(load16(self + (index << 1u) + 0xD4u), 16);
    const float scaled = static_cast<float>(static_cast<s32>(level));
    const u32 row = self + (index << 2u);
    if (static_cast<s32>(level) < static_cast<s32>(limit)) {
        const u32 mode = load8(self + index + 0xD8u);
        if (mode == 1u) {
            ctx.fpr[0] = psp_mul(scaled, psp_mul(scaled, float_at(rt, row + 0xF4u)));
            return;
        }
        if (mode == 0u) {
            const float shifted = static_cast<float>(static_cast<s32>(level - limit));
            ctx.fpr[0] = float_at(rt, row + 0xE4u) - psp_mul(shifted, psp_mul(shifted, float_at(rt, row + 0xF4u)));
            return;
        }
        if (mode != 2u) {
            ctx.fpr[0] = 0.0f;
            return;
        }
        ctx.fpr[0] = psp_mul(float_at(rt, row + 0xE4u), scaled) / static_cast<float>(static_cast<s32>(limit));
        return;
    }
    if (static_cast<s32>(level) < static_cast<s32>(limit + (limit << 1u))) {
        const float shifted = static_cast<float>(static_cast<s32>(level - limit));
        ctx.fpr[0] = float_at(rt, row + 0xE4u) + psp_mul(psp_mul(shifted, psp_mul(shifted, float_at(rt, row + 0xF4u))), -0.25f);
        return;
    }
    ctx.fpr[0] = 0.0f;
}
// 0x0899865C (a0 = the object): chains to the base at 0x089946BC, installs the vtable 0x08CCBE20 at +0 and 0x08CCC078 at +0x38, sets the flag word
// at +0x12C (low three bits cleared, bits 3-4 = 2), the floats 0.3 and 10.0 at +0x124 and +0x128, clears +0x120 and +0x130..+0x154 and two 12-byte
// records at +0x158, copies the pair at 0x08C8C260 to +0x170 and +0x174, sets 1.0 at +0x178 and zero at +0x17C, calls 0x08A76AA0(+0x180, the
// pair's first word) and 0x089D8A54(+0x184), and clears +0x188.
void func_0899865C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0u}, {31u, 4u}});
    const u32 self = ctx.gpr[4];
    call_here(rt, ctx, 0x089946BCu);
    u32 flags = word(rt, self + 0x12Cu) & ~7u;
    put(rt, self, 0x08CCBE20u);
    flags = (flags & ~0x18u) | ((2u & 3u) << 3);
    put(rt, self + 0x38u, 0x08CCC078u);
    put_float(rt, self + 0x124u, std::bit_cast<float>(0x3E99999Au));
    put_float(rt, self + 0x128u, std::bit_cast<float>(0x41200000u));
    put(rt, self + 0x12Cu, flags);
    put(rt, self + 0x120u, 0u);
    for (u32 offset = 0x130u; offset <= 0x154u; offset += 4u) put(rt, self + offset, 0u);
    for (u32 i = 0; i < 2; ++i) {
        const u32 record = self + 0x158u + 0xCu * i;
        put(rt, record, 0u);
        put(rt, record + 4u, 0u);
        put(rt, record + 8u, 0u);
    }
    const u32 pair = 0x08C8C260u;
    const u32 first = word(rt, pair);
    const u32 second = word(rt, pair + 4u);
    put(rt, self + 0x174u, second);
    put(rt, self + 0x170u, first);
    put_float(rt, self + 0x178u, std::bit_cast<float>(0x3F800000u));
    put(rt, self + 0x17Cu, 0u);
    call_set(rt, ctx, 0x08A76AA0u, {self + 0x180u, first});
    call_set(rt, ctx, 0x089D8A54u, {self + 0x184u});
    put(rt, self + 0x188u, 0u);
}
// 0x08A4CFEC (a0 = the object, a1/a2/a3 = bytes passed on (a3 and t0 masked to 8 bits), f12 = a float): reads the float at +0x30; when it is not above zero
// the object's +0x28 is zeroed and 0x08A4CFCC(object, a1, a2, a3 & 0xFF, 1) runs first (the value at +0x28 read again afterwards), otherwise +0x30 is zeroed
// and the loaded value is the one kept. That value is stored at +0x34 and, by the object's low two bits at +0x58 (1: (+0x50 - +0x48 - the value) * 0.5,
// 2: +0x50 - +0x48 - the value, anything else: nothing), at +0x28. With t0's low byte clear 0x08A4CFCC(object, a1, a2, a3 & 0xFF, 0) runs too and the
// function ends in a jump to 0x08A4CF24(object) with f12 = the incoming float.
void func_08A4CFEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5], second = ctx.gpr[6];
    const u32 third = ctx.gpr[7] & 0xFFu, choose = ctx.gpr[8] & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {52u, 0x20u}, {31u, 0x14u}});
    ctx.gpr[16] = self;
    ctx.gpr[17] = choose;
    ctx.gpr[18] = first;
    ctx.gpr[19] = second;
    ctx.gpr[20] = third;
    ctx.fpr[20] = ctx.fpr[12];
    ctx.fpr[0] = 0.0f;
    float held = float_at(rt, self + 0x30u);
    put_float(rt, self + 0x28u, ctx.fpr[0]);
    if (held <= ctx.fpr[0]) {
        call_set(rt, ctx, 0x08A4CFCCu, {self, first, second, third, 1u});
        held = float_at(rt, self + 0x28u);
    } else {
        put_float(rt, self + 0x30u, ctx.fpr[0]);
    }
    const u32 kind = load8(self + 0x58u) & 3u;
    const float span = float_at(rt, self + 0x50u) - float_at(rt, self + 0x48u);
    put_float(rt, self + 0x34u, held);
    if (kind == 1u) put_float(rt, self + 0x28u, psp_mul(span - held, 0.5f));
    else if (kind == 2u) put_float(rt, self + 0x28u, span - held);
    ctx.gpr[2] = kind == 1u ? 1u : 2u;
    ctx.fpr[12] = ctx.fpr[20];
    if (choose == 0u) {
        call_set(rt, ctx, 0x08A4CFCCu, {self, first, second, third, 0u});
        ctx.fpr[12] = ctx.fpr[20];
    }
    tail_call(ctx, 0x08A4CF24u, {self});
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_274
} // namespace gt::game

#define HOT274(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_274::name, gt::ReturnKind::kind)
HOT274(0x08BE79E4u, func_08BE79E4, Word);
HOT274(0x08BE7AE0u, func_08BE7AE0, Word);
HOT274(0x08BE7BDCu, func_08BE7BDC, Word);
HOT274(0x0881CBE8u, func_0881CBE8, Word);
HOT274(0x0883F40Cu, func_0883F40C, Word);
HOT274(0x08872054u, func_08872054, Word);
HOT274(0x089106A4u, func_089106A4, Word);
// HOT274(0x0890F90Cu, func_0890F90C, Word);  // no comparable synthetic case yet
// HOT274(0x0892A698u, func_0892A698, Word);  // no comparable synthetic case yet
HOT274(0x0894C07Cu, func_0894C07C, Float);
HOT274(0x0899865Cu, func_0899865C, Word);
HOT274(0x08A4CFECu, func_08A4CFEC, Word);
