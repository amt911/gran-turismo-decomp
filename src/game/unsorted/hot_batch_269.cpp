// Hot batch 269: fifty-nine- and sixty-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (handle-guarded calls through temporaries, a variable-length integer encoder,
// a flag-table parser, float rounding by bit masks, unsigned-to-float conversion loops and a lock with retries).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_269 {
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

// 0x088BCA94 (a0 = the object): the per-frame step of a timer-like state. A non-zero byte at *(object+0x14) takes only the flags
// halfword of the second object (object+0x24); otherwise the value at second+0x28 is raised towards the float at table+0x530 by the
// float at table+0x4F4 (both from object+8) while the state byte at +0x12 allows it, then the timer at +0x38 counts down and bit 3 of
// the flags sets the float at +0x30 to 1.0. v0 = flags & 8.
void func_088BCA94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 cursor = word(rt, object + 0x14u);
    const u32 table = word(rt, object + 0x8u);
    const u32 self = word(rt, object + 0x24u);
    const float step = float_at(rt, table + 0x4F4u);
    u32 flags = 0u;
    if (load8(cursor) != 0u) {
        flags = load16(self + 0x2u);
    } else {
        const u32 state = load8(self + 0x12u) - 1u;
        const u32 moving = (state & 0xFFu) < 2u ? 1u : 0u;
        u32 gate = 0u;
        if (moving != 0u) gate = sext(load8(self + 0x96u), 8) != 0u ? 1u : 0u;
        float level = float_at(rt, self + 0x28u);
        if (gate == 0u) {
            flags = load16(self + 0x2u);
            put_float(rt, self + 0x28u, level);
        } else {
            const float cap = float_at(rt, table + 0x530u);
            const bool below = cap < level;
            flags = load16(self + 0x2u);
            if (below) {
                ctx.fpr[0] = step + cap;
                if (!(level < ctx.fpr[0])) level = ctx.fpr[0];
                put_float(rt, self + 0x28u, level);
            } else if ((flags & 0x100u) != 0u) {
                put_float(rt, self + 0x28u, level);
            } else {
                ctx.gpr[1] = 0xC0000000u;
                ctx.fpr[0] = std::bit_cast<float>(ctx.gpr[1]);
                ctx.fpr[0] = step * ctx.fpr[0];
                ctx.fpr[0] = cap + ctx.fpr[0];
                if (!(ctx.fpr[0] < level)) level = ctx.fpr[0];
                put_float(rt, self + 0x28u, level);
            }
        }
    }
    const u32 timer = sext(load16(self + 0x38u), 16);
    if (static_cast<s32>(timer) > 0) store16(self + 0x38u, timer - 1u);
    ctx.gpr[2] = flags & 8u;
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[1] = 0x3F800000u;
        ctx.fpr[0] = std::bit_cast<float>(ctx.gpr[1]);
        put_float(rt, self + 0x30u, ctx.fpr[0]);
    }
}
// 0x088CF328 (a0 = the object; v0 = 4, the +0x95 byte, 1, or the last call's): in mode 2 (the object's word +0x12C) the counter at +0x128 is advanced; past the
// limit at +0x124 it restarts at 0 when the object's byte +0x94 is set, and otherwise the mode becomes 4 and the function ends. With the object's byte +0x95
// set the +0x13C float becomes 100.0 and +0x138 is zeroed. Otherwise 0x088FE2FC(object's word +0xC) gives a handle (null ends the function) and the mode picks
// the reading: 0 or 2 take 0x088FDC78(handle, +0x128) into +0x138 and 0x088FDCF4(handle, +0x128) into +0x13C, mode 1 takes 0x088FDB9C(handle, +0x128) into
// +0x138 and clears the object's word +0xE4; any other mode leaves v0 = 1.
void func_088CF328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x8u}, {17u, 0x4u}});
    ctx.gpr[16] = self;
    if (word(rt, self + 0x12Cu) == 2u) {
        const u32 next = word(rt, self + 0x128u) + 1u;
        const bool below = static_cast<s32>(next) < static_cast<s32>(word(rt, self + 0x124u));
        put(rt, self + 0x128u, next);
        if (!below) {
            if (load8(self + 0x94u) == 0u) {
                put(rt, self + 0x12Cu, 4u);
                ctx.gpr[2] = 4u;
                return;
            }
            put(rt, self + 0x128u, 0u);
        }
    }
    const u32 quiet = load8(self + 0x95u);
    if (quiet != 0u) {
        put_float(rt, self + 0x13Cu, 100.0f);
        put(rt, self + 0x138u, 0u);
        ctx.gpr[2] = quiet;
        return;
    }
    const u32 handle = call_set(rt, ctx, 0x088FE2FCu, {word(rt, self + 0xCu)});
    ctx.gpr[17] = handle;
    if (handle == 0u) return;
    const u32 mode = word(rt, self + 0x12Cu);
    if (mode == 0u || mode == 2u) {
        call_set(rt, ctx, 0x088FDC78u, {handle, word(rt, self + 0x128u)});
        put_float(rt, self + 0x138u, ctx.fpr[0]);
        call_set(rt, ctx, 0x088FDCF4u, {handle, word(rt, self + 0x128u)});
        put_float(rt, self + 0x13Cu, ctx.fpr[0]);
        return;
    }
    if (mode != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    call_set(rt, ctx, 0x088FDB9Cu, {handle, word(rt, self + 0x128u)});
    put_float(rt, self + 0x138u, ctx.fpr[0]);
    put(rt, self + 0xE4u, 0u);
}
// 0x089ACBB4 (a0 = the object, a1 = the source record): when the source's pending pointer at +0xC0 is set, 0x089DFAAC fills two stack words
// and, if the byte at +0xFC is set, a text chosen by the words at +0xF0 and +0xF4 is written into the object with 0x08B85EB8 at the frame word
// it names; otherwise (no pending pointer, or the byte clear) the plain text 0x08C8C74C is written. v0 = the object.
void func_089ACBB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    const u32 object = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    ctx.gpr[17] = object;
    ctx.gpr[16] = source;
    const u32 pending = word(rt, source + 0xC0u);
    bool plain = true;
    if (pending != 0u && load8(source + 0xFCu) != 0u) {
        plain = false;
        ctx.gpr[4] = pending;
        ctx.gpr[5] = frame.at(8u);
        ctx.gpr[6] = frame.at(0xCu);
        call_here(rt, ctx, 0x089DFAACu);
        const bool first_set = word(rt, source + 0xF0u) != 0u;
        const bool second_set = word(rt, source + 0xF4u) != 0u;
        u32 text = 0u, off = 0u;
        if (!first_set) {
            if (second_set) { text = 0x08CA5114u; off = 3u; }
            else { text = 0x08CA510Cu; off = 4u; }
        } else {
            if (second_set) { text = 0x08CA5128u; off = 1u; }
            else { text = 0x08CA511Cu; off = 2u; }
        }
        ctx.gpr[4] = object;
        ctx.gpr[5] = text;
        ctx.gpr[6] = frame.at(off);
        call_here(rt, ctx, 0x08B85EB8u);
    }
    if (plain) {
        ctx.gpr[5] = 0x08C8C74Cu;
        ctx.gpr[4] = object;
        ctx.gpr[6] = frame.at(0u);
        call_here(rt, ctx, 0x08B85EB8u);
    }
    ctx.gpr[2] = object;
}
void func_08AA5E90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 writer = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    // `ext rt, rs, position, size`: the `size` bits of rs from `position`
    const auto extract = [](u32 source, unsigned position, unsigned size) {
        return (source >> position) & ((1u << size) - 1u);
    };
    if (value < 0x80u) {
        store8(frame.at(0u), value & 0x7Fu);
        call_set(rt, ctx, 0x08AA5D2Cu, {writer, frame.at(0u), 1u});
    } else if (value < 0x4000u) {
        store8(frame.at(0u), extract(value, 8u, 6u) | 0xFFFFFF80u);
        store8(frame.at(1u), value);
        call_set(rt, ctx, 0x08AA5D2Cu, {writer, frame.at(0u), 2u});
    } else if (value <= 0x1FFFFFu) {
        store8(frame.at(0u), extract(value, 16u, 5u) | 0xFFFFFFC0u);
        store8(frame.at(1u), value >> 8);
        store8(frame.at(2u), value);
        call_set(rt, ctx, 0x08AA5D2Cu, {writer, frame.at(0u), 3u});
    } else if (value <= 0x0FFFFFFFu) {
        store8(frame.at(0u), extract(value, 24u, 4u) | 0xFFFFFFE0u);
        store8(frame.at(1u), value >> 16);
        store8(frame.at(2u), value >> 8);
        store8(frame.at(3u), value);
        call_set(rt, ctx, 0x08AA5D2Cu, {writer, frame.at(0u), 4u});
    } else {
        ctx.gpr[2] = value >> 8;
    }
}
// Decodes one arithmetic-coded value into a length table: a byte below 0x81 ends the run, otherwise its low
// seven bits index the two signed-byte record at 0x08CDFB84 (destination, bit count) and the value that
// follows the byte is read either as base-128 digits terminated by a byte with the high bit set, or -- for the
// kind 4 -- as a run of non-negative bytes whose start pointer is the value. A destination index >= 0 then sets
// the 1 << count bit of the word before that entry and stores the value at entry + count; the next byte
// decides whether to go on.
void func_08B50D70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; { G[5] = G[4]; jump(ctx, 0x08B50C8Cu); } }
// func_08B50D70 with other constants:
void func_08B4E72C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; { G[5] = G[4]; jump(ctx, 0x08B4E700u); } }
void func_08B50C18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; { G[5] = G[4]; jump(ctx, 0x08B50BF8u); } }
void func_08B50C84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; { G[5] = G[4]; jump(ctx, 0x08B50C20u); } }
// `floorf` by bit masks: below 1 in magnitude it answers +0, -0 or -1 depending on the sign and the magnitude,
// an integral value comes back unchanged, a fraction is cleared (magnitude increased by one unit when the
// value is negative), and a NaN or infinity is doubled and returned. The mask shifted by the exponent picks
// the fraction bits, and the +0.5-style guard at 0x08CB62B0 is the "inexact" addition of the original.
// `floorf` by bit masks: below 1 in magnitude it answers +0, -0 or -1 depending on the sign and the magnitude,
// an integral value comes back unchanged, a fraction is cleared (the magnitude increased by one unit when the
// value is negative), and a NaN or infinity is doubled and returned. The mask shifted by the exponent picks the
// fraction bits; the constant at 0x08CB62B0 is the "inexact" addition of the original, kept as a load.
void func_08B663B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float x = ctx.fpr[12];
    const u32 bits = std::bit_cast<u32>(x);
    const u32 magnitude = bits << 1u >> 1u; // the sign bit cleared, as the `ins` at the head does
    const s32 exponent = static_cast<s32>(magnitude >> 23) - 0x7F;
    const float guard_constant = float_at(rt, 0x08CB62B0u);
    if (exponent >= 0x17) {
        if (0x7F7FFFFFu < magnitude) ctx.fpr[12] = x + x; // a NaN or infinity comes back doubled
        ctx.fpr[0] = ctx.fpr[12];
        return;
    }
    u32 result = bits;
    if (exponent < 0) {
        if (0.0f < x + guard_constant) {
            if (static_cast<s32>(bits) < 0) result = magnitude == 0u ? bits : 0xBF800000u;
            else result = 0u;
        }
    } else {
        const u32 mask = 0x007FFFFFu >> exponent;
        if ((bits & mask) != 0u && 0.0f < x + guard_constant) {
            u32 rounded = bits;
            if (static_cast<s32>(bits) < 0) rounded += 0x00800000u >> exponent;
            result = rounded & ~mask;
        }
    }
    ctx.fpr[12] = std::bit_cast<float>(result);
    ctx.fpr[0] = ctx.fpr[12];
}
// 0x08850B84 (a0 = the destination, a1 = the source): a 0x804-byte buffer comes from 0x08B2B5E0; 0x088547C4 and 0x08854678 turn the source
// into a node (0x08A5BB7C with 0x08CA0000 / 0x08C9D3BC when it is null), 0x088A5B3C reads a count, and the count's float pairs are copied
// into the buffer (its first word is the count). 0x08A44D9C writes the buffer out and the destination is moved with 0x08A5BAD8 / 0x08A5B9EC.
void func_08850B84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x430u); auto &F = ctx.fpr; put(rt, frame.at(0x41Cu), G[19]); G[19] = G[4]; G[4] = 0x804u; put(rt, frame.at(0x418u), G[18]); G[18] = frame.at(4u); put(rt, frame.at(0x410u), G[16]); G[16] = G[5]; put(rt, frame.at(0x420u), G[31]); put(rt, frame.at(0x414u), G[17]); call_here(rt, ctx, 0x08B2B5E0u); G[5] = G[16]; G[4] = G[18]; G[17] = G[2]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9D3BCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x088A5B3Cu); G[5] = word(rt, frame.at(8u)); put(rt, G[17], G[5]); if (static_cast<std::int32_t>(G[5]) > 0) { G[4] = 0u; G[3] = frame.at(0xCu); G[2] = G[17]; do { F[0] = float_at(rt, G[3]); G[4] += 1u; put_float(rt, G[2] + 4u, F[0]); F[1] = float_at(rt, G[3] + 4u); G[3] += 8u; put_float(rt, G[2] + 8u, F[1]); G[2] += 8u; } while (G[5] != G[4]); } G[5] = G[17]; G[4] = frame.at(0u); G[6] = 0x804u; G[7] = 1u; call_here(rt, ctx, 0x08A44D9Cu); G[5] = word(rt, frame.at(0u)); if (G[19] != frame.at(0u)) { G[4] = G[19]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x41Cu)); G[18] = word(rt, frame.at(0x418u)); G[17] = word(rt, frame.at(0x414u)); G[16] = word(rt, frame.at(0x410u)); } } }
// 0x08851670 (a0 = the destination, a1 passed on, a3 = a second source): two 0x088547C4 lookups into stack slots; each slot's word is
// checked (0x08A5BB7C with 0x08C9D3BC when it is null), converted by 0x08854678 and released with 0x08A5B9EC. 0x088A78B4 joins the two
// results, 0x08A85B1C stores the combined value in a stack word, which is moved into the destination (0x08A5BAD8 when it differs) and
// released with 0x08A5B9EC.
void func_08851670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(8u); put(rt, frame.at(0x20u), G[20]); G[20] = G[4]; G[4] = G[19]; put(rt, frame.at(0x24u), G[21]); G[21] = frame.at(4u); put(rt, frame.at(0x14u), G[17]); G[17] = G[7]; put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x18u), G[18]); call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08C9D3BCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[19]; G[18] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[21]; G[5] = G[17]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C9D3BCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = G[2]; G[4] = G[21]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x088A78B4u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[20]; if (G[20] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x08891984 (a0 = the object): two lookups through 0x088984D4 (+0xC with +0x18, then +0xC with +0x1C, the first stored at +0x24); then a
// table entry (count at +0x70, entries at +0x44) is passed to 0x0888FBD8 with the object's words, its result stored at +0x28. 0x08890C5C
// and 0x08890B20 run on the same entry, 0x0889605C joins them, 0x088963C4 runs on +0x24, and the entry's word +0x50 becomes 0x481907FF
// with the byte +0x6B set to 1.
void func_08891984(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); G[16] = G[4]; G[5] = word(rt, G[16] + 0x18u); G[4] = word(rt, G[4] + 0xCu); call_here(rt, ctx, 0x088984D4u); G[4] = word(rt, G[16] + 0xCu); G[5] = word(rt, G[16] + 0x1Cu); put(rt, G[16] + 0x24u, G[2]); call_here(rt, ctx, 0x088984D4u); G[3] = word(rt, G[16] + 0x70u); G[7] = word(rt, G[16] + 0xCu); G[8] = word(rt, G[16] + 0x10u); G[3] = (G[3] << 2) + G[16]; G[4] = word(rt, G[3] + 0x44u); G[9] = word(rt, G[16] + 0x14u); G[11] = word(rt, G[16] + 0x18u); G[6] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 4u); G[10] = 1u; put(rt, G[16] + 0x28u, G[2]); call_here(rt, ctx, 0x0888FBD8u); G[5] = 0u; G[2] = word(rt, G[16] + 0x70u); G[18] = word(rt, G[16] + 0x24u); G[2] = (G[2] << 2) + G[16]; G[4] = word(rt, G[2] + 0x44u); call_here(rt, ctx, 0x08890C5Cu); G[17] = G[2]; G[2] = word(rt, G[16] + 0x70u); G[5] = 0u; G[2] = (G[2] << 2) + G[16]; G[4] = word(rt, G[2] + 0x44u); call_here(rt, ctx, 0x08890B20u); G[6] = G[2]; G[4] = G[18]; G[5] = G[17]; call_here(rt, ctx, 0x0889605Cu); G[4] = word(rt, G[16] + 0x24u); call_here(rt, ctx, 0x088963C4u); G[3] = word(rt, G[16] + 0x70u); G[2] = 0x481907FFu; G[3] = (G[3] << 2) + G[16]; G[4] = 1u; put(rt, G[3] + 0x50u, G[2]); store8(G[16] + 0x6Bu, G[4]); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x088A2274 (a0 = the object): 0x08B344E0 runs on object+4 plus 4; the object's first block (+0x10 .. +0x44 and the word +0x30 past +0x44)
// is cleared and the byte +0x78 zeroed. When the object's word +8 is a pointer, the 0x30-byte block at +0x10 is copied there, 4 words
// at a time; the last word goes after it. Then it tail-jumps to 0x08B3457C with a0 = object+4's word plus 4.
void func_088A2274(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0u), G[16]); G[16] = G[4]; put(rt, frame.at(4u), G[31]); G[4] = word(rt, G[4] + 4u); G[4] += 4u; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16] + 8u); G[3] = G[16] + 0x10u; G[2] = G[16] + 0x44u; put(rt, G[16] + 0x10u, 0u); put(rt, G[16] + 0x44u, 0u); store8(G[16] + 0x78u, 0u); put(rt, G[2] + 0x30u, 0u); for (std::uint32_t off = 4u; off <= 0x30u; off += 4u) put(rt, G[3] + off, 0u); for (std::uint32_t off = 4u; off <= 0x2Cu; off += 4u) put(rt, G[2] + off, 0u); if (G[4] != 0u) { G[6] = G[3]; G[7] = G[4]; G[8] = G[16] + 0x40u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[8]); G[2] = word(rt, G[6]); put(rt, G[7], G[2]); } G[4] = word(rt, G[16] + 4u); G[4] += 4u; G[16] = word(rt, frame.at(0u)); } jump(ctx, 0x08B3457Cu); } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_269
} // namespace gt::game

#define HOT269(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_269::name, gt::ReturnKind::kind)
HOT269(0x088BCA94u, func_088BCA94, Word);
HOT269(0x088CF328u, func_088CF328, Word);
HOT269(0x089ACBB4u, func_089ACBB4, Word);
HOT269(0x08AA5E90u, func_08AA5E90, Word);
HOT269(0x08B50D70u, func_08B50D70, Word);
HOT269(0x08B4E72Cu, func_08B4E72C, Word);
HOT269(0x08B50C18u, func_08B50C18, Word);
HOT269(0x08B50C84u, func_08B50C84, Word);
HOT269(0x08B663B4u, func_08B663B4, Float);
// HOT269(0x08850B84u, func_08850B84, Word);  // no comparable synthetic case yet
// HOT269(0x08851670u, func_08851670, Word);  // no comparable synthetic case yet
// HOT269(0x08891984u, func_08891984, Word);  // no comparable synthetic case yet
// HOT269(0x088A2274u, func_088A2274, Word);  // no comparable synthetic case yet
