// Hot batch 268: fifty-eight-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (two jump-table dispatchers, static initialisers, a quaternion rotation, a logarithm kernel,
// grid spacing from byte counts, a heap compaction, list erases and block copies).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_268 {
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// 0x088A2934 (a0 = the object, a1 = the destination): calls 0x08B344E0 with the word at object+4 (+4 added). When the word at object+8 is not zero,
// copies a 0x34-byte block into the destination: three 16-byte groups from object+0x10 (object+0x44 when the byte at object+0x78 is not zero), then the
// word at the group end (object+0x40, or +0x74) — and the result is 1. Then calls 0x08B3457C with the word at object+4 (+4) and returns the result (0 or 1).
void func_088A2934(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(8u), G[18]); G[18] = G[5]; put(rt, frame.at(4u), G[17]); G[17] = 0u; put(rt, frame.at(0u), G[16]); G[16] = G[4]; put(rt, frame.at(0xCu), G[31]); G[4] = word(rt, G[4] + 4u); G[4] += 4u; call_here(rt, ctx, 0x08B344E0u); G[2] = word(rt, G[16] + 8u); if (G[2] != 0u) { G[2] = load8(G[16] + 0x78u); G[7] = G[18]; if (G[2] == 0u) { G[6] = G[16] + 0x10u; G[8] = G[16] + 0x40u; } else { G[6] = G[16] + 0x44u; G[8] = G[16] + 0x74u; } do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[8]); G[2] = word(rt, G[6]); G[17] = 1u; put(rt, G[7], G[2]); } G[4] = word(rt, G[16] + 4u); G[4] += 4u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x088C35F0 (a0 = low word, a1 = high word of an argument): adds 1 to the 64-bit counter at 0x08D75F48 (low word) / 0x08D75F4C (high word) and
// stores the float 0x3F0E38E4 at 0x08CE304C. The answer is the carry, unless the new counter is (1, 0) — then, when the byte at 0x08D75F50 is 0 and
// 0x08B6441C on 0x08D75F50 returns non-zero, it fills the record at 0x08D75F5C, calls 0x08B64494 on 0x08D75F50 and tail-calls 0x08B77B1C with
// a0 = 0x088C3548. The argument (1, 0xFFFF) is needed; otherwise the answer is 1 (low word not 1) or 0xFFFF (high word not 0xFFFF).
void func_088C35F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 arg_low = ctx.gpr[4];
    const u32 arg_high = ctx.gpr[5];
    u32 result = 1u;
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        if (arg_low != 1u) {
            result = 1u;
        } else if (arg_high != 0xFFFFu) {
            result = 0xFFFFu;
        } else {
            const u32 old_low = word(rt, 0x08D75F48u);
            const u32 old_high = word(rt, 0x08D75F4Cu);
            const u32 next_low = old_low + 1u;
            const u32 carry = next_low < old_low ? 1u : 0u;
            const u32 next_high = old_high + carry;
            ctx.gpr[1] = 0x3F0E38E4u;
            ctx.fpr[0] = std::bit_cast<float>(ctx.gpr[1]);
            put_float(rt, 0x08CE304Cu, ctx.fpr[0]);
            put(rt, 0x08D75F48u, next_low);
            put(rt, 0x08D75F4Cu, next_high);
            result = carry;
            if (next_low == arg_low && next_high == 0u) {
                result = signed_byte(rt, 0x08D75F50u);
                if (result == 0u) {
                    ctx.gpr[4] = 0x08D75F50u;
                    call_here(rt, ctx, 0x08B6441Cu);
                    result = ctx.gpr[2];
                    if (result != 0u) {
                        const u32 record = 0x08D75F5Cu;
                        put(rt, record + 0x18u, 0x1001u);
                        put(rt, record + 0xCu, 0x08D75F68u);
                        put(rt, record + 0x10u, 0u);
                        put(rt, record + 0x4u, 0u);
                        put(rt, record + 0x8u, 0u);
                        put(rt, record + 0x14u, 0x08D75F68u);
                        put(rt, record + 0x1Cu, 0u);
                        put(rt, record + 0x20u, 0u);
                        put(rt, record + 0x24u, 0u);
                        put(rt, record, 0u);
                        ctx.gpr[4] = 0x08D75F50u;
                        call_here(rt, ctx, 0x08B64494u);
                        ctx.gpr[4] = 0x088C3548u;
                        ctx.gpr[5] = record;
                        ctx.gpr[6] = 0x08D70000u;
                        ctx.gpr[7] = next_high;
                        tail = true;
                    }
                }
            }
        }
    }
    if (tail) jump(ctx, 0x08B77B1Cu);
    else ctx.gpr[2] = result;
}
// 0x089161F0 (a0 = low word, a1 = high word of an argument): when a0 = 1 and a1 = 0xFFFF it clears the record at 0x08CF205C (counter -1 at +0xC,
// 0 elsewhere), calls 0x08B28DCC with a0 = 0x08CF2094 and then sets the record's float at +0x34 to 1.0, zeroes its words at +0x1C..+0x30 and the four
// bytes 0x08CF2064..0x08CF2067, and answers 0x08CF205C. When a0 = 0 and a1 = 0xFFFF it tail-calls 0x08B28DC4 with a0 = 0x08CF2094 (answer 0xFFFF).
// Otherwise the answer is 1 (a0 neither 0 nor 1) or 0xFFFF (a0 = 0 or 1 with a1 other than 0xFFFF).
void func_089161F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { bool tail = false; { GuestFrame frame(ctx, 0x10u); auto &F = ctx.fpr; G[2] = 1u; put(rt, frame.at(4u), G[31]); put(rt, frame.at(0u), G[16]); if (G[4] == G[2]) { G[2] = 0xFFFFu; if (G[5] == G[2]) { G[16] = 0x08CF0000u; G[3] = 0x08CF205Cu; G[2] = 0xFFFFFFFFu; G[4] = 0x08CF0000u; put(rt, G[3] + 0xCu, G[2]); G[4] = 0x08CF2094u; put(rt, G[3] + 0x18u, 0u); put(rt, G[3] + 4u, 0u); put(rt, G[3] + 0x10u, 0u); put(rt, G[3] + 0x14u, 0u); put(rt, 0x08CF205Cu, 0u); call_here(rt, ctx, 0x08B28DCCu); G[3] = 0xFFFFFFFFu; G[2] = 0xFFFFFFFEu; G[2] = 0x08CF205Cu; G[1] = 0x3F800000u; F[0] = std::bit_cast<float>(G[1]); put_float(rt, G[2] + 0x34u, F[0]); G[3] = 0x08CF2064u; G[4] = 0x08CF2068u; for (std::uint32_t off = 0x1Cu; off <= 0x30u; off += 4u) put(rt, G[2] + off, 0u); for (; G[3] != G[4]; G[3] += 1u) store8(G[3], 0u); } } else { G[2] = 0xFFFFu; if (G[4] == 0u && G[5] == G[2]) { G[4] = 0x08CF2094u; tail = true; } } G[16] = word(rt, frame.at(0u)); } if (tail) jump(ctx, 0x08B28DC4u); } }
// 0x089664D4 (a0 = the object, a1 = a selector; tail call): the five-entry jump table at 0x08C8B604 selects a default-value trampoline, in index
// order: 0 goes to 0x08966480 with 0; 1, 2 and 3 call 0x08966480(object, 1) first and then tail-call 0x089661B8 with f12 = 0.5, 0.0 and 1.0;
// 4 goes to 0x089662F8 with 1; any other selector returns.
void func_089664D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], selector = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    ctx.gpr[16] = object;
    switch (selector) {
    case 0x0u:
        tail_call(ctx, 0x08966480u, {object, 0x0u});
        return;
    case 0x1u:
        call_set(rt, ctx, 0x08966480u, {object, 0x1u});
        ctx.fpr[12] = std::bit_cast<float>(0x3F000000u);
        tail_call(ctx, 0x089661B8u, {object, 0x1u});
        return;
    case 0x2u:
        call_set(rt, ctx, 0x08966480u, {object, 0x1u});
        ctx.fpr[12] = 0.0f;
        tail_call(ctx, 0x089661B8u, {object, 0x1u});
        return;
    case 0x3u:
        call_set(rt, ctx, 0x08966480u, {object, 0x1u});
        ctx.fpr[12] = std::bit_cast<float>(0x3F800000u);
        tail_call(ctx, 0x089661B8u, {object, 0x1u});
        return;
    case 0x4u:
        tail_call(ctx, 0x089662F8u, {object, 0x1u});
        return;
    default:
        // the asm's selector test leaves 0 in v0
        ctx.gpr[2] = 0u;
        return;
    }
}
// 0x08966610 (a0 = the object, a1 = a selector; tail call): the five-entry jump table at 0x08C8B618 selects a default-value trampoline, in index
// order: 0 goes to 0x089665BC with 0; 1, 2 and 3 call 0x089665BC(object, 1) first and then tail-call 0x08966204 with f12 = 0.5, 0.0 and 1.0;
// 4 goes to 0x089663BC with 1; any other selector returns.
void func_08966610(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], selector = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    ctx.gpr[16] = object;
    switch (selector) {
    case 0x0u:
        tail_call(ctx, 0x089665BCu, {object, 0x0u});
        return;
    case 0x1u:
        call_set(rt, ctx, 0x089665BCu, {object, 0x1u});
        ctx.fpr[12] = std::bit_cast<float>(0x3F000000u);
        tail_call(ctx, 0x08966204u, {object, 0x1u});
        return;
    case 0x2u:
        call_set(rt, ctx, 0x089665BCu, {object, 0x1u});
        ctx.fpr[12] = 0.0f;
        tail_call(ctx, 0x08966204u, {object, 0x1u});
        return;
    case 0x3u:
        call_set(rt, ctx, 0x089665BCu, {object, 0x1u});
        ctx.fpr[12] = std::bit_cast<float>(0x3F800000u);
        tail_call(ctx, 0x08966204u, {object, 0x1u});
        return;
    case 0x4u:
        tail_call(ctx, 0x089663BCu, {object, 0x1u});
        return;
    default:
        // the asm's selector test leaves 0 in v0
        ctx.gpr[2] = 0u;
        return;
    }
}
// 0x089E0188 (a0 = the object; tail-calls 0x089E00E4): two (count, index) byte pairs: count at +0x208 with index at +0x20A, and count2 at +0x209 with
// index2 at +0x20B. An index above count - 1 (signed) is lowered to count - 1 and stored back. Then eight floats at +0x1E8..+0x1FC: 1.0 / count times the
// index and the index + 1, and 1.0 / count2 times index2 and index2 + 1, in the asm's order; the tail call gets the registers as the asm leaves them.
void func_089E0188(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 count = load8(object + 0x208u);
    u32 index = load8(object + 0x20Au);
    const float inverse_count = 1.0f / static_cast<float>(count);
    const s32 lowered = static_cast<s32>(count) - 1;
    if (lowered < static_cast<s32>(index)) {
        store8(object + 0x20Au, static_cast<u32>(lowered));
        index = static_cast<u32>(lowered);
    }
    index &= 0xFFu;
    const u32 count2 = load8(object + 0x209u);
    const float inverse_count2 = 1.0f / static_cast<float>(count2);
    u32 index2 = load8(object + 0x20Bu);
    const s32 lowered2 = static_cast<s32>(count2) - 1;
    if (lowered2 < static_cast<s32>(index2 & 0xFFu)) {
        store8(object + 0x20Bu, static_cast<u32>(lowered2));
        index2 = static_cast<u32>(lowered2);
    }
    index2 &= 0xFFu;
    const float index_f = static_cast<float>(index);
    const float index_next = static_cast<float>(index + 1u);
    const float index2_f = static_cast<float>(index2);
    const float index2_next = static_cast<float>(index2 + 1u);
    const float scaled = inverse_count * index_f;
    const float scaled_next = inverse_count * index_next;
    const float second = inverse_count2 * index2_f;
    const float second_next = inverse_count2 * index2_next;
    put_float(rt, object + 0x1E8u, scaled);
    put_float(rt, object + 0x1F0u, scaled_next);
    put_float(rt, object + 0x1F8u, scaled_next);
    put_float(rt, object + 0x200u, scaled);
    put_float(rt, object + 0x1ECu, second);
    put_float(rt, object + 0x1F4u, second);
    put_float(rt, object + 0x204u, second_next);
    put_float(rt, object + 0x1FCu, second_next);
    ctx.gpr[2] = index2 + 1u;
    ctx.gpr[3] = static_cast<u32>(lowered2);
    ctx.gpr[5] = index + 1u;
    ctx.gpr[7] = object;
    ctx.gpr[8] = index2;
    ctx.fpr[0] = scaled_next;
    ctx.fpr[1] = second_next;
    ctx.fpr[2] = scaled;
    ctx.fpr[3] = second;
    ctx.fpr[5] = inverse_count2;
    ctx.fpr[12] = inverse_count;
    jump(ctx, 0x089E00E4u);
}
// 0x089F3B58 (a0 = the object): calls 0x089E20D0 on it; sets the word at +0 to 0x08CC8288 and at +0x38 to 0x08CC84C4; fills the eight words at
// +0x22C..+0x248 with 0x08D74FDC; calls 0x089E4C14(object + off, 0x08CF6ED8) for off = 0x24C..0x268 (step 4); then +0x26C and +0x270 get 16.0f
// and +0x274 gets 0. Answers the last callee's result.
void func_089F3B58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    ctx.gpr[16] = object;
    ctx.gpr[17] = 0x08CF0000u;
    call_here(rt, ctx, 0x089E20D0u);
    put(rt, object, 0x08CC8288u);
    put(rt, object + 0x38u, 0x08CC84C4u);
    for (u32 off = 0x22Cu; off <= 0x248u; off += 4u) put(rt, object + off, 0x08D74FDCu);
    for (u32 off = 0x24Cu; off <= 0x268u; off += 4u) {
        ctx.gpr[4] = object + off;
        ctx.gpr[5] = 0x08CF6ED8u;
        call_here(rt, ctx, 0x089E4C14u);
    }
    ctx.gpr[1] = 0x41800000u;
    ctx.fpr[0] = std::bit_cast<float>(ctx.gpr[1]);
    put_float(rt, object + 0x270u, ctx.fpr[0]);
    put(rt, object + 0x274u, 0u);
    put_float(rt, object + 0x26Cu, ctx.fpr[0]);
}
// 0x089FB25C (a0 = the object, a1 = a value): stores the value at +0xC. A value >= 0: calls 0x089F9CA8(value) (found); when found is not the object,
// calls 0x08C0E654(object, found); with the list (begin = word +0, end = word +4) holding exactly one 0x20-byte entry it calls 0x08A0B050(begin, +0xC),
// stores -1 at +0xC and answers -1; otherwise it answers 1. A value < 0: fills four floats of 1.0 and the int -1 at the bottom of a 0x30 frame, then
// calls 0x08C0DBBC(object, begin + 0x20, end, frame) — or, when the count (end - begin) >> 5 is below 2 unsigned, 0x08C0E3B8(object, end, 1 - count, frame) —
// and ends with the 0x08A0B050(begin, +0xC) call, answering its result.
void func_089FB25C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); auto &F = ctx.fpr; put(rt, frame.at(0x20u), G[16]); G[1] = 0x3F800000u; F[0] = std::bit_cast<float>(G[1]); G[16] = G[4]; put(rt, frame.at(0x24u), G[31]); put(rt, G[4] + 0xCu, G[5]); if (static_cast<std::int32_t>(G[5]) >= 0) { G[4] = G[5]; call_here(rt, ctx, 0x089F9CA8u); G[5] = G[2]; G[4] = G[16]; if (G[16] != G[2]) call_here(rt, ctx, 0x08C0E654u); G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = G[2]; G[3] -= G[2]; G[3] = sra(G[3], 5); G[2] = 1u; if (G[3] == G[2]) { G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, 0x08A0B050u); G[2] = 0xFFFFFFFFu; put(rt, G[16] + 0xCu, G[2]); } } else { G[8] = word(rt, G[4] + 4u); G[5] = word(rt, G[4]); G[7] = frame.at(0u); G[6] = G[8]; G[2] = G[8] - G[5]; G[9] = sra(G[2], 5); G[3] = G[9] < 2u ? 1u : 0u; G[2] = 0xFFFFFFFFu; G[5] += 0x20u; put_float(rt, frame.at(0u), F[0]); put(rt, frame.at(0x10u), G[2]); put_float(rt, frame.at(0xCu), F[0]); put_float(rt, frame.at(8u), F[0]); put_float(rt, frame.at(4u), F[0]); if (G[3] == 0u) call_here(rt, ctx, 0x08C0DBBCu); else { G[6] = 1u; G[6] -= G[9]; G[5] = G[8]; call_here(rt, ctx, 0x08C0E3B8u); } G[5] = word(rt, G[16] + 0xCu); G[4] = word(rt, G[16]); call_here(rt, ctx, 0x08A0B050u); } G[16] = word(rt, frame.at(0x20u)); } } }
void func_08A1EC18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[22]); G[22] = G[9]; put(rt, frame.at(0x14u), G[21]); G[21] = G[6]; put(rt, frame.at(0x10u), G[20]); G[20] = G[8]; put(rt, frame.at(0xCu), G[19]); G[19] = G[4]; put(rt, frame.at(8u), G[18]); G[18] = G[7]; put(rt, frame.at(4u), G[17]); G[17] = G[5]; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0u), G[16]); put(rt, G[6], 0u); put(rt, G[7], 0u); put(rt, G[8], 0u); put(rt, G[9], 0u); call_here(rt, ctx, 0x08AF6CE8u); G[3] = 0u; if (G[2] != 0u) { G[2] = word(rt, G[19] + 0x20u); G[16] = 0u; G[3] = G[17] - G[2]; if (G[2] != 0u) G[16] = G[3]; G[17] -= G[16]; G[4] = G[17]; put(rt, G[18], G[17]); call_here(rt, ctx, 0x08B2B5E0u); G[4] = G[2]; put(rt, G[21], G[2]); G[5] = G[19]; G[6] = word(rt, G[18]); call_here(rt, ctx, 0x08B79A88u); G[4] = G[16]; G[3] = 1u; if (G[16] != 0u) { call_here(rt, ctx, 0x08B59AC8u); put(rt, G[20], G[2]); G[5] = G[19] + G[17]; G[6] = G[16]; put(rt, G[22], G[16]); G[4] = word(rt, G[20]); call_here(rt, ctx, 0x08B79A88u); G[3] = 1u; } } G[2] = G[3]; G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08A4D420 (a0 = the object): resets its default fields: ints -1 at +0x3C and 0xFF000000 at +0x40 and +0x44; floats 1.0 at +0x20, +0x24, +0x7C and
// +0x80; 640.0 at +0x8, +0x18, +0x50; 480.0 at +0xC, +0x1C, +0x54; zero at the other float and word slots listed in the asm; and the flag word at
// +0x58 (its byte 0 cleared, bits 8-9 and 13 and 15 cleared, 0x1C00 set), which it answers.
void func_08A4D420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const float zero = 0.0f;
    const float one = 1.0f;
    const float width = 640.0f;
    const float height = 480.0f;
    put(rt, object + 0x3Cu, 0xFFFFFFFFu);
    put(rt, object + 0x44u, 0xFF000000u);
    put_float(rt, object + 0x80u, one);
    put_float(rt, object + 0x0u, zero);
    put_float(rt, object + 0x4u, zero);
    put_float(rt, object + 0x8u, width);
    put_float(rt, object + 0xCu, height);
    put_float(rt, object + 0x10u, zero);
    put_float(rt, object + 0x14u, zero);
    put_float(rt, object + 0x18u, width);
    put_float(rt, object + 0x1Cu, height);
    put_float(rt, object + 0x20u, one);
    put_float(rt, object + 0x24u, one);
    for (u32 off = 0x28u; off <= 0x38u; off += 4u) put_float(rt, object + off, zero);
    put(rt, object + 0x40u, 0xFF000000u);
    for (u32 off = 0x5Cu; off <= 0x68u; off += 4u) put_float(rt, object + off, zero);
    for (u32 off = 0x6Cu; off <= 0x78u; off += 4u) put(rt, object + off, 0u);
    put_float(rt, object + 0x7Cu, one);
    for (u32 off = 0x84u; off <= 0x90u; off += 4u) put(rt, object + off, 0u);
    store16(object + 0x94u, 0u);
    put(rt, object + 0x98u, 0u);
    store8(object + 0x58u, 0u);
    u32 flags = word(rt, object + 0x58u);
    flags &= ~(0x3u << 8u);
    flags |= 0x1C00u;
    flags &= ~(1u << 13u);
    flags &= ~(1u << 15u);
    put(rt, object + 0x58u, flags);
    put_float(rt, object + 0x50u, width);
    put_float(rt, object + 0x4Cu, zero);
    put_float(rt, object + 0x54u, height);
    put(rt, object + 0x9Cu, 0u);
    put_float(rt, object + 0xA0u, zero);
    put(rt, object + 0xA4u, 0u);
    put_float(rt, object + 0x48u, zero);
    ctx.fpr[0] = one;
    ctx.fpr[1] = width;
    ctx.fpr[2] = height;
    ctx.fpr[3] = zero;
    ctx.gpr[3] = 0xFF000000u;
    ctx.gpr[2] = flags;
}
// func_08A4D420 with other constants:
void func_08A4DBA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const float zero = 0.0f;
    const float one = 1.0f;
    const float width = 640.0f;
    const float height = 480.0f;
    put(rt, object + 0x3Cu, 0xFFFFFFFFu);
    put(rt, object + 0x44u, 0xFF000000u);
    put_float(rt, object + 0x80u, one);
    put_float(rt, object + 0x0u, zero);
    put_float(rt, object + 0x4u, zero);
    put_float(rt, object + 0x8u, width);
    put_float(rt, object + 0xCu, height);
    put_float(rt, object + 0x10u, zero);
    put_float(rt, object + 0x14u, zero);
    put_float(rt, object + 0x18u, width);
    put_float(rt, object + 0x1Cu, height);
    put_float(rt, object + 0x20u, one);
    put_float(rt, object + 0x24u, one);
    for (u32 off = 0x28u; off <= 0x38u; off += 4u) put_float(rt, object + off, zero);
    put(rt, object + 0x40u, 0xFF000000u);
    for (u32 off = 0x5Cu; off <= 0x68u; off += 4u) put_float(rt, object + off, zero);
    for (u32 off = 0x6Cu; off <= 0x78u; off += 4u) put(rt, object + off, 0u);
    put_float(rt, object + 0x7Cu, one);
    for (u32 off = 0x84u; off <= 0x90u; off += 4u) put(rt, object + off, 0u);
    store16(object + 0x94u, 0u);
    put(rt, object + 0x98u, 0u);
    store8(object + 0x58u, 0u);
    u32 flags = word(rt, object + 0x58u);
    flags &= ~(0x3u << 8u);
    flags |= 0x1C00u;
    flags &= ~(1u << 13u);
    flags &= ~(1u << 15u);
    put(rt, object + 0x58u, flags);
    put_float(rt, object + 0x50u, width);
    put_float(rt, object + 0x4Cu, zero);
    put_float(rt, object + 0x54u, height);
    put(rt, object + 0x9Cu, 0u);
    put_float(rt, object + 0xA0u, zero);
    put(rt, object + 0xA4u, 0u);
    put_float(rt, object + 0x48u, zero);
    ctx.fpr[0] = one;
    ctx.fpr[1] = width;
    ctx.fpr[2] = height;
    ctx.fpr[3] = zero;
    ctx.gpr[3] = 0xFF000000u;
    ctx.gpr[2] = flags;
}
void func_08AC79B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); G[2] = 0x08D00000u; put(rt, frame.at(0x24u), G[21]); G[21] = G[5]; put(rt, frame.at(0x20u), G[20]); G[20] = G[4]; put(rt, frame.at(0x1Cu), G[19]); G[19] = 6u; put(rt, frame.at(0x18u), G[18]); G[18] = 0u; put(rt, frame.at(0x14u), G[17]); G[17] = 0x08CFFD90u; put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x10u), G[16]); G[16] = word(rt, G[17] + 8u); bool found = false; while (true) { G[18] += 1u; G[4] = G[16]; call_here(rt, ctx, 0x08B34888u); G[2] = load8(G[17] + 0xDu); G[4] = G[16]; if (G[2] == 0u) { found = true; break; } G[17] += 0x1Cu; call_here(rt, ctx, 0x08B34B24u); if (G[18] == G[19]) break; G[16] = word(rt, G[17] + 8u); } if (found) { G[2] = 1u; store8(G[17] + 0xDu, G[2]); G[3] = word(rt, G[20] + 4u); G[2] = word(rt, G[20]); G[4] = word(rt, G[17] + 4u); put(rt, G[17] + 0x14u, G[3]); put(rt, G[17] + 0x10u, G[2]); put(rt, G[17] + 0x18u, G[21]); call_here(rt, ctx, 0x08B28C74u); G[4] = G[16]; G[16] = word(rt, G[17]); call_here(rt, ctx, 0x08B34B24u); G[2] = G[16]; } else { G[2] = 0x3000u; G[4] = G[20]; G[6] = G[21]; G[5] = frame.at(0u); G[7] = 0u; put(rt, frame.at(4u), G[2]); put(rt, frame.at(0u), 0u); call_here(rt, ctx, 0x08B1B92Cu); G[16] = G[2]; } G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08AE740C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(4u), G[17]); G[17] = G[4]; G[4] += 0x14u; put(rt, frame.at(8u), G[18]); G[18] = 0u; put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08AE6E4Cu); G[3] = load8(G[17] + 0x36u); G[2] = sext(G[3], 8); if (static_cast<std::int32_t>(G[2]) > 0) { G[16] = G[17] + 0x30u; do { G[2] = sext(load16(G[16] + 8u), 16); G[5] = 3u; G[6] = 0u; G[7] = 0u; G[18] += 1u; G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08AEF874u); G[4] = sext(load16(G[16] + 8u), 16); call_here(rt, ctx, 0x08AEF1A8u); G[3] = load8(G[17] + 0x36u); } G[2] = sext(G[3], 8); G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[16] += 2u; } while (G[2] != 0u); } G[4] = sext(load16(G[17] + 0x34u), 16); if (static_cast<std::int32_t>(G[4]) >= 0) call_here(rt, ctx, 0x08ADC230u); G[4] = word(rt, G[17]); G[5] = 0x08D40000u; put(rt, G[17] + 0xCu, 0u); G[6] = 0x08D409A4u; if (G[4] != G[17]) { G[2] = word(rt, G[17] + 4u); put(rt, G[4] + 4u, G[2]); G[3] = word(rt, G[17] + 4u); put(rt, G[17] + 4u, G[17]); put(rt, G[3], G[4]); put(rt, G[17], G[17]); } G[3] = word(rt, 0x08D409A4u); put(rt, G[17] + 4u, G[6]); put(rt, G[3] + 4u, G[17]); G[2] = word(rt, G[17] + 4u); put(rt, G[17], G[3]); put(rt, G[2], G[17]); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
void func_08B0EA60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x150u); put(rt, frame.at(0x148u), G[18]); G[18] = frame.at(0x40u); put(rt, frame.at(0x140u), G[16]); G[16] = G[4]; G[4] = frame.at(0u); put(rt, frame.at(0x14Cu), G[31]); put(rt, frame.at(0x144u), G[17]); call_here(rt, ctx, 0x08B0CE58u); G[4] = G[18]; call_here(rt, ctx, 0x08B0E0CCu); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x08B0EA48u); G[16] = G[2]; if (G[2] != 0u) { G[2] = 0xDu; put(rt, G[16] + 0x7Cu, G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08B0DE3Cu); G[6] = G[16] + 0xA8u; G[7] = frame.at(0u); G[8] = G[16] + 0xD8u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[8]); G[2] = word(rt, G[6] + 8u); G[3] = word(rt, G[6]); G[5] = word(rt, G[6] + 4u); G[4] = G[16]; put(rt, G[7] + 8u, G[2]); put(rt, G[7], G[3]); put(rt, G[7] + 4u, G[5]); call_here(rt, ctx, 0x08B0EA58u); } G[2] = word(rt, frame.at(0u)); G[16] = 0u; G[17] = 0u; if (G[2] == 0u) { G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } G[4] = G[18]; call_here(rt, ctx, 0x08B0DDF0u); G[2] = G[16]; G[3] = G[17]; G[18] = word(rt, frame.at(0x148u)); G[17] = word(rt, frame.at(0x144u)); G[16] = word(rt, frame.at(0x140u)); } } }
void func_08B2BB74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0xCu), G[19]); G[19] = G[4]; put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); put(rt, frame.at(0x14u), G[31]); G[18] = 0u; call_here(rt, ctx, 0x08B2BB10u); G[2] = word(rt, G[19] + 0x48u); G[17] = word(rt, G[19] + 0x44u); G[16] = word(rt, G[19] + 0x2Cu); G[2] = G[2] << 3; G[20] = G[17] + G[2]; put(rt, G[19] + 0x38u, 0u); G[3] = word(rt, G[17] + 4u); while (true) { if (G[3] != 0u) { G[4] = word(rt, G[3]); if (G[16] != G[3]) { G[2] = G[3] - G[16]; G[7] = G[2] - 4u; G[2] = G[4] & 1u; G[6] = G[4] + 4u; G[5] = G[3]; G[4] = G[16]; if (G[2] != 0u) { put(rt, G[16], G[7]); put(rt, G[16] + 4u, 0u); if (G[18] == 0u) put(rt, G[19] + 0x38u, G[16]); else put(rt, G[18] + 4u, G[16]); G[18] = G[16]; G[16] = G[3]; } else { call_here(rt, ctx, 0x08B79BACu); put(rt, G[17] + 4u, G[16]); } } G[2] = word(rt, G[16]); G[3] = G[16] + 4u; G[2] &= ~3u; G[16] = G[3] + G[2]; } G[17] += 8u; if (G[20] == G[17]) break; G[3] = word(rt, G[17] + 4u); } put(rt, G[19] + 0x3Cu, G[16]); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
void func_08B4B86C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; F[4] = float_at(rt, G[4] + 4u); F[5] = float_at(rt, G[4]); F[11] = float_at(rt, G[4] + 8u); F[15] = F[4] * F[4]; F[12] = float_at(rt, G[4] + 0xCu); G[1] = 0x3F000000u; F[10] = std::bit_cast<float>(G[1]); F[1] = F[5] * F[4]; F[13] = F[11] * F[12]; F[6] = F[11] * F[11]; F[0] = F[10] - F[15]; F[14] = F[4] * F[12]; F[2] = F[5] * F[11]; F[3] = F[1] - F[13]; F[0] = F[0] - F[6]; F[8] = float_at(rt, G[6]); F[9] = float_at(rt, G[6] + 4u); F[7] = F[2] + F[14]; F[0] = F[0] * F[8]; F[3] = F[3] * F[9]; F[8] = float_at(rt, G[6] + 8u); F[9] = F[5] * F[5]; F[6] = F[10] - F[6]; F[0] = F[0] + F[3]; F[7] = F[7] * F[8]; F[4] = F[4] * F[11]; F[5] = F[5] * F[12]; F[1] = F[1] + F[13]; F[0] = F[0] + F[7]; F[6] = F[6] - F[9]; F[3] = F[4] - F[5]; F[5] = F[5] + F[4]; F[0] = F[0] + F[0]; F[2] = F[2] - F[14]; F[10] = F[10] - F[9]; put_float(rt, G[5], F[0]); F[10] = F[10] - F[15]; F[0] = float_at(rt, G[6]); F[4] = float_at(rt, G[6] + 4u); F[7] = float_at(rt, G[6] + 8u); F[1] = F[1] * F[0]; F[6] = F[6] * F[4]; F[3] = F[3] * F[7]; F[1] = F[1] + F[6]; F[1] = F[1] + F[3]; F[1] = F[1] + F[1]; put_float(rt, G[5] + 4u, F[1]); F[0] = float_at(rt, G[6]); F[1] = float_at(rt, G[6] + 4u); F[3] = float_at(rt, G[6] + 8u); F[2] = F[2] * F[0]; F[5] = F[5] * F[1]; F[10] = F[10] * F[3]; F[2] = F[2] + F[5]; F[2] = F[2] + F[10]; F[2] = F[2] + F[2]; put_float(rt, G[5] + 8u, F[2]); } }
// 0x08B6EE80 (a0 and a1 = two values; v0 / v1 = the last call's): 0x08B71CE0(a1) makes a pair, 0x08B71394(pair, word 0x08CB6900, word
// 0x08CB6904) scales it, 0x08B71CE0(a0) makes the second pair and 0x08B71328 compares pairs: (scaled, second) when a0 is not negative,
// else (second, the constants) and then (scaled, that result).
void func_08B6EE80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x18u}, {21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}});
    ctx.gpr[16] = self;
    call_set(rt, ctx, 0x08B71CE0u, {argument});
    const u32 first_low = ctx.gpr[2];
    const u32 first_high = ctx.gpr[3];
    const u32 scale_low = word(rt, 0x08CB6900u);
    const u32 scale_high = word(rt, 0x08CB6904u);
    ctx.gpr[18] = scale_low;
    ctx.gpr[19] = scale_high;
    call_set(rt, ctx, 0x08B71394u, {first_low, first_high, scale_low, scale_high});
    const u32 scaled_low = ctx.gpr[2];
    const u32 scaled_high = ctx.gpr[3];
    ctx.gpr[20] = scaled_low;
    ctx.gpr[21] = scaled_high;
    call_set(rt, ctx, 0x08B71CE0u, {self});
    const u32 second_low = ctx.gpr[2];
    const u32 second_high = ctx.gpr[3];
    if (static_cast<s32>(self) >= 0) {
        call_set(rt, ctx, 0x08B71328u, {scaled_low, scaled_high, second_low, second_high});
    } else {
        call_set(rt, ctx, 0x08B71328u, {second_low, second_high, scale_low, scale_high});
        const u32 compared_low = ctx.gpr[2];
        const u32 compared_high = ctx.gpr[3];
        call_set(rt, ctx, 0x08B71328u, {scaled_low, scaled_high, compared_low, compared_high});
    }
}
void func_08B846C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 bits = std::bit_cast<u32>(ctx.fpr[12]);
    const u32 fraction = bits & ~(((1u << 9u) - 1u) << 23u);
    const u32 biased = fraction + 0xFF800000u;
    const u32 magnitude = ins(bits, 0u, 31u);
    if (static_cast<s32>(bits) <= 0) {
        ctx.fpr[0] = std::bit_cast<float>(magnitude != 0u ? (0xFF800000u | 0xFFFFu) : 0xFF800000u);
        return;
    }
    u32 low = biased;
    u32 exponent_word = bits;
    u32 high = fraction;
    if (!(static_cast<s32>((0x00350000u | 0x4F3u)) < static_cast<s32>(fraction))) {
        low = fraction;
        exponent_word = bits + 0xFF800000u;
        high = biased;
    }
    const u32 upper = high + 0x01800000u;
    const float numerator = static_cast<float>(static_cast<std::int32_t>(low));
    const float denominator = static_cast<float>(static_cast<std::int32_t>(upper));
    const s32 step = static_cast<s32>(exponent_word) >> 23;
    const float ratio = numerator / denominator;
    const u32 product = static_cast<u32>(static_cast<std::int64_t>(step) * static_cast<std::int64_t>(static_cast<std::int32_t>((0x00B10000u | 0x7218u))));
    const float coefficient = static_cast<float>(static_cast<std::int32_t>(product + (0xA8A90000u | 0xD830u)));
    const float square = psp_mul(ratio, ratio);
    const float scaled = psp_mul(coefficient, float_at(rt, 0x08CB6210u));
    const float cubic = psp_mul(psp_mul(psp_mul(square, float_at(rt, 0x08CB6214u)) + float_at(rt, 0x08CB6218u), square) + float_at(rt, 0x08CB621Cu), ratio);
    ctx.fpr[0] = scaled + cubic;
}
// 0x08B846C0 (f12 = a float; f0 = the answer): a float bit trick. With f12's bits not above zero as a signed word the answer is bit 31 ? 0xFF80FFFF : 0xFF800000
// as a float. Otherwise the fraction bits (23-31 cleared) with the 0xFF800000 bias added and 0x01800000 more are two integers whose ratio is the fraction, scaled by
// 2^(bits >> 23) times 0x00B17218 as a 32-bit product plus 0xA8A9D830 (another bit trick, read as a float's integer). The ratio squared feeds the cubic
// (((r2 * 0x08CB6214) + 0x08CB6218) * r2 + 0x08CB621C) * ratio, added to the coefficient times 0x08CB6210 — unless the fraction bits are above 0x003504F3, in
// which case the exponent word and the scale swap as the original does.
void func_08C286C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[20]); G[20] = G[6]; put(rt, frame.at(0xCu), G[19]); G[19] = G[4]; put(rt, frame.at(0u), G[16]); put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); G[2] = word(rt, G[4] + 0xCu); G[16] = G[5]; bool loop = false; if (G[2] == G[5]) { G[21] = G[4] + 4u; G[18] = G[5]; if (G[6] == G[21]) { G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08C28648u); put(rt, G[19] + 0x10u, G[21]); put(rt, G[19] + 0x14u, 0u); put(rt, G[19] + 0xCu, G[21]); put(rt, G[19] + 8u, 0u); } else { G[21] = G[19] + 4u; loop = G[20] != G[5]; } } else { G[18] = G[5]; G[21] = G[19] + 4u; loop = G[20] != G[5]; } if (loop) { do { G[4] = G[18]; call_here(rt, ctx, 0x08B5F100u); G[5] = G[21]; G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08B5F444u); G[17] = G[2] + 0x10u; G[4] = G[2] + 0x14u; G[16] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; G[5] = 0x18u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[2] = word(rt, G[19] + 0x14u); G[16] = G[18]; G[2] -= 1u; put(rt, G[19] + 0x14u, G[2]); } while (G[18] != G[20]); } G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_268
} // namespace gt::game

