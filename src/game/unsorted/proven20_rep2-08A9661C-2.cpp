// New batch, main session 534 (draft, unverified: the differential gate decides). Functions of 38-40 instructions the
// recompiler emitted, written by hand from `tools.disasm` as structured C. No names — none has evidence — every
// comment says what the instructions do. Arguments: a0-a3, t0-t3 (EABI32); float arguments in f12-f15.
// The value-object wrappers below (build a temporary on the frame, throw its word as a message when null, unwrap it,
// destroy it, then turn it into the word of the object at frame +0 and assign that to the target) are the same shape
// in several variants; each keeps the call order of its own listing.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace new_batch_main_534_p20 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

s32 signed_of(u32 value) { return static_cast<s32>(value); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
u32 sign_extended_byte(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
u32 byte_swapped(u32 value) { return __builtin_bswap32(value); }

// A guest call: the argument registers are set as the original sets them before the jal (a0-a3, t0-t3 in order) and
// afterwards v0 holds the result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same, keeping v1 / f0 (a 64-bit or float result) and the callee's a1, which the caller's next call can read.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original sets them.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                         std::initializer_list<u32> arguments = {}) {
    ctx.gpr[3] = word(rt, object);
    return call_indirect(rt, ctx, word(rt, ctx.gpr[3] + slot), arguments, {});
}

// Allegrex trunc.w.s: toward zero; NaN and out of range give 0x7FFFFFFF. The integer travels in the float's bits
// (an mfc1 right after it moves it out).
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// The same instruction with the PSP runtime's exact edges (psprecomp's fpu_float_to_word, mode 1): non-finite gives
// INT_MAX, INT_MIN for -infinity; out of range clamps to INT_MIN below and INT_MAX above; otherwise toward zero. The
// shared trunc_w_s above answers INT_MAX for -2^31 and for values below it, so this variant is the one that keeps a
// symbolic trunc.w.s operand equal to the original (only func_08A9661C uses it).
s32 trunc_w_s_exact(float value) {
    if (!std::isfinite(value)) {
        return std::isinf(value) && std::signbit(value) ? std::numeric_limits<s32>::min()
                                                        : std::numeric_limits<s32>::max();
    }
    const double input = static_cast<double>(value);
    constexpr double lowest = static_cast<double>(std::numeric_limits<s32>::min());
    constexpr double highest = static_cast<double>(std::numeric_limits<s32>::max());
    if (input <= lowest) return std::numeric_limits<s32>::min();
    if (input >= highest) return std::numeric_limits<s32>::max();
    return static_cast<s32>(input);
}

// The values the compiler uses for the two library calls the wrappers share: kAssign(dst, object) assigns and
// kDestroy(object) destroys; kReportNull(message) is what the originals do with a null pointer.
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kDestroy = 0x08A5B9ECu;
constexpr u32 kReportNull = 0x08A5BB7Cu;

// The end of a function that built a value object at `temporary`: assigned to `target` (skipped when the target is
// that temporary itself), then the temporary is destroyed; v0 is the last call's.
void keep_temporary(Runtime &rt, AllegrexContext &ctx, u32 target, u32 temporary) {
    if (target != temporary) call(rt, ctx, kAssign, {target, word(rt, temporary)});
    call(rt, ctx, kDestroy, {temporary});
}

// The shared start of the message wrappers: `build` fills the temporary at frame +4, its word is thrown as
// `message` when null, then unwrapped with func_088294D0.
u32 build_and_unwrap(Runtime &rt, AllegrexContext &ctx, u32 build, u32 temporary, u32 a1, u32 message) {
    call(rt, ctx, build, {temporary, a1});
    u32 value = word(rt, temporary);
    ctx.gpr[4] = message;
    if (value == 0u) call(rt, ctx, kReportNull, {message});
    value = call(rt, ctx, 0x088294D0u, {value});
    return value;
}

// The plain wrappers: func_0885EDF8 of the value into `second`, which `finish` turns into the value object at
// frame +0 for the target (the temporary destroyed in between).
void value_through_two(Runtime &rt, AllegrexContext &ctx, u32 build, u32 message, u32 first, u32 second,
                       u32 finish) {
    const u32 target = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(4u);
    const u32 value = build_and_unwrap(rt, ctx, build, temporary, a1, message);
    call(rt, ctx, kDestroy, {temporary});
    const u32 object = call(rt, ctx, first, {value});
    const u32 made = call(rt, ctx, second, {object});
    call(rt, ctx, finish, {frame.at(0u), made});
    keep_temporary(rt, ctx, target, frame.at(0u));
}

// 0x08B61484(stream, position, remaining): feeds [position, position + remaining) to func_08B7E89C until it consumed
// everything. A -1 answer asks func_08B77D40, whose word at +0 must be 4 to go on, otherwise the loop ends.
// v0 = total - the bytes still unconsumed.

// 0x08C792EC(self, source): clears the member word at self + 4, stores the three source words through the offsets
// their own words at -0xC give (the first into self, the fourth into the object at source + 4), then initializes the
// object at self + 8 and hands it to func_08C54A7C with self + [self - 0xC].

// 0x088315AC(target): the temporary at frame +4 (message 0x08C9A2F8) unwrapped and destroyed, func_0885EDEC of it
// and func_088D5D98 of that + 4 give the word of the value object at frame +0 that the target receives.

// 0x088334D8(target): the same start, then func_0885EDF8 of the value and func_088DA880 of that give the word of the
// value object at frame +0 (func_08A85B1C) that the target receives.

// 0x08833E1C(target): func_0885EDF8 of the value, the temporary destroyed, then func_088D9EF8 of that word gives
// the value object at frame +0 (func_08A97A6C) that the target receives.

// 0x08833FCC / 0x08834068(target): func_0885EDF8 of the value, the temporary destroyed, then 0x088D698C / 0x088D699C
// of that word gives the value object at frame +0 (func_08A85B1C) that the target receives.

// 0x088345D4(target): the same start, then func_0885EDF8 of the value, the temporary destroyed, and the float
// func_088DA460 answers becomes the value object at frame +0 (f12 into func_08A87EEC) that the target receives.

// 0x08841BD4(target): the temporary at frame +4 (message 0x08C9C584) built and unwrapped with func_088418B4 /
// func_0884177C, destroyed, then func_0888EB9C of it and func_0888FC14 of that give the value object at frame +0
// that the target receives.

// 0x08856E5C(target): the temporary at frame +4 (message 0x08C9E188) built and unwrapped with func_088547C4 /
// func_08854678 (no extra unwrap), func_088A5AA0's float kept while the temporary is destroyed, then f12 into
// func_08A87EEC makes the value object at frame +0 that the target receives.

// 0x088578B0(target): the same start; func_088A6608's word, then func_08932598 of it, gives the value object at
// frame +0 through func_08A97A6C.

// 0x088A5DB8(holder, argument): when func_088A579C(word(holder)) answers 0 the object is created (flag kept) and
// func_088A5D50 runs; then func_0892F95C(word(holder)->+0x4C0, 0x1A, argument) runs, the creation path releases with
// func_088A5748, and v0 is 1 unless both answer words are -1 (v1 stays -1, as the listing leaves it).

// 0x089C95D4(self): stores the vtable 0x08CBB888 at +0, runs func_08C012FC(self + 0x14, word(self + 0x1C)), makes
// self + 0x18 the list sentinel of the member at self + 0x14 (+0x10 and +0xC point at it, +8 and +0x14 are 0), runs
// func_089C946C(self) and func_08C01C34(self + 0x48, word(self + 0x48 + 8)), destroys self + 0x40 / +0x3C / +0x38, runs
// func_08C00980(self + 0x30) and func_08C012FC(self + 0x14, its +8), then tail-jumps to func_08A780B0(self).

// 0x089D60F4(target): func_089D5DF4 builds a value object at frame +0 (message 0x08CA6E2C); its node at +0x24,
// when that node's +4 is set, goes into frame +4 and func_08A76AAC builds the value object at frame +8 from it; the
// target receives it and both temporaries are destroyed.

// 0x08A14650(hole, argument, count, holder): with count > 0 the holder's object (a null one reported as 0x08CA9A08)
// answers its virtual slot 0x3C and that is the flag (1 when non-zero), otherwise the flag stays 1. func_08A14610
// builds the value object at frame +0 (message 0x08CA9A6C) that func_08A14374 gets with the flag, then it is
// destroyed.

// 0x08A33BD4(target): func_08A33604 builds the temporary at frame +4 (message 0x08CACCEC), func_08B1B668 of its
// word + 0x14 answers a 64-bit pair that func_08A83160 turns into the value object at frame +0 (with the a1 the
// destroyed temporary's call left) for the target.

// 0x08A3AC40(hole, argument, count, holder): with count > 0 the holder's object (a null one reported as 0x08CAD518)
// answers its virtual slot 0x54 in f0, otherwise the value is 0.0. func_08A3A9D0 builds the value object at frame +0
// (message 0x08CAD544) that func_08A3A4CC gets with f12 = the value; then it is destroyed.

// The three scaler variants (0x08A738A8 signed half, 0x08A9661C signed byte, 0x08AB0788 unsigned half at a0 + 0x14):
// the holder's number goes in f12, the other object's virtual `slot` (an integer, null reported as `message`) in f13
// into func_08B67720, whose answer truncates toward zero into the word of the value object at frame +0.
template <typename Load>
void scaled_value(Runtime &rt, AllegrexContext &ctx, u32 message, u32 slot, Load load) {
    const u32 holder = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    const u32 other = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const float number = load(rt, holder + 0x14u);
    const u32 object = word(rt, other);
    ctx.gpr[4] = message;
    if (object == 0u) call(rt, ctx, kReportNull, {message});
    const GuestResult method = call_virtual(rt, ctx, object, slot, {object});
    const float answer = call_keep(rt, ctx, 0x08B67720u, {},
                                   {number, static_cast<float>(signed_of(method.v0))}).f0;
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), static_cast<u32>(trunc_w_s(answer))});
    keep_temporary(rt, ctx, target, frame.at(0u));
}

