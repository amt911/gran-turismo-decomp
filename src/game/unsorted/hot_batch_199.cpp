// Hot batch 199: thirty-four-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_199 {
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
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// Resolves a pointer to member function stored as (adjustment * 2 + is_virtual) at `packed_at` and the function / vtable offset at
// `function_at` of `self`, for the object `base`: returns the function to call and sets `object` to the adjusted object.
u32 resolve_member(psprecomp::Runtime &rt, u32 self, u32 packed_at, u32 function_at, u32 base, u32 &object) {
    const u32 packed = word(rt, self + packed_at);
    const u32 function = word(rt, self + function_at);
    object = base + static_cast<u32>(static_cast<s32>(packed) >> 1);
    if ((packed & 1u) == 0u) return function;
    return word(rt, word(rt, object) + function);
}
// Two pointers to member function chained: the first (self + 0x14 / 0x18) is called on a1, and its result is the object for the
// second (self + 0x1C / 0x20), which is tail called. a0 = self, a1 = the first object.
void call_member_chain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 target;
    {
        GuestFrame frame(ctx, 0x10u);
        u32 first_object;
        const u32 first = resolve_member(rt, self, 0x18u, 0x14u, ctx.gpr[5], first_object);
        ctx.gpr[6] = word(rt, self + 0x14u);
        ctx.gpr[7] = first;
        ctx.gpr[4] = first_object;
        const u32 result = call_indirect(rt, ctx, first, {first_object});
        u32 second_object;
        target = resolve_member(rt, self, 0x20u, 0x1Cu, result, second_object);
        ctx.gpr[4] = second_object;
        ctx.gpr[5] = result;
        ctx.gpr[25] = target;
        ctx.gpr[2] = target;
    }
    tail_call(ctx, target, {ctx.gpr[4], ctx.gpr[5]});
}
// Four words (a0..a3) are spilled to a frame, 0x08B72314 reads each pair (frame +0 with +0x10, +8 with +0x28); when both results
// are at least 2, 0x08B72440(first, second) decides, else the answer is 1.
void compare_spilled_pairs(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 first = frame.at(0x10u);
    const u32 second = frame.at(0x28u);
    put(rt, frame.at(0u), ctx.gpr[4]);
    put(rt, frame.at(4u), ctx.gpr[5]);
    put(rt, frame.at(8u), ctx.gpr[6]);
    put(rt, frame.at(0xCu), ctx.gpr[7]);
    call(rt, ctx, 0x08B72314u, {frame.at(0u), first});
    call(rt, ctx, 0x08B72314u, {frame.at(8u), second});
    u32 answer = 1u;
    if (word(rt, first) >= 2u && word(rt, second) >= 2u) answer = call(rt, ctx, 0x08B72440u, {first, second});
    ctx.gpr[3] = answer;
    ctx.gpr[2] = answer;
}
// A destructor: set the vtable and, when the byte at +0x43 is set, release the objects at +8 / +0x14 / +0x1C / +0x24 (0x08B61FC0),
// then continue into 0x08B5C280(self).
void release_four_then_base(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owns = rt.memory().load8(self + 0x43u);
        put(rt, self, vtable);
        ctx.gpr[2] = vtable;
        ctx.gpr[3] = owns;
        if (owns != 0u) {
            for (const u32 offset : {0x8u, 0x14u, 0x1Cu, 0x24u}) {
                const u32 object = word(rt, self + offset);
                ctx.gpr[2] = object;
                ctx.gpr[4] = object;
                if (object != 0u) call(rt, ctx, 0x08B61FC0u, {object});
            }
        }
        ctx.gpr[4] = self;
    }
    tail_call(ctx, 0x08B5C280u, {self});
}
// a0 = self, a1 = a destination string: the 64-bit value at +0x18 / +0x1C goes through `transform(lo, hi, 0, 0x3FF00000)` and is
// written back; 0x08A8B098(scratch, lo, hi) builds a string from the old value, copied into a1 (0x08A5BAD8) unless it is a1 itself
// and released (0x08A5B9EC).
void rescale_and_describe(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 transform) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 low = word(rt, self + 0x18u);
    const u32 high = word(rt, self + 0x1Cu);
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0x3FF00000u;
    ctx.gpr[5] = high;
    ctx.gpr[4] = low;
    const GuestResult scaled = call_guest(rt, ctx, transform, {low, high, 0u, 0x3FF00000u}, {});
    put(rt, self + 0x18u, scaled.v0);
    put(rt, self + 0x1Cu, scaled.v1);
    ctx.gpr[2] = scaled.v0;
    ctx.gpr[3] = scaled.v1;
    ctx.gpr[6] = low;
    ctx.gpr[7] = high;
    call(rt, ctx, 0x08A8B098u, {frame.at(0u), high, low, high});
    ctx.gpr[4] = destination;
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// A guest call with the argument registers set as the original sets them before the jal; v0 / v1 / f0 afterwards are the callee's.
std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target,
                       std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08979738(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08978000u); G[4] = 0x08CA2F94u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08977760u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0898AEA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x089896CCu); G[4] = 0x08CA39F0u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08989414u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08BF8408(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
// func_08BF8408 with other constants:
void func_08B8CE80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
// func_08B8CE80 with other constants:
void func_08BF0390(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08BF3E1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08BFC928(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C05738(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C07784(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C0BF88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C0F294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C37200(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08BEB148(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08BEB69C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08BF2464(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08BF270C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08BF3738(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08BF69CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08BFC680(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C006CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C03CB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C04298(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C059E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C08A14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C0A274(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C0A7C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C10700(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C13508(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C2D004(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_0896DC4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x08969244u); G[4] = 0x08CA2880u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16] + 0x94u); G[4] = G[17]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C58E34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_four_then_base(rt, ctx, 0x08CDBAB8u);
}
void func_08B71980(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    compare_spilled_pairs(rt, ctx);
}
void func_0886DF08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[5] = 5u; G[17] = G[6]; G[16] = G[4]; call_here(rt, ctx, 0x0886A9A0u); G[4] = G[16]; if (G[2] == 0u) { G[5] = word(rt, G[16] + 0x70u); G[5] += 0x14u; call_here(rt, ctx, 0x0886AAA4u); } G[4] = word(rt, G[16] + 0x70u); G[5] = G[18]; G[6] = G[17]; G[4] += 0x14u; call_here(rt, ctx, 0x0886F874u); G[4] = G[16]; G[5] = 5u; G[3] = 1u; if (G[2] == 0u) { call_here(rt, ctx, 0x0886AA0Cu); G[3] = 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08980470(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x0897E844u); G[4] = 0x08CA3400u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0897E39Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089C0160(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x089BEE4Cu); G[4] = 0x08CA5EB4u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089BF490u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089C01E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x089BEE4Cu); G[4] = 0x08CA5EB4u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089BF4FCu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A358F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08A354ECu); G[4] = 0x08CACF04u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A34F08u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A396A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08A391F0u); G[4] = 0x08CAD378u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A38B2Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A3B050(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08A3A9D0u); G[4] = 0x08CAD544u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A3A318u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A3B0D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08A3A9D0u); G[4] = 0x08CAD544u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A3A310u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A3B2A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08A3A9D0u); G[4] = 0x08CAD544u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A3A328u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A7150C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08A70F28u); G[4] = 0x08CB0A14u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A7107Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A71594(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08A70F28u); G[4] = 0x08CB0A14u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A710DCu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089F2558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x089F2518u); G[4] = 0x08CA8158u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089F1764u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089F2A10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x089F2518u); G[4] = 0x08CA8158u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089F172Cu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089F2A98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x089F2518u); G[4] = 0x08CA8158u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089F1734u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089F2B20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x089F2518u); G[4] = 0x08CA8158u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089F173Cu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089F2BA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x089F2518u); G[4] = 0x08CA8158u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089F1744u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089F2C30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x089F2518u); G[4] = 0x08CA8158u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089F174Cu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Fetches an object through 0x089F2518 into a stack temporary, asserts it (0x08CA8158), converts it with 0x089F1754 and passes it to 0x08A6D2D4. The result is copied into a0 (0x08A5BAD8) unless a0 already is the temporary, and both temporaries are released (0x08A5B9EC).
void func_089F2CB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x089F2518u); G[4] = 0x08CA8158u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089F1754u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Same as func_089F2CB8, with 0x089F175C for the conversion.
void func_089F2D40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x089F2518u); G[4] = 0x08CA8158u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089F175Cu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C02570(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C104F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C13DF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C13F8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
void func_08C140E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_member_chain(rt, ctx);
}
// Gets an object through 0x089BA1E4 into a stack temporary, asserts it (0x08CA5C04), stores its +0x1C field into the out cell via 0x08A76AAC, copies it into a0 (0x08A5BAD8) unless a0 is the cell, and releases both cells (0x08A5B9EC).
void func_089BA2F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x089BA1E4u); G[4] = 0x08CA5C04u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[17]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Gets an object through 0x089BB3A8 into a stack temporary, asserts it (0x08CA5CB0), stores its +0x54 field through 0x08A76AAC, copies it into a0 (0x08A5BAD8) unless a0 is the cell, and releases both cells (0x08A5B9EC).
void func_089BBD28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x089BB3A8u); G[4] = 0x08CA5CB0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16] + 0x54u); G[4] = G[17]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Gets an object through 0x089BB3A8 into a stack temporary, asserts it (0x08CA5CB0), stores its +0x50 field through 0x08A76AAC, copies it into a0 (0x08A5BAD8) unless a0 is the cell, and releases both cells (0x08A5B9EC).
void func_089BBDB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x089BB3A8u); G[4] = 0x08CA5CB0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16] + 0x50u); G[4] = G[17]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Gets an object through 0x08A0FD80 into a stack temporary, asserts it (0x08CA97A4), stores its +0x50 field through 0x08A76AAC, copies it into a0 (0x08A5BAD8) unless a0 is the cell, and releases both cells (0x08A5B9EC).
void func_08A103E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x08A0FD80u); G[4] = 0x08CA97A4u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16] + 0x50u); G[4] = G[17]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C58EBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_four_then_base(rt, ctx, 0x08CDBAB8u);
}
void func_08C58FD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_four_then_base(rt, ctx, 0x08CDBAC8u);
}
void func_08C5905C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_four_then_base(rt, ctx, 0x08CDBAC8u);
}
void func_08B71A08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    compare_spilled_pairs(rt, ctx);
}
void func_08B71BD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    compare_spilled_pairs(rt, ctx);
}
void func_08B71C58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    compare_spilled_pairs(rt, ctx);
}
// Calls 0x0886A9A0(self, 5); if that returns 0, 0x0886AAA4(self, field +0x70, + 0x64) first. Then 0x0886F874 on field +0x70 + 0x64: returns 1 when it is nonzero, else calls 0x0886AA0C(self, 5) and returns 0.
void func_0886EB48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[5] = 5u; G[17] = G[6]; G[16] = G[4]; call_here(rt, ctx, 0x0886A9A0u); G[4] = G[16]; if (G[2] == 0u) { G[5] = word(rt, G[16] + 0x70u); G[5] += 0x64u; call_here(rt, ctx, 0x0886AAA4u); } G[4] = word(rt, G[16] + 0x70u); G[5] = G[18]; G[6] = G[17]; G[4] += 0x64u; call_here(rt, ctx, 0x0886F874u); G[4] = G[16]; G[5] = 5u; G[3] = 1u; if (G[2] == 0u) { call_here(rt, ctx, 0x0886AA0Cu); G[3] = 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x0886A9A0(self, 5); if that returns 0, 0x0886AAA4(self, field +0x74, + 0x14) first. Then 0x0886F874 on field +0x74 + 0x14: returns 1 when it is nonzero, else calls 0x0886AA0C(self, 5) and returns 0.
void func_0887EE68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[5] = 5u; G[17] = G[6]; G[16] = G[4]; call_here(rt, ctx, 0x0886A9A0u); G[4] = G[16]; if (G[2] == 0u) { G[5] = word(rt, G[16] + 0x74u); G[5] += 0x14u; call_here(rt, ctx, 0x0886AAA4u); } G[4] = word(rt, G[16] + 0x74u); G[5] = G[18]; G[6] = G[17]; G[4] += 0x14u; call_here(rt, ctx, 0x0886F874u); G[4] = G[16]; G[5] = 5u; G[3] = 1u; if (G[2] == 0u) { call_here(rt, ctx, 0x0886AA0Cu); G[3] = 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x0886A9A0(self, 5); if that returns 0, 0x0886AAA4(self, field +0x74, + 0x50) first. Then 0x0886F874 on field +0x74 + 0x50: returns 1 when it is nonzero, else calls 0x0886AA0C(self, 5) and returns 0.
void func_0887F7E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[5] = 5u; G[17] = G[6]; G[16] = G[4]; call_here(rt, ctx, 0x0886A9A0u); G[4] = G[16]; if (G[2] == 0u) { G[5] = word(rt, G[16] + 0x74u); G[5] += 0x50u; call_here(rt, ctx, 0x0886AAA4u); } G[4] = word(rt, G[16] + 0x74u); G[5] = G[18]; G[6] = G[17]; G[4] += 0x50u; call_here(rt, ctx, 0x0886F874u); G[4] = G[16]; G[5] = 5u; G[3] = 1u; if (G[2] == 0u) { call_here(rt, ctx, 0x0886AA0Cu); G[3] = 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Gets an object through 0x088435A8 and asserts it (0x08C9C7CC); reads its 0x08843404 result's +0x84 word into 0x08A85B1C with a temporary at sp+4. The copy into a0 (0x08A5BAD8) and both releases (0x08A5B9EC) follow as in func_089BA2F8.
void func_08843680(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x088435A8u); G[4] = 0x08C9C7CCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08843404u); G[5] = word(rt, G[2] + 0x84u); G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Same as func_08843680, with the byte at +0x80 of the 0x08843404 result, through 0x08A97A6C.
void func_08843E7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x088435A8u); G[4] = 0x08C9C7CCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08843404u); G[5] = load8(G[2] + 0x80u); G[4] = G[17]; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x08B344E0 on self, then fills the self+0x30 cell through 0x0886924C with the handler at *a1 (or 0,0 when it is null), copies *a1 into self+0x208 (0x08A5BAD8) unless a1 is that cell, and finishes with 0x08B3457C(self).
void func_0880C0AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16] + 0x30u; G[2] = word(rt, G[17]); G[5] = frame.at(8u); if (G[2] != 0u) { G[2] = 0x0880C838u; put(rt, frame.at(8u), G[2]); put(rt, frame.at(0xCu), G[16]); call_here(rt, ctx, 0x0886924Cu); } else { G[5] = frame.at(0u); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); call_here(rt, ctx, 0x0886924Cu); } G[2] = G[16] + 0x208u; G[4] = G[2]; if (G[17] != G[2]) { G[5] = word(rt, G[17]); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08B3457Cu); } G[16] = s0; G[17] = s1; }
// For a2 > 0: fetches a pointer through 0x0880F0C0 into a temporary, asserts it and its owner (0x08C986F4 / 0x08C986DC, 0x08A5BB7C), calls the object's vtable entry +0x3C with the object, stores the result at owner+0x290, then releases the temporary (0x08A5B9EC).
void func_0880F1F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 holder = G[7];
        G[4] = frame.at(0u);
        if (static_cast<std::int32_t>(G[6]) > 0) {
            call_here(rt, ctx, 0x0880F0C0u);
            const u32 owner = word(rt, frame.at(0u));
            G[4] = 0x08C986F4u;
            if (owner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            const u32 object = word(rt, holder);
            const u32 target = word(rt, owner + 0xE8u);
            G[4] = 0x08C986DCu;
            if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            G[3] = word(rt, object);
            G[2] = word(rt, G[3] + 0x3Cu);
            G[4] = object;
            call_here(rt, ctx, G[2]);
            put(rt, target + 0x290u, G[2]);
            G[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}
// Initialises the object at a0: calls 0x08B344E0 on its +8 member, 0x0885E430 on +4, 0x08B3457C on the member, then 0x0885C3C8. Then it fills the 8-entry table at its first word (+0x30/+0x34 zeroed, each entry's +0x38/+0x3C set to -1).
void func_0885C538(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 8u; G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17] + 4u); call_here(rt, ctx, 0x0885E430u); G[4] = G[16]; call_here(rt, ctx, 0x08B3457Cu); G[4] = G[17]; call_here(rt, ctx, 0x0885C3C8u); G[2] = word(rt, G[17]); G[4] = 0u; G[6] = 0xFFFFFFFFu; put(rt, G[2] + 0x30u, 0u); G[7] = 0xFFFFFFFFu; G[5] = 8u; G[2] = word(rt, G[17]); put(rt, G[2] + 0x34u, 0u); do { G[3] = word(rt, G[17]); G[2] = G[4] << 3; G[4] += 1u; G[2] += G[3]; put(rt, G[2] + 0x38u, G[6]); put(rt, G[2] + 0x3Cu, G[7]); } while (G[4] != G[5]); } G[16] = s0; G[17] = s1; }
// Sets a flag byte (+0x198) of the object at a0+4 (0x088DA788): bit 0 when a3 (masked to a byte) is 0, else bit 1 and a copy of the message through 0x088936A4 with the length 0x18.
void func_0888D82C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0xB0u); G[7] &= 0xFFu; const bool zero = G[7] == 0u; G[18] = G[6]; G[17] = G[5]; G[16] = G[4]; G[4] = word(rt, G[4] + 4u); call_here(rt, ctx, 0x088DA788u); G[3] = load8(G[2] + 0x198u); if (zero) { G[3] |= 1u; store8(G[2] + 0x198u, G[3]); } else { G[5] = frame.at(0u); G[3] |= 2u; store8(G[2] + 0x198u, G[3]); G[2] = 0x18u; G[4] = word(rt, G[16] + 0x18u); put(rt, frame.at(0u), G[2]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(0xCu), G[17]); call_here(rt, ctx, 0x088936A4u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Same as func_08843680, with the +0x7C word of the 0x08843404 result.
void func_08843DF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x088435A8u); G[4] = 0x08C9C7CCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08843404u); G[5] = word(rt, G[2] + 0x7Cu); G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Same as func_08843680, with the byte at +0x81 of the 0x08843404 result, through 0x08A97A6C.
void func_08843F04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x088435A8u); G[4] = 0x08C9C7CCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08843404u); G[5] = load8(G[2] + 0x81u); G[4] = G[17]; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Looks for the id a1 in the table of the object 0x0888F550 returns (count at +0xD8, table at +0xDC, 32-byte entries, big-endian words): returns 1 when it is found, else 0. The table is searched from entry 0 when the first entry does not match.
void func_0888FF7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 wanted = G[5];
        call_here(rt, ctx, 0x0888F550u);
        const u32 owner = G[2];
        const u32 count = __builtin_bswap32(word(rt, owner + 0xD8u));
        const u32 table = __builtin_bswap32(word(rt, owner + 0xDCu));
        G[4] = table;
        G[5] = count;
        G[2] = 0u;
        bool found = false;
        if (static_cast<std::int32_t>(wanted) < static_cast<std::int32_t>(count)) {
            G[3] = __builtin_bswap32(word(rt, (wanted << 5) + table));
            G[2] = 1u;
            found = G[3] == wanted;
        }
        if (!found) {
            u32 cursor = table;
            u32 index = 0u;
            G[3] = table;
            for (;;) {
                const bool more = static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count);
                index += 1u;
                if (!more) {
                    G[2] = 0u;
                    break;
                }
                G[2] = __builtin_bswap32(word(rt, cursor));
                cursor += 0x20u;
                G[3] = cursor;
                if (G[2] == wanted) {
                    G[2] = 1u;
                    found = true;
                    break;
                }
            }
            G[4] = index;
        }
    }
}
// Stores the value a1 (of a2 words) into the buffer of the object at a0 when its capacity (+4) holds it: 0x08891124 checks, then 0x08B79A88 and 0x0888F53C store it. Returns 1 when stored, else 0.
void func_08891710(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 holder = G[4];
        const u32 source = G[5];
        const u32 count = G[6];
        const u32 capacity = word(rt, holder + 4u);
        G[4] = source;
        G[5] = count;
        bool stored = false;
        if (capacity >= count) {
            call_here(rt, ctx, 0x08891124u);
            G[5] = source;
            G[6] = count;
            if (G[2] != 0u) {
                G[4] = word(rt, holder);
                put(rt, holder + 4u, count);
                call_here(rt, ctx, 0x08B79A88u);
                G[6] = word(rt, holder + 4u);
                G[5] = word(rt, holder);
                G[4] = holder + 8u;
                call_here(rt, ctx, 0x0888F53Cu);
                stored = true;
            }
        }
        G[2] = stored ? 1u : 0u;
    }
}
// Stores 0xFF into the byte at plane+index and into its mirror plane+value (the signed byte there), unless that byte was already 0xFF; in that case 0x088A2274 is first called on +4 + value*124. The byte at plane+index is then set and 0x088A2274 is tail-called on +4 + index*124.
void func_088A2364(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = 0xFFFFFFFFu; G[17] = G[4]; G[16] = G[5]; G[6] = word(rt, G[4] + 0xCu); G[2] = G[6] + G[5]; G[3] = sext(load8(G[2]), 8); G[4] = G[3] << 7; G[2] = G[3] << 2; G[5] = G[6] + G[3]; G[2] = G[4] - G[2]; if (G[3] != G[18]) { store8(G[5], G[18]); G[4] = word(rt, G[17] + 4u); G[4] += G[2]; call_here(rt, ctx, 0x088A2274u); G[6] = word(rt, G[17] + 0xCu); } G[4] = G[16] + G[6]; store8(G[4], G[18]); G[3] = G[16] << 7; G[2] = G[16] << 2; G[4] = word(rt, G[17] + 4u); G[3] -= G[2]; G[4] += G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x088A2274u); }
// Object setup: vtable 0x08CC2BD0 at +0, 0x08958324 on +0xC, then three 0x180-byte sub-objects from +0x38 are
// initialised by 0x0893600C; +4 = 0x65000000 (0x65 byte-swapped), 0x088A70CC(self), and +0x4C0/+0x4C4/+0x4C8/+0x4D0
// words and the byte +0x4CC are cleared.
void func_088A7310(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    {
        GuestFrame frame(ctx, 0x10u);
        G[2] = 0x08CC2BD0u;
        put(rt, self, G[2]);
        G[4] = self + 0xCu;
        call_here(rt, ctx, 0x08958324u);
        u32 slot = self + 0x38u;
        for (u32 i = 0; i < 3u; ++i) {
            G[4] = slot;
            call_here(rt, ctx, 0x0893600Cu);
            slot += 0x180u;
        }
        G[2] = 0x65000000u;
        put(rt, self + 4u, G[2]);
        G[4] = self;
        call_here(rt, ctx, 0x088A70CCu);
        put(rt, self + 0x4D0u, 0u);
        put(rt, self + 0x4C0u, 0u);
        put(rt, self + 0x4C4u, 0u);
        put(rt, self + 0x4C8u, 0u);
        store8(self + 0x4CCu, 0u);
    }
}
// Record setup from a0 (self) and a1 (owner): 0x088B1888(self+0x2E0) gives a2 for 0x08B36018(owner, 0); then a
// 0x20-byte frame holds owner and the words self+0x308 / +0x30C and is passed to 0x08BB0E20, 0x08BB0E4C, 0x088B3D38
// (self+0x310) and 0x08BB0E78 (self+0x32A) with the frame's own address as a0.
void func_088B1C04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[16] = G[4]; G[4] = word(rt, G[4] + 0x2E0u); call_here(rt, ctx, 0x088B1888u); G[6] = G[2]; G[4] = G[17]; G[5] = 0u; call_here(rt, ctx, 0x08B36018u); G[4] = frame.at(0u); G[5] = G[16] + 0x329u; put(rt, frame.at(0u), G[17]); call_here(rt, ctx, 0x08BB0E20u); G[4] = frame.at(0u); G[3] = word(rt, G[16] + 0x30Cu); G[2] = word(rt, G[16] + 0x308u); G[5] = frame.at(8u); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(8u), G[2]); call_here(rt, ctx, 0x08BB0E4Cu); G[5] = frame.at(0u); G[4] = G[16] + 0x310u; call_here(rt, ctx, 0x088B3D38u); G[4] = frame.at(0u); G[5] = G[16] + 0x32Au; call_here(rt, ctx, 0x08BB0E78u); } G[16] = s0; G[17] = s1; }
// Calls 0x088C50B8(frame, word self+0x1C, byte obj+0x10) and reads the frame's first word. For a1 >= 0 it loops a1 + 1
// times: value = first ^ value (zeroed when that is 0), 0x088C5324(frame) returns the next value + 1. Then 0x088C50C4(frame, value).
// obj = word self+0x24; the start value is byte obj+0x11 - 1 + 1 (the same byte), and a1 < 0 skips the loop.
void func_088BBC70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[16] = word(rt, G[4] + 0x24u); G[5] = word(rt, G[4] + 0x1Cu); G[4] = frame.at(0u); G[6] = load8(G[16] + 0x10u); call_here(rt, ctx, 0x088C50B8u); G[2] = load8(G[16] + 0x11u); G[18] = word(rt, frame.at(0u)); G[2] -= 1u; if (static_cast<std::int32_t>(G[17]) >= 0) { G[17] += 1u; G[16] = 0u; G[5] = G[2] + 1u; do { G[2] = G[18] ^ G[5]; G[16] += 1u; if (G[2] == 0u) G[5] = 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x088C5324u); G[5] = G[2] + 1u; } while (G[17] != G[16]); } G[4] = frame.at(0u); G[5] = G[2]; call_here(rt, ctx, 0x088C50C4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// a1 = the object: 0x088C4D28(obj) first; if the word at obj+8 points at a block whose byte +3 is 2, the block at
// obj+0x18 supplies bytes +0x98 (gate), +0x97 and +0x99; when either of the last two is set, the halfword
// (+0x99 << 8 | +0x97) is stored at (word obj+0x24) +0x68 and the function tail-calls 0x088BB57C. Otherwise it returns.
void func_088BBE4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[5];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        G[4] = self;
        call_here(rt, ctx, 0x088C4D28u);
        G[3] = 2u;
        G[2] = word(rt, self + 8u);
        G[4] = sext(load8(G[2] + 3u), 8);
        if (G[4] == G[3]) {
            G[3] = word(rt, self + 0x18u);
            G[2] = load8(G[3] + 0x98u);
            if (G[2] != 0u) {
                G[5] = load8(G[3] + 0x97u);
                G[2] = load8(G[3] + 0x99u);
                if (G[5] != 0u || G[2] != 0u) {
                    G[4] = word(rt, self + 0x24u);
                    G[2] = ((G[2] & 0xFFu) << 8) | G[5];
                    store16(G[4] + 0x68u, G[2]);
                    tail = true;
                }
            }
        }
    }
    if (tail) {
        jump(ctx, 0x088BB57Cu);
    }
}
// Object setup: vtable 0x08CC2BD0 at +0, 0x08958324 on +0xC, then three 0x180-byte sub-objects from +0x38 are
// initialised by 0x0893600C; +4 = 0x65000000 (0x65 byte-swapped), 0x088A70CC(self), and +0x4C0/+0x4C4/+0x4C8/+0x4D0
// words and the byte +0x4CC are cleared.
void func_088A73E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    {
        GuestFrame frame(ctx, 0x10u);
        G[2] = 0x08CC2BD0u;
        put(rt, self, G[2]);
        G[4] = self + 0xCu;
        call_here(rt, ctx, 0x08958324u);
        u32 slot = self + 0x38u;
        for (u32 i = 0; i < 3u; ++i) {
            G[4] = slot;
            call_here(rt, ctx, 0x0893600Cu);
            slot += 0x180u;
        }
        G[2] = 0x65000000u;
        put(rt, self + 4u, G[2]);
        G[4] = self;
        call_here(rt, ctx, 0x088A70CCu);
        put(rt, self + 0x4D0u, 0u);
        put(rt, self + 0x4C0u, 0u);
        put(rt, self + 0x4C4u, 0u);
        put(rt, self + 0x4C8u, 0u);
        store8(self + 0x4CCu, 0u);
    }
}
// Forwards to a sub-object: while the word at self+0x5C8 is set, 0x08917918(obj, 1) runs; it returns early when that
// result is 7, and again after a second call (on the same word) when the result is 6. Otherwise the object's vtable
// slot +0x30 is tail-called with (obj, self, a1).
void func_088D9DD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 arg = G[5];
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        G[5] = 1u;
        G[2] = word(rt, self + 0x5C8u);
        G[4] = G[2];
        if (G[2] != 0u) {
            call_here(rt, ctx, 0x08917918u);
            G[3] = 7u;
            G[5] = 1u;
            if (G[2] != G[3]) {
                G[4] = word(rt, self + 0x5C8u);
                call_here(rt, ctx, 0x08917918u);
                G[3] = 6u;
                G[5] = self;
                G[6] = arg;
                if (G[2] != G[3]) {
                    G[4] = word(rt, self + 0x5C8u);
                    G[2] = word(rt, G[4]);
                    G[25] = word(rt, G[2] + 0x30u);
                    target = G[25];
                }
            }
        }
    }
    if (target != 0u) {
        jump(ctx, target);
    }
}
// Slot = word(self+0xC0) + 760 * a1: 0x088E89CC(slot, a1); owner = 0x088F8D58(word self+0x14C, a1); then
// 0x088F8938(owner), the owner's vtable slot +0x10 is called with (owner, 0), and the vtable slot +0x1C is tail-called
// with (owner, 0).
void func_088DA8DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[2] = G[5] << 5; G[17] = G[4]; G[4] = G[5] << 7; G[4] = G[4] - G[2]; G[4] = G[4] - G[5]; G[3] = word(rt, G[17] + 0xC0u); G[4] <<= 3; G[16] = G[5]; G[4] = G[3] + G[4]; call_here(rt, ctx, 0x088E89CCu); G[4] = word(rt, G[17] + 0x14Cu); G[5] = G[16]; call_here(rt, ctx, 0x088F8D58u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x088F8938u); G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x10u); G[5] = 0u; call_here(rt, ctx, G[2]); G[3] = word(rt, G[16]); G[4] = G[16]; G[25] = word(rt, G[3] + 0x1Cu); G[5] = 0u; target = G[25]; } G[16] = s0; G[17] = s1; jump(ctx, target); }
// Third argument a2 == 0: clears word obj+0x124 (obj = word self) and the four halfwords of the block at obj+0x120,
// returning that block. Otherwise 0x088E511C(self, a1, a2) decides: when it is nonzero, 0x08B79A88(block, a1, a2 << 1)
// runs and obj+0x124 takes a2.
void func_088E5148(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 arg = G[5];
    const u32 third = G[6];
    {
        GuestFrame frame(ctx, 0x10u);
        if (third == 0u) {
            put(rt, word(rt, self) + 0x124u, 0u);
            G[3] = word(rt, self);
            G[2] = word(rt, G[3] + 0x120u);
            store16(G[2] + 6u, 0u);
            store16(G[2], 0u);
            store16(G[2] + 2u, 0u);
            store16(G[2] + 4u, 0u);
        } else {
            call_here(rt, ctx, 0x088E511Cu);
            G[5] = arg;
            G[6] = third << 1;
            if (G[2] != 0u) {
                G[2] = word(rt, self);
                G[4] = word(rt, G[2] + 0x120u);
                call_here(rt, ctx, 0x08B79A88u);
                G[3] = word(rt, self);
                put(rt, G[3] + 0x124u, third);
            }
        }
    }
}
// Byte obj+0x52F (sign-extended) compared with a1: when they differ, 0x08B344E0(obj+0xEC), then the vtable slot +0x50
// of obj is called with (obj, -1); a nonzero result gets a1 stored at +8, and obj+0x52F gets a1. Then obj+0xEC is
// tail-called to 0x08B3457C. When equal it returns the sign-extended byte.
void func_088E698C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[3] = word(rt, G[4]); G[2] = sext(load8(G[3] + 0x52Fu), 8); G[4] = G[3] + 0xECu; if (G[2] != G[5]) { call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = 0xFFFFFFFFu; call_here(rt, ctx, G[2]); if (G[2] != 0u) { store8(G[2] + 0x8u, G[17]); G[2] = word(rt, G[16]); store8(G[2] + 0x52Fu, G[17]); } G[4] = word(rt, G[16]); G[4] += 0xECu; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B3457Cu); }
// Copies the 0x90-byte table at 0x08CDD650 to a0: 16-byte word blocks when a0 and the table are both 4-aligned, else
// 8-byte halfword blocks. Then the halfword after the table is written at the end and returned in v0.
void func_088EF828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dst = G[4];
    const u32 table = 0x08CDD650u;
    const u32 end = table + 0x90u;
    u32 out = dst;
    u32 in = table;
    if (((dst | table) & 3u) != 0u) {
        do {
            const u32 h0 = load16(in);
            const u32 h1 = load16(in + 2u);
            const u32 h2 = load16(in + 4u);
            const u32 h3 = load16(in + 6u);
            store16(out, h0);
            in += 8u;
            out += 8u;
            store16(out - 6u, h1);
            store16(out - 4u, h2);
            store16(out - 2u, h3);
            G[3] = h1;
            G[4] = h2;
            G[5] = h3;
        } while (in != end);
    } else {
        do {
            const u32 w0 = word(rt, in);
            const u32 w1 = word(rt, in + 4u);
            const u32 w2 = word(rt, in + 8u);
            const u32 w3 = word(rt, in + 0xCu);
            put(rt, out, w0);
            in += 0x10u;
            out += 0x10u;
            put(rt, out - 0xCu, w1);
            put(rt, out - 8u, w2);
            put(rt, out - 4u, w3);
            G[3] = w1;
            G[4] = w2;
            G[5] = w3;
        } while (in != end);
    }
    G[6] = out;
    G[7] = in;
    G[8] = end;
    G[2] = load16(in);
    store16(out, G[2]);
}
// Object init: vtable 0x08CC3B30 at +0 and 0x08B28DCC(self+4); word +0x2C = 0; two 0x408-byte slots from +0x30 get
// 0x08CC3BA8 (and zero at +0x404); word +0x840 = 0x12345678; 0x088F5AFC(self+0x844); then -1 at +0x9C8, zero at
// +0x9B8, +0x9BC, and bytes +0x9CC / +0x9C4. Returns -1.
void func_088F1BB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    {
        GuestFrame frame(ctx, 0x10u);
        G[2] = 0x08CC3B30u;
        put(rt, self, G[2]);
        G[4] = self + 4u;
        call_here(rt, ctx, 0x08B28DCCu);
        put(rt, self + 0x2Cu, 0u);
        G[2] = 0x08CC3BA8u;
        G[3] = self + 0x30u;
        for (u32 i = 0; i < 2u; ++i) {
            put(rt, G[3], G[2]);
            put(rt, G[3] + 0x404u, 0u);
            G[3] += 0x408u;
        }
        G[4] = 0u;
        G[2] = 0x12345678u;
        put(rt, self + 0x840u, G[2]);
        G[4] = self + 0x844u;
        call_here(rt, ctx, 0x088F5AFCu);
        G[2] = 0xFFFFFFFFu;
        put(rt, self + 0x9C8u, G[2]);
        store8(self + 0x9CCu, 0u);
        put(rt, self + 0x9B8u, 0u);
        put(rt, self + 0x9BCu, 0u);
        store8(self + 0x9C4u, 0u);
    }
}
// Copies the 16-byte block at a1 to a0, then fills a0's fields from a2 (three floats at +0x10..+0x18) and a3 (floats at
// +0x1C..+0x2C); clears word +0x30 and sets bit 8 / clears bit 9 of word +0x100 and clears bytes +0xFC and +0xFD.
// Floats move as raw bits, so no NaN is canonicalised.
void func_088F7364(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dst = G[4];
    const u32 src = G[5];
    const u32 pair = G[6];
    const u32 ext = G[7];
    G[2] = dst + 0x1Cu;
    G[3] = dst + 0x10u;
    ctx.fpr[0] = float_at(rt, src);
    put_float(rt, dst, ctx.fpr[0]);
    ctx.fpr[1] = float_at(rt, src + 4u);
    put_float(rt, dst + 4u, ctx.fpr[1]);
    ctx.fpr[0] = float_at(rt, src + 8u);
    put_float(rt, dst + 8u, ctx.fpr[0]);
    ctx.fpr[1] = float_at(rt, src + 0xCu);
    put_float(rt, dst + 0xCu, ctx.fpr[1]);
    ctx.fpr[0] = float_at(rt, ext + 4u);
    ctx.fpr[1] = float_at(rt, ext + 0xCu);
    ctx.fpr[2] = float_at(rt, ext + 0x10u);
    ctx.fpr[3] = float_at(rt, ext + 8u);
    ctx.fpr[4] = float_at(rt, ext);
    put_float(rt, dst + 0x2Cu, ctx.fpr[2]);
    put_float(rt, dst + 0x24u, ctx.fpr[3]);
    put_float(rt, dst + 0x20u, ctx.fpr[0]);
    put_float(rt, dst + 0x28u, ctx.fpr[1]);
    put_float(rt, dst + 0x1Cu, ctx.fpr[4]);
    ctx.fpr[0] = float_at(rt, pair);
    put_float(rt, dst + 0x10u, ctx.fpr[0]);
    ctx.fpr[1] = float_at(rt, pair + 4u);
    put_float(rt, dst + 0x14u, ctx.fpr[1]);
    ctx.fpr[0] = float_at(rt, pair + 8u);
    put_float(rt, dst + 0x18u, ctx.fpr[0]);
    G[2] = word(rt, dst + 0x100u);
    put(rt, dst + 0x30u, 0u);
    G[2] |= 0x100u;
    G[2] &= ~(1u << 9);
    put(rt, dst + 0x100u, G[2]);
    store8(dst + 0xFCu, 0u);
    store8(dst + 0xFDu, 0u);
}
// Same as func_088E698C with byte obj+0x52E, the store at result+9 and obj+0x52E: when obj+0x52E (sign-extended) differs
// from a1, 0x08B344E0(obj+0xEC) runs, then the vtable slot +0x50 is called with (obj, -1), and obj+0xEC is tail-called to
// 0x08B3457C. When equal it returns the sign-extended byte.
void func_088E6A14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[3] = word(rt, G[4]); G[2] = sext(load8(G[3] + 0x52Eu), 8); G[4] = G[3] + 0xECu; if (G[2] != G[5]) { call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = 0xFFFFFFFFu; call_here(rt, ctx, G[2]); if (G[2] != 0u) { store8(G[2] + 0x9u, G[17]); G[2] = word(rt, G[16]); store8(G[2] + 0x52Eu, G[17]); } G[4] = word(rt, G[16]); G[4] += 0xECu; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B3457Cu); }
// Vtable 0x08CC5DC8 at +0. For the 13 words at self+0x250 + 4i: a nonzero one gets its vtable slot +4 called on it
// and is cleared. Then 0x08925FF8(self) and a tail call to 0x08B64654(self).
void func_0891FE68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC5DC8u; G[19] = G[4]; G[18] = 0xDu; G[17] = 0u; G[16] = G[4]; put(rt, G[4], G[2]); do { G[2] = word(rt, G[16] + 0x250u); G[17] += 1u; G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); put(rt, G[16] + 0x250u, 0u); } G[16] += 4u; } while (G[17] != G[18]); G[4] = G[19]; call_here(rt, ctx, 0x08925FF8u); G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B64654u); }
// Byte self+0x1FCF set: nothing (returns that byte). Otherwise a record (entry word +0 plus word +8 << 3) feeds
// self+0x1FB4 / self+0x1FA4 and the table at self+0x1F70 (indexed by the record's first word): the slot's
// vtable +0x18 is called with (object, word record+4); then self+0x1FC5 = 1, self+0x1FAC / +0x1FA8 take the record.
// Returns word record+4 on that path.
void func_089274C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 entry = G[5];
    {
        GuestFrame frame(ctx, 0x10u);
        G[2] = load8(self + 0x1FCFu);
        if (G[2] == 0u) {
            const u32 record = word(rt, entry) + (word(rt, entry + 8u) << 3);
            G[3] = word(rt, self + 0x1FA4u);
            put(rt, self + 0x1FB4u, G[3]);
            G[2] = word(rt, record) << 2;
            G[2] += self;
            G[3] = word(rt, G[2] + 0x1F70u);
            put(rt, self + 0x1FA4u, G[3]);
            G[4] = G[3];
            G[6] = word(rt, G[3]);
            G[2] = word(rt, G[6] + 0x18u);
            G[5] = word(rt, record + 4u);
            call_here(rt, ctx, G[2]);
            G[3] = 1u;
            store8(self + 0x1FC5u, G[3]);
            G[2] = word(rt, record + 4u);
            G[3] = word(rt, record);
            put(rt, self + 0x1FACu, G[2]);
            put(rt, self + 0x1FA8u, G[3]);
        }
    }
}
// 0x08931900(self, a1) gives (v0, v1). If both are -1, returns 0. Otherwise 0x089363FC and 0x08936578 build an
// argument, 0x08938CB4(word 0x08CF2980, that result, a1) decides; the return value is 1 when it is nonzero, else 0.
void func_08930F8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; call_here(rt, ctx, 0x08931900u); G[16] = G[2]; G[2] = 0xFFFFFFFFu; G[17] = G[3]; if (G[16] == G[2] && G[3] == G[2]) G[3] = 0u; else { call_here(rt, ctx, 0x089363FCu); G[4] = G[2]; G[6] = G[16]; G[7] = G[17]; call_here(rt, ctx, 0x08936578u); G[3] = 0x08CF0000u; G[4] = word(rt, 0x08CF2980u); G[5] = G[2]; G[6] = G[18]; call_here(rt, ctx, 0x08938CB4u); G[3] = 1u; if (G[2] == 0u) G[3] = 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08939F4C(self, ...) first. offset = a1 - low + 0x18 where low = a1 rounded toward zero modulo 8 (signed).
// If word self+0x10 is 0: self+0xC = offset, 0x08B35DA0(lo of offset * a2) runs and words +0x10 / +4 / +8 are set
// from its result, a1 and a2. Then 0x08939F54(self) and a tail call to 0x0893A2AC.
void func_0893A31C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[18] = G[6]; G[16] = G[4]; call_here(rt, ctx, 0x08939F4Cu); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 31); G[2] >>= 29; G[3] = G[17] + G[2]; G[3] &= 7u; G[3] -= G[2]; G[2] = word(rt, G[16] + 0x10u); G[3] = G[17] - G[3]; G[3] += 0x18u; if (G[2] == 0u) { { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[18]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } put(rt, G[16] + 0xCu, G[3]); G[4] = ctx.lo; call_here(rt, ctx, 0x08B35DA0u); put(rt, G[16] + 0x10u, G[2]); put(rt, G[16] + 4u, G[17]); put(rt, G[16] + 8u, G[18]); } G[4] = G[16]; call_here(rt, ctx, 0x08939F54u); G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x0893A2ACu); }
// Float angle to a sign: x = f12. Writes to a0 the float +1.0 when x < -pi/2 or 0 <= x < pi/2, else -1.0 (ranges
// checked in that order with pi/2 = 0x3FC90FDB; the -1.0 branch covers -pi/2 <= x < 0 and x >= pi/2). f0 and f1 are left
// as the asm leaves them on each path.
void func_08949B9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float x = ctx.fpr[12];
    const float pi = std::bit_cast<float>(0x40490FDBu);
    const float half_pi = std::bit_cast<float>(0x3FC90FDBu);
    const float neg_half_pi = std::bit_cast<float>(0xBFC90FDBu);
    bool below = x < neg_half_pi;
    ctx.fpr[0] = pi;
    ctx.fpr[1] = 1.0f;
    ctx.fpr[0] = x + ctx.fpr[0];
    if (!below) {
        ctx.fpr[0] = 0.0f;
        ctx.fpr[1] = -1.0f;
        below = x < ctx.fpr[0];
        ctx.fpr[0] = -x;
        if (!below) {
            ctx.fpr[0] = half_pi;
            below = x < ctx.fpr[0];
            ctx.fpr[1] = 1.0f;
            ctx.fpr[0] = x;
            if (!below) {
                ctx.fpr[0] = pi;
                ctx.fpr[0] = ctx.fpr[0] - x;
                ctx.fpr[1] = -1.0f;
            }
        }
    }
    put_float(rt, G[4], ctx.fpr[1]);
}
// 0x08959180(self, a1) runs first; then 0x0894CFF8(self, a1) gives the object obj. obj gets: byte +0x74 = 1, word
// +0x3C / +0 / +0x9C = -1, byte +0x78 = 0. 0x08958D40(self) then gives a2, and obj is tail-called to 0x0895A0D8 with
// (obj, obj+4, a2).
void func_08958E98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[17] = G[5]; call_here(rt, ctx, 0x08959180u); G[5] = G[17]; G[4] = G[18]; G[16] = G[2]; call_here(rt, ctx, 0x0894CFF8u); G[19] = G[2]; G[3] = 0xFFFFFFFFu; G[2] = 1u; G[4] = G[18]; store8(G[16] + 0x74u, G[2]); G[17] = G[16] + 4u; put(rt, G[16] + 0x3Cu, G[3]); put(rt, G[16], G[3]); put(rt, G[16] + 0x9Cu, G[3]); store8(G[16] + 0x78u, 0u); call_here(rt, ctx, 0x08958D40u); G[6] = G[2]; G[4] = G[19]; G[5] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x0895A0D8u); }
// 0x08959180(self, ...) returns a record; if its word +0xA4 is nonzero, the record's +0x38 minus +0 is multiplied by
// 0x55555556 (divide by 3, signed) and the result is stored at a2 with a2-word from the record at a3, and a2's
// third output (+0xA8) at t0; returns 1 then, else 0 (v0 = a3).
void func_089592BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 outQuotient = ctx.gpr[6];
    const u32 outFlag = ctx.gpr[7];
    const u32 outExtra = ctx.gpr[8];
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call_set(rt, ctx, 0x08959180u, {ctx.gpr[4], ctx.gpr[5], outQuotient, outFlag, outExtra});
    const u32 flag = word(rt, record + 0xA4u);
    u32 found = 0u;
    if (flag != 0u) {
        const u32 span = word(rt, record + 0x38u) - word(rt, record);
        const std::int64_t product = static_cast<std::int64_t>(static_cast<std::int32_t>(span)) * std::int64_t{0x55555556};
        ctx.lo = static_cast<u32>(product);
        ctx.hi = static_cast<u32>(static_cast<std::uint64_t>(product) >> 32);
        const u32 sign = static_cast<u32>(static_cast<std::int32_t>(span) >> 31);
        ctx.gpr[3] = sign;
        found = 1u;
        put(rt, outQuotient, ctx.hi - sign);
        put(rt, outFlag, flag);
        put(rt, outExtra, word(rt, record + 0xA8u));
    }
    ctx.gpr[2] = found;
}
void func_0895A050(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; call_here(rt, ctx, 0x08959180u); G[4] = G[17]; G[5] = G[18]; G[16] = G[2]; call_here(rt, ctx, 0x0894CFF8u); G[3] = word(rt, G[2] + 8u); G[2] = 4u; G[4] = sext(load8(G[3] + 3u), 8); bool call = false; if (G[4] != G[2]) G[4] = G[16]; else { G[2] = load8(G[16] + 0x76u); G[4] = G[17]; G[5] = G[18]; if (G[2] == 0u) call = true; else { G[3] = word(rt, G[16]); G[2] = 0xFFFFFFFFu; if (G[3] == G[2]) G[4] = G[16]; else call = true; } } if (call) { call_here(rt, ctx, 0x0895A004u); G[4] = G[16]; } } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x089593B8u); }
void func_0897D76C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // a0 = object, a1 = a nine-float source: 0x08A76ACC(a0, a1), vtable 0x08CB8E48 to +0, then the floats at +0, +0xC,
    // +0x18, +4, +0x10, +0x1C, +8, +0x14, +0x20 are copied in that order to +0x14..+0x34.
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 self = G[4];
    const u32 source = G[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call_here(rt, ctx, 0x08A76ACCu);
        put(rt, self, 0x08CB8E48u);
        G[2] = 0x08CB8E48u;
        const u32 destination = self + 0x14u;
        G[3] = destination;
        for (const u32 offset : {0x0u, 0xCu, 0x18u, 0x4u, 0x10u, 0x1Cu, 0x8u, 0x14u, 0x20u}) {
            const float value = float_at(rt, source + offset);
            ctx.fpr[0] = value;
            put_float(rt, destination + offset, value);
        }
    }
    G[16] = s0;
    G[17] = s1;
}
void func_08992008(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Walks the list at [self+0x78+0xC] calling each node's virtual +0x1A0(node); asks +0x1A4(self) whether to keep the
    // list, stores the chosen head ([+0x78+0xC] or [+0x78+0x10]) at +0x9C and the word at +0x94 at +0xA0.
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    const u32 self = G[4];
    {
        GuestFrame frame(ctx, 0x10u);
        u32 node = word(rt, self + 0x84u);
        while (node != 0u) {
            const u32 vtable = word(rt, node);
            const u32 update = word(rt, vtable + 0x1A0u);
            G[2] = vtable;
            G[3] = update;
            G[4] = node;
            call_here(rt, ctx, update);
            node = word(rt, node + 0x54u);
        }
        const u32 vtable = word(rt, self);
        const u32 keep = word(rt, vtable + 0x1A4u);
        G[2] = keep;
        G[4] = self;
        call_here(rt, ctx, keep);
        const u32 head = G[2] != 0u ? word(rt, self + 0x84u) : word(rt, self + 0x88u);
        put(rt, self + 0x9Cu, head);
        const u32 value = word(rt, self + 0x94u);
        put(rt, self + 0xA0u, value);
        G[2] = value;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
void func_08999FC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08999AD4u); G[4] = 0x08CA4598u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089996B8u); ctx.fpr[12] = ctx.fpr[0]; G[4] = G[17]; call_here(rt, ctx, 0x08A87EECu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089B5C4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4] + 0x124u); G[17] = G[5]; if (G[2] != 0u) { G[16] = word(rt, G[2] + 0xF4u); while (G[16] != 0u) { G[2] = word(rt, G[16] + 0xE0u); G[4] = G[16]; G[2] &= 0x1000u; G[5] = 0u; if (G[2] == 0u) call_here(rt, ctx, 0x089687D8u); G[4] = G[16]; call_here(rt, ctx, 0x08968A38u); G[16] = G[2]; } } G[4] = G[17]; if (G[17] != 0u) { G[5] = 1u; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x089687D8u); }
void func_089C1AE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // With the object at +0x78: 0x0896A35C(object, 0, 0, sp, sp+4) fills two floats, 0x089C172C(self, [+0x78]) builds the
    // transform, the pairs (+0x90 / +0x94 and the two filled floats) are stacked at sp+0x10 and 0x089C19E8(self, sp+0x10)
    // applies them with f12 = float(+0xA0); 0x089C1AD4(self) finishes.
    const u32 s0 = G[16];
    const u32 self = G[4];
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 first = frame.at(0u);
        const u32 second = frame.at(4u);
        const u32 object = word(rt, self + 0x78u);
        if (object != 0u) {
            G[4] = object;
            G[5] = 0u;
            G[6] = 0u;
            G[7] = first;
            G[8] = second;
            call_here(rt, ctx, 0x0896A35Cu);
            G[4] = self;
            G[5] = word(rt, self + 0x78u);
            call_here(rt, ctx, 0x089C172Cu);
            put_float(rt, frame.at(0x14u), float_at(rt, self + 0x94u));
            put_float(rt, frame.at(0x10u), float_at(rt, self + 0x90u));
            put_float(rt, frame.at(0x1Cu), float_at(rt, second));
            put_float(rt, frame.at(0x18u), float_at(rt, first));
            ctx.fpr[12] = float_at(rt, self + 0xA0u);
            G[4] = self;
            G[5] = frame.at(0x10u);
            call_here(rt, ctx, 0x089C19E8u);
            G[4] = self;
            call_here(rt, ctx, 0x089C1AD4u);
        }
    }
    G[16] = s0;
}
void func_089E1C08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Locks 0x08CF55FC (0x08B344E0), builds the string 0x089C4DE0(sp, a1, a2), moves it into self+0x20C (0x08A5BAD8
    // unless it is that address) and releases the temporary, sets +0x224 = 1 and unlocks (0x08B3457C).
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    const u32 s3 = G[19];
    const u32 self = G[4];
    const u32 first = G[5];
    const u32 second = G[6];
    {
        GuestFrame frame(ctx, 0x30u);
        G[4] = 0x08CF55FCu;
        call_here(rt, ctx, 0x08B344E0u);
        G[4] = frame.at(0u);
        G[5] = first;
        G[6] = second;
        call_here(rt, ctx, 0x089C4DE0u);
        const u32 destination = self + 0x20Cu;
        if (destination != frame.at(0u)) {
            G[4] = destination;
            G[5] = word(rt, frame.at(0u));
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        put(rt, self + 0x224u, 1u);
        G[4] = 0x08CF55FCu;
        call_here(rt, ctx, 0x08B3457Cu);
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
}
void func_089FCFB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC7808u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CC79A4u; G[4] = G[4] + 0x68u; put(rt, G[16] + 0x38u, G[2]); call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, G[16] + 0x64u); G[2] = 0x08D74FD0u; G[5] = 0xFFFFFFFFu; G[17] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x089BBAC8u); } G[16] = s0; G[17] = s1; }
void func_08A073E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x30u); G[4] = G[5]; G[16] = G[5]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); call_here(rt, ctx, 0x089A8B68u); G[4] = G[16]; ctx.fpr[20] = ctx.fpr[0]; call_here(rt, ctx, 0x089A8B80u); G[3] = 0xFFFFFFFFu; G[2] = 0xFFFFFFFEu; G[5] = word(rt, G[16]); G[2] = 0x08C90000u; put_float(rt, frame.at(8u), ctx.fpr[20]); G[4] = G[16]; G[7] = frame.at(0u); put_float(rt, frame.at(0xCu), ctx.fpr[0]); G[6] = 2u; G[8] = 0u; put(rt, frame.at(0u), 0u); G[9] = 0u; put(rt, frame.at(4u), 0u); G[3] = word(rt, G[5] + 0x10Cu); G[5] = word(rt, 0x08C8CC00u); call_here(rt, ctx, G[3]); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; }
void func_08A12190(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // a3 = a holder, only when a2 > 0: 0x08A12150(sp) stores a string at sp; word(a3) (both checked by 0x08A5BB7C)
    // answers virtual +0x3C and whether that answer is non-zero goes to string+0x1D; the string is released.
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 holder = G[7];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 first = frame.at(0u);
        G[4] = first;
        if (static_cast<s32>(G[6]) > 0) {
            call_here(rt, ctx, 0x08A12150u);
            const u32 string = word(rt, first);
            if (string == 0u) {
                G[4] = 0x08CA9930u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 object = word(rt, holder);
            if (object == 0u) {
                G[4] = 0x08CA9904u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 vtable = word(rt, object);
            const u32 method = word(rt, vtable + 0x3Cu);
            G[2] = method;
            G[4] = object;
            call_here(rt, ctx, method);
            store8(string + 0x1Du, G[2] != 0u ? 1u : 0u);
            G[4] = first;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
    G[16] = s0;
    G[17] = s1;
}
void func_08A19BA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[17] = G[4]; put(rt, G[4] + 0x28u, G[5]); G[4] = 0x08CA9DACu; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0xDCu); G[5] = 0u; call_here(rt, ctx, G[2]); put(rt, G[17] + 0x2Cu, G[2]); G[4] = 0x08CA9DACu; G[16] = word(rt, G[18]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16] + 0x1Cu); put(rt, G[17] + 0x30u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A209A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // When +0x18 is set: the object at +0x14 answers virtual +0x34(+0x18); if f12 <= 0 the virtual +0x38(+0x18) runs and
    // +0x18 is cleared. f20 (the incoming f12) is saved and restored.
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    const u32 self = G[4];
    {
        GuestFrame frame(ctx, 0x20u);
        put_float(rt, frame.at(0x10u), ctx.fpr[20]);
        ctx.fpr[20] = ctx.fpr[12];
        const u32 value = word(rt, self + 0x18u);
        if (value != 0u) {
            const u32 owner = word(rt, self + 0x14u);
            const u32 vtable = word(rt, owner);
            const u32 method = word(rt, vtable + 0x34u);
            G[2] = vtable;
            G[3] = method;
            G[4] = owner;
            G[5] = value;
            call_here(rt, ctx, method);
            ctx.fpr[0] = 0.0f;
            const bool release = ctx.fpr[20] <= ctx.fpr[0];
            if (release) {
                const u32 second_vtable = word(rt, owner);
                const u32 second = word(rt, second_vtable + 0x38u);
                G[2] = second_vtable;
                G[3] = second;
                G[4] = owner;
                G[5] = value;
                call_here(rt, ctx, second);
                put(rt, self + 0x18u, 0u);
            }
        }
        ctx.fpr[20] = float_at(rt, frame.at(0x10u));
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
void func_08A34FB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // 0x08B35FD8(a1, 0x08CACEF4) decides; when it answers non-zero, the object at +0x1C (checked by 0x08A5BB7C) is tail
    // called into 0x08A3A3E4(object, a1) with f12 = the incoming f12 (f20). f20 is saved and restored.
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 owner = G[4];
    const u32 other = G[5];
    u32 object = 0u;
    bool forward = false;
    {
        GuestFrame frame(ctx, 0x20u);
        put_float(rt, frame.at(0x10u), ctx.fpr[20]);
        ctx.fpr[20] = ctx.fpr[12];
        G[4] = other;
        G[5] = 0x08CACEF4u;
        call_here(rt, ctx, 0x08B35FD8u);
        if (G[2] != 0u) {
            object = word(rt, owner + 0x1Cu);
            if (object == 0u) {
                G[4] = 0x08CACEC8u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            ctx.fpr[12] = ctx.fpr[20];
            G[4] = object;
            G[5] = other;
            forward = true;
        }
        ctx.fpr[20] = float_at(rt, frame.at(0x10u));
    }
    G[16] = s0;
    G[17] = s1;
    if (forward) tail_call(ctx, 0x08A3A3E4u, {object, other});
}
void func_08A351B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[4]; G[16] = G[5]; G[17] = word(rt, G[4] + 0x18u); G[4] = 0x08CACEC8u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17]; G[5] = G[16]; G[6] = 0u; call_here(rt, ctx, 0x08A3A73Cu); G[16] = word(rt, G[18] + 0x18u); G[4] = 0x08CACEC8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08A3A66Cu); }
void func_08A406E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0xA0u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08A3F684u); G[4] = 0x08CADA84u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = frame.at(0u); G[5] = G[16]; G[6] = frame.at(8u); G[7] = 0x80u; call_here(rt, ctx, 0x08A4064Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A12218(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // a3 = a holder, only when a2 > 0: 0x08A12150(sp) stores a string at sp; word(a3) (both checked by 0x08A5BB7C)
    // answers virtual +0x3C and whether that answer is non-zero goes to string+0x1E; the string is released.
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 holder = G[7];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 first = frame.at(0u);
        G[4] = first;
        if (static_cast<s32>(G[6]) > 0) {
            call_here(rt, ctx, 0x08A12150u);
            const u32 string = word(rt, first);
            if (string == 0u) {
                G[4] = 0x08CA9930u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 object = word(rt, holder);
            if (object == 0u) {
                G[4] = 0x08CA9904u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 vtable = word(rt, object);
            const u32 method = word(rt, vtable + 0x3Cu);
            G[2] = method;
            G[4] = object;
            call_here(rt, ctx, method);
            store8(string + 0x1Eu, G[2] != 0u ? 1u : 0u);
            G[4] = first;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
    G[16] = s0;
    G[17] = s1;
}
void func_08A3AFC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08A3A9D0u); G[4] = 0x08CAD544u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A3A320u); ctx.fpr[12] = ctx.fpr[0]; G[4] = G[17]; call_here(rt, ctx, 0x08A87EECu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A44ADC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // When a2 <= 0: 0x08A449B8(sp) fills a string; the object at sp (checked by 0x08A5BB7C) has its +0x18 word turned
    // into a string at sp+4 (0x08A85B1C), which replaces a0 (0x08A5BAD8) unless it is sp+4; both are released.
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    const u32 destination = G[4];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 first = frame.at(0u);
        const u32 second = frame.at(4u);
        G[4] = first;
        if (static_cast<s32>(G[6]) <= 0) {
            call_here(rt, ctx, 0x08A449B8u);
            const u32 object = word(rt, first);
            if (object == 0u) {
                G[4] = 0x08CADE28u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            G[4] = second;
            G[5] = word(rt, object + 0x18u);
            call_here(rt, ctx, 0x08A85B1Cu);
            if (destination != second) {
                G[4] = destination;
                G[5] = word(rt, second);
                call_here(rt, ctx, 0x08A5BAD8u);
            }
            G[4] = second;
            call_here(rt, ctx, 0x08A5B9ECu);
            G[4] = first;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
void func_08A50EC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Zeroes the object's words +0, +4, +0xC, +0x10 and +0x20..+0x2C, its bytes +8..+0xB, +0x14, +0x5C, +0x5D and its
    // shorts +0x18, +0x1A, +0x1E, sets the short at +0x1C to 0x400 and runs 0x08B28D34(self + 0x30).
    const u32 s0 = G[16];
    const u32 self = G[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
        store8(self + 8u, 0u);
        store8(self + 9u, 0u);
        store8(self + 0xAu, 0u);
        store8(self + 0xBu, 0u);
        put(rt, self + 0xCu, 0u);
        put(rt, self + 0x10u, 0u);
        store8(self + 0x14u, 0u);
        store16(self + 0x1Au, 0u);
        store8(self + 0x15u, 0u);
        store8(self + 0x16u, 0u);
        store8(self + 0x17u, 0u);
        store16(self + 0x18u, 0u);
        store16(self + 0x1Cu, 0x400u);
        store16(self + 0x1Eu, 0u);
        put(rt, self + 0x20u, 0u);
        put(rt, self + 0x24u, 0u);
        put(rt, self + 0x28u, 0u);
        put(rt, self + 0x2Cu, 0u);
        G[4] = self + 0x30u;
        call_here(rt, ctx, 0x08B28D34u);
        store8(self + 0x5Du, 0u);
        store8(self + 0x5Cu, 0u);
    }
    G[16] = s0;
}
void func_08A58E68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // a1 = holder, a2 = source of the new object: the object is word(a1+0x1C) or, when zero, word(word(a1+0x18)+0xC)
    // (both checked by 0x08A5BB7C); the new one (word(a2)) is retained (0x08A5BA28), the old one released (0x08A5B970)
    // and the new one replaces it.
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    const u32 source = G[5];
    const u32 replacement = G[6];
    u32 object = word(rt, source + 0x1Cu);
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) {
            const u32 holder = word(rt, source + 0x18u);
            if (holder == 0u) {
                G[4] = 0x08CAF864u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            object = word(rt, holder + 0xCu);
        }
        const u32 incoming = word(rt, replacement);
        const u32 previous = word(rt, object);
        G[2] = incoming;
        if (incoming != 0u) {
            G[4] = incoming;
            call_here(rt, ctx, 0x08A5BA28u);
        }
        if (previous != 0u) {
            G[4] = previous;
            call_here(rt, ctx, 0x08A5B970u);
        }
        put(rt, object, incoming);
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
void func_08A6B418(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[2] = 0x08CD2338u;
    put(rt, self, ctx.gpr[2]);
    call_here(rt, ctx, 0x08A6AFBCu);
    const u32 object = word(rt, self + 0x1Cu);
    const u32 item = object - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    ctx.gpr[3] = object;
    ctx.gpr[4] = object - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (item != 0x08D74FD0u) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = item;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08A72308u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0x24u;
    ctx.gpr[6] = 4u;
    call_here(rt, ctx, 0x08A5BC54u);
}
void func_08A7161C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[2] = 0x08CCD748u;
    put(rt, self, ctx.gpr[2]);
    ctx.gpr[4] = word(rt, self + 0x18u);
    ctx.gpr[5] = word(rt, self + 0x1Cu);
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08C249F8u);
    const u32 first = word(rt, self + 0x18u);
    ctx.gpr[2] = first;
    ctx.gpr[4] = first;
    ctx.gpr[5] = word(rt, self + 0x20u) - first;
    ctx.gpr[6] = 4u;
    if (first != 0u) call_here(rt, ctx, 0x08A5BC54u);
    ctx.gpr[4] = self + 0x14u;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08A780B0u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0x24u;
    ctx.gpr[6] = 4u;
    call_here(rt, ctx, 0x08A5BC54u);
}
// Constructor: stores the vtable 0x08CD2338 at self and runs 0x08A6AFBC(self). When the object at self+0x1C is not the
// 0x08D74FD0 sentinel, 0x08B60804 runs on it (and 0x08B8542C when its result is not positive). Then 0x08A72308(self) and
// 0x08A5BC54(self, 0x24, 4) finish it.
// Destructor-like: vtable 0x08CCD748. 0x08C249F8(*(self+0x18), *(self+0x1C), &tmp) runs first; then when the pointer at
// self+0x18 is set, 0x08A5BC54(it, *(self+0x20) - it, 4). After that 0x08A5B9EC(self+0x14) and 0x08A780B0(self) run, and
// 0x08A5BC54(self, 0x24, 4) finishes.
void func_08A8BC0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rescale_and_describe(rt, ctx, 0x08B71328u);
}
// a0 = out, a2 = flag. When the flag is 0: 0x08A98674(&tmp) fills tmp; a zero tmp[0] logs 0x08CB23CC (0x08A5BB7C); then
// 0x08A9846C(&tmp[1], tmp[0]). When out is not &tmp[1], 0x08A5BAD8(out, tmp[1]). Both locals are released (0x08A5B9EC).
// A nonzero flag returns at once with v0 unchanged.
void func_08A9932C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[4] = frame.at(0u);
    if (ctx.gpr[6] != 0u) return;
    call_here(rt, ctx, 0x08A98674u);
    const u32 owner = word(rt, frame.at(0u));
    ctx.gpr[4] = 0x08CB23CCu;
    if (owner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[5] = owner;
    call_here(rt, ctx, 0x08A9846Cu);
    if (out != frame.at(4u)) {
        ctx.gpr[4] = out;
        ctx.gpr[5] = word(rt, frame.at(4u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(4u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
void func_08A8BC94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rescale_and_describe(rt, ctx, 0x08B712B0u);
}
// a2 points at a flag. With flag 0: 0x08A85B1C(&tmp[1], 1); when self is not &tmp[1], 0x08A5BAD8(self, tmp[1]); then
// 0x08A5B9EC(&tmp[1]). With a nonzero flag the same with &tmp[0] and a1 = 0 (the release is 0x08A5BAD8 on tmp[0]).
void func_08AA0D0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = word(rt, ctx.gpr[6]);
    GuestFrame frame(ctx, 0x20u);
    if (flag == 0u) {
        ctx.gpr[4] = frame.at(4u);
        ctx.gpr[5] = 1u;
        call_here(rt, ctx, 0x08A85B1Cu);
        if (self != frame.at(4u)) {
            ctx.gpr[4] = self;
            ctx.gpr[5] = word(rt, frame.at(4u));
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = frame.at(4u);
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        ctx.gpr[4] = frame.at(0u);
        ctx.gpr[5] = 0u;
        call_here(rt, ctx, 0x08A85B1Cu);
        if (self != frame.at(0u)) {
            ctx.gpr[4] = self;
            ctx.gpr[5] = word(rt, frame.at(0u));
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// List removal: 0x08C2B010(self+0x24) returns the node. When it is not the head (self+0x28), 0x08B5F444(node, head) gives
// the payload; 0x08A5B9EC(payload+0x14) releases it, 0x08A69D68(payload+0x10) runs, and 0x08A5BC54(payload, 0x18, 4) finishes.
// The count at self+0x38 then drops by one.
void func_08AAE5F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x24u; G[16] = G[4]; G[4] = G[18]; G[16] += 0x28u; call_here(rt, ctx, 0x08C2B010u); G[4] = G[2]; G[5] = G[16]; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B5F444u); G[17] = G[2] + 0x10u; G[4] = G[2] + 0x14u; G[16] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A69D68u); G[4] = G[16]; G[5] = 0x18u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[2] = word(rt, G[18] + 0x14u); G[2] -= 1u; put(rt, G[18] + 0x14u, G[2]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Copy helper: 0x08A6972C(&tmp[2]) and 0x08AAE214(&tmp[3], a2) fill two locals; 0x08C35350(self+0x24, &tmp[2]) returns a pair.
// Its low word goes to tmp[0] and tmp[4..] (also its low byte to tmp[4] and the word to tmp[0x14]); 0x08A5B9EC(&tmp[3]) and
// 0x08A69D68(&tmp[2]) finish.
void func_08AAE678(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 third = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    const u32 a = frame.at(8u);
    const u32 b = frame.at(0xCu);
    ctx.gpr[4] = a;
    call_here(rt, ctx, 0x08A6972Cu);
    ctx.gpr[4] = b;
    ctx.gpr[5] = third;
    call_here(rt, ctx, 0x08AAE214u);
    ctx.gpr[4] = self + 0x24u;
    ctx.gpr[5] = a;
    call_here(rt, ctx, 0x08C35350u);
    const u32 low = ctx.gpr[2];
    put(rt, frame.at(0u), low);
    put(rt, frame.at(0x14u), ctx.gpr[3]);
    store8(frame.at(4u), word(rt, frame.at(0x14u)));
    put(rt, frame.at(0x10u), low);
    ctx.gpr[4] = b;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = a;
    call_here(rt, ctx, 0x08A69D68u);
}
void func_08AD7E28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = G[5] << 4; G[5] = G[4] + G[5]; G[5] += 4u; G[2] = sext(load8(G[5] + 5u), 8); G[7] = G[4]; G[4] = word(rt, G[4] + 0x24u); G[2] <<= 4; ctx.fpr[0] = std::bit_cast<float>(G[6]); G[4] += G[2]; G[3] = word(rt, G[4] + 8u); ctx.fpr[3] = static_cast<float>(static_cast<std::int32_t>(G[6])); ctx.fpr[0] = std::bit_cast<float>(G[3]); G[2] = G[3] >> 1; G[6] = G[3] & 1u; G[6] |= G[2]; ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(G[3])); if (static_cast<std::int32_t>(G[3]) < 0) { ctx.fpr[0] = std::bit_cast<float>(G[6]); ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(G[6])); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[1]; } G[2] = sext(load8(G[7] + 0x44u), 8); G[1] = 0x39800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[2] = ctx.fpr[1] * ctx.fpr[0]; if (G[2] != 0u) { put_float(rt, G[5] + 8u, ctx.fpr[2]); return; } G[4] = sext(load16(G[4]), 16); ctx.fpr[1] = std::bit_cast<float>(G[4]); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[4])); ctx.fpr[0] = ctx.fpr[3] / ctx.fpr[0]; ctx.fpr[0] = ctx.fpr[2] * ctx.fpr[0]; put_float(rt, G[5] + 8u, ctx.fpr[0]); }
void func_08ADFB98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s8 = G[30]; { GuestFrame frame(ctx, 0x30u); G[30] = G[29]; G[17] = G[4]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x08AEB808u); G[3] = 0x08D40000u; G[2] = word(rt, 0x08D4069Cu); G[5] = 1u; G[2] <<= 2; G[2] += 0xFu; G[2] &= ~0xFu; G[29] -= G[2]; G[4] = G[29]; call_here(rt, ctx, 0x08ADE2B4u); G[16] = G[2]; call_here(rt, ctx, 0x08AEB82Cu); G[4] = G[29]; G[5] = G[16]; G[6] = G[17]; ctx.fpr[12] = ctx.fpr[20]; call_here(rt, ctx, 0x08ADF794u); G[29] = G[30]; ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; G[30] = s8; }
void func_08AE29E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x10u; G[17] = G[6]; G[6] = 0u; G[16] = G[4]; put(rt, G[5], G[2]); G[2] = sext(load16(G[4] + 0x12u), 16); G[4] = G[2]; bool direct = true; if (static_cast<std::int32_t>(G[2]) >= 0) { G[5] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08ADBE98u); if (G[2] != 0u) { G[7] = word(rt, G[2] + 0x14u); G[4] = sext(load8(G[2] + 8u), 8); G[5] = sext(load8(G[2] + 9u), 8); G[6] = word(rt, G[2] + 0x10u); direct = false; } } if (direct) { G[2] = word(rt, G[16] + 0x14u); G[6] = 0u; G[7] = 0u; G[5] = G[2] & 0xFFFFu; G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 16); } call_here(rt, ctx, 0x08AD9CD4u); put(rt, G[17], G[2]); } G[16] = s0; G[17] = s1; }
// Scans the null-terminated pointer array at a0: each element goes to 0x08B35FD8(element, a1). The index of the first element
// whose call returns 0 is the answer; when the array ends (or starts empty) the answer is a2.
void func_08AEA0F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 array = ctx.gpr[4];
    const u32 operand = ctx.gpr[5];
    const u32 fallback = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    u32 index = 0u;
    if (word(rt, array) != 0u) {
        for (;;) {
            ctx.gpr[4] = word(rt, array + index * 4u);
            ctx.gpr[5] = operand;
            call_here(rt, ctx, 0x08B35FD8u);
            const u32 current = index;
            index += 1u;
            if (ctx.gpr[2] == 0u) {
                ctx.gpr[2] = current;
                ctx.gpr[5] = current;
                return;
            }
            if (word(rt, array + index * 4u) == 0u) break;
        }
    }
    ctx.gpr[2] = fallback;
    ctx.gpr[5] = fallback;
}
void func_08B15408(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = G[8]; G[18] = G[5]; G[8] = G[6]; G[17] = 0xFFFFFFFFu; G[6] = G[2]; G[16] = 0xFFFFFFFFu; G[4] = word(rt, G[5] + 0xCu); G[7] = G[9]; if (G[4] != 0u) { G[2] = 2u; put(rt, G[5] + 4u, G[2]); } else { G[4] = word(rt, G[5] + 0x10u); call_here(rt, ctx, 0x08B33B30u); G[16] = G[2]; G[17] = G[3]; G[4] = G[2]; if (static_cast<std::int32_t>(G[3]) < 0) { call_here(rt, ctx, 0x08B1830Cu); put(rt, G[18] + 4u, G[2]); } } G[2] = G[16]; G[3] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Walks the list whose head is at 0x08D688FC (node: +4 next, +8 payload): the first node whose 0x08B35FD8(payload, a0) returns
// 0 is the answer; 0 when the list ends. An empty list gives 0.
void func_08B18FA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 key = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, 0x08D688FCu);
    if (node == 0u) {
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = 0u;
        return;
    }
    for (;;) {
        ctx.gpr[4] = word(rt, node + 8u);
        ctx.gpr[5] = key;
        call_here(rt, ctx, 0x08B35FD8u);
        if (ctx.gpr[2] == 0u) {
            ctx.gpr[2] = node;
            return;
        }
        node = word(rt, node + 4u);
        if (node == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
    }
}
void func_08B26D0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[6] << 4; G[10] = G[2] + G[4]; G[9] = word(rt, G[10]); if (static_cast<std::int32_t>(G[5]) < 0) { G[7] = G[5]; G[5] = G[6]; } else { G[3] = G[4] + (G[5] << 4); G[2] = word(rt, G[3]); G[2] = G[9] < G[2] ? 1u : 0u; G[8] = G[5]; if (G[2] != 0u) { G[7] = G[5]; G[5] = G[6]; } else { for (;;) { G[7] = sext(load16(G[3] + 6u), 16); G[2] = G[7] << 4; G[3] = G[4] + G[2]; if (static_cast<std::int32_t>(G[7]) < 0) break; G[2] = word(rt, G[3]); G[2] = G[9] < G[2] ? 1u : 0u; if (G[2] != 0u) break; G[8] = G[7]; } if (static_cast<std::int32_t>(G[8]) < 0) G[5] = G[6]; else { G[2] = (G[8] << 4) + G[4]; store16(G[2] + 6u, G[6]); } } } G[2] = G[5]; store16(G[10] + 6u, G[7]); }
// Dispatch on a0. a0 = 1 and a1 = 0xFFFF: 0x08C19CEC(0x08D691F0, 0x08CB54C0, 0), then tail call 0x08B331B0(0x08D691D8, ...).
// a0 = 0 and a1 = 0xFFFF: 0x08B34DA0(0x08D691D8, 0xFFFF), then tail call 0x08C19DB8(0x08D691F0, 0xFFFF). Otherwise return with
// v0 = 1 (a0 = 1) or 0xFFFF (a0 = 0) and v1 = a1.
void func_08B33328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 kind = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    u32 target = 0u;
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 1u;
        ctx.gpr[3] = value;
        if (kind == 1u) {
            if (value == 0xFFFFu) {
                ctx.gpr[4] = 0x08D691F0u;
                ctx.gpr[5] = 0x08CB54C0u;
                ctx.gpr[6] = 0u;
                call_here(rt, ctx, 0x08C19CECu);
                ctx.gpr[4] = 0x08D691D8u;
                target = 0x08B331B0u;
                tail = true;
            }
        } else if (kind == 0u) {
            ctx.gpr[2] = 0xFFFFu;
            if (value == 0xFFFFu) {
                ctx.gpr[4] = 0x08D691D8u;
                call_here(rt, ctx, 0x08B34DA0u);
                ctx.gpr[4] = 0x08D691F0u;
                target = 0x08C19DB8u;
                tail = true;
            }
        }
    }
    if (tail) tail_call(ctx, target, {ctx.gpr[4], ctx.gpr[5]});
}
void func_08B4E24C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = (G[6] << 2) + G[4]; ctx.fpr[1] = float_at(rt, G[6]); G[2] = (G[5] << 2) + G[4]; ctx.fpr[1] = ctx.fpr[1] * ctx.fpr[12]; ctx.fpr[0] = float_at(rt, G[2]); G[3] = G[5] + 4u; G[3] <<= 2; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; G[3] += G[4]; G[7] = G[5] + 8u; G[7] <<= 2; put_float(rt, G[2], ctx.fpr[0]); G[7] += G[4]; G[5] += 0xCu; ctx.fpr[0] = float_at(rt, G[6] + 0x10u); ctx.fpr[1] = float_at(rt, G[3]); G[5] <<= 2; ctx.fpr[0] = ctx.fpr[12] * ctx.fpr[0]; G[5] += G[4]; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; put_float(rt, G[3], ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[6] + 0x20u); ctx.fpr[1] = float_at(rt, G[7]); ctx.fpr[0] = ctx.fpr[12] * ctx.fpr[0]; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; put_float(rt, G[7], ctx.fpr[1]); ctx.fpr[2] = float_at(rt, G[6] + 0x30u); ctx.fpr[0] = float_at(rt, G[5]); ctx.fpr[12] = ctx.fpr[12] * ctx.fpr[2]; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[12]; put_float(rt, G[5], ctx.fpr[0]); }
void func_08B61DF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { G[5] = 0x08D6E1A0u; GuestFrame frame(ctx, 0x10u); G[3] = G[4] < G[5] ? 1u : 0u; bool pool = false; if (G[3] == 0u) { G[2] = 0x08D721A0u; G[2] = G[4] < G[2] ? 1u : 0u; pool = G[2] != 0u; G[2] = G[4] - G[5]; } if (!pool) { G[4] -= 0x50u; tail = true; } else { G[16] = G[2] >> 9; call_here(rt, ctx, 0x08C7A888u); G[4] = 0x08D70000u; G[5] = word(rt, 0x08D6E194u); G[3] = 1u; G[3] <<= (G[16] & 31u); G[3] = ~(0u | G[3]); G[3] &= G[5]; put(rt, 0x08D6E194u, G[3]); G[3] = 0x08D70000u; G[4] = G[2]; put(rt, 0x08D6E198u, G[2]); call_here(rt, ctx, 0x08C7A8A8u); } } G[16] = s0; if (tail) jump(ctx, 0x08B35254u); }
void func_08B63A70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[18] = G[5]; G[17] = G[4]; G[2] = word(rt, G[4] + 0xCu); put(rt, frame.at(0x10u), G[6]); G[2] -= G[7]; G[16] = G[2] - 1u; G[4] = G[16]; for (;;) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B63614u); G[16] = G[2]; G[2] = word(rt, frame.at(0u)); G[4] = G[17]; G[5] = G[2]; if (G[2] == 0u) break; call_here(rt, ctx, 0x08B63924u); G[4] = G[2]; G[5] = G[18]; G[6] = frame.at(0x10u); call_here(rt, ctx, 0x08B639D8u); G[4] = G[16]; if (G[2] != 0u) { G[2] = 1u; break; } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B7B5D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x90u); G[2] = 4u; put(rt, frame.at(0x78u), G[6]); put(rt, frame.at(0x7Cu), G[7]); put(rt, frame.at(0x80u), G[8]); put(rt, frame.at(0x84u), G[9]); put(rt, frame.at(0x88u), G[10]); put(rt, frame.at(0x8Cu), G[11]); G[16] = G[5]; put(rt, frame.at(0x14u), G[4]); put(rt, frame.at(4u), G[4]); store16(frame.at(0x10u), G[2]); call_here(rt, ctx, 0x08B35F60u); G[3] = 0x08B7B5D0u; G[4] = frame.at(0x78u); put(rt, frame.at(0x24u), G[3]); put(rt, frame.at(0u), G[4]); put(rt, frame.at(0x18u), G[2]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0x34u), 0u); put(rt, frame.at(0x48u), 0u); call_here(rt, ctx, 0x08B796C4u); G[4] = G[2]; G[7] = word(rt, frame.at(0u)); G[6] = G[16]; G[5] = frame.at(4u); call_here(rt, ctx, 0x08B7F220u); } G[16] = s0; }
// Destructor-like: self's vtable becomes 0x08CC40C0 and 0x08BBB838(*(self+0x10), *(self+0x14), &tmp[1]) runs; the pointer at
// +0x10 is released (0x08B35254) when set. Then 0x08BBBA34(*(self+4), *(self+8), &tmp[0]) runs, the pointer at +4 is released,
// the vtable becomes 0x08CC4040 and 0x08B64654(self) finishes.
void func_08BBBD9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[2] = 0x08CC40C0u;
    put(rt, self, ctx.gpr[2]);
    ctx.gpr[4] = word(rt, self + 0x10u);
    ctx.gpr[5] = word(rt, self + 0x14u);
    ctx.gpr[6] = frame.at(1u);
    call_here(rt, ctx, 0x08BBB838u);
    const u32 first = word(rt, self + 0x10u);
    ctx.gpr[2] = first;
    ctx.gpr[4] = first;
    if (first != 0u) call_here(rt, ctx, 0x08B35254u);
    ctx.gpr[4] = word(rt, self + 4u);
    ctx.gpr[5] = word(rt, self + 8u);
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08BBBA34u);
    const u32 second = word(rt, self + 4u);
    ctx.gpr[2] = second;
    ctx.gpr[4] = second;
    if (second != 0u) call_here(rt, ctx, 0x08B35254u);
    ctx.gpr[2] = 0x08CC4040u;
    put(rt, self, ctx.gpr[2]);
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08B64654u);
}
void func_08BBE8D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { G[18] = G[4]; do { G[4] = G[16]; G[5] = G[17]; G[18] += 0x10u; if (G[16] != 0u) { call_here(rt, ctx, 0x08B9432Cu); G[2] = word(rt, G[17] + 0xCu); G[3] = word(rt, G[17] + 4u); G[4] = word(rt, G[17] + 8u); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 4u, G[3]); put(rt, G[16] + 8u, G[4]); } G[17] = G[18]; G[16] += 0x10u; } while (G[19] != G[18]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Copies a run of 16-byte records from [a0, a1) to the buffer at a2. For each record, 0x08B9432C(dest, source) runs when dest is
// not null, then the record's words at +0xC, +4 and +8 are stored at dest. Returns (v0) the destination after the last record.
void func_08BBEC68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { G[18] = G[4]; do { G[4] = G[16]; G[5] = G[17]; G[18] += 0x10u; if (G[16] != 0u) { call_here(rt, ctx, 0x08B9432Cu); G[2] = word(rt, G[17] + 0xCu); G[3] = word(rt, G[17] + 4u); G[4] = word(rt, G[17] + 8u); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 4u, G[3]); put(rt, G[16] + 8u, G[4]); } G[17] = G[18]; G[16] += 0x10u; } while (G[19] != G[18]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Copies a run of 16-byte records from [a0, a1) to the buffer at a2. For each record, 0x08B9432C(dest, source) runs when dest is
// not null, then the record's words at +0xC, +4 and +8 are stored at dest. Returns (v0) the destination after the last record.
void func_08BBF048(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { G[18] = G[4]; do { G[4] = G[16]; G[5] = G[17]; G[18] += 0x10u; if (G[16] != 0u) { call_here(rt, ctx, 0x08B9432Cu); G[2] = word(rt, G[17] + 0xCu); G[3] = word(rt, G[17] + 4u); G[4] = word(rt, G[17] + 8u); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 4u, G[3]); put(rt, G[16] + 8u, G[4]); } G[17] = G[18]; G[16] += 0x10u; } while (G[19] != G[18]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Allocates an 8-byte object (0x08B62344) with vtable 0x08CC4F50 and runs 0x08C7464C(object + 4, a2) on its second part. The slot at a1 takes the
// new object; its old occupant, when there was one, is tail called through its vtable's +4 entry with a0 = occupant and v0 = vtable.
// Without an occupant the function returns with v0 = 0.
void func_08BC3AC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 slot = ctx.gpr[5];
        const u32 source = ctx.gpr[6];
        ctx.gpr[4] = 0x8u;
        call_here(rt, ctx, 0x08B62344u);
        const u32 object = ctx.gpr[2];
        put(rt, object, 0x08CC4F50u);
        ctx.gpr[4] = object + 4u;
        ctx.gpr[5] = source;
        call_here(rt, ctx, 0x08C7464Cu);
        const u32 previous = word(rt, slot);
        put(rt, slot, object);
        ctx.gpr[2] = previous;
        ctx.gpr[4] = previous;
        if (previous != 0u) {
            const u32 vtable = word(rt, previous);
            ctx.gpr[2] = vtable;
            target = word(rt, vtable + 4u);
        }
    }
    if (target != 0u) jump(ctx, target);
}
// Allocates a 0x14-byte block (0x08B62344), initialises it through 0x08BC624C (floats 1.0 at +8 and +0, 0.5 at +0xC, zero word at
// +0x10), then clears the record at a0 (two words and a flag byte) and fills it with 0x08BC60E4(record, block, 0). The flag byte is
// set to 1 afterwards; v0 = record.
void func_08BC62EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 record = ctx.gpr[4];
    ctx.gpr[4] = 0x14u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 block = ctx.gpr[2];
    ctx.gpr[4] = block;
    call_here(rt, ctx, 0x08BC624Cu);
    ctx.fpr[1] = 1.0f;
    ctx.fpr[0] = 0.5f;
    put_float(rt, block + 8u, ctx.fpr[1]);
    put_float(rt, block + 0xCu, ctx.fpr[0]);
    put_float(rt, block, ctx.fpr[1]);
    put_float(rt, block + 4u, ctx.fpr[1]);
    put(rt, block + 0x10u, 0u);
    put(rt, record, 0u);
    put(rt, record + 4u, 0u);
    store8(record + 8u, 0u);
    ctx.gpr[4] = record;
    ctx.gpr[5] = block;
    ctx.gpr[6] = 0u;
    call_here(rt, ctx, 0x08BC60E4u);
    store8(record + 8u, 1u);
    ctx.gpr[2] = record;
}
// Sets the vtable at a0 to 0x08CCBA90 and calls 0x08A5B9EC on the members at +0x3C and +0x38. 0x08B856B0 then reads the range
// +0x2C..+0x34 into a frame slot; the storage at +0x2C (size: the range rounded down to words) goes to 0x08A5BC54 when it is not
// null, and 0x08974124(self) ends the function.
void func_08BE75C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CCBA90u);
    ctx.gpr[4] = self + 0x3Cu;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = self + 0x38u;
    call_here(rt, ctx, 0x08A5B9ECu);
    const u32 range = self + 0x2Cu;
    ctx.gpr[4] = word(rt, range);
    ctx.gpr[5] = word(rt, range + 4u);
    ctx.gpr[6] = frame.at(0u);
    call_here(rt, ctx, 0x08B856B0u);
    const u32 begin = word(rt, range);
    const u32 end = word(rt, range + 8u);
    const u32 bytes = static_cast<u32>(static_cast<s32>(end - begin) >> 2) << 2;
    ctx.gpr[4] = begin;
    ctx.gpr[5] = bytes;
    ctx.gpr[6] = 4u;
    if (begin != 0u) call_here(rt, ctx, 0x08A5BC54u);
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08974124u);
}
// Sets the vtable at a0 to 0x08CD5E58. When the node at (a0 + 0x14) - 0xC is not the sentinel 0x08D74FD0, 0x08B60804(node - 4, -1)
// runs and, if it returns <= 0, 0x08B8542C(node, frame slot). Then the vtable becomes 0x08CD5E30 and 0x08A5B9EC(self + 0xC) and
// 0x08A5BB5C(self) run.
void func_08C3BFB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CD5E58u);
    const u32 end = word(rt, self + 0x14u);
    const u32 node = end - 0xCu;
    if (node != 0x08D74FD0u) {
        ctx.gpr[4] = end - 4u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = node;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<std::int32_t>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    put(rt, self, 0x08CD5E30u);
    ctx.gpr[4] = self + 0xCu;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08A5BB5Cu);
}
// Partition step of a sort over 8-byte records (float key at +4), from a0 up to a1, with the pivot key read from a2 + 4. Keys below
// the pivot are scanned up from the front and keys above it down from the back; each crossing pair is swapped. Returns (v0) the
// first record of the upper part.
void func_08C3EA44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float pivot = float_at(rt, ctx.gpr[6] + 4u);
    u32 low = ctx.gpr[4];
    u32 high = ctx.gpr[5];
    for (;;) {
        float low_key = float_at(rt, low + 4u);
        while (low_key < pivot) {
            low += 8u;
            low_key = float_at(rt, low + 4u);
        }
        u32 scan = high - 8u;
        float scan_key = float_at(rt, scan + 4u);
        bool crossed = low < scan;
        if (pivot < scan_key) {
            high -= 0xCu;
            bool more = false;
            do {
                scan_key = float_at(rt, high);
                scan -= 8u;
                more = pivot < scan_key;
                high -= 8u;
            } while (more);
            crossed = low < scan;
        }
        high = scan;
        if (!crossed) break;
        const u32 scan_word0 = word(rt, scan);
        const u32 scan_word1 = word(rt, scan + 4u);
        const u32 low_word = word(rt, low);
        put(rt, low, scan_word0);
        put(rt, low + 4u, scan_word1);
        low += 8u;
        put(rt, scan, low_word);
        put_float(rt, scan + 4u, low_key);
    }
    ctx.gpr[2] = low;
}
// Teardown: sets the vtable at a0 to 0x08CDB7F0, then 0x08B5C274 runs and is compared with the pointer that was at +0x10 before it;
// when they differ and that pointer is set, 0x08B61FC0 releases it. The object at +8, when set, gets the function at its vtable's
// +4 called with a0 = object. 0x08B61BC8(self + 0xC) and 0x08B5C280(self) run, and the function tail calls 0x08B64654(self).
void func_08C5A1C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDB7F0u);
        const u32 old_pointer = word(rt, self + 0x10u);
        call_here(rt, ctx, 0x08B5C274u);
        if (old_pointer != ctx.gpr[2]) {
            ctx.gpr[4] = word(rt, self + 0x10u);
            if (ctx.gpr[4] != 0u) call_here(rt, ctx, 0x08B61FC0u);
        }
        const u32 member = word(rt, self + 8u);
        ctx.gpr[4] = member;
        if (member != 0u) {
            const u32 vtable = word(rt, member);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable + 4u);
            call_here(rt, ctx, ctx.gpr[2]);
        }
        ctx.gpr[4] = self + 0xCu;
        call_here(rt, ctx, 0x08B61BC8u);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08B5C280u);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// Flag-record helper: the word at a2 + 0xC gets its bits masked with 0xFFFFBFA5 and or'ed with 0x208 while 0x08C67404 runs on a
