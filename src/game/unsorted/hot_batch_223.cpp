// Hot batch 223: sixty-one- to sixty-four-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_223 {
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
    if (!(value >= -2237483648.0f && value < 2237483648.0f)) return 0x7FFFFFFF;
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

// Slot lookup shared by the family of functions below (each passes its second flag and slot). object = a0. When object[0] is a
// pointer p, the first slot is what the vtable[8] method of p returns (p is the argument). Otherwise the flag at 0x08D75290
// decides: when it is clear, func_08B6441C checks it, and a nonzero answer clears the slot 0x08D75878 (its three words) and
// calls func_08B64494 on the flag. The first slot is then 0x08D75878. The second flag decides the same way for the slot given:
// when it is clear, func_08B6441C checks it, and a nonzero answer clears the slot and calls func_08B64494 on it. v0 = object[0]
// + 4 when the first slot is the given slot, else 0. v1 is the last value the code left in it.
void slot_lookup(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t flag, std::uint32_t slot) {
    constexpr std::uint32_t kFirstFlag = 0x08D75290u;
    constexpr std::uint32_t kFirstSlot = 0x08D75878u;
    constexpr std::uint32_t kCheck = 0x08B6441Cu;
    constexpr std::uint32_t kClear = 0x08B64494u;

    const std::uint32_t object = ctx.gpr[4];
    if (object == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    std::uint32_t first = 0u;
    const std::uint32_t pointer = word(rt, object);
    if (pointer != 0u) {
        const std::uint32_t vtable = word(rt, pointer);
        const std::uint32_t method = word(rt, vtable + 8u);
        ctx.gpr[2] = method;
        ctx.gpr[3] = vtable;
        ctx.gpr[4] = pointer;
        call_here(rt, ctx, method);
        first = ctx.gpr[2];
    } else {
        if (sext(rt.memory().load8(kFirstFlag), 8) == 0u) {
            ctx.gpr[4] = kFirstFlag;
            call_here(rt, ctx, kCheck);
            if (ctx.gpr[2] != 0u) {
                put(rt, kFirstSlot + 4u, 0u);
                put(rt, kFirstSlot + 8u, 0u);
                put(rt, kFirstSlot, 0u);
                ctx.gpr[4] = kFirstFlag;
                call_here(rt, ctx, kClear);
            }
        }
        first = kFirstSlot;
    }

    std::uint32_t v1 = sext(rt.memory().load8(flag), 8);
    if (v1 == 0u) {
        ctx.gpr[4] = flag;
        call_here(rt, ctx, kCheck);
        if (ctx.gpr[2] != 0u) {
            put(rt, slot + 8u, 0u);
            put(rt, slot + 4u, 0u);
            put(rt, slot, 0u);
            ctx.gpr[4] = flag;
            call_here(rt, ctx, kClear);
        }
        v1 = ctx.gpr[3];
    }
    ctx.gpr[2] = first == slot ? word(rt, object) + 4u : 0u;
    ctx.gpr[3] = v1;
}

// Body shared by the nine float-slot functions below: object = a0, mode = a2, target = a3. Mode 0 asks func_0897E844 for a
// slot, reads its float at +offset and fills the two slots of the pair (the object is copied to the second one when it
// differs). Mode 1 calls the method at vtable[0x54] of target's object and stores its float result at the slot's +offset.
// Any other mode returns 1.
void float_slot(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::uint32_t first_callee,
                std::uint32_t missing_a, std::uint32_t missing_b, std::uint32_t offset) {
    constexpr std::uint32_t kReportMissing = 0x08A5BB7Cu;
    constexpr std::uint32_t kCopy = 0x08A5BAD8u;
    constexpr std::uint32_t kFill = 0x08A87EECu;
    constexpr std::uint32_t kRelease = 0x08A5B9ECu;

    const std::uint32_t object = ctx.gpr[4];
    const std::uint32_t target = ctx.gpr[7];
    if (ctx.gpr[6] == 0u) {
        ctx.gpr[4] = frame.at(4u);
        call_here(rt, ctx, first_callee);
        const std::uint32_t pointer = word(rt, frame.at(4u));
        if (pointer == 0u) {
            ctx.gpr[4] = missing_a;
            call_here(rt, ctx, kReportMissing);
        }
        ctx.fpr[12] = float_at(rt, pointer + offset);
        const std::uint32_t fill = frame.at(8u);
        ctx.gpr[4] = fill;
        call_here(rt, ctx, kFill);
        ctx.gpr[5] = word(rt, frame.at(8u));
        if (object != fill) {
            ctx.gpr[4] = object;
            call_here(rt, ctx, kCopy);
        }
        ctx.gpr[4] = fill;
        call_here(rt, ctx, kRelease);
        ctx.gpr[4] = frame.at(4u);
        call_here(rt, ctx, kRelease);
    } else if (ctx.gpr[6] == 1u) {
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, first_callee);
        const std::uint32_t slot = word(rt, frame.at(0u));
        if (slot == 0u) {
            ctx.gpr[4] = missing_a;
            call_here(rt, ctx, kReportMissing);
        }
        const std::uint32_t pointer = word(rt, target);
        if (pointer == 0u) {
            ctx.gpr[4] = missing_b;
            call_here(rt, ctx, kReportMissing);
        }
        ctx.gpr[3] = word(rt, pointer);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x54u);
        ctx.gpr[4] = pointer;
        call_here(rt, ctx, ctx.gpr[2]);
        put_float(rt, slot + offset, ctx.fpr[0]);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, kRelease);
    } else {
        ctx.gpr[2] = 1u;
    }
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08B9C7D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D75798u), 8); G[18] = 0x08D75798u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D757DCu; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D757DCu, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D757DCu; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_0898037C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0897E844u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x200u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0897E844u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA3390u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x200u, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_0899C558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CA482Cu; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x089B9E60u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x0899CD50u; call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x0899CE20u; call_here(rt, ctx, 0x08B8A004u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08BA0394(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D757C8u), 8); G[18] = 0x08D757C8u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D757E8u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D757E8u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D757E8u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BA04F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D75790u), 8); G[18] = 0x08D75790u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D757F4u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D757F4u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D757F4u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BA0654(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D75708u), 8); G[18] = 0x08D75708u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D75800u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D75800u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D75800u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BA07B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D75780u), 8); G[18] = 0x08D75780u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D7580Cu; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D7580Cu, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D7580Cu; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BA0914(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D75778u), 8); G[18] = 0x08D75778u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D75818u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D75818u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D75818u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BA0A74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D75770u), 8); G[18] = 0x08D75770u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D75824u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D75824u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D75824u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BA0BD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D75768u), 8); G[18] = 0x08D75768u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D75830u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D75830u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D75830u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BA0E34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D75788u), 8); G[18] = 0x08D75788u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D75848u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D75848u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D75848u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BA0F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D75760u), 8); G[18] = 0x08D75760u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D75854u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D75854u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D75854u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BA10F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D75758u), 8); G[18] = 0x08D75758u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D75860u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D75860u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D75860u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BA1254(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D757B8u), 8); G[18] = 0x08D757B8u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D7586Cu; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D7586Cu, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D7586Cu; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BBE2D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D762D8u), 8); G[18] = 0x08D762D8u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D76388u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D76388u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D76388u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BC9F18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D76380u), 8); G[18] = 0x08D76380u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D76394u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D76394u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D76394u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 8u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BCA078(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D76378u), 8); G[18] = 0x08D76378u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D763A0u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D763A0u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D763A0u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 8u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BCA1D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D76370u), 8); G[18] = 0x08D76370u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D763ACu; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D763ACu, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D763ACu; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BCA338(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D76368u), 8); G[18] = 0x08D76368u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D763B8u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D763B8u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D763B8u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BCA498(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D76360u), 8); G[18] = 0x08D76360u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D763C4u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D763C4u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D763C4u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
// func_08BCA5F8(object = a0): the slot lookup of the family with flag 0x08d76358 and slot 0x08D763D0 (second flag and slot; see slot_lookup).
void func_08BCA5F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    slot_lookup(rt, ctx, 0x08D76358u, 0x08D763D0u);
}