// Written out apart from scaled_value: s0 (the object), s1 (the target) and f20 (the number) stay in their registers
// across the calls, saved in the frame and reloaded from it as the original does.
void func_08A9661C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 message = 0x08CB21E8u;
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    ctx.gpr[17] = ctx.gpr[5];  // target
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put_float(rt, frame.at(0x20u), ctx.fpr[20]);
    put(rt, frame.at(0x18u), ctx.gpr[31]);
    const s32 number = signed_byte(rt, ctx.gpr[4] + 0x14u);
    ctx.gpr[16] = word(rt, ctx.gpr[7]);  // object
    ctx.fpr[0] = std::bit_cast<float>(number);
    ctx.gpr[4] = message;
    ctx.fpr[20] = static_cast<float>(number);
    if (ctx.gpr[16] == 0u) call_keep(rt, ctx, kReportNull, {message});

    const u32 method = call_virtual(rt, ctx, ctx.gpr[16], 0x34u, {ctx.gpr[16]}).v0;
    ctx.fpr[0] = std::bit_cast<float>(method);
    const float answer =
        call_keep(rt, ctx, 0x08B67720u, {}, {ctx.fpr[20], static_cast<float>(signed_of(method))}).f0;
    const s32 truncated = trunc_w_s_exact(answer);
    ctx.fpr[0] = std::bit_cast<float>(truncated);
    call_keep(rt, ctx, 0x08A85B1Cu, {ctx.gpr[29], static_cast<u32>(truncated)});

    if (ctx.gpr[17] != ctx.gpr[29]) call_keep(rt, ctx, kAssign, {ctx.gpr[17], word(rt, ctx.gpr[29])});
    call_keep(rt, ctx, kDestroy, {ctx.gpr[29]});

    ctx.gpr[31] = word(rt, ctx.gpr[29] + 0x18u);
    ctx.gpr[17] = word(rt, ctx.gpr[29] + 0x14u);
    ctx.gpr[16] = word(rt, ctx.gpr[29] + 0x10u);
    ctx.fpr[20] = float_at(rt, ctx.gpr[29] + 0x20u);
}