// frame copy of the word and byte from a1 (a3 is the sign-extended byte). The record's word is then restored, and v0 is the
// callee's result; v1 is the word read back from the frame.
void func_08C676F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x50u); G[2] = 0xFFFFBFA5u; G[7] = sext(G[7] & 0xFFu, 8); G[18] = G[6]; G[19] = word(rt, G[6] + 0xCu); G[9] = load8(G[5] + 4u); G[3] = word(rt, G[5]); G[2] = G[19] & G[2]; G[2] |= 0x208u; G[5] = frame.at(0x10u); put(rt, G[6] + 0xCu, G[2]); store8(frame.at(0x14u), G[9]); put(rt, frame.at(0x10u), G[3]); call_here(rt, ctx, 0x08C67404u); G[16] = G[2]; put(rt, frame.at(0x24u), G[3]); G[2] = load8(frame.at(0x24u)); put(rt, G[18] + 0xCu, G[19]); store8(frame.at(4u), G[2]); G[2] = G[16]; G[17] = word(rt, frame.at(4u)); G[3] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Allocates an 8-byte object (0x08B62344) with vtable 0x08CC4F08 and runs 0x08B9432C(object + 4, a2) on its second part. The slot at a1 takes the
// new object; its old occupant, when there was one, is tail called through its vtable's +4 entry with a0 = occupant and v0 = vtable.
// Without an occupant the function returns with v0 = 0.
void func_08BC3C40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[4] = 0x8u; G[18] = G[5]; G[17] = G[6]; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[2] = 0x08CC4F08u; put(rt, G[16], G[2]); G[4] = G[16] + 4u; G[5] = G[17]; call_here(rt, ctx, 0x08B9432Cu); G[2] = word(rt, G[18]); put(rt, G[18], G[16]); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[25] = word(rt, G[2] + 4u); target = G[25]; } } G[16] = s0; G[17] = s1; G[18] = s2; if (target != 0u) jump(ctx, target); }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_199
} // namespace gt::game