// func_08BCA758(object = a0): the slot lookup of the family with flag 0x08d76350 and slot 0x08D763DC (second flag and slot; see slot_lookup).
void func_08BCA758(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    slot_lookup(rt, ctx, 0x08D76350u, 0x08D763DCu);
}

// func_08BCA8B8(object = a0): the slot lookup of the family with flag 0x08d76348 and slot 0x08D763E8 (second flag and slot; see slot_lookup).
void func_08BCA8B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    slot_lookup(rt, ctx, 0x08D76348u, 0x08D763E8u);
}

// func_08BCAA18(object = a0): the slot lookup of the family with flag 0x08d76340 and slot 0x08D763F4 (second flag and slot; see slot_lookup).
void func_08BCAA18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    slot_lookup(rt, ctx, 0x08D76340u, 0x08D763F4u);
}

// func_08BCAB78(object = a0): the slot lookup of the family with flag 0x08d76338 and slot 0x08D76400 (second flag and slot; see slot_lookup).
void func_08BCAB78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    slot_lookup(rt, ctx, 0x08D76338u, 0x08D76400u);
}

// func_08BCACD8(object = a0): the slot lookup of the family with flag 0x08d762d0 and slot 0x08D7640C (second flag and slot; see slot_lookup).
void func_08BCACD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    slot_lookup(rt, ctx, 0x08D762D0u, 0x08D7640Cu);
}