// 0x08AC87E4: tears the global state down: stores 0 at 0x08CFFF99, releases 0x08CFFF9C, clears it, spins on
// 0x08CFFF98 through func_08B2EFDC while it is zero, then runs the shutdown calls and tail-calls the last one with
// 0x08CFFF58.

// 0x08B3209C(destination, record): copies the record's 0x14 bytes around a func_08B7C830 call into the frame, stores
// them into destination + 8 through func_08C7AEE0 and answers 1 when its result is non-negative (0x3A99-style
// `srl v0, v0, 31; xori v0, v0, 1`).

// 0x08C32210(hole, input, holder): func_08C31850 builds at frame +8 (a0 = the incoming a1, a1 = that address); the
// float there then either wraps the temporary at frame +4 (holder's word 0, assigned to the holder) or is taken by
// func_08B8C5AC and the holder's object's +0xF4 virtual runs with the frame; the frame object is destroyed.

// 0x08C5B9A4(a0-a3, t0-t3): the byte a1 (sign-extended from a3) is stored through func_08C5942C and the tail after it
// is copied with func_08B79A88. s1 = t0 - t2, or word(t3) when t0 is 0; s0 = t1; the new cursor (t1 + the bytes
// written) goes back through t3 and v0 is the copy's answer (the insert's when t0 is 0).