#define HOT199(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_199::name, gt::ReturnKind::kind)
// HOT199(0x08979738u, func_08979738, Word);  // no comparable synthetic case yet
// HOT199(0x0898AEA8u, func_0898AEA8, Word);  // no comparable synthetic case yet
HOT199(0x08BF8408u, func_08BF8408, Word);
HOT199(0x08B8CE80u, func_08B8CE80, Word);
HOT199(0x08BF0390u, func_08BF0390, Word);
HOT199(0x08BF3E1Cu, func_08BF3E1C, Word);
HOT199(0x08BFC928u, func_08BFC928, Word);
HOT199(0x08C05738u, func_08C05738, Word);
HOT199(0x08C07784u, func_08C07784, Word);
HOT199(0x08C0BF88u, func_08C0BF88, Word);
HOT199(0x08C0F294u, func_08C0F294, Word);
HOT199(0x08C37200u, func_08C37200, Word);
HOT199(0x08BEB148u, func_08BEB148, Word);
HOT199(0x08BEB69Cu, func_08BEB69C, Word);
HOT199(0x08BF2464u, func_08BF2464, Word);
HOT199(0x08BF270Cu, func_08BF270C, Word);
HOT199(0x08BF3738u, func_08BF3738, Word);
HOT199(0x08BF69CCu, func_08BF69CC, Word);
HOT199(0x08BFC680u, func_08BFC680, Word);
HOT199(0x08C006CCu, func_08C006CC, Word);
HOT199(0x08C03CB0u, func_08C03CB0, Word);
HOT199(0x08C04298u, func_08C04298, Word);
HOT199(0x08C059E0u, func_08C059E0, Word);
HOT199(0x08C08A14u, func_08C08A14, Word);
HOT199(0x08C0A274u, func_08C0A274, Word);
HOT199(0x08C0A7C8u, func_08C0A7C8, Word);
HOT199(0x08C10700u, func_08C10700, Word);
HOT199(0x08C13508u, func_08C13508, Word);
HOT199(0x08C2D004u, func_08C2D004, Word);
// HOT199(0x0896DC4Cu, func_0896DC4C, Word);  // no comparable synthetic case yet
HOT199(0x08C58E34u, func_08C58E34, Word);
HOT199(0x08B71980u, func_08B71980, Word);
HOT199(0x0886DF08u, func_0886DF08, Word);
// HOT199(0x08980470u, func_08980470, Word);  // no comparable synthetic case yet
// HOT199(0x089C0160u, func_089C0160, Word);  // no comparable synthetic case yet
// HOT199(0x089C01E8u, func_089C01E8, Word);  // no comparable synthetic case yet
// HOT199(0x08A358F0u, func_08A358F0, Word);  // no comparable synthetic case yet
// HOT199(0x08A396A4u, func_08A396A4, Word);  // no comparable synthetic case yet
// HOT199(0x08A3B050u, func_08A3B050, Word);  // no comparable synthetic case yet
// HOT199(0x08A3B0D8u, func_08A3B0D8, Word);  // no comparable synthetic case yet
// HOT199(0x08A3B2A8u, func_08A3B2A8, Word);  // no comparable synthetic case yet
// HOT199(0x08A7150Cu, func_08A7150C, Word);  // no comparable synthetic case yet
// HOT199(0x08A71594u, func_08A71594, Word);  // no comparable synthetic case yet
// HOT199(0x089F2558u, func_089F2558, Word);  // no comparable synthetic case yet
// HOT199(0x089F2A10u, func_089F2A10, Word);  // no comparable synthetic case yet
// HOT199(0x089F2A98u, func_089F2A98, Word);  // no comparable synthetic case yet
// HOT199(0x089F2B20u, func_089F2B20, Word);  // no comparable synthetic case yet
// HOT199(0x089F2BA8u, func_089F2BA8, Word);  // no comparable synthetic case yet
// HOT199(0x089F2C30u, func_089F2C30, Word);  // no comparable synthetic case yet
// HOT199(0x089F2CB8u, func_089F2CB8, Word);  // no comparable synthetic case yet
// HOT199(0x089F2D40u, func_089F2D40, Word);  // no comparable synthetic case yet
HOT199(0x08C02570u, func_08C02570, Word);
HOT199(0x08C104F0u, func_08C104F0, Word);
HOT199(0x08C13DF0u, func_08C13DF0, Word);
HOT199(0x08C13F8Cu, func_08C13F8C, Word);
HOT199(0x08C140E0u, func_08C140E0, Word);
// HOT199(0x089BA2F8u, func_089BA2F8, Word);  // no comparable synthetic case yet
// HOT199(0x089BBD28u, func_089BBD28, Word);  // no comparable synthetic case yet
// HOT199(0x089BBDB0u, func_089BBDB0, Word);  // no comparable synthetic case yet
// HOT199(0x08A103E0u, func_08A103E0, Word);  // no comparable synthetic case yet
HOT199(0x08C58EBCu, func_08C58EBC, Word);
HOT199(0x08C58FD4u, func_08C58FD4, Word);
HOT199(0x08C5905Cu, func_08C5905C, Word);
HOT199(0x08B71A08u, func_08B71A08, Word);
HOT199(0x08B71BD0u, func_08B71BD0, Word);
HOT199(0x08B71C58u, func_08B71C58, Word);
// HOT199(0x0886EB48u, func_0886EB48, Word);  // no comparable synthetic case yet
// HOT199(0x0887EE68u, func_0887EE68, Word);  // no comparable synthetic case yet
HOT199(0x0887F7E8u, func_0887F7E8, Word);
// HOT199(0x08843680u, func_08843680, Word);  // no comparable synthetic case yet
// HOT199(0x08843E7Cu, func_08843E7C, Word);  // no comparable synthetic case yet
// HOT199(0x0880C0ACu, func_0880C0AC, Word);  // no comparable synthetic case yet
HOT199(0x0880F1F4u, func_0880F1F4, Word);
// HOT199(0x0885C538u, func_0885C538, Word);  // no comparable synthetic case yet
// HOT199(0x0888D82Cu, func_0888D82C, Word);  // no comparable synthetic case yet
// HOT199(0x08843DF4u, func_08843DF4, Word);  // no comparable synthetic case yet
// HOT199(0x08843F04u, func_08843F04, Word);  // no comparable synthetic case yet
HOT199(0x0888FF7Cu, func_0888FF7C, Word);
HOT199(0x08891710u, func_08891710, Word);
// HOT199(0x088A2364u, func_088A2364, Word);  // no comparable synthetic case yet
HOT199(0x088A7310u, func_088A7310, Word);
HOT199(0x088B1C04u, func_088B1C04, Word);
// HOT199(0x088BBC70u, func_088BBC70, Word);  // no comparable synthetic case yet
HOT199(0x088BBE4Cu, func_088BBE4C, Word);
HOT199(0x088A73E4u, func_088A73E4, Word);
HOT199(0x088D9DD0u, func_088D9DD0, Word);
// HOT199(0x088DA8DCu, func_088DA8DC, Word);  // no comparable synthetic case yet
HOT199(0x088E5148u, func_088E5148, Word);
// HOT199(0x088E698Cu, func_088E698C, Word);  // no comparable synthetic case yet
HOT199(0x088EF828u, func_088EF828, Word);
HOT199(0x088F1BB8u, func_088F1BB8, Word);
HOT199(0x088F7364u, func_088F7364, Word);
HOT199(0x088E6A14u, func_088E6A14, Word);
// HOT199(0x0891FE68u, func_0891FE68, Word);  // no comparable synthetic case yet
HOT199(0x089274C8u, func_089274C8, Word);
// HOT199(0x08930F8Cu, func_08930F8C, Word);  // no comparable synthetic case yet
HOT199(0x0893A31Cu, func_0893A31C, Word);
HOT199(0x08949B9Cu, func_08949B9C, Float);
HOT199(0x08958E98u, func_08958E98, Word);
HOT199(0x089592BCu, func_089592BC, Word);
HOT199(0x0895A050u, func_0895A050, Word);
HOT199(0x0897D76Cu, func_0897D76C, Word);
HOT199(0x08992008u, func_08992008, Word);
// HOT199(0x08999FC0u, func_08999FC0, Word);  // no comparable synthetic case yet
HOT199(0x089B5C4Cu, func_089B5C4C, Word);
HOT199(0x089C1AE0u, func_089C1AE0, Word);
HOT199(0x089E1C08u, func_089E1C08, Word);
// HOT199(0x089FCFB8u, func_089FCFB8, Word);  // no comparable synthetic case yet
// HOT199(0x08A073E0u, func_08A073E0, Word);  // no comparable synthetic case yet
HOT199(0x08A12190u, func_08A12190, Word);
// HOT199(0x08A19BA0u, func_08A19BA0, Word);  // no comparable synthetic case yet
HOT199(0x08A209A4u, func_08A209A4, Word);
HOT199(0x08A34FB8u, func_08A34FB8, Word);
// HOT199(0x08A351B4u, func_08A351B4, Word);  // no comparable synthetic case yet
// HOT199(0x08A406E4u, func_08A406E4, Word);  // no comparable synthetic case yet
HOT199(0x08A12218u, func_08A12218, Word);
// HOT199(0x08A3AFC8u, func_08A3AFC8, Word);  // no comparable synthetic case yet
HOT199(0x08A44ADCu, func_08A44ADC, Word);
HOT199(0x08A50EC0u, func_08A50EC0, Word);
HOT199(0x08A58E68u, func_08A58E68, Word);
HOT199(0x08A6B418u, func_08A6B418, Word);
HOT199(0x08A7161Cu, func_08A7161C, Word);
HOT199(0x08A8BC0Cu, func_08A8BC0C, Word);
HOT199(0x08A9932Cu, func_08A9932C, Word);
HOT199(0x08A8BC94u, func_08A8BC94, Word);
HOT199(0x08AA0D0Cu, func_08AA0D0C, Word);
// HOT199(0x08AAE5F0u, func_08AAE5F0, Word);  // no comparable synthetic case yet
HOT199(0x08AAE678u, func_08AAE678, Word);
HOT199(0x08AD7E28u, func_08AD7E28, Word);
HOT199(0x08ADFB98u, func_08ADFB98, Word);
HOT199(0x08AE29E4u, func_08AE29E4, Word);
HOT199(0x08AEA0F0u, func_08AEA0F0, Word);
HOT199(0x08B15408u, func_08B15408, DoubleWord);
HOT199(0x08B18FA8u, func_08B18FA8, Word);
// HOT199(0x08B26D0Cu, func_08B26D0C, Word);  // no comparable synthetic case yet
HOT199(0x08B33328u, func_08B33328, Word);
HOT199(0x08B4E24Cu, func_08B4E24C, Word);
HOT199(0x08B61DF4u, func_08B61DF4, Word);
// HOT199(0x08B63A70u, func_08B63A70, Word);  // no comparable synthetic case yet
HOT199(0x08B7B5D8u, func_08B7B5D8, Word);
HOT199(0x08BBBD9Cu, func_08BBBD9C, Word);
HOT199(0x08BBE8D0u, func_08BBE8D0, Word);
// HOT199(0x08BBEC68u, func_08BBEC68, Word);  // no comparable synthetic case yet
// HOT199(0x08BBF048u, func_08BBF048, Word);  // no comparable synthetic case yet
HOT199(0x08BC3AC0u, func_08BC3AC0, Word);
HOT199(0x08BC62ECu, func_08BC62EC, Word);
HOT199(0x08BE75C4u, func_08BE75C4, Word);
HOT199(0x08C3BFB8u, func_08C3BFB8, Word);
HOT199(0x08C3EA44u, func_08C3EA44, Word);
HOT199(0x08C5A1C4u, func_08C5A1C4, Word);
// HOT199(0x08C676F0u, func_08C676F0, DoubleWord);  // no comparable synthetic case yet
// HOT199(0x08BC3C40u, func_08BC3C40, Word);  // no comparable synthetic case yet