// func_08BCAE38(object = a0): the slot lookup of the family with flag 0x08d762c8 and slot 0x08D76418 (second flag and slot; see slot_lookup).
void func_08BCAE38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    slot_lookup(rt, ctx, 0x08D762C8u, 0x08D76418u);
}

// func_08BCAF98(object = a0): the slot lookup of the family with flag 0x08d762b8 and slot 0x08D76424 (second flag and slot; see slot_lookup).
void func_08BCAF98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    slot_lookup(rt, ctx, 0x08D762B8u, 0x08D76424u);
}

// func_08BCB0F8(object = a0): the slot lookup of the family with flag 0x08d762b0 and slot 0x08D76430 (second flag and slot; see slot_lookup).
void func_08BCB0F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    slot_lookup(rt, ctx, 0x08D762B0u, 0x08D76430u);
}

// func_08BCB258(object = a0): the slot lookup of the family with flag 0x08d762c0 and slot 0x08D7643C (second flag and slot; see slot_lookup).
void func_08BCB258(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    slot_lookup(rt, ctx, 0x08D762C0u, 0x08D7643Cu);
}

// func_08C4E6B0(object = a0): the slot lookup of the family with flag 0x08d77378 and slot 0x08D77380 (second flag and slot; see slot_lookup).
void func_08C4E6B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    slot_lookup(rt, ctx, 0x08D77378u, 0x08D77380u);
}

// func_08981438(object = a0, mode = a2, target = a3): the float-slot body with first callee 0x0897E844, float at +0x1AC
// (see float_slot).
void func_08981438(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    float_slot(rt, ctx, frame, 0x0897E844u, 0x08CA3400u, 0x08CA3390u, 0x1ACu);
}

// func_0898152C(object = a0, mode = a2, target = a3): the float-slot body with first callee 0x0897E844, float at +0x1B0
// (see float_slot).
void func_0898152C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    float_slot(rt, ctx, frame, 0x0897E844u, 0x08CA3400u, 0x08CA3390u, 0x1B0u);
}