// 0x088288DC / 0x0882897C / 0x08828A1C(target, a1, guard): func_088248E4 builds the temporary at frame +4
// (message 0x08C99B4C); its word's +0x14 is the handle and the temporary is destroyed right away; a positive guard
// leaves at once, otherwise the getter turns the handle into the value object at frame +0 that the target receives.
void guarded_value(Runtime &rt, AllegrexContext &ctx, u32 getter, u32 finish) {
    const u32 target = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 guard = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 temporary = frame.at(4u);
    call(rt, ctx, 0x088248E4u, {temporary, a1});
    const u32 value = word(rt, temporary);
    ctx.gpr[4] = 0x08C99B4Cu;
    if (value == 0u) call(rt, ctx, kReportNull, {0x08C99B4Cu});
    const u32 handle = word(rt, value + 0x14u);  // the delay slot of the destroy
    const GuestResult destroyed = call_keep(rt, ctx, kDestroy, {temporary});
    if (signed_of(guard) > 0) return;
    const u32 made = call(rt, ctx, getter, {handle, destroyed.a1});
    call(rt, ctx, finish, {frame.at(0u), made});
    keep_temporary(rt, ctx, target, frame.at(0u));
}


// 0x0885EA5C(object): the +0x5AC object's two probes decide the flag: 1 for a non-positive 64-bit value or an exact
// zero below 0x3A99, 0 for a large value (after 0x2710 ticks) or a non-zero small one (after 0x3E8 ticks); v0 = the
// flag, as the listing leaves it in v1.

// 0x0887A038(destination, source): func_08AB85F0 builds the temporary at frame +4 and two func_08AB856C calls read
// it, the word goes into the destination through func_088757EC and the source through func_08879E14; then the
// temporary's cell is released (func_08B60804 with -1) and freed with func_08B93554 when the count was not positive.

// 0x08895BFC(self): zeroes the func_08B36018 range word(self) + 0x20 .. word(self + 4), then fills the record
// func_08894B60 returns with zeros (and the byte-swapped word at +0x14), resets the object's counters and zeroes the
// two func_0892B440 blocks.

} // namespace
} // namespace new_batch_main_534_p20
} // namespace gt::game

#define NEW534(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_534_p20::name, gt::ReturnKind::kind)
NEW534(0x08A9661Cu, func_08A9661C, Word);
