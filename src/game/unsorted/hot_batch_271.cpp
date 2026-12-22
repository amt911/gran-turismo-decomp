// Hot batch 271: sixty-one-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (a 64-bit cross-multiplied comparison, cursor moves with wrap-around, a recursive matrix chain,
// pointer rebasing after a move, a tag search over records, list scans and handle-guarded calls through temporaries).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_271 {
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

// 0x088E1310 (a0 = the object): when word +0x640 is set, 0x088DBF0C, 0x088DBE80 and 0x088DBC40 run on it. Then a byte at +0x20 set is
// cleared after 0x088DD7D8; otherwise a byte at +0x22 picks 0x088E0CB8, and a byte at +0x23, or word +0x30 == 2 with a byte at +0x1F,
// picks 0x088DDB6C. Otherwise, for each index while 0x088D9F80(object) exceeds it, 0x088D636C(object+4) answers a value that goes
// to 0x088DD144(object, index, value, 0, 0). Every path then runs 0x088E06E8(object) and tail-calls 0x088DF63C.
void func_088E1310(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0x8u}, {16u, 0x0u}});
    ctx.gpr[17] = object;
    if (word(rt, object + 0x640u) != 0u) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088DBF0Cu);
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088DBE80u);
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088DBC40u);
    }
    const auto finish = [&] {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088E06E8u);
        jump(ctx, 0x088DF63Cu);
    };
    if (load8(object + 0x20u) != 0u) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088DD7D8u);
        store8(object + 0x20u, 0u);
        finish();
        return;
    }
    if (load8(object + 0x22u) != 0u) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088E0CB8u);
        finish();
        return;
    }
    if (load8(object + 0x23u) != 0u || (word(rt, object + 0x30u) == 2u && load8(object + 0x1Fu) != 0u)) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088DDB6Cu);
        finish();
        return;
    }
    for (u32 index = 0u;; ++index) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088D9F80u);
        ctx.gpr[5] = index;
        if (static_cast<s32>(index) >= static_cast<s32>(ctx.gpr[2])) break;
        ctx.gpr[4] = object + 0x4u;
        call_here(rt, ctx, 0x088D636Cu);
        const u32 value = ctx.gpr[2];
        call_set(rt, ctx, 0x088DD144u, {object, index, value, 0u, 0u});
    }
    finish();
}
// 0x08903208 (a0 = the object, a1 = a destination, a2 = a value, a3 = a source): when the object's +0x8C and +0x90 words are both
// set, 0x088FB728(object+0x20, sp, sp+0xC) runs and then, if it returned nonzero, 0x08901DB8(object, destination, object+0x20,
// sp, sp+0xC, 0, word(object+0x94)-1, 0); otherwise 0x08B79BAC(sp+0x18, value) and 0x08B79BAC(sp+0x24, source, 0xC) build two
// 12-byte values and 0x08908A14(destination, object, sp+0x18) runs. v0 = the last call's.
void func_08903208(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x44u}, {19u, 0x3Cu}, {17u, 0x34u}, {16u, 0x30u}, {31u, 0x48u}, {20u, 0x40u}, {18u, 0x38u}});
    ctx.gpr[21] = frame.at(0x18u);
    ctx.gpr[19] = destination;
    ctx.gpr[17] = source;
    ctx.gpr[16] = object;
    if (word(rt, object + 0x8Cu) != 0u && word(rt, object + 0x90u) != 0u) {
        ctx.gpr[18] = object + 0x20u;
        ctx.gpr[20] = frame.at(0xCu);
        call_set(rt, ctx, 0x088FB728u, {object + 0x20u, frame.at(0u), frame.at(0xCu), value, source});
        if (ctx.gpr[2] != 0u)
            call_set(rt, ctx, 0x08901DB8u, {object, destination, object + 0x20u, frame.at(0u), frame.at(0xCu), 0u, word(rt, object + 0x94u) - 1u, 0u});
        return;
    }
    call_set(rt, ctx, 0x08B79BACu, {frame.at(0x18u), value, 0xCu});
    call_set(rt, ctx, 0x08B79BACu, {frame.at(0x24u), source, 0xCu});
    call_set(rt, ctx, 0x08908A14u, {destination, object, frame.at(0x18u)});
}
// 0x08935D44 (a0, a1, a2): 0x0893273C(a0) answers a limit that a1 must stay below. The word at +0x1DC of
// 0x089363FC() then passes through 0x08936578 and 0x089386DC to find a1's index, and the entries from there on
// (0x08938984, one per step while 0x0893273C()'s count holds) are checked against a2's +4 word up to index
// a1 + 1; answers 1 on a match, 0 otherwise.
void func_08935D44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], first = ctx.gpr[5], second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame,
                         {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {16u, 0x0u}, {31u, 0x18u}, {21u, 0x14u}, {17u, 0x4u}});
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x0893273Cu);
    const u32 limit = ctx.gpr[2];
    if (static_cast<s32>(first) >= static_cast<s32>(limit)) {
        ctx.gpr[2] = 0u;
        return;
    }
    call_here(rt, ctx, 0x089363FCu);
    ctx.gpr[4] = object;
    const u32 table = word(rt, ctx.gpr[2] + 0x1DCu);
    call_here(rt, ctx, 0x08932730u);
    const u32 offset = ctx.gpr[3], base = ctx.gpr[2];
    call_here(rt, ctx, 0x089363FCu);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[7] = offset;
    ctx.gpr[6] = base;
    call_here(rt, ctx, 0x08936578u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = table;
    call_here(rt, ctx, 0x089386DCu);
    const u32 found = ctx.gpr[2];
    const u32 target = first + 1u;
    u32 result = 0u;
    if (found != 0xFFFFFFFFu && static_cast<s32>(limit) > 0) {
        u32 index = 0u;
        for (;;) {
            ctx.gpr[4] = table;
            ctx.gpr[5] = found + index;
            ctx.gpr[6] = second;
            call_here(rt, ctx, 0x08938984u);
            const u32 entry = word(rt, second + 4u);
            ++index;
            if (entry == target) {
                result = 1u;
                break;
            }
            if (limit == index) break;
        }
    }
    ctx.gpr[2] = result;
}
void func_0898A220(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(8u), G[18]); G[18] = G[5]; put(rt, frame.at(4u), G[17]); G[17] = G[4]; put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0u), G[16]); G[16] = word(rt, G[4] + 0x1E0u); G[4] = 0x08CA39B4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[18]; call_here(rt, ctx, 0x089CBFDCu); G[3] = word(rt, G[18]); G[2] = word(rt, G[3] - 0xCu); G[4] = G[17]; if (G[2] != 0u) { call_here(rt, ctx, 0x089BD4DCu); G[16] = word(rt, G[17] + 0x1E0u); G[4] = 0x08CA39B4u; G[19] = G[2]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089CBF68u); G[5] = G[2]; G[4] = G[19]; G[6] = G[18]; call_here(rt, ctx, 0x08968668u); G[5] = G[2]; G[4] = G[17]; if (G[2] != 0u) target = 0x0898A0CCu; else { G[5] = G[18]; target = 0x0898952Cu; } } G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } if (target != 0u) jump(ctx, target); } }
// 0x089CE820 (a0 = the object, a1 = the requested index): the index kept at +0x198 is clamped into
// 0x089CE0F8's count (zero when negative, count - 1 when not below it) unless flag 4 of +0x14C is set, +0x1C0
// is set to 1, and when 0x089CE03C accepts the stored index and +0x1A0 is negative the function tail-calls
// 0x089CE694(object, index, +0x14C & 1).
void func_089CE820(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 requested = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}, {18u, 0x8u}});
    const u32 previous = word(rt, object + 0x198u);
    ctx.gpr[4] = object;
    ctx.gpr[5] = previous;
    call_here(rt, ctx, 0x089CE03Cu);
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[2] = word(rt, object + 0x1A0u);
        if (static_cast<s32>(ctx.gpr[2]) < 0) {
            ctx.gpr[4] = object;
            ctx.gpr[5] = previous;
            ctx.gpr[6] = 0u;
            call_here(rt, ctx, 0x089CE694u);
        }
    }
    const u32 flags = word(rt, object + 0x14Cu);
    put(rt, object + 0x198u, requested);
    if ((flags & 4u) == 0u) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x089CE0F8u);
        const u32 count = ctx.gpr[2];
        if (static_cast<s32>(requested) < 0) {
            if (static_cast<s32>(count) > 0) put(rt, object + 0x198u, 0u);
        } else if (!(static_cast<s32>(requested) < static_cast<s32>(count))) {
            put(rt, object + 0x198u, count - 1u);
        }
    }
    const u32 index = word(rt, object + 0x198u);
    put(rt, object + 0x1C0u, 1u);
    ctx.gpr[4] = object;
    ctx.gpr[5] = index;
    call_here(rt, ctx, 0x089CE03Cu);
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[2] = word(rt, object + 0x1A0u);
        if (static_cast<s32>(ctx.gpr[2]) < 0) {
            ctx.gpr[4] = object;
            ctx.gpr[5] = index;
            ctx.gpr[6] = flags & 1u;
            jump(ctx, 0x089CE694u);
        }
    }
}
// 0x089CFAB8 (a0 = the object, a1 = how many entries to try): 0x089CE124's limit moves the +0x198 index one
// step forward (flag 4 of +0x14C skips that step) and 0x089CF084/0x089CF978 walk an entry per accepted round,
// up to a1 of them; answers 1 when a different index was reached and 0x089CE914 moved to it, else 0.
void func_089CFAB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 attempts = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x10u}});
    u32 index = word(rt, object + 0x198u);
    if (static_cast<s32>(attempts) <= 0) {
        ctx.gpr[2] = 0u;
        return;
    }
    u32 accepted = 0u;
    for (;;) {
        const bool flagged = (word(rt, object + 0x14Cu) & 4u) != 0u;
        ++index;
        if (!flagged) {
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x089CE124u);
            if (index == ctx.gpr[2] && (word(rt, object + 0x14Cu) & 2u) == 0u) {
                ctx.gpr[4] = object;
                call_here(rt, ctx, 0x089CE124u);
                index = ctx.gpr[2] - 1u;
                break;
            }
        }
        if (index == word(rt, object + 0x198u)) {
            ctx.gpr[2] = 0u;
            return;
        }
        ctx.gpr[4] = object;
        ctx.gpr[5] = index;
        call_here(rt, ctx, 0x089CF084u);
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[4] = object;
            ctx.gpr[5] = index;
            call_here(rt, ctx, 0x089CF978u);
            if (ctx.gpr[2] == 0u) continue;
        }
        ++accepted;
        if (accepted == attempts) break;
    }
    if (index == word(rt, object + 0x198u)) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[4] = object;
    ctx.gpr[5] = index;
    call_here(rt, ctx, 0x089CE914u);
    ctx.gpr[2] = 1u;
}
void func_089FB168(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); auto &F = ctx.fpr; put(rt, frame.at(0x30u), G[20]); G[1] = 0x3F800000u; F[0] = std::bit_cast<float>(G[1]); G[20] = G[4]; put(rt, frame.at(0x2Cu), G[19]); G[19] = G[5]; put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); G[6] = word(rt, G[4] + 4u); G[7] = word(rt, G[4]); put_float(rt, frame.at(0u), F[0]); G[2] = G[6] - G[7]; G[16] = sra(G[2], 5); G[3] = G[5] < G[16] ? 1u : 0u; G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); put_float(rt, frame.at(0xCu), F[0]); put_float(rt, frame.at(8u), F[0]); put_float(rt, frame.at(4u), F[0]); if (G[3] != 0u) { G[5] = G[5] << 5; G[5] = G[7] + G[5]; call_here(rt, ctx, 0x08C0DBBCu); } else { G[5] = G[6]; G[7] = frame.at(0u); G[6] = G[19] - G[16]; call_here(rt, ctx, 0x08C0E3B8u); } G[2] = static_cast<std::int32_t>(G[19]) < 2 ? 1u : 0u; G[3] = 1u; G[2] ^= 1u; if (G[16] == G[3] && G[2] != 0u) { G[18] = 1u; G[17] = word(rt, G[20]); while (true) { G[2] = G[18] << 5; G[18] += 1u; G[16] = G[2] + G[17]; G[5] = G[17]; G[4] = G[16]; if (G[16] != G[17]) { call_here(rt, ctx, 0x089641C4u); G[3] = word(rt, G[17] + 0x10u); put(rt, G[16] + 0x10u, G[3]); } G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[19]) ? 1u : 0u; if (G[2] == 0u) break; G[17] = word(rt, G[20]); } } G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// 0x08A08D14 (a0 = the object): 0x0896BDF8(object) runs first. Then the object's word 0 is set to 0x08CBC288, words +0x38 to
// 0x08CBC4C0, and the sub-blocks at +0xE8, +0xF4, +0x100, +0x130, +0x160 and +0x180 are cleared or given their initial values
// (1.0 and 0.5 floats, -1 counts). 0x089FA09C(object+0x10C) runs, and the low 8 bits of the word at +0x1A0 are cleared. v0 = that word.
void func_08A08D14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    ctx.gpr[16] = object;
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x0896BDF8u);
    put(rt, object, 0x08CBC288u);
    const u32 a = object + 0xE8u;
    const u32 b = object + 0xF4u;
    const u32 c = object + 0x100u;
    put(rt, object + 0x38u, 0x08CBC4C0u);
    put(rt, a + 0x8u, 0u);
    put(rt, a + 0x4u, 0u);
    put(rt, b + 0x8u, 0u);
    put(rt, b + 0x4u, 0u);
    put(rt, object + 0xE8u, 0u);
    put(rt, object + 0xF4u, 0u);
    put(rt, object + 0x100u, 0u);
    put(rt, c + 0x8u, 0u);
    put(rt, c + 0x4u, 0u);
    ctx.gpr[4] = object + 0x10Cu;
    call_here(rt, ctx, 0x089FA09Cu);
    const u32 p = object + 0x130u;
    const u32 q = object + 0x160u;
    const u32 r = object + 0x180u;
    put(rt, object + 0x11Cu, 0u);
    put(rt, object + 0x120u, 0u);
    put_float(rt, p, 1.0f);
    put(rt, p + 0x10u, 0xFFFFFFFFu);
    put_float(rt, p + 0x4u, 1.0f);
    put_float(rt, p + 0x8u, 1.0f);
    put(rt, p + 0xCu, 0u);
    put(rt, object + 0x150u, 0u);
    put(rt, object + 0x154u, 0u);
    put(rt, object + 0x158u, 0u);
    put_float(rt, q, 0.5f);
    put_float(rt, q + 0x8u, 0.5f);
    put_float(rt, q + 0xCu, 1.0f);
    put(rt, q + 0x10u, 0xFFFFFFFFu);
    put_float(rt, q + 0x4u, 0.5f);
    put(rt, object + 0x180u, 0u);
    put(rt, r + 0x10u, 0xFFFFFFFFu);
    put(rt, r + 0x4u, 0u);
    put(rt, r + 0x8u, 0u);
    put(rt, r + 0xCu, 0u);
    const u32 flags = word(rt, object + 0x1A0u) & ~0xFFu;
    put(rt, object + 0x1A0u, flags);
    ctx.gpr[2] = flags;
}
// 0x08A129EC (a0 = a record, a1 = another): 0x08A128FC reads a stack copy of a1's five words (at 0, 4, 8,
// 0xC, 0x10). Answers 0 when a0's +4 word is below a1's and 1 when it is above; on a tie it compares the low
// 32-bit halves of (a0[+8]*a0[+0xC])*a1[+0x10] against (a1[+8]*a1[+0xC])*a0[+0x10], then the same products
// of the truncated low halves.
void func_08A129EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); auto madd = [&](std::uint32_t a, std::uint32_t b) { std::int64_t acc = static_cast<std::int64_t>((static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo); acc += static_cast<std::int64_t>(static_cast<std::int32_t>(a)) * static_cast<std::int64_t>(static_cast<std::int32_t>(b)); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(acc) >> 32); ctx.lo = static_cast<std::uint32_t>(acc); }; auto multu = [&](std::uint32_t a, std::uint32_t b) { const std::uint64_t p = static_cast<std::uint64_t>(a) * b; ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(p >> 32); }; put(rt, frame.at(0x20u), G[16]); G[16] = G[4]; G[4] = frame.at(0u); put(rt, frame.at(0x24u), G[31]); G[2] = word(rt, G[5]); G[3] = word(rt, G[5] + 4u); G[7] = word(rt, G[5] + 0xCu); G[8] = word(rt, G[5] + 0x10u); G[6] = word(rt, G[5] + 8u); put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), G[3]); put(rt, frame.at(0xCu), G[7]); put(rt, frame.at(8u), G[6]); put(rt, frame.at(0x10u), G[8]); call_here(rt, ctx, 0x08A128FCu); G[2] = word(rt, G[16] + 4u); G[3] = word(rt, frame.at(4u)); G[4] = G[3] < G[2] ? 1u : 0u; G[2] = G[2] < G[3] ? 1u : 0u; G[7] = 0u; if (G[2] == 0u) { G[7] = 1u; if (G[4] == 0u) { G[4] = word(rt, G[16] + 0xCu); G[8] = word(rt, G[16] + 8u); G[6] = word(rt, frame.at(0xCu)); G[10] = word(rt, frame.at(0x10u)); multu(G[8], G[4]); G[4] = word(rt, frame.at(8u)); G[2] = word(rt, G[16] + 0x10u); G[8] = ctx.lo; G[9] = ctx.hi; multu(G[4], G[6]); G[4] = ctx.lo; G[5] = ctx.hi; multu(G[8], G[10]); G[13] = ctx.hi; G[12] = ctx.lo; ctx.lo = G[13]; madd(G[10], G[9]); G[10] = ctx.lo; multu(G[4], G[2]); G[9] = ctx.hi; G[8] = ctx.lo; ctx.lo = G[9]; madd(G[2], G[5]); G[9] = ctx.lo; G[6] = G[10] < G[9] ? 1u : 0u; G[7] = 0u; if (G[6] == 0u) { G[2] = G[12] < G[8] ? 1u : 0u; if (G[10] != G[9] || G[2] == 0u) G[7] = 1u; } } } G[2] = G[7]; G[16] = word(rt, frame.at(0x20u)); } } }
// 0x08A3D494 (a0, a1, a2): with a1 below 2, 0x08A5BB7C guards a2's object and its +0x3C virtual method
// answers a value. 0x08B496C0(global 0x08D69524, value) and 0x08B85EB8(sp+4, that, sp+1) fill sp+4,
// 0x08A6D2D4(sp+8, sp+4) and 0x08A5B9EC(sp+8) run, and a0 is released through 0x08A5BAD8 when it differs from
// sp+8. An object at sp+4 whose -0xC word is not 0x08D74FD0 is released through 0x08B60804 and then
// 0x08B8542C when that answers non-positive.
void func_08A3D494(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); G[5] = static_cast<std::int32_t>(G[5]) < 2 ? 1u : 0u; put(rt, frame.at(0x1Cu), G[19]); G[3] = 0u; G[19] = frame.at(4u); put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; put(rt, frame.at(0x14u), G[17]); G[17] = frame.at(8u); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x10u), G[16]); if (G[5] == 0u) { G[16] = word(rt, G[6]); G[4] = 0x08CAD7CCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[2]; } G[2] = 0x08D70000u; G[4] = word(rt, 0x08D69524u); G[5] = G[3]; call_here(rt, ctx, 0x08B496C0u); G[5] = G[2]; G[6] = frame.at(1u); G[4] = G[19]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[17]; G[5] = G[19]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x08A471A0 (a0 = the list, a1 = the count, a2 = a cell holding an object): when the count is positive, the object's vtable slot
// at +0xC fills a temporary (sp+0xC). 0x08B1E528 answers from that value. A nonzero answer goes through 0x08B7DC58 (with f0 as the
// float argument of 0x08A87EEC on sp+8); a zero answer goes through 0x08A76AA0 on sp+4. The slot is then handed to 0x08A5BAD8
// (with the list) when it is not the list, and to 0x08A5B9EC. Finally a cell at sp+0xC minus 0xC is passed to 0x08B60804 and,
// when that answer is not positive, to 0x08B8542C, unless it is the constant 0x08D74FD0. v0 = the last call's.
void func_08A471A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 list = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    ctx.gpr[17] = list;
    if (count <= 0) return;
    const u32 object = word(rt, ctx.gpr[6]);
    ctx.gpr[16] = object;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAEA9Cu});
    ctx.gpr[4] = frame.at(0xCu);
    ctx.gpr[5] = object;
    call_here(rt, ctx, word(rt, word(rt, object) + 0xCu));
    const u32 value = call_set(rt, ctx, 0x08B1E528u, {word(rt, frame.at(0xCu))});
    u32 slot;
    if (value != 0u) {
        call_set(rt, ctx, 0x08B7DC58u, {value, 0u});
        ctx.fpr[12] = ctx.fpr[0];
        slot = frame.at(0x8u);
        ctx.gpr[16] = slot;
        call_set(rt, ctx, 0x08A87EECu, {slot});
    } else {
        slot = frame.at(0x4u);
        ctx.gpr[16] = slot;
        call_set(rt, ctx, 0x08A76AA0u, {slot});
    }
    if (list != slot) call_set(rt, ctx, 0x08A5BAD8u, {list, word(rt, slot)});
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 cell = word(rt, frame.at(0xCu));
    const u32 head = cell - 0xCu;
    ctx.gpr[16] = head;
    if (head != 0x08D74FD0u) {
        const s32 answer = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {cell - 0x4u, 0xFFFFFFFFu}));
        if (answer <= 0) call_set(rt, ctx, 0x08B8542Cu, {head, frame.at(0u)});
    }
}
// 0x08A47294 (a0 = the list, a1 = the count, a2 = a cell holding an object): when the count is positive, the object's vtable slot
// at +0xC fills a temporary (sp+0xC). 0x08B1E528 answers from that value. A nonzero answer goes through 0x08B1E390 and then
// 0x08A97A6C on sp+8; a zero answer goes through 0x08A76AA0 on sp+4. The slot is then handed to 0x08A5BAD8 (with the list) when
// it is not the list, and to 0x08A5B9EC. Finally a cell at sp+0xC minus 0xC is passed to 0x08B60804 and, when that answer is not
// positive, to 0x08B8542C, unless it is the constant 0x08D74FD0. v0 = the last call's.
void func_08A47294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 list = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    ctx.gpr[17] = list;
    if (count <= 0) return;
    const u32 object = word(rt, ctx.gpr[6]);
    ctx.gpr[16] = object;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAEA9Cu});
    ctx.gpr[4] = frame.at(0xCu);
    ctx.gpr[5] = object;
    call_here(rt, ctx, word(rt, word(rt, object) + 0xCu));
    const u32 value = call_set(rt, ctx, 0x08B1E528u, {word(rt, frame.at(0xCu))});
    u32 slot;
    if (value != 0u) {
        const u32 converted = call_set(rt, ctx, 0x08B1E390u, {value, 0u});
        slot = frame.at(0x8u);
        ctx.gpr[16] = slot;
        call_set(rt, ctx, 0x08A97A6Cu, {slot, converted});
    } else {
        slot = frame.at(0x4u);
        ctx.gpr[16] = slot;
        call_set(rt, ctx, 0x08A76AA0u, {slot});
    }
    if (list != slot) call_set(rt, ctx, 0x08A5BAD8u, {list, word(rt, slot)});
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 cell = word(rt, frame.at(0xCu));
    const u32 head = cell - 0xCu;
    ctx.gpr[16] = head;
    if (head != 0x08D74FD0u) {
        const s32 answer = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {cell - 0x4u, 0xFFFFFFFFu}));
        if (answer <= 0) call_set(rt, ctx, 0x08B8542Cu, {head, frame.at(0u)});
    }
}
// 0x08A69420 (a0, a1, a2, a3): only when a2 == 1, 0x08A68F54 fills sp+8 (guarded by 0x08A5BB7C) and its
// word is 0x08A68D78's first argument; a3's object (guarded too) runs its +0xC virtual method into sp+4, whose
// -4 word, when not negative, goes through 0x08B88FF8 first, and the signed byte at sp+4 answers
// 0x08A68D78; the sp+4 object is released (0x08B60804, 0x08B8542C) before 0x08A5B9EC(sp+8).
void func_08A69420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 argument = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}});
    ctx.gpr[2] = 1u;
    if (static_cast<s32>(ctx.gpr[6]) != 1) return;
    ctx.gpr[4] = frame.at(8u);
    call_here(rt, ctx, 0x08A68F54u);
    const u32 text = word(rt, frame.at(8u));
    if (text == 0u) {
        ctx.gpr[4] = 0x08CB041Cu;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 object = word(rt, argument);
    if (object == 0u) {
        ctx.gpr[4] = 0x08CB03B8u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 table = word(rt, object);
    ctx.gpr[5] = object;
    ctx.gpr[2] = word(rt, table + 0xCu);
    ctx.gpr[4] = frame.at(4u);
    call_here(rt, ctx, ctx.gpr[2]);
    u32 pointer = word(rt, frame.at(4u));
    if (static_cast<s32>(word(rt, pointer - 4u)) >= 0) {
        ctx.gpr[4] = frame.at(4u);
        call_here(rt, ctx, 0x08B88FF8u);
        pointer = word(rt, frame.at(4u));
    }
    ctx.gpr[5] = sext(load8(pointer), 8u);
    ctx.gpr[4] = text;
    call_here(rt, ctx, 0x08A68D78u);
    const u32 slot = word(rt, frame.at(4u));
    const u32 inner = slot - 0xCu;
    ctx.gpr[4] = slot - 4u;
    if (inner != 0x08D74FD0u) {
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = inner;
        if (static_cast<s32>(ctx.gpr[2]) <= 0) {
            ctx.gpr[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    ctx.gpr[4] = frame.at(8u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x08A8207C (a0, a1, a2): 0x08A983D8(a0, 0x08CF6ED8) then 0x08A818A0(sp+4, a1, a2) fill sp+4, and when it
// holds a value 0x08C29370(a1+0x14, sp+4) answers an entry whose +0x10 slot (unless it is a1+0x18) is replaced
// through 0x08A98C1C(sp, 2) and the old strings released through 0x08A5BAD8; 0x08A5B9EC(sp+4) then runs and a0
// answers.
void func_08A8207C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], list = ctx.gpr[5], argument = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {19u, 0x1Cu}, {16u, 0x10u}, {31u, 0x20u}, {18u, 0x18u}});
    ctx.gpr[5] = 0x08CF6ED8u;
    call_here(rt, ctx, 0x08A983D8u);
    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[5] = list;
    ctx.gpr[6] = argument;
    call_here(rt, ctx, 0x08A818A0u);
    if (word(rt, frame.at(4u)) != 0u) {
        ctx.gpr[4] = list + 0x14u;
        ctx.gpr[5] = frame.at(4u);
        call_here(rt, ctx, 0x08C29370u);
        const u32 entry = ctx.gpr[2];
        ctx.gpr[5] = 2u;
        ctx.gpr[4] = frame.at(0u);
        const u32 target = entry + 0x10u;
        if (list + 0x18u != entry) {
            call_here(rt, ctx, 0x08A98C1Cu);
            if (object != frame.at(0u)) {
                ctx.gpr[4] = object;
                ctx.gpr[5] = word(rt, frame.at(0u));
                call_here(rt, ctx, 0x08A5BAD8u);
            }
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
            u32 current = word(rt, word(rt, object) + 0x14u);
            if (current != target) {
                ctx.gpr[4] = current;
                ctx.gpr[5] = word(rt, entry + 0x10u);
                call_here(rt, ctx, 0x08A5BAD8u);
                current = word(rt, word(rt, object) + 0x14u);
            }
            if (current + 4u != entry + 0x14u) {
                ctx.gpr[4] = current + 4u;
                ctx.gpr[5] = word(rt, target + 4u);
                call_here(rt, ctx, 0x08A5BAD8u);
            }
        }
    }
    ctx.gpr[4] = frame.at(4u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[2] = object;
}
// 0x08AC1788 (a1 = a record table): its +0 header word and +2 16-bit count give the first record, and each
// record is read by 0x08AC26A4/0x08AC2690 into a stack slot and skipped by its +6 byte. A record whose slot
// reads 0x4E414D45 ("NAME") passes through 0x08AC2730/0x08AC2864 into a second slot, and when that answers
// non-negative 0x08AC2900's node answers; nothing found answers 0.
void func_08AC1788(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}});
    u32 cursor = load16(table) + table;
    u32 result = 0u;
    if (static_cast<s32>(load16(table + 2u)) > 0) {
        u32 index = 0u;
        for (;;) {
            ctx.gpr[4] = frame.at(0u);
            ctx.gpr[5] = cursor;
            call_here(rt, ctx, 0x08AC26A4u);
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08AC2690u);
            ++index;
            ctx.gpr[5] = frame.at(0u);
            ctx.gpr[6] = 0u;
            bool found = false;
            if (ctx.gpr[2] == ((0x4E41u << 16) | 0x4D45u)) { // "NAME"
                ctx.gpr[4] = frame.at(4u);
                call_here(rt, ctx, 0x08AC2730u);
                ctx.gpr[4] = frame.at(4u);
                call_here(rt, ctx, 0x08AC2864u);
                if (static_cast<s32>(ctx.gpr[2]) < 0) {
                    ctx.gpr[4] = frame.at(4u);
                    call_here(rt, ctx, 0x08AC26DCu);
                } else {
                    ctx.gpr[4] = frame.at(4u);
                    call_here(rt, ctx, 0x08AC2900u);
                    result = ctx.gpr[2];
                    found = true;
                    ctx.gpr[4] = frame.at(0u);
                    call_here(rt, ctx, 0x08AC26B4u);
                }
            }
            if (found) break;
            const u32 step = load8(cursor + 6u);
            ctx.gpr[4] = frame.at(0u);
            cursor += step;
            call_here(rt, ctx, 0x08AC26B4u);
            if (static_cast<s32>(index) >= static_cast<s32>(load16(table + 2u))) break;
        }
    }
    ctx.gpr[2] = result;
}
// 0x08AD3D7C (a0 = the object): its word +4 (the object's own address before a move) gives the displacement delta = object - old; the
// word +4 is then set to the object. With delta 0 it returns the old value. Otherwise words +0x14 and +0x1C are moved by delta when
// nonzero, 0x08AD3CFC(word +0x14 + 0x30*i, delta) runs for each of the count at +0x10, and each nonzero pointer in the array at
// +0x1C (count at +0x18) moves by delta and goes to 0x08AD3CDC. v0 = 0, except the delta-0 return.
void func_08AD3D7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    ctx.gpr[16] = object;
    const u32 old = word(rt, object + 0x4u);
    const u32 delta = object - old;
    ctx.gpr[18] = delta;
    ctx.gpr[2] = old;
    put(rt, object + 0x4u, object);
    if (delta == 0u) return;
    const u32 link = word(rt, object + 0x14u);
    if (link != 0u) put(rt, object + 0x14u, link + delta);
    const u32 count = word(rt, object + 0x10u);
    if (count != 0u) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            call_set(rt, ctx, 0x08AD3CFCu, {word(rt, object + 0x14u) + offset, delta});
            ++index;
            offset += 0x30u;
        } while (index < word(rt, object + 0x10u));
    }
    const u32 table = word(rt, object + 0x1Cu);
    if (table != 0u) put(rt, object + 0x1Cu, table + delta);
    if (word(rt, object + 0x18u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    u32 index = 0u;
    do {
        const u32 slot = word(rt, object + 0x1Cu) + (index << 2);
        const u32 pointer = word(rt, slot);
        ++index;
        if (pointer != 0u) put(rt, slot, delta + pointer);
        call_set(rt, ctx, 0x08AD3CDCu, {word(rt, slot), delta});
    } while (index < word(rt, object + 0x18u));
    ctx.gpr[2] = 0u;
}
// 0x08ADA778 (a0, a1 = an amount): 0x08AD9E74(a0, 0x08C90C74) answers an object; when it exists the amount
// is clamped through 0x08ADAA90's limits (a negative reading clears it), and a positive amount advances the
// object's +0x38 cursor by it, wrapped with its +0x2C period, and its +0x40 total, between 0x08AEB808 and
// 0x08AEB82C. Answers the clamped amount, or 0.
void func_08ADA778(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    u32 amount = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {18u, 0x8u}, {17u, 0x4u}, {31u, 0xCu}});
    ctx.gpr[5] = 0x08C90C74u;
    call_here(rt, ctx, 0x08AD9E74u);
    const u32 holder = ctx.gpr[2];
    ctx.gpr[2] = 0u;
    if (holder == 0u) return;
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08ADAA90u);
    bool valid;
    if (static_cast<s32>(amount) < static_cast<s32>(ctx.gpr[2])) {
        valid = static_cast<s32>(amount) >= 0;
    } else {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08ADAA90u);
        valid = static_cast<s32>(ctx.gpr[2]) >= 0;
    }
    if (!valid) amount = 0u;
    if (valid) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08ADAA90u);
        if (!(static_cast<s32>(amount) < static_cast<s32>(ctx.gpr[2]))) {
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x08ADAA90u);
            amount = ctx.gpr[2];
        }
    }
    ctx.gpr[2] = amount;
    if (static_cast<s32>(amount) <= 0) return;
    call_here(rt, ctx, 0x08AEB808u);
    const u32 period = word(rt, holder + 0x2Cu);
    u32 cursor = word(rt, holder + 0x38u) + amount;
    if (!(static_cast<s32>(cursor) < static_cast<s32>(period))) {
        cursor -= period;
        while (!(static_cast<s32>(cursor) < static_cast<s32>(period))) cursor -= period;
    }
    const u32 total = word(rt, holder + 0x40u) + amount;
    put(rt, holder + 0x38u, cursor);
    put(rt, holder + 0x40u, total);
    call_here(rt, ctx, 0x08AEB82Cu);
    ctx.gpr[2] = amount;
}
// 0x08AF5BF0 (a0 = the object, a1 = an index, a2 = the caller's record): the element at
// word[+0x9C] + index*0x80 carries three 16-bit child indices at +8, +6 and +0xA. Each non-negative one runs
// 0x08B4E734 and recurses (0x08AF5BF0) with a frame area around sp+0x40 and sp; 0x08AF5830 draws the element
// from its +0xC byte and the areas at +0x50, +0x40 and +0x5C; and the +0xA index also goes through
// 0x08B507B8 and 0x08B79BAC(word[object+0x50] + index*0x48, a2, 0x40).
void func_08AF5BF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xA0u); put(rt, frame.at(0x90u), G[20]); G[5] = G[5] << 7; G[20] = frame.at(0x40u); put(rt, frame.at(0x8Cu), G[19]); G[19] = G[4]; put(rt, frame.at(0x84u), G[17]); G[17] = G[6]; put(rt, frame.at(0x80u), G[16]); put(rt, frame.at(0x94u), G[31]); put(rt, frame.at(0x88u), G[18]); G[2] = word(rt, G[4] + 0x9Cu); G[4] = G[20]; G[16] = G[2] + G[5]; G[18] = sext(load16(G[16] + 8u), 16); G[5] = G[6]; if (static_cast<std::int32_t>(G[18]) >= 0) { call_here(rt, ctx, 0x08B4E734u); G[4] = G[19]; G[5] = G[18]; G[6] = G[20]; call_here(rt, ctx, 0x08AF5BF0u); } G[8] = load8(G[16] + 0xCu); G[5] = G[16] + 0x50u; G[4] = G[17]; G[7] = G[16] + 0x5Cu; G[6] = G[16] + 0x40u; call_here(rt, ctx, 0x08AF5830u); G[18] = sext(load16(G[16] + 6u), 16); G[4] = frame.at(0u); G[5] = G[17]; if (static_cast<std::int32_t>(G[18]) >= 0) { call_here(rt, ctx, 0x08B4E734u); G[4] = G[19]; G[5] = G[18]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08AF5BF0u); } G[2] = sext(load16(G[16] + 0xAu), 16); G[4] = G[17]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08B507B8u); G[4] = sext(load16(G[16] + 0xAu), 16); G[3] = word(rt, G[19] + 0x50u); G[5] = G[17]; G[2] = G[4] << 6; G[4] = G[4] << 3; G[4] += G[2]; G[4] = G[3] + G[4]; G[6] = 0x40u; call_here(rt, ctx, 0x08B79BACu); } G[20] = word(rt, frame.at(0x90u)); G[19] = word(rt, frame.at(0x8Cu)); G[18] = word(rt, frame.at(0x88u)); G[17] = word(rt, frame.at(0x84u)); G[16] = word(rt, frame.at(0x80u)); } } }
// Fills a table from a NULL-terminated array of 8-byte entries: when the count argument is 0 it counts the
// entries first (one 8-byte step per non-null entry); then for every index below the 16-bit count at +0x1E it
// takes the entry through 0x08C40B9C (array, count, entry) and, when that answers a node, stores the node's
// +4 word at index*4 in the table reached through the argument's +0x14.
void func_08AF92E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], argument = ctx.gpr[5], second = ctx.gpr[6], third = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {31u, 0x14u}, {16u, 0x0u}});
    ctx.gpr[20] = argument;
    ctx.gpr[19] = second;
    ctx.gpr[18] = object;
    ctx.gpr[17] = third;
    if (second == 0u) return;
    u32 count = third;
    if (third == 0u) {
        count = 0u;
        if (word(rt, second) != 0u) {
            u32 cursor = second, walker = second + 0x8u;
            for (;;) {
                const u32 entry = word(rt, walker);
                cursor += 0x8u;
                walker += 0x8u;
                if (entry == 0u) break;
            }
            count = sra(cursor - second, 3);
        }
        ctx.gpr[17] = count;
    }
    for (u32 index = 0u; index < load16(object + 0x1Eu); ++index) {
        const u32 entry = word(rt, (index << 3) + word(rt, object + 0x58u));
        const u32 node = call_set(rt, ctx, 0x08C40B9Cu, {second, count, entry});
        if (node != 0u) {
            const u32 table = word(rt, argument + 0x14u);
            put(rt, (index << 2) + table, word(rt, node + 0x4u));
        }
    }
    ctx.gpr[2] = 0u;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_271
} // namespace gt::game