#define HOT268(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_268::name, gt::ReturnKind::kind)
// HOT268(0x088A2934u, func_088A2934, Word);  // no comparable synthetic case yet
HOT268(0x088C35F0u, func_088C35F0, Word);
HOT268(0x089161F0u, func_089161F0, Word);
HOT268(0x089664D4u, func_089664D4, Word);
HOT268(0x08966610u, func_08966610, Word);
HOT268(0x089E0188u, func_089E0188, Word);
HOT268(0x089F3B58u, func_089F3B58, Word);
HOT268(0x089FB25Cu, func_089FB25C, Word);
// HOT268(0x08A1EC18u, func_08A1EC18, Word);  // no comparable synthetic case yet
HOT268(0x08A4D420u, func_08A4D420, Word);
HOT268(0x08A4DBA4u, func_08A4DBA4, Word);
// HOT268(0x08AC79B0u, func_08AC79B0, Word);  // no comparable synthetic case yet
// HOT268(0x08AE740Cu, func_08AE740C, Word);  // no comparable synthetic case yet
HOT268(0x08B0EA60u, func_08B0EA60, DoubleWord);
// HOT268(0x08B2BB74u, func_08B2BB74, Word);  // no comparable synthetic case yet
HOT268(0x08B4B86Cu, func_08B4B86C, Word);
HOT268(0x08B6EE80u, func_08B6EE80, DoubleWord);
HOT268(0x08B846C0u, func_08B846C0, Float);
// HOT268(0x08C286C4u, func_08C286C4, Word);  // no comparable synthetic case yet