// func_08981810(object = a0, mode = a2, target = a3): the float-slot body with first callee 0x0897E844, float at +0x138
// (see float_slot).
void func_08981810(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    float_slot(rt, ctx, frame, 0x0897E844u, 0x08CA3400u, 0x08CA3390u, 0x138u);
}

// func_08981B28(object = a0, mode = a2, target = a3): the float-slot body with first callee 0x0897E844, float at +0x160
// (see float_slot).
void func_08981B28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    float_slot(rt, ctx, frame, 0x0897E844u, 0x08CA3400u, 0x08CA3390u, 0x160u);
}

// func_0898C258(object = a0, mode = a2, target = a3): the float-slot body with first callee 0x089896CC, float at +0x1AC
// (see float_slot).
void func_0898C258(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    float_slot(rt, ctx, frame, 0x089896CCu, 0x08CA39F0u, 0x08CA39E8u, 0x1ACu);
}

// func_0898C34C(object = a0, mode = a2, target = a3): the float-slot body with first callee 0x089896CC, float at +0x1B0
// (see float_slot).
void func_0898C34C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    float_slot(rt, ctx, frame, 0x089896CCu, 0x08CA39F0u, 0x08CA39E8u, 0x1B0u);
}

// func_0898C630(object = a0, mode = a2, target = a3): the float-slot body with first callee 0x089896CC, float at +0x138
// (see float_slot).
void func_0898C630(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    float_slot(rt, ctx, frame, 0x089896CCu, 0x08CA39F0u, 0x08CA39E8u, 0x138u);
}

// func_0898C948(object = a0, mode = a2, target = a3): the float-slot body with first callee 0x089896CC, float at +0x160
// (see float_slot).
void func_0898C948(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    float_slot(rt, ctx, frame, 0x089896CCu, 0x08CA39F0u, 0x08CA39E8u, 0x160u);
}