#define HOT271(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_271::name, gt::ReturnKind::kind)
HOT271(0x088E1310u, func_088E1310, Word);
HOT271(0x08903208u, func_08903208, Word);
HOT271(0x08935D44u, func_08935D44, Word);
// HOT271(0x0898A220u, func_0898A220, Word);  // no comparable synthetic case yet
HOT271(0x089CE820u, func_089CE820, Word);
HOT271(0x089CFAB8u, func_089CFAB8, Word);
// HOT271(0x089FB168u, func_089FB168, Word);  // no comparable synthetic case yet
HOT271(0x08A08D14u, func_08A08D14, Word);
HOT271(0x08A129ECu, func_08A129EC, Word);
HOT271(0x08A3D494u, func_08A3D494, Word);
HOT271(0x08A471A0u, func_08A471A0, Word);
HOT271(0x08A47294u, func_08A47294, Word);
HOT271(0x08A69420u, func_08A69420, Word);
HOT271(0x08A8207Cu, func_08A8207C, Word);
HOT271(0x08AC1788u, func_08AC1788, Word);
HOT271(0x08AD3D7Cu, func_08AD3D7C, Word);
HOT271(0x08ADA778u, func_08ADA778, Word);
HOT271(0x08AF5BF0u, func_08AF5BF0, Word);
HOT271(0x08AF92E8u, func_08AF92E8, Word);
