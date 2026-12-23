// Hot batch 237: fifty-seven-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (handle-guarded calls through temporaries, check chains, destructors, table interpolation and sums).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_237 {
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

// Twelve checks on the object in a0, called in order with the object: answers 1 only when every one answers nonzero;
// the first 0 ends the sequence and answers 0.
void func_08934238(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[16] = object;
    static constexpr u32 checks[] = {0x089338C4u, 0x089339D4u, 0x08933A64u, 0x08933B0Cu, 0x08933BB4u, 0x08933C5Cu,
                                     0x08933EB0u, 0x08933FB8u, 0x08934090u, 0x089324DCu, 0x08934120u, 0x089341A0u};
    bool all = true;
    for (const u32 check : checks) {
        ctx.gpr[3] = 0u;
        if (call_set(rt, ctx, check, {object}) == 0u) {
            all = false;
            break;
        }
    }
    ctx.gpr[2] = all ? 1u : 0u;
    ctx.gpr[3] = ctx.gpr[2];
}
// With a positive count (a2): 0x088248E4 fills a temporary at sp+4 and the record it points to gives the handle (+0x14).
// The object in the slot at a3 gives the first value (its vtable's +0x3C method, called with the object), then 0x0885C2C0
// and 0x0885C164 work on handle and value, 0x08A97A6C runs on the temporary, and 0x08A5BAD8 / 0x08A5B9EC finish it.
void func_08827AB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 slot = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {18u, 0x18u}, {31u, 0x20u}, {17u, 0x14u}, {16u, 0x10u}});
    if (static_cast<s32>(count) > 0) {
        const u32 temp = frame.at(4u);
        call_set(rt, ctx, 0x088248E4u, {temp, ctx.gpr[5]});
        const u32 record = word(rt, temp);
        if (record == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
        const u32 handle = word(rt, record + 0x14u);
        call_set(rt, ctx, 0x08A5B9ECu, {temp});
        const u32 target = word(rt, slot);
        if (target == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B24u});
        const u32 method = word(rt, word(rt, target) + 0x3Cu);
        const u32 first = call_set(rt, ctx, method, {target});
        const u32 found = call_set(rt, ctx, 0x0885C2C0u, {handle, first});
        if (found != 0xFFFFFFFFu) call_set(rt, ctx, 0x0885C164u, {handle, found});
        call_set(rt, ctx, 0x08A97A6Cu, {frame.at(0u), (found + 1u) != 0u ? 1u : 0u});
        const u32 kept = word(rt, frame.at(0u));
        if (object != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {object, kept});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
}
// With a positive count (a2): from two entries on, the object in the slot at a3 (+4, then its vtable's +0x3C method) gives
// the middle value. 0x088297A8 fills a temporary at sp+0 from a1, 0x088294D0 turns its word into a handle, and the slot's
// object (+0, then its +0x3C method) goes to 0x0885F82C with the handle, its result and the middle value.
void func_0882A954(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 position = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 slot = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {31u, 0x20u}, {19u, 0x1Cu}, {16u, 0x10u}});
    if (static_cast<s32>(count) > 0) {
        u32 middle = 0u;
        if (static_cast<s32>(count) >= 2) {
            const u32 first = word(rt, slot + 4u);
            if (first == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
            middle = call_set(rt, ctx, word(rt, word(rt, first) + 0x3Cu), {first});
        }
        call_set(rt, ctx, 0x088297A8u, {frame.at(0u), position});
        const u32 result = word(rt, frame.at(0u));
        if (result == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
        const u32 handle = call_set(rt, ctx, 0x088294D0u, {result});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        const u32 target = word(rt, slot);
        if (target == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
        const u32 value = call_set(rt, ctx, word(rt, word(rt, target) + 0x3Cu), {target});
        call_set(rt, ctx, 0x0885F82Cu, {handle, value, middle});
    }
}
// Advances one animation step: 0x08B0979C / 0x08B099A4 turn the object into a frame index whose span (index
// times 0x3C) is compared with the counter at +0x56C. When the child at +0x538 answers its +0xBC hook, it runs
// the child's +0xA0 hook and the object's +0xA8 (only if the child answered) and +0xAC hooks and answers 6;
// when the span has outrun the counter it runs the object's +0x10 hook plus 0x08B0A998(0x1E) and answers 0,
// otherwise 5. The counter is bumped either way.
void func_088EC1A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[16] = object;
    const u32 id = call_set(rt, ctx, 0x08B0979Cu, {object, argument});
    const u32 scale = call_set(rt, ctx, 0x08B099A4u, {id, 0x1u});
    const u32 span = (scale << 6) - (scale << 2);
    ctx.gpr[17] = span;
    const u32 child = word(rt, object + 0x538u);
    const u32 first = call_set(rt, ctx, word(rt, word(rt, child) + 0xBCu), {child});
    u32 answer = 0u;
    if (first != 0u) {
        const u32 other_child = word(rt, object + 0x538u);
        const u32 second = call_set(rt, ctx, word(rt, word(rt, other_child) + 0xA0u), {other_child});
        if (second != 0u) call_set(rt, ctx, word(rt, word(rt, object) + 0xA8u), {object});
        call_set(rt, ctx, word(rt, word(rt, object) + 0xACu), {object});
        answer = 0x6u;
    } else if (span < word(rt, object + 0x56Cu)) {
        call_set(rt, ctx, word(rt, word(rt, object) + 0x10u), {object});
        call_set(rt, ctx, 0x08B0A998u, {0x1Eu});
    } else {
        answer = 0x5u;
    }
    put(rt, object + 0x56Cu, word(rt, object + 0x56Cu) + 1u);
    ctx.gpr[2] = answer;
}
// Tears down the object at a0: stores its vtable 0x08CC67B8, then calls the virtual method (at vtable +4) of each of
// the 44 entries at +0x8C + 4i and of those at +0x13C + 4i (nonzero only), then the virtual methods of the objects at
// +0x1EC and +0x1F0, then 0x08938FCC on the sub-objects at +0x2D0 and +0x1F4. Tail-calls 0x08B64654 with the object.
void func_08936FAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC67B8u; put(rt, frame.at(0xCu), G[19]); G[19] = G[4]; put(rt, frame.at(8u), G[18]); G[18] = 0x2Cu; put(rt, frame.at(4u), G[17]); G[17] = 0u; put(rt, frame.at(0u), G[16]); G[16] = G[4]; put(rt, frame.at(0x10u), G[31]); put(rt, G[4], G[2]); G[2] = word(rt, G[16] + 0x8Cu); for (;;) { G[17] += 1u; G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } G[2] = word(rt, G[16] + 0x13Cu); G[16] += 4u; G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } if (G[17] == G[18]) break; G[2] = word(rt, G[16] + 0x8Cu); } G[4] = word(rt, G[19] + 0x1ECu); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 4u); call_here(rt, ctx, G[2]); } G[4] = word(rt, G[19] + 0x1F0u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 4u); call_here(rt, ctx, G[2]); } G[4] = G[19] + 0x2D0u; call_here(rt, ctx, 0x08938FCCu); G[4] = G[19] + 0x1F4u; call_here(rt, ctx, 0x08938FCCu); G[4] = G[19]; G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } jump(ctx, 0x08B64654u); } }
void func_089FB48C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x50u); put(rt, frame.at(0x3Cu), G[19]); G[19] = frame.at(0xCu); put(rt, frame.at(0x38u), G[18]); G[18] = G[5]; put(rt, frame.at(0x34u), G[17]); G[17] = G[4]; put(rt, frame.at(0x30u), G[16]); put(rt, frame.at(0x40u), G[31]); G[16] = G[6]; call_here(rt, ctx, 0x089F9BFCu); G[4] = G[17] << 2; G[3] = word(rt, G[2]); G[2] = G[17] << 4; G[2] -= G[4]; G[3] += G[2]; G[4] = G[3]; G[5] = G[16]; if (G[3] != G[16]) call_here(rt, ctx, 0x08C0E654u); call_here(rt, ctx, 0x089F9E54u); G[16] = G[2]; G[5] = G[18]; G[4] = G[19]; call_here(rt, ctx, 0x08B88F44u); G[4] = G[16]; G[5] = G[19]; put(rt, frame.at(0x10u), G[17]); call_here(rt, ctx, 0x08C0DEF8u); G[5] = 0xFFFFFFFFu; G[6] = word(rt, frame.at(0xCu)); put(rt, frame.at(0x24u), G[3]); G[16] = G[6] - 0xCu; G[3] = load8(frame.at(0x24u)); put(rt, frame.at(4u), G[2]); G[4] = G[6] - 4u; put(rt, frame.at(0x20u), G[2]); G[2] = 0x08D74FD0u; store8(frame.at(8u), G[3]); if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[19] = word(rt, frame.at(0x3Cu)); G[18] = word(rt, frame.at(0x38u)); G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } } }
void func_08A083F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); G[20] = frame.at(4u); put(rt, frame.at(0x1Cu), G[19]); G[19] = G[4]; G[4] = G[20]; put(rt, frame.at(0x10u), G[16]); G[16] = G[6]; put(rt, frame.at(0x18u), G[18]); G[18] = 0xFFFFFFFFu; put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x24u), G[31]); G[17] = G[7]; call_here(rt, ctx, 0x08A08228u); { const bool none = static_cast<std::int32_t>(G[16]) <= 0; G[16] = word(rt, frame.at(4u)); if (!none) { G[16] = word(rt, G[17]); G[4] = 0x08CA90B8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[18] = G[2]; G[16] = word(rt, frame.at(4u)); } } G[4] = 0x08CA90C0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[18]; G[2] = word(rt, G[3] + 0x1B0u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[12] = ctx.fpr[0]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A87EECu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Table interpolation: the low 12 bits of a0 are a phase; phase >> 3 indexes a table of signed halfwords at 0x08CE019C
// and phase & 7 blends the two neighbours, low + ((high - low) * fraction >> 3). The table is read as is below 0x800
// (from 0x400 on, from the next entries), negated from 0x800 and read from the far end from 0xC00 on, as the original's
// four ranges do.
void func_08AF0E9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 table = 0x08CE019Cu;
    const u32 phase = ctx.gpr[4] & 0xFFFu;
    const u32 index = phase >> 3;
    const u32 fraction = phase & 7u;
    u32 low = 0u;
    u32 high = 0u;
    if (phase < 0x400u) {
        low = signed_half(rt, table + 2u * index);
        high = signed_half(rt, table + 2u * index + 2u);
    } else if (phase < 0x800u) {
        low = signed_half(rt, table + 2u * (0x100u - index));
        high = signed_half(rt, table + 2u * (0xFFu - index));
    } else if (phase < 0xC00u) {
        low = 0u - signed_half(rt, table + 2u * (index - 0x100u));
        high = 0u - signed_half(rt, table + 2u * (index - 0xFFu));
    } else {
        low = 0u - signed_half(rt, table + 2u * (0x200u - index));
        high = 0u - signed_half(rt, table + 2u * (0x1FFu - index));
    }
    ctx.gpr[2] = low + sra((high - low) * fraction, 3);
}
// Sums four 0x08BBBEC4 results (the a0 record's +0x00, +0x0C, +0x18, +0x24 against a1 +0x38/+0x50 and a2 +0x38/+0x50)
// and subtracts f12 times f14 clamped to [-f13, f13].
void func_08B061D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 record = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    const u32 partner = ctx.gpr[6];
    const float scale = ctx.fpr[12];
    const float bound = ctx.fpr[13];
    const float offset = ctx.fpr[14];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame,
                         {{31u, 0xCu}, {16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {52u, 0x10u}, {53u, 0x14u}, {54u, 0x18u},
                          {55u, 0x1Cu}, {56u, 0x20u}, {57u, 0x24u}});
    ctx.gpr[16] = record;
    ctx.gpr[17] = other;
    ctx.gpr[18] = partner;
    ctx.fpr[25] = scale;
    ctx.fpr[23] = bound;
    ctx.fpr[24] = offset;
    const auto distance = [&](u32 a, u32 b) {
        call_set(rt, ctx, 0x08BBBEC4u, {a, b});
        return ctx.fpr[0];
    };
    const float d1 = distance(record, other + 0x38u);
    const float d2 = distance(record + 0xCu, other + 0x50u);
    const float d3 = distance(record + 0x18u, partner + 0x38u);
    const float d4 = distance(record + 0x24u, partner + 0x50u);
    float clamped = -bound;
    if (!(offset < clamped)) clamped = offset;
    if (!(clamped < bound)) clamped = bound;
    ctx.fpr[1] = clamped;
    ctx.fpr[0] = ((d1 + d2) + (d3 + d4)) - clamped * scale;
}
// Runs 0x08B0CE58 and 0x08B15C84 on the temporary at sp+0, then 0x08B0EA48 with the record at a1. A record it answers gets
// the words of a2 (+0 and +4) into the temporary, 0x08B0DE3C, its +0x7C word cleared, and its +0xA8 block copied into the object
// (0x3C bytes), then 0x08B0EA58 on the record. 0x08B159F4 runs on the temporary last and the object is answered.
void func_08B15CB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 pair = ctx.gpr[6];
    GuestFrame frame(ctx, 0x150u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14Cu}, {18u, 0x148u}, {17u, 0x144u}, {16u, 0x140u}});
    call_here(rt, ctx, 0x08B0CE58u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B15C84u);
    ctx.gpr[5] = source;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B0EA48u);
    const u32 record = ctx.gpr[2];
    if (record != 0u) {
        const u32 pair_high = word(rt, pair + 4u);
        const u32 pair_low = word(rt, pair);
        ctx.gpr[4] = record;
        ctx.gpr[2] = 1u;
        put(rt, frame.at(0x124u), pair_high);
        put(rt, frame.at(0x120u), pair_low);
        store8(frame.at(0x10Cu), 1u);
        store8(frame.at(0x128u), 0u);
        put(rt, record + 0x7Cu, 0u);
        call_here(rt, ctx, 0x08B0DE3Cu);
        u32 from = record + 0xA8u;
        u32 to = object;
        const u32 end = record + 0xD8u;
        do {
            const u32 w0 = word(rt, from);
            const u32 w1 = word(rt, from + 4u);
            const u32 w2 = word(rt, from + 8u);
            const u32 w3 = word(rt, from + 0xCu);
            put(rt, to, w0);
            from += 0x10u;
            to += 0x10u;
            put(rt, to - 0xCu, w1);
            put(rt, to - 8u, w2);
            put(rt, to - 4u, w3);
        } while (from != end);
        const u32 tail_end = word(rt, from + 8u);
        const u32 tail_first = word(rt, from);
        const u32 tail_second = word(rt, from + 4u);
        put(rt, to + 8u, tail_end);
        put(rt, to, tail_first);
        put(rt, to + 4u, tail_second);
        ctx.gpr[2] = tail_end;
        ctx.gpr[3] = tail_first;
        ctx.gpr[4] = record;
        ctx.gpr[5] = tail_second;
        ctx.gpr[6] = from;
        ctx.gpr[7] = to;
        ctx.gpr[8] = end;
        call_here(rt, ctx, 0x08B0EA58u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B159F4u);
    ctx.gpr[2] = object;
}
// Runs 0x08B36018 on the frame with a1 = 0 and a2 = 0x4E8, then 0x08B7394C on the frame's 0x4E8 record (the object +1 is
// stored at sp+0x4D0). When that fails, or the word at sp+0xE90 is 2, the answer is 0. Otherwise the record's bytes at
// sp+0x4EC (8 bytes each, flags 1 and 2 take the word after them) are walked into the object at a1 (bytes at +0x4E0, words
// at +0x10 + 4i), its words and halfwords are copied from the frame, and the answer is the object at a1.
void func_08B73CB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0xEC0u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0xEB8u}, {17u, 0xEB4u}, {16u, 0xEB0u}});
    ctx.gpr[16] = object + 1u;
    ctx.gpr[17] = out;
    call_set(rt, ctx, 0x08B36018u, {frame.at(0u), 0u, 0x4E8u});
    put(rt, frame.at(0x4D0u), object + 1u);
    const u32 failed = call_set(rt, ctx, 0x08B7394Cu, {frame.at(0u), frame.at(0x4E8u)});
    const u32 kind = word(rt, frame.at(0xE90u));
    ctx.gpr[3] = kind;
    u32 answer = out;
    if (failed != 0u || kind == 2u) {
        answer = 0u;
    } else {
        const u32 end = frame.at(0xE84u);
        u32 source = frame.at(0x4ECu);
        u32 cell = out;
        u32 slot = out;
        do {
            const u32 flag = sext(load8(source), 8);
            store8(cell + 0x4E0u, flag);
            if (flag == 1u || flag == 2u) put(rt, slot + 0x10u, word(rt, source - 4u));
            else put(rt, slot + 0x10u, 0u);
            source += 8u;
            cell += 1u;
            slot += 4u;
        } while (source != end);
        put(rt, out + 8u, word(rt, frame.at(0xE84u)));
        store16(out + 0x4DCu, word(rt, frame.at(0xE88u)));
        store16(out + 0x4DEu, word(rt, frame.at(0xEA4u)));
        const u32 tail_v1 = word(rt, frame.at(0x4E4u));
        put(rt, out + 0xCu, tail_v1);
        put(rt, out + 4u, word(rt, frame.at(0xEACu)));
        ctx.gpr[3] = tail_v1;
    }
    ctx.gpr[2] = answer;
}
// Appends a 40-byte record to the vector at a0 (begin +0, end +4, capacity +8). When a1 is the end and there is room, it
// builds the record from a2 (vtable 0x08CCE6E0, then a2's words; an end of 0 gets no record) and moves the end on by
// 0x28; otherwise it grows the vector through 0x08BF5120. Answers the address of element (a1 - begin) / 40.
void func_08BF5450(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 vector = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 index = sra(position - word(rt, vector), 3) * 0xCCCCCCCDu;
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[16] = vector;
    ctx.gpr[17] = index;
    const u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u) && end == position) {
        if (end != 0u) {
            put(rt, end + 4u, word(rt, source + 4u));
            put(rt, end + 8u, word(rt, source + 8u));
            for (u32 offset = 0xCu; offset <= 0x1Cu; offset += 4u) put(rt, end + offset, word(rt, source + offset));
            put(rt, end, 0x08CCE6E0u);
            put(rt, end + 0x24u, word(rt, source + 0x24u));
            put(rt, end + 0x20u, word(rt, source + 0x20u));
        }
        put(rt, vector + 4u, end + 0x28u);
    } else {
        call_here(rt, ctx, 0x08BF5120u);
    }
    ctx.gpr[2] = word(rt, vector) + index * 40u;
    ctx.gpr[3] = index << 5;
}
// Runs 0x08B65660 on the block at +0xB0 of the object, then writes the table at 0x08CDC420's entries into the object and
// the block (vtable words, and the sub-record words at the offsets the table gives), clears the block's +0x70..+0x84 fields,
// runs 0x08C771D4 on the +0xC record and answers 0x08C54A7C on the block with the record.
void func_08C7A14C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 block = object + 0xB0u;
    const u32 record = object + 0xCu;
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    call_set(rt, ctx, 0x08B65660u, {block});
    const u32 table = 0x08CDC420u;
    const u32 entry_a = word(rt, table + 8u);
    const u32 entry_b = word(rt, table + 0x10u);
    const u32 entry_c = word(rt, table + 4u);
    store8(block + 0x74u, 0u);
    const u32 slot_a = object + word(rt, entry_a - 0xCu);
    put(rt, object + 4u, 0u);
    const u32 slot_b = object + word(rt, entry_b - 0xCu);
    const u32 slot_c = object + word(rt, entry_c - 0xCu);
    const u32 w18 = word(rt, table + 0x18u);
    const u32 w0c = word(rt, table + 0xCu);
    const u32 w14 = word(rt, table + 0x14u);
    put(rt, slot_a, w0c);
    put(rt, slot_b + 8u, w14);
    put(rt, slot_c, w18);
    put(rt, object, 0x08CDC454u);
    put(rt, block, 0x08CDC47Cu);
    put(rt, object + 8u, 0x08CDC468u);
    put(rt, block + 0x70u, 0u);
    store8(block + 0x75u, 0u);
    put(rt, block + 0x78u, 0u);
    put(rt, block + 0x7Cu, 0u);
    put(rt, block + 0x80u, 0u);
    put(rt, block + 0x84u, 0u);
    call_set(rt, ctx, 0x08C771D4u, {record, slot_c, w0c, w14, w18});
    call_set(rt, ctx, 0x08C54A7Cu, {block, record});
}
// 0x08C56804 (a0 = the object, a1 = a signed byte): the object's +4 word is cleared and 0x08C55FDC(frame, object, 1) is run; when the frame's first
// byte is zero the object is returned. Otherwise the object's stream at +0x78 (through the object's vtable's -0xC adjust) is inspected: with room
// left (word +4 < word +8) the byte before the end is dropped when it matches the argument; when not, the stream's virtual +0x2C is called with the
// argument's low byte. A -1 answer from it runs 0x08C54CFC(object + adjust, word +0x14 | 1) first. The object is the return value.
void func_08C56804(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 value = sext(ctx.gpr[5], 8);
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    ctx.gpr[16] = object;
    ctx.gpr[17] = value;
    put(rt, object + 0x4u, 0u);
    call_set(rt, ctx, 0x08C55FDCu, {frame.at(0x0u), object, 0x1u});
    if (load8(frame.at(0x0u)) == 0u) {
        ctx.gpr[2] = object;
        return;
    }
    const u32 vtable = word(rt, object);
    const u32 adjust = word(rt, vtable - 0xCu);
    const u32 stream = word(rt, object + adjust + 0x78u);
    // A stream with no room left calls its virtual +0x2C; a null one only runs the failure path.
    const auto fail = [&](u32 slot) {
        const u32 base = object + slot;
        call_set(rt, ctx, 0x08C54CFCu, {base, word(rt, base + 0x14u) | 0x1u});
        ctx.gpr[2] = object;
    };
    if (stream == 0u) {
        fail(adjust);
        return;
    }
    const u32 position = word(rt, stream + 0x4u);
    const u32 end = word(rt, stream + 0x8u);
    if (position < end) {
        if (sext(load8(end - 1u), 8) == value) {
            put(rt, stream + 0x8u, end - 1u);
            ctx.gpr[2] = object;
            return;
        }
    }
    const u32 result = call_set(rt, ctx, word(rt, word(rt, stream) + 0x2Cu), {stream, value & 0xFFu});
    if (result == 0xFFFFFFFFu) {
        fail(word(rt, word(rt, object) - 0xCu));
        return;
    }
    ctx.gpr[2] = object;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_237
} // namespace gt::game

#define HOT237(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_237::name, gt::ReturnKind::kind)
HOT237(0x08934238u, func_08934238, Word);
HOT237(0x08827AB4u, func_08827AB4, Word);
HOT237(0x0882A954u, func_0882A954, Word);
HOT237(0x088EC1A8u, func_088EC1A8, Word);
// HOT237(0x08936FACu, func_08936FAC, Word);  // no comparable synthetic case yet
// HOT237(0x089FB48Cu, func_089FB48C, Word);  // no comparable synthetic case yet
// HOT237(0x08A083F0u, func_08A083F0, Word);  // no comparable synthetic case yet
HOT237(0x08AF0E9Cu, func_08AF0E9C, Word);
HOT237(0x08B061D8u, func_08B061D8, Float);
HOT237(0x08B15CB8u, func_08B15CB8, Word);
HOT237(0x08B73CB8u, func_08B73CB8, Word);
HOT237(0x08BF5450u, func_08BF5450, Word);
HOT237(0x08C7A14Cu, func_08C7A14C, Word);
HOT237(0x08C56804u, func_08C56804, Word);