// func_0898F26C(object = a0, mode = a2, target = a3): the float-slot body with first callee 0x0898E170, float at +0x1EC
// (see float_slot).
void func_0898F26C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    float_slot(rt, ctx, frame, 0x0898E170u, 0x08CA3CB8u, 0x08CA3C7Cu, 0x1ECu);
}
void func_0898F360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0898E170u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x1F0u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0898E170u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA3C7Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x1F0u, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_0898F644(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0898E170u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x178u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0898E170u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA3C7Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x178u, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_0898F95C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0898E170u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x1A0u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0898E170u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA3C7Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x1A0u, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_089954A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08995460u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA4294u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x128u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x08995460u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA4294u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA4208u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x128u, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_089F0F5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CA8058u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x089FD934u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x089F1468u; call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x089F15E4u; call_here(rt, ctx, 0x08B8A004u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_089FD1BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CA878Cu; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x089BA3DCu); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x089FCE88u; call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x089FD0D8u; call_here(rt, ctx, 0x08B8A004u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08A0EF38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CA95E0u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x08A0EE9Cu; call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CA95ECu; G[6] = 0x08A0EBF4u; call_here(rt, ctx, 0x08B87108u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08A11D04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CA98D8u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08965418u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x08A11C60u; call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x08A11A98u; call_here(rt, ctx, 0x08B8A004u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08A442DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CADD98u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CADDA0u; G[6] = 0x08A4412Cu; call_here(rt, ctx, 0x08B86FB0u); G[4] = G[18]; G[5] = 0x08CADDA8u; G[6] = 0x08A43F60u; call_here(rt, ctx, 0x08B86FB0u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08A55774(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CAF654u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A5261Cu); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x08A555F0u; call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x08A55398u; call_here(rt, ctx, 0x08B8A004u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08A58CE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CAF8D8u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A5261Cu); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x08A59014u; call_here(rt, ctx, 0x08BFD550u); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x08A58C2Cu; call_here(rt, ctx, 0x08B8A004u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08A8964C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CB1A40u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A719ACu); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x08A89528u; call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CB1A4Cu; G[6] = 0x08A89750u; call_here(rt, ctx, 0x08B87108u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08AB4EE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CB3E70u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CB3E78u; G[6] = 0x08AB4E18u; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08CB3E80u; G[6] = 0x08AB4CECu; call_here(rt, ctx, 0x08B87108u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_223
} // namespace gt::game

#define HOT223(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_223::name, gt::ReturnKind::kind)
HOT223(0x08B9C7D4u, func_08B9C7D4, Word);
HOT223(0x0898037Cu, func_0898037C, Word);
HOT223(0x0899C558u, func_0899C558, Word);
HOT223(0x08BA0394u, func_08BA0394, Word);
HOT223(0x08BA04F4u, func_08BA04F4, Word);
HOT223(0x08BA0654u, func_08BA0654, Word);
HOT223(0x08BA07B4u, func_08BA07B4, Word);
HOT223(0x08BA0914u, func_08BA0914, Word);
HOT223(0x08BA0A74u, func_08BA0A74, Word);
HOT223(0x08BA0BD4u, func_08BA0BD4, Word);
HOT223(0x08BA0E34u, func_08BA0E34, Word);
HOT223(0x08BA0F94u, func_08BA0F94, Word);
HOT223(0x08BA10F4u, func_08BA10F4, Word);
HOT223(0x08BA1254u, func_08BA1254, Word);
HOT223(0x08BBE2D0u, func_08BBE2D0, Word);
HOT223(0x08BC9F18u, func_08BC9F18, Word);
HOT223(0x08BCA078u, func_08BCA078, Word);
HOT223(0x08BCA1D8u, func_08BCA1D8, Word);
HOT223(0x08BCA338u, func_08BCA338, Word);
HOT223(0x08BCA498u, func_08BCA498, Word);
HOT223(0x08BCA5F8u, func_08BCA5F8, Word);
HOT223(0x08BCA758u, func_08BCA758, Word);
HOT223(0x08BCA8B8u, func_08BCA8B8, Word);
HOT223(0x08BCAA18u, func_08BCAA18, Word);
HOT223(0x08BCAB78u, func_08BCAB78, Word);
HOT223(0x08BCACD8u, func_08BCACD8, Word);
HOT223(0x08BCAE38u, func_08BCAE38, Word);
HOT223(0x08BCAF98u, func_08BCAF98, Word);
HOT223(0x08BCB0F8u, func_08BCB0F8, Word);
HOT223(0x08BCB258u, func_08BCB258, Word);
HOT223(0x08C4E6B0u, func_08C4E6B0, Word);
HOT223(0x08981438u, func_08981438, Word);
HOT223(0x0898152Cu, func_0898152C, Word);
HOT223(0x08981810u, func_08981810, Word);
HOT223(0x08981B28u, func_08981B28, Word);
HOT223(0x0898C258u, func_0898C258, Word);
HOT223(0x0898C34Cu, func_0898C34C, Word);
HOT223(0x0898C630u, func_0898C630, Word);
HOT223(0x0898C948u, func_0898C948, Word);
HOT223(0x0898F26Cu, func_0898F26C, Word);
HOT223(0x0898F360u, func_0898F360, Word);
HOT223(0x0898F644u, func_0898F644, Word);
HOT223(0x0898F95Cu, func_0898F95C, Word);
HOT223(0x089954A0u, func_089954A0, Word);
HOT223(0x089F0F5Cu, func_089F0F5C, Word);
HOT223(0x089FD1BCu, func_089FD1BC, Word);
HOT223(0x08A0EF38u, func_08A0EF38, Word);
HOT223(0x08A11D04u, func_08A11D04, Word);
HOT223(0x08A442DCu, func_08A442DC, Word);
HOT223(0x08A55774u, func_08A55774, Word);
HOT223(0x08A58CE8u, func_08A58CE8, Word);
HOT223(0x08A8964Cu, func_08A8964C, Word);
HOT223(0x08AB4EE8u, func_08AB4EE8, Word);
