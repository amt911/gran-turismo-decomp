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
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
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
void func_089F2CB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x089F2518u); G[4] = 0x08CA8158u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089F1754u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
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
void func_089BA2F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x089BA1E4u); G[4] = 0x08CA5C04u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[17]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089BBD28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x089BB3A8u); G[4] = 0x08CA5CB0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16] + 0x54u); G[4] = G[17]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089BBDB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(8u); call_here(rt, ctx, 0x089BB3A8u); G[4] = 0x08CA5CB0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16] + 0x50u); G[4] = G[17]; G[5] = frame.at(4u); put(rt, frame.at(4u), G[2]); call_here(rt, ctx, 0x08A76AACu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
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
void func_0886EB48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[5] = 5u; G[17] = G[6]; G[16] = G[4]; call_here(rt, ctx, 0x0886A9A0u); G[4] = G[16]; if (G[2] == 0u) { G[5] = word(rt, G[16] + 0x70u); G[5] += 0x64u; call_here(rt, ctx, 0x0886AAA4u); } G[4] = word(rt, G[16] + 0x70u); G[5] = G[18]; G[6] = G[17]; G[4] += 0x64u; call_here(rt, ctx, 0x0886F874u); G[4] = G[16]; G[5] = 5u; G[3] = 1u; if (G[2] == 0u) { call_here(rt, ctx, 0x0886AA0Cu); G[3] = 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0887EE68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[5] = 5u; G[17] = G[6]; G[16] = G[4]; call_here(rt, ctx, 0x0886A9A0u); G[4] = G[16]; if (G[2] == 0u) { G[5] = word(rt, G[16] + 0x74u); G[5] += 0x14u; call_here(rt, ctx, 0x0886AAA4u); } G[4] = word(rt, G[16] + 0x74u); G[5] = G[18]; G[6] = G[17]; G[4] += 0x14u; call_here(rt, ctx, 0x0886F874u); G[4] = G[16]; G[5] = 5u; G[3] = 1u; if (G[2] == 0u) { call_here(rt, ctx, 0x0886AA0Cu); G[3] = 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0887F7E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[5] = 5u; G[17] = G[6]; G[16] = G[4]; call_here(rt, ctx, 0x0886A9A0u); G[4] = G[16]; if (G[2] == 0u) { G[5] = word(rt, G[16] + 0x74u); G[5] += 0x50u; call_here(rt, ctx, 0x0886AAA4u); } G[4] = word(rt, G[16] + 0x74u); G[5] = G[18]; G[6] = G[17]; G[4] += 0x50u; call_here(rt, ctx, 0x0886F874u); G[4] = G[16]; G[5] = 5u; G[3] = 1u; if (G[2] == 0u) { call_here(rt, ctx, 0x0886AA0Cu); G[3] = 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08843680(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x088435A8u); G[4] = 0x08C9C7CCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08843404u); G[5] = word(rt, G[2] + 0x84u); G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08843E7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x088435A8u); G[4] = 0x08C9C7CCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08843404u); G[5] = load8(G[2] + 0x80u); G[4] = G[17]; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0880C0AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16] + 0x30u; G[2] = word(rt, G[17]); G[5] = frame.at(8u); if (G[2] != 0u) { G[2] = 0x0880C838u; put(rt, frame.at(8u), G[2]); put(rt, frame.at(0xCu), G[16]); call_here(rt, ctx, 0x0886924Cu); } else { G[5] = frame.at(0u); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); call_here(rt, ctx, 0x0886924Cu); } G[2] = G[16] + 0x208u; G[4] = G[2]; if (G[17] != G[2]) { G[5] = word(rt, G[17]); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08B3457Cu); } G[16] = s0; G[17] = s1; }
void func_0880F1F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x0880F0C0u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08C986F4u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16]); G[4] = 0x08C986DCu; G[17] = word(rt, G[17] + 0xE8u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); put(rt, G[17] + 0x290u, G[2]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_0885C538(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 8u; G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17] + 4u); call_here(rt, ctx, 0x0885E430u); G[4] = G[16]; call_here(rt, ctx, 0x08B3457Cu); G[4] = G[17]; call_here(rt, ctx, 0x0885C3C8u); G[2] = word(rt, G[17]); G[4] = 0u; G[6] = 0xFFFFFFFFu; put(rt, G[2] + 0x30u, 0u); G[7] = 0xFFFFFFFFu; G[5] = 8u; G[2] = word(rt, G[17]); put(rt, G[2] + 0x34u, 0u); do { G[3] = word(rt, G[17]); G[2] = G[4] << 3; G[4] += 1u; G[2] += G[3]; put(rt, G[2] + 0x38u, G[6]); put(rt, G[2] + 0x3Cu, G[7]); } while (G[4] != G[5]); } G[16] = s0; G[17] = s1; }
void func_0888D82C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0xB0u); G[7] &= 0xFFu; const bool zero = G[7] == 0u; G[18] = G[6]; G[17] = G[5]; G[16] = G[4]; G[4] = word(rt, G[4] + 4u); call_here(rt, ctx, 0x088DA788u); G[3] = load8(G[2] + 0x198u); if (zero) { G[3] |= 1u; store8(G[2] + 0x198u, G[3]); } else { G[5] = frame.at(0u); G[3] |= 2u; store8(G[2] + 0x198u, G[3]); G[2] = 0x18u; G[4] = word(rt, G[16] + 0x18u); put(rt, frame.at(0u), G[2]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(0xCu), G[17]); call_here(rt, ctx, 0x088936A4u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08843DF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x088435A8u); G[4] = 0x08C9C7CCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08843404u); G[5] = word(rt, G[2] + 0x7Cu); G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08843F04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x088435A8u); G[4] = 0x08C9C7CCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08843404u); G[5] = load8(G[2] + 0x81u); G[4] = G[17]; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0888FF7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x0888F550u); G[3] = word(rt, G[2] + 0xD8u); G[4] = word(rt, G[2] + 0xDCu); G[5] = __builtin_bswap32(G[3]); G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u; G[4] = __builtin_bswap32(G[4]); bool hit = false; if (G[2] != 0u) { G[2] = (G[16] << 5) + G[4]; G[3] = word(rt, G[2]); G[3] = __builtin_bswap32(G[3]); G[2] = 1u; if (G[16] == G[3]) hit = true; } if (!hit) { G[3] = G[4]; G[4] = 0u; for (;;) { G[2] = static_cast<std::int32_t>(G[4]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u; G[4] += 1u; if (G[2] == 0u) break; G[2] = word(rt, G[3]); G[2] = __builtin_bswap32(G[2]); G[3] += 0x20u; if (G[16] == G[2]) { G[2] = 1u; break; } } } } G[16] = s0; }
void func_08891710(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[17] = G[5]; G[16] = G[6]; G[2] = word(rt, G[4] + 4u); G[4] = G[5]; G[2] = G[2] < G[6] ? 1u : 0u; G[5] = G[6]; bool ok = false; if (G[2] == 0u) { call_here(rt, ctx, 0x08891124u); G[5] = G[17]; G[6] = G[16]; if (G[2] != 0u) { G[4] = word(rt, G[18]); put(rt, G[18] + 4u, G[16]); call_here(rt, ctx, 0x08B79A88u); G[6] = word(rt, G[18] + 4u); G[5] = word(rt, G[18]); G[4] = G[18] + 8u; call_here(rt, ctx, 0x0888F53Cu); ok = true; } } G[2] = ok ? 1u : 0u; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088A2364(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = 0xFFFFFFFFu; G[17] = G[4]; G[16] = G[5]; G[6] = word(rt, G[4] + 0xCu); G[2] = G[6] + G[5]; G[3] = sext(load8(G[2]), 8); G[4] = G[3] << 7; G[2] = G[3] << 2; G[5] = G[6] + G[3]; G[2] = G[4] - G[2]; if (G[3] != G[18]) { store8(G[5], G[18]); G[4] = word(rt, G[17] + 4u); G[4] += G[2]; call_here(rt, ctx, 0x088A2274u); G[6] = word(rt, G[17] + 0xCu); } G[4] = G[16] + G[6]; store8(G[4], G[18]); G[3] = G[16] << 7; G[2] = G[16] << 2; G[4] = word(rt, G[17] + 4u); G[3] -= G[2]; G[4] += G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x088A2274u); }
void func_088A7310(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC2BD0u; G[18] = 3u; G[17] = G[4]; G[16] = G[17] + 0x38u; put(rt, G[4], G[2]); G[4] = G[4] + 0xCu; call_here(rt, ctx, 0x08958324u); do { G[4] = G[16]; G[18] -= 1u; call_here(rt, ctx, 0x0893600Cu); G[16] += 0x180u; } while (G[18] != 0u); G[2] = 0x65u; G[2] = __builtin_bswap32(G[2]); put(rt, G[17] + 4u, G[2]); G[4] = G[17]; call_here(rt, ctx, 0x088A70CCu); put(rt, G[17] + 0x4D0u, 0u); put(rt, G[17] + 0x4C0u, 0u); put(rt, G[17] + 0x4C4u, 0u); put(rt, G[17] + 0x4C8u, 0u); store8(G[17] + 0x4CCu, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088B1C04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[16] = G[4]; G[4] = word(rt, G[4] + 0x2E0u); call_here(rt, ctx, 0x088B1888u); G[6] = G[2]; G[4] = G[17]; G[5] = 0u; call_here(rt, ctx, 0x08B36018u); G[4] = frame.at(0u); G[5] = G[16] + 0x329u; put(rt, frame.at(0u), G[17]); call_here(rt, ctx, 0x08BB0E20u); G[4] = frame.at(0u); G[3] = word(rt, G[16] + 0x30Cu); G[2] = word(rt, G[16] + 0x308u); G[5] = frame.at(8u); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(8u), G[2]); call_here(rt, ctx, 0x08BB0E4Cu); G[5] = frame.at(0u); G[4] = G[16] + 0x310u; call_here(rt, ctx, 0x088B3D38u); G[4] = frame.at(0u); G[5] = G[16] + 0x32Au; call_here(rt, ctx, 0x08BB0E78u); } G[16] = s0; G[17] = s1; }
void func_088BBC70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[16] = word(rt, G[4] + 0x24u); G[5] = word(rt, G[4] + 0x1Cu); G[4] = frame.at(0u); G[6] = load8(G[16] + 0x10u); call_here(rt, ctx, 0x088C50B8u); G[2] = load8(G[16] + 0x11u); G[18] = word(rt, frame.at(0u)); G[2] -= 1u; if (static_cast<std::int32_t>(G[17]) >= 0) { G[17] += 1u; G[16] = 0u; G[5] = G[2] + 1u; do { G[2] = G[18] ^ G[5]; G[16] += 1u; if (G[2] == 0u) G[5] = 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x088C5324u); G[5] = G[2] + 1u; } while (G[17] != G[16]); } G[4] = frame.at(0u); G[5] = G[2]; call_here(rt, ctx, 0x088C50C4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088BBE4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[4] = G[5]; G[16] = G[5]; call_here(rt, ctx, 0x088C4D28u); G[3] = 2u; G[2] = word(rt, G[16] + 8u); G[4] = sext(load8(G[2] + 3u), 8); if (G[4] == G[3]) { G[3] = word(rt, G[16] + 0x18u); G[2] = load8(G[3] + 0x98u); if (G[2] != 0u) { G[5] = load8(G[3] + 0x97u); G[2] = load8(G[3] + 0x99u); if (G[5] != 0u || G[2] != 0u) { G[4] = word(rt, G[16] + 0x24u); G[2] &= 0xFFu; G[2] <<= 8; G[2] |= G[5]; store16(G[4] + 0x68u, G[2]); tail = true; } } } } G[16] = s0; if (tail) jump(ctx, 0x088BB57Cu); }
void func_088A73E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC2BD0u; G[18] = 3u; G[17] = G[4]; G[16] = G[17] + 0x38u; put(rt, G[4], G[2]); G[4] = G[4] + 0xCu; call_here(rt, ctx, 0x08958324u); do { G[4] = G[16]; G[18] -= 1u; call_here(rt, ctx, 0x0893600Cu); G[16] += 0x180u; } while (G[18] != 0u); G[2] = 0x65u; G[2] = __builtin_bswap32(G[2]); put(rt, G[17] + 4u, G[2]); G[4] = G[17]; call_here(rt, ctx, 0x088A70CCu); put(rt, G[17] + 0x4D0u, 0u); put(rt, G[17] + 0x4C0u, 0u); put(rt, G[17] + 0x4C4u, 0u); put(rt, G[17] + 0x4C8u, 0u); store8(G[17] + 0x4CCu, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088D9DD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[5] = 1u; G[16] = G[4]; G[2] = word(rt, G[4] + 0x5C8u); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08917918u); G[3] = 7u; G[5] = 1u; if (G[2] != G[3]) { G[4] = word(rt, G[16] + 0x5C8u); call_here(rt, ctx, 0x08917918u); G[3] = 6u; G[5] = G[16]; G[6] = G[17]; if (G[2] != G[3]) { G[4] = word(rt, G[16] + 0x5C8u); G[2] = word(rt, G[4]); G[25] = word(rt, G[2] + 0x30u); target = G[25]; } } } } G[16] = s0; G[17] = s1; if (target != 0u) jump(ctx, target); }
void func_088DA8DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[2] = G[5] << 5; G[17] = G[4]; G[4] = G[5] << 7; G[4] = G[4] - G[2]; G[4] = G[4] - G[5]; G[3] = word(rt, G[17] + 0xC0u); G[4] <<= 3; G[16] = G[5]; G[4] = G[3] + G[4]; call_here(rt, ctx, 0x088E89CCu); G[4] = word(rt, G[17] + 0x14Cu); G[5] = G[16]; call_here(rt, ctx, 0x088F8D58u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x088F8938u); G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x10u); G[5] = 0u; call_here(rt, ctx, G[2]); G[3] = word(rt, G[16]); G[4] = G[16]; G[25] = word(rt, G[3] + 0x1Cu); G[5] = 0u; target = G[25]; } G[16] = s0; G[17] = s1; jump(ctx, target); }
void func_088E5148(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[6] == 0u) { G[2] = word(rt, G[4]); put(rt, G[2] + 0x124u, 0u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x120u); store16(G[2] + 6u, 0u); store16(G[2], 0u); store16(G[2] + 2u, 0u); store16(G[2] + 4u, 0u); } else { call_here(rt, ctx, 0x088E511Cu); G[5] = G[18]; G[6] = G[16] << 1; if (G[2] != 0u) { G[2] = word(rt, G[17]); G[4] = word(rt, G[2] + 0x120u); call_here(rt, ctx, 0x08B79A88u); G[3] = word(rt, G[17]); put(rt, G[3] + 0x124u, G[16]); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088E698C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[3] = word(rt, G[4]); G[2] = sext(load8(G[3] + 0x52Fu), 8); G[4] = G[3] + 0xECu; if (G[2] != G[5]) { call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = 0xFFFFFFFFu; call_here(rt, ctx, G[2]); if (G[2] != 0u) { store8(G[2] + 0x8u, G[17]); G[2] = word(rt, G[16]); store8(G[2] + 0x52Fu, G[17]); } G[4] = word(rt, G[16]); G[4] += 0xECu; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B3457Cu); }
void func_088EF828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = 0x08CDD650u; G[2] = G[4] | G[7]; G[2] &= 3u; G[6] = G[4]; G[8] = G[7] + 0x90u; if (G[2] != 0u) { do { G[2] = load16(G[7]); G[3] = load16(G[7] + 2u); G[4] = load16(G[7] + 4u); G[5] = load16(G[7] + 6u); store16(G[6], G[2]); G[7] += 8u; G[6] += 8u; store16(G[6] - 6u, G[3]); store16(G[6] - 4u, G[4]); store16(G[6] - 2u, G[5]); } while (G[7] != G[8]); } else { do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[6], G[2]); G[7] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[7] != G[8]); } G[2] = load16(G[7]); store16(G[6], G[2]); }
void func_088F1BB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC3B30u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] = G[4] + 4u; call_here(rt, ctx, 0x08B28DCCu); put(rt, G[16] + 0x2Cu, 0u); G[2] = 0x08CC3BA8u; G[3] = G[16] + 0x30u; G[4] = 2u; do { G[4] -= 1u; put(rt, G[3], G[2]); put(rt, G[3] + 0x404u, 0u); G[3] += 0x408u; } while (G[4] != 0u); G[2] = 0x12345678u; put(rt, G[16] + 0x840u, G[2]); G[4] = G[16] + 0x844u; call_here(rt, ctx, 0x088F5AFCu); G[2] = 0xFFFFFFFFu; put(rt, G[16] + 0x9C8u, G[2]); store8(G[16] + 0x9CCu, 0u); put(rt, G[16] + 0x9B8u, 0u); put(rt, G[16] + 0x9BCu, 0u); store8(G[16] + 0x9C4u, 0u); } G[16] = s0; }
void func_088F7364(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = float_at(rt, G[5]); G[2] = G[4] + 0x1Cu; G[3] = G[4] + 0x10u; put_float(rt, G[4], ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[5] + 4u); put_float(rt, G[4] + 4u, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[5] + 8u); put_float(rt, G[4] + 8u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[5] + 0xCu); put_float(rt, G[4] + 0xCu, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[7] + 4u); ctx.fpr[1] = float_at(rt, G[7] + 0xCu); ctx.fpr[2] = float_at(rt, G[7] + 0x10u); ctx.fpr[3] = float_at(rt, G[7] + 8u); ctx.fpr[4] = float_at(rt, G[7]); put_float(rt, G[2] + 0x10u, ctx.fpr[2]); put_float(rt, G[2] + 8u, ctx.fpr[3]); put_float(rt, G[2] + 4u, ctx.fpr[0]); put_float(rt, G[2] + 0xCu, ctx.fpr[1]); put_float(rt, G[4] + 0x1Cu, ctx.fpr[4]); ctx.fpr[0] = float_at(rt, G[6]); put_float(rt, G[4] + 0x10u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[6] + 4u); put_float(rt, G[3] + 4u, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[6] + 8u); put_float(rt, G[3] + 8u, ctx.fpr[0]); G[2] = word(rt, G[4] + 0x100u); put(rt, G[4] + 0x30u, 0u); G[2] |= 0x100u; G[2] &= ~(1u << 9); put(rt, G[4] + 0x100u, G[2]); store8(G[4] + 0xFCu, 0u); store8(G[4] + 0xFDu, 0u); }
void func_088E6A14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[3] = word(rt, G[4]); G[2] = sext(load8(G[3] + 0x52Eu), 8); G[4] = G[3] + 0xECu; if (G[2] != G[5]) { call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = 0xFFFFFFFFu; call_here(rt, ctx, G[2]); if (G[2] != 0u) { store8(G[2] + 0x9u, G[17]); G[2] = word(rt, G[16]); store8(G[2] + 0x52Eu, G[17]); } G[4] = word(rt, G[16]); G[4] += 0xECu; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B3457Cu); }
void func_0891FE68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC5DC8u; G[19] = G[4]; G[18] = 0xDu; G[17] = 0u; G[16] = G[4]; put(rt, G[4], G[2]); do { G[2] = word(rt, G[16] + 0x250u); G[17] += 1u; G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); put(rt, G[16] + 0x250u, 0u); } G[16] += 4u; } while (G[17] != G[18]); G[4] = G[19]; call_here(rt, ctx, 0x08925FF8u); G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B64654u); }
void func_089274C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = load8(G[4] + 0x1FCFu); G[17] = G[4]; if (G[2] == 0u) { G[2] = word(rt, G[5] + 8u); G[16] = word(rt, G[5]); G[3] = word(rt, G[4] + 0x1FA4u); G[2] <<= 3; G[16] += G[2]; put(rt, G[4] + 0x1FB4u, G[3]); G[2] = word(rt, G[16]); G[2] <<= 2; G[2] += G[4]; G[3] = word(rt, G[2] + 0x1F70u); put(rt, G[4] + 0x1FA4u, G[3]); G[4] = G[3]; G[6] = word(rt, G[3]); G[2] = word(rt, G[6] + 0x18u); G[5] = word(rt, G[16] + 4u); call_here(rt, ctx, G[2]); G[3] = 1u; store8(G[17] + 0x1FC5u, G[3]); G[2] = word(rt, G[16] + 4u); G[3] = word(rt, G[16]); put(rt, G[17] + 0x1FACu, G[2]); put(rt, G[17] + 0x1FA8u, G[3]); } } G[16] = s0; G[17] = s1; }
void func_08930F8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; call_here(rt, ctx, 0x08931900u); G[16] = G[2]; G[2] = 0xFFFFFFFFu; G[17] = G[3]; if (G[16] == G[2] && G[3] == G[2]) G[3] = 0u; else { call_here(rt, ctx, 0x089363FCu); G[4] = G[2]; G[6] = G[16]; G[7] = G[17]; call_here(rt, ctx, 0x08936578u); G[3] = 0x08CF0000u; G[4] = word(rt, 0x08CF2980u); G[5] = G[2]; G[6] = G[18]; call_here(rt, ctx, 0x08938CB4u); G[3] = 1u; if (G[2] == 0u) G[3] = 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0893A31C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[18] = G[6]; G[16] = G[4]; call_here(rt, ctx, 0x08939F4Cu); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 31); G[2] >>= 29; G[3] = G[17] + G[2]; G[3] &= 7u; G[3] -= G[2]; G[2] = word(rt, G[16] + 0x10u); G[3] = G[17] - G[3]; G[3] += 0x18u; if (G[2] == 0u) { { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[18]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } put(rt, G[16] + 0xCu, G[3]); G[4] = ctx.lo; call_here(rt, ctx, 0x08B35DA0u); put(rt, G[16] + 0x10u, G[2]); put(rt, G[16] + 4u, G[17]); put(rt, G[16] + 8u, G[18]); } G[4] = G[16]; call_here(rt, ctx, 0x08939F54u); G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x0893A2ACu); }
void func_08949B9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[1] = 0xBFC90FDBu; ctx.fpr[1] = std::bit_cast<float>(G[1]); bool c = ctx.fpr[12] < ctx.fpr[1]; G[1] = 0x40490FDBu; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[1] = 0x3F800000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[0] = ctx.fpr[12] + ctx.fpr[0]; if (!c) { ctx.fpr[0] = 0.0f; G[1] = 0xBF800000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); c = ctx.fpr[12] < ctx.fpr[0]; ctx.fpr[0] = -ctx.fpr[12]; if (!c) { G[1] = 0x3FC90FDBu; ctx.fpr[0] = std::bit_cast<float>(G[1]); c = ctx.fpr[12] < ctx.fpr[0]; G[1] = 0x3F800000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[0] = ctx.fpr[12]; if (!c) { G[1] = 0x40490FDBu; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[12]; G[1] = 0xBF800000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); } } } put_float(rt, G[4], ctx.fpr[1]); }
void func_08958E98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[17] = G[5]; call_here(rt, ctx, 0x08959180u); G[5] = G[17]; G[4] = G[18]; G[16] = G[2]; call_here(rt, ctx, 0x0894CFF8u); G[19] = G[2]; G[3] = 0xFFFFFFFFu; G[2] = 1u; G[4] = G[18]; store8(G[16] + 0x74u, G[2]); G[17] = G[16] + 4u; put(rt, G[16] + 0x3Cu, G[3]); put(rt, G[16], G[3]); put(rt, G[16] + 0x9Cu, G[3]); store8(G[16] + 0x78u, 0u); call_here(rt, ctx, 0x08958D40u); G[6] = G[2]; G[4] = G[19]; G[5] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x0895A0D8u); }
void func_089592BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[8]; G[17] = G[7]; G[16] = G[6]; call_here(rt, ctx, 0x08959180u); G[5] = G[2]; G[6] = word(rt, G[2] + 0xA4u); G[7] = 0u; if (G[6] != 0u) { G[3] = word(rt, G[2] + 0x38u); G[4] = word(rt, G[2]); G[2] = 0x55555556u; G[3] -= G[4]; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 31); G[7] = 1u; G[2] = ctx.hi; G[2] -= G[3]; put(rt, G[16], G[2]); put(rt, G[17], G[6]); G[2] = word(rt, G[5] + 0xA8u); put(rt, G[18], G[2]); } G[2] = G[7]; } G[16] = s0; G[17] = s1; G[18] = s2; }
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
void func_08A6B418(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CD2338u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08A6AFBCu); G[3] = word(rt, G[16] + 0x1Cu); G[2] = 0x08D74FD0u; G[5] = 0xFFFFFFFFu; G[17] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08A72308u); G[4] = G[16]; G[5] = 0x24u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); } G[16] = s0; G[17] = s1; }
void func_08A7161C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CCD748u; G[17] = G[4]; G[6] = frame.at(0u); G[16] = G[4] + 0x18u; put(rt, G[4], G[2]); G[5] = word(rt, G[16] + 4u); G[4] = word(rt, G[4] + 0x18u); call_here(rt, ctx, 0x08C249F8u); G[2] = word(rt, G[17] + 0x18u); G[5] = word(rt, G[16] + 8u); G[6] = 4u; G[4] = G[2]; G[5] = G[5] - G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = G[17] + 0x14u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[17]; G[5] = 0x24u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); } G[16] = s0; G[17] = s1; }
void func_08A8BC0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rescale_and_describe(rt, ctx, 0x08B71328u);
}
void func_08A9932C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = frame.at(0u); if (G[6] == 0u) { call_here(rt, ctx, 0x08A98674u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CB23CCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x08A9846Cu); G[4] = G[17]; if (G[17] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A8BC94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    rescale_and_describe(rt, ctx, 0x08B712B0u);
}
void func_08AA0D0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; G[2] = word(rt, G[6]); { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[5] = 1u; G[16] = G[4]; G[4] = G[17]; if (G[2] == 0u) { call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[16]; if (G[16] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); G[5] = 0u; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_08AAE5F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x24u; G[16] = G[4]; G[4] = G[18]; G[16] += 0x28u; call_here(rt, ctx, 0x08C2B010u); G[4] = G[2]; G[5] = G[16]; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B5F444u); G[17] = G[2] + 0x10u; G[4] = G[2] + 0x14u; G[16] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A69D68u); G[4] = G[16]; G[5] = 0x18u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[2] = word(rt, G[18] + 0x14u); G[2] -= 1u; put(rt, G[18] + 0x14u, G[2]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AAE678(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x40u); G[16] = frame.at(8u); G[19] = G[4]; G[4] = G[16]; G[18] = frame.at(0xCu); G[17] = G[6]; call_here(rt, ctx, 0x08A6972Cu); G[5] = G[17]; G[4] = G[18]; call_here(rt, ctx, 0x08AAE214u); G[5] = G[16]; G[4] = G[19] + 0x24u; call_here(rt, ctx, 0x08C35350u); put(rt, frame.at(0x14u), G[3]); G[4] = G[18]; G[3] = load8(frame.at(0x14u)); put(rt, frame.at(0u), G[2]); store8(frame.at(4u), G[3]); put(rt, frame.at(0x10u), G[2]); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08A69D68u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08AD7E28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = G[5] << 4; G[5] = G[4] + G[5]; G[5] += 4u; G[2] = sext(load8(G[5] + 5u), 8); G[7] = G[4]; G[4] = word(rt, G[4] + 0x24u); G[2] <<= 4; ctx.fpr[0] = std::bit_cast<float>(G[6]); G[4] += G[2]; G[3] = word(rt, G[4] + 8u); ctx.fpr[3] = static_cast<float>(static_cast<std::int32_t>(G[6])); ctx.fpr[0] = std::bit_cast<float>(G[3]); G[2] = G[3] >> 1; G[6] = G[3] & 1u; G[6] |= G[2]; ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(G[3])); if (static_cast<std::int32_t>(G[3]) < 0) { ctx.fpr[0] = std::bit_cast<float>(G[6]); ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(G[6])); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[1]; } G[2] = sext(load8(G[7] + 0x44u), 8); G[1] = 0x39800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[2] = ctx.fpr[1] * ctx.fpr[0]; if (G[2] != 0u) { put_float(rt, G[5] + 8u, ctx.fpr[2]); return; } G[4] = sext(load16(G[4]), 16); ctx.fpr[1] = std::bit_cast<float>(G[4]); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[4])); ctx.fpr[0] = ctx.fpr[3] / ctx.fpr[0]; ctx.fpr[0] = ctx.fpr[2] * ctx.fpr[0]; put_float(rt, G[5] + 8u, ctx.fpr[0]); }
void func_08ADFB98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s8 = G[30]; { GuestFrame frame(ctx, 0x30u); G[30] = G[29]; G[17] = G[4]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x08AEB808u); G[3] = 0x08D40000u; G[2] = word(rt, 0x08D4069Cu); G[5] = 1u; G[2] <<= 2; G[2] += 0xFu; G[2] &= ~0xFu; G[29] -= G[2]; G[4] = G[29]; call_here(rt, ctx, 0x08ADE2B4u); G[16] = G[2]; call_here(rt, ctx, 0x08AEB82Cu); G[4] = G[29]; G[5] = G[16]; G[6] = G[17]; ctx.fpr[12] = ctx.fpr[20]; call_here(rt, ctx, 0x08ADF794u); G[29] = G[30]; ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; G[30] = s8; }
void func_08AE29E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x10u; G[17] = G[6]; G[6] = 0u; G[16] = G[4]; put(rt, G[5], G[2]); G[2] = sext(load16(G[4] + 0x12u), 16); G[4] = G[2]; bool direct = true; if (static_cast<std::int32_t>(G[2]) >= 0) { G[5] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08ADBE98u); if (G[2] != 0u) { G[7] = word(rt, G[2] + 0x14u); G[4] = sext(load8(G[2] + 8u), 8); G[5] = sext(load8(G[2] + 9u), 8); G[6] = word(rt, G[2] + 0x10u); direct = false; } } if (direct) { G[2] = word(rt, G[16] + 0x14u); G[6] = 0u; G[7] = 0u; G[5] = G[2] & 0xFFFFu; G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 16); } call_here(rt, ctx, 0x08AD9CD4u); put(rt, G[17], G[2]); } G[16] = s0; G[17] = s1; }
void func_08AEA0F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[5]; G[17] = 0u; G[2] = word(rt, G[4]); G[16] = G[4]; G[5] = G[19]; if (G[2] != 0u) { G[3] = 0u; G[2] = G[3] + G[16]; for (;;) { G[4] = word(rt, G[2]); G[5] = G[18]; call_here(rt, ctx, 0x08B35FD8u); G[5] = G[17]; G[17] += 1u; G[3] = G[17] << 2; G[4] = G[3] + G[16]; if (G[2] == 0u) break; G[2] = word(rt, G[4]); const bool more = G[2] != 0u; G[2] = G[3] + G[16]; if (!more) { G[5] = G[19]; break; } } } G[2] = G[5]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B15408(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = G[8]; G[18] = G[5]; G[8] = G[6]; G[17] = 0xFFFFFFFFu; G[6] = G[2]; G[16] = 0xFFFFFFFFu; G[4] = word(rt, G[5] + 0xCu); G[7] = G[9]; if (G[4] != 0u) { G[2] = 2u; put(rt, G[5] + 4u, G[2]); } else { G[4] = word(rt, G[5] + 0x10u); call_here(rt, ctx, 0x08B33B30u); G[16] = G[2]; G[17] = G[3]; G[4] = G[2]; if (static_cast<std::int32_t>(G[3]) < 0) { call_here(rt, ctx, 0x08B1830Cu); put(rt, G[18] + 4u, G[2]); } } G[2] = G[16]; G[3] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B18FA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[3] = word(rt, 0x08D688FCu); G[16] = G[3]; G[2] = G[3]; if (G[3] == 0u) G[2] = 0u; else for (;;) { G[4] = word(rt, G[2] + 8u); G[5] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] == 0u) { G[2] = G[16]; if (G[16] == 0u) G[2] = 0u; break; } G[2] = 0u; if (G[16] != 0u) { G[2] = G[16] + 4u; G[16] = word(rt, G[2]); } else G[16] = word(rt, G[2]); G[2] = G[16]; if (G[16] == 0u) { G[2] = 0u; break; } } } G[16] = s0; G[17] = s1; }
void func_08B26D0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[6] << 4; G[10] = G[2] + G[4]; G[9] = word(rt, G[10]); if (static_cast<std::int32_t>(G[5]) < 0) { G[7] = G[5]; G[5] = G[6]; } else { G[3] = G[4] + (G[5] << 4); G[2] = word(rt, G[3]); G[2] = G[9] < G[2] ? 1u : 0u; G[8] = G[5]; if (G[2] != 0u) { G[7] = G[5]; G[5] = G[6]; } else { for (;;) { G[7] = sext(load16(G[3] + 6u), 16); G[2] = G[7] << 4; G[3] = G[4] + G[2]; if (static_cast<std::int32_t>(G[7]) < 0) break; G[2] = word(rt, G[3]); G[2] = G[9] < G[2] ? 1u : 0u; if (G[2] != 0u) break; G[8] = G[7]; } if (static_cast<std::int32_t>(G[8]) < 0) G[5] = G[6]; else { G[2] = (G[8] << 4) + G[4]; store16(G[2] + 6u, G[6]); } } } G[2] = G[5]; store16(G[10] + 6u, G[7]); }
void func_08B33328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; G[3] = G[5]; if (G[4] == G[2]) { G[2] = 0xFFFFu; G[4] = 0x08D691F0u; G[5] = 0x08CB54C0u; G[6] = 0u; if (G[3] == G[2]) { call_here(rt, ctx, 0x08C19CECu); G[4] = 0x08D691D8u; target = 0x08B331B0u; } } else { const bool zero = G[4] == 0u; G[4] = 0x08D70000u; if (zero) { G[2] = 0xFFFFu; G[4] = 0x08D691D8u; if (G[5] == G[2]) { call_here(rt, ctx, 0x08B34DA0u); G[4] = 0x08D691F0u; target = 0x08C19DB8u; } } } } if (target != 0u) jump(ctx, target); }
void func_08B4E24C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = (G[6] << 2) + G[4]; ctx.fpr[1] = float_at(rt, G[6]); G[2] = (G[5] << 2) + G[4]; ctx.fpr[1] = ctx.fpr[1] * ctx.fpr[12]; ctx.fpr[0] = float_at(rt, G[2]); G[3] = G[5] + 4u; G[3] <<= 2; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; G[3] += G[4]; G[7] = G[5] + 8u; G[7] <<= 2; put_float(rt, G[2], ctx.fpr[0]); G[7] += G[4]; G[5] += 0xCu; ctx.fpr[0] = float_at(rt, G[6] + 0x10u); ctx.fpr[1] = float_at(rt, G[3]); G[5] <<= 2; ctx.fpr[0] = ctx.fpr[12] * ctx.fpr[0]; G[5] += G[4]; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; put_float(rt, G[3], ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[6] + 0x20u); ctx.fpr[1] = float_at(rt, G[7]); ctx.fpr[0] = ctx.fpr[12] * ctx.fpr[0]; ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; put_float(rt, G[7], ctx.fpr[1]); ctx.fpr[2] = float_at(rt, G[6] + 0x30u); ctx.fpr[0] = float_at(rt, G[5]); ctx.fpr[12] = ctx.fpr[12] * ctx.fpr[2]; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[12]; put_float(rt, G[5], ctx.fpr[0]); }
void func_08B61DF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { G[5] = 0x08D6E1A0u; GuestFrame frame(ctx, 0x10u); G[3] = G[4] < G[5] ? 1u : 0u; bool pool = false; if (G[3] == 0u) { G[2] = 0x08D721A0u; G[2] = G[4] < G[2] ? 1u : 0u; pool = G[2] != 0u; G[2] = G[4] - G[5]; } if (!pool) { G[4] -= 0x50u; tail = true; } else { G[16] = G[2] >> 9; call_here(rt, ctx, 0x08C7A888u); G[4] = 0x08D70000u; G[5] = word(rt, 0x08D6E194u); G[3] = 1u; G[3] <<= (G[16] & 31u); G[3] = ~(0u | G[3]); G[3] &= G[5]; put(rt, 0x08D6E194u, G[3]); G[3] = 0x08D70000u; G[4] = G[2]; put(rt, 0x08D6E198u, G[2]); call_here(rt, ctx, 0x08C7A8A8u); } } G[16] = s0; if (tail) jump(ctx, 0x08B35254u); }
void func_08B63A70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[18] = G[5]; G[17] = G[4]; G[2] = word(rt, G[4] + 0xCu); put(rt, frame.at(0x10u), G[6]); G[2] -= G[7]; G[16] = G[2] - 1u; G[4] = G[16]; for (;;) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B63614u); G[16] = G[2]; G[2] = word(rt, frame.at(0u)); G[4] = G[17]; G[5] = G[2]; if (G[2] == 0u) break; call_here(rt, ctx, 0x08B63924u); G[4] = G[2]; G[5] = G[18]; G[6] = frame.at(0x10u); call_here(rt, ctx, 0x08B639D8u); G[4] = G[16]; if (G[2] != 0u) { G[2] = 1u; break; } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B7B5D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x90u); G[2] = 4u; put(rt, frame.at(0x78u), G[6]); put(rt, frame.at(0x7Cu), G[7]); put(rt, frame.at(0x80u), G[8]); put(rt, frame.at(0x84u), G[9]); put(rt, frame.at(0x88u), G[10]); put(rt, frame.at(0x8Cu), G[11]); G[16] = G[5]; put(rt, frame.at(0x14u), G[4]); put(rt, frame.at(4u), G[4]); store16(frame.at(0x10u), G[2]); call_here(rt, ctx, 0x08B35F60u); G[3] = 0x08B7B5D0u; G[4] = frame.at(0x78u); put(rt, frame.at(0x24u), G[3]); put(rt, frame.at(0u), G[4]); put(rt, frame.at(0x18u), G[2]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0x34u), 0u); put(rt, frame.at(0x48u), 0u); call_here(rt, ctx, 0x08B796C4u); G[4] = G[2]; G[7] = word(rt, frame.at(0u)); G[6] = G[16]; G[5] = frame.at(4u); call_here(rt, ctx, 0x08B7F220u); } G[16] = s0; }
void func_08BBBD9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[2] = 0x08CC40C0u; G[6] = frame.at(1u); G[4] = word(rt, G[4] + 0x10u); G[5] = word(rt, G[16] + 0x14u); put(rt, G[16], G[2]); call_here(rt, ctx, 0x08BBB838u); G[2] = word(rt, G[16] + 0x10u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); G[4] = word(rt, G[16] + 4u); G[5] = word(rt, G[16] + 8u); G[6] = frame.at(0u); call_here(rt, ctx, 0x08BBBA34u); G[2] = word(rt, G[16] + 4u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); G[2] = 0x08CC4040u; put(rt, G[16], G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; }
void func_08BBE8D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { G[18] = G[4]; do { G[4] = G[16]; G[5] = G[17]; G[18] += 0x10u; if (G[16] != 0u) { call_here(rt, ctx, 0x08B9432Cu); G[2] = word(rt, G[17] + 0xCu); G[3] = word(rt, G[17] + 4u); G[4] = word(rt, G[17] + 8u); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 4u, G[3]); put(rt, G[16] + 8u, G[4]); } G[17] = G[18]; G[16] += 0x10u; } while (G[19] != G[18]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08BBEC68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { G[18] = G[4]; do { G[4] = G[16]; G[5] = G[17]; G[18] += 0x10u; if (G[16] != 0u) { call_here(rt, ctx, 0x08B9432Cu); G[2] = word(rt, G[17] + 0xCu); G[3] = word(rt, G[17] + 4u); G[4] = word(rt, G[17] + 8u); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 4u, G[3]); put(rt, G[16] + 8u, G[4]); } G[17] = G[18]; G[16] += 0x10u; } while (G[19] != G[18]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08BBF048(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { G[18] = G[4]; do { G[4] = G[16]; G[5] = G[17]; G[18] += 0x10u; if (G[16] != 0u) { call_here(rt, ctx, 0x08B9432Cu); G[2] = word(rt, G[17] + 0xCu); G[3] = word(rt, G[17] + 4u); G[4] = word(rt, G[17] + 8u); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 4u, G[3]); put(rt, G[16] + 8u, G[4]); } G[17] = G[18]; G[16] += 0x10u; } while (G[19] != G[18]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08BC3AC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[4] = 0x8u; G[18] = G[5]; G[17] = G[6]; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[2] = 0x08CC4F50u; put(rt, G[16], G[2]); G[4] = G[16] + 4u; G[5] = G[17]; call_here(rt, ctx, 0x08C7464Cu); G[2] = word(rt, G[18]); put(rt, G[18], G[16]); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[25] = word(rt, G[2] + 4u); target = G[25]; } } G[16] = s0; G[17] = s1; G[18] = s2; if (target != 0u) jump(ctx, target); }
void func_08BC62EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = 0x14u; call_here(rt, ctx, 0x08B62344u); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08BC624Cu); G[1] = 0x3F800000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); G[1] = 0x3F000000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, G[16] + 8u, ctx.fpr[1]); G[5] = G[16]; G[4] = G[17]; put_float(rt, G[16] + 0xCu, ctx.fpr[0]); G[6] = 0u; put_float(rt, G[16], ctx.fpr[1]); put_float(rt, G[16] + 4u, ctx.fpr[1]); put(rt, G[16] + 0x10u, 0u); put(rt, G[17], 0u); put(rt, G[17] + 4u, 0u); store8(G[17] + 8u, 0u); call_here(rt, ctx, 0x08BC60E4u); G[2] = 1u; store8(G[17] + 8u, G[2]); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08BE75C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CCBA90u; G[17] = G[4]; G[16] = G[17] + 0x2Cu; put(rt, G[4], G[2]); G[4] = G[4] + 0x3Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17] + 0x38u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, G[17] + 0x2Cu); G[5] = word(rt, G[16] + 4u); G[6] = frame.at(0u); call_here(rt, ctx, 0x08B856B0u); G[2] = word(rt, G[17] + 0x2Cu); G[5] = word(rt, G[16] + 8u); G[6] = 4u; G[4] = G[2]; G[5] = G[5] - G[2]; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = G[17]; call_here(rt, ctx, 0x08974124u); } G[16] = s0; G[17] = s1; }
void func_08C3BFB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CD5E58u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x14u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = 0x08CD5E30u; put(rt, G[16], G[2]); G[4] = G[16] + 0xCu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08A5BB5Cu); } G[16] = s0; G[17] = s1; }
void func_08C3EA44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[1] = float_at(rt, G[6] + 4u); G[7] = G[4]; for (;;) { for (;;) { ctx.fpr[2] = float_at(rt, G[7] + 4u); if (ctx.fpr[2] < ctx.fpr[1]) G[7] += 8u; else break; } G[6] = G[5] - 8u; ctx.fpr[0] = float_at(rt, G[6] + 4u); const bool c = ctx.fpr[1] < ctx.fpr[0]; G[2] = G[7] < G[6] ? 1u : 0u; if (c) { G[5] -= 0xCu; for (;;) { ctx.fpr[0] = float_at(rt, G[5]); G[6] -= 8u; const bool c2 = ctx.fpr[1] < ctx.fpr[0]; G[5] -= 8u; if (!c2) break; } G[2] = G[7] < G[6] ? 1u : 0u; } G[5] = G[6]; if (G[2] == 0u) break; G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[7]); put(rt, G[7], G[2]); put(rt, G[7] + 4u, G[3]); G[7] += 8u; put(rt, G[6], G[4]); put_float(rt, G[6] + 4u, ctx.fpr[2]); } G[2] = G[7]; }
void func_08C5A1C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDB7F0u; G[17] = G[4]; put(rt, G[4], G[2]); G[16] = word(rt, G[4] + 0x10u); call_here(rt, ctx, 0x08B5C274u); if (G[16] != G[2]) { G[4] = word(rt, G[17] + 0x10u); if (G[4] != 0u) call_here(rt, ctx, 0x08B61FC0u); } G[4] = word(rt, G[17] + 8u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 4u); call_here(rt, ctx, G[2]); } G[4] = G[17] + 0xCu; call_here(rt, ctx, 0x08B61BC8u); G[4] = G[17]; call_here(rt, ctx, 0x08B5C280u); G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_08C676F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x50u); G[2] = 0xFFFFBFA5u; G[7] = sext(G[7] & 0xFFu, 8); G[18] = G[6]; G[19] = word(rt, G[6] + 0xCu); G[9] = load8(G[5] + 4u); G[3] = word(rt, G[5]); G[2] = G[19] & G[2]; G[2] |= 0x208u; G[5] = frame.at(0x10u); put(rt, G[6] + 0xCu, G[2]); store8(frame.at(0x14u), G[9]); put(rt, frame.at(0x10u), G[3]); call_here(rt, ctx, 0x08C67404u); G[16] = G[2]; put(rt, frame.at(0x24u), G[3]); G[2] = load8(frame.at(0x24u)); put(rt, G[18] + 0xCu, G[19]); store8(frame.at(4u), G[2]); G[2] = G[16]; G[17] = word(rt, frame.at(4u)); G[3] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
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
