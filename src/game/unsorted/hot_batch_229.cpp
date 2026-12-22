// Hot batch 229: sixty-three- to eighty-six-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_229 {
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

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose argument registers are set like the original sets them before the jal (a0-a3, t0-t3 in order): what
// the callee does not take stays as the caller had it, and v0 at its entry is the caller's (a plain `jal` leaves it alone).
inline u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    take(ctx, result);
    return result.v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: the callee starts with v0 = its own address and v1 = the vtable.
inline u32 call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 object, u32 slot,
                           std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the rep 0xC bytes
// before the data, its count at -4): unless it is the empty rep `empty`, func_08B60804(&count, -1) steps the count and
// `release`(rep, frame_base) frees it when the old count was not positive.
inline void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot, u32 empty, u32 release, u32 frame_base) {
    const u32 text = word(rt, slot);
    const u32 rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == empty) return;
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, release, {rep, frame_base});
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// func_0881F1DC(owner, unused, count, source): builds a value object in the frame (func_0881BD98 makes the slot,
// func_0881B068 the object itself) and destroys the slot again. With count > 0 the source object's virtual slot 0x3C runs
// on the source object and its result is stored at the built object's +0x20; otherwise the built object's +0x20 is
// assigned into a second frame slot (func_08A85B1C), owner takes that slot over (func_08A5BAD8) unless it is the slot
// itself, and the slot is destroyed. v0 is the last call's.
void func_0881F1DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x0881BD98u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C98F48u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C98EFCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); put(rt, G[17] + 0x20u, G[2]); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0881BD98u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C98F48u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = word(rt, G[16] + 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
// func_0880AFAC(self): initialises self — func_08B85EB8 builds the text 0x08C98334 at frame +4 (through frame +1),
// self->+0's virtual slot 0x108 runs with (self, &text), the text is released, func_08965B18's new object is retained
// (func_08A5BA08) and installed at self->+0x38 with the old one released (func_08A5B930), then
// func_08B8850C(self, 0x08CF6F14, 0x0880B53C) and four func_08B87108(self, key, handler) registrations. v0 is the last
// call's.
void func_0880AFAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    const u32 slot = word(rt, word(rt, self) + 0x108u);
    call_set(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08C98334u, frame.at(1u)});
    call_set(rt, ctx, slot, {self, frame.at(4u)});
    release_string(rt, ctx, frame.at(4u), 0x08D74FD0u, 0x08B8542Cu, frame.at(0u));
    const u32 object = call_set(rt, ctx, 0x08965B18u, {});
    if (object != 0u) call_set(rt, ctx, 0x08A5BA08u, {object});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call_set(rt, ctx, 0x08A5B930u, {previous});
    put(rt, self + 0x38u, object);
    call_set(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x0880B53Cu});
    call_set(rt, ctx, 0x08B87108u, {self, 0x08C9839Cu, 0x0880AD64u});
    call_set(rt, ctx, 0x08B87108u, {self, 0x08C983A4u, 0x0880B2D8u});
    call_set(rt, ctx, 0x08B87108u, {self, 0x08C983ACu, 0x0880AE0Cu});
    call_set(rt, ctx, 0x08B87108u, {self, 0x08C983B0u, 0x0880B0F8u});
    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
    ctx.gpr[17] = word(rt, frame.at(0x14u));
}
// func_08A1917C(result, object) -> result: the text built at frame +8 (func_08AAB5DC) receives 0x08CA9CB0,
// func_08A5D454(object), 0x08CA9CBC and then either 0x08CA9CC0 or the object's virtual slot 0xC (func_08AAB710 appends
// it), plus 0x08CA9CC8; func_08AAB540's characters are copied into result (func_08B88F44) and both texts are released.
// v0 = result.
void func_08A1917C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 result = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x1Cu), ctx.gpr[19]);
    put(rt, frame.at(0x20u), ctx.gpr[31]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    const u32 text = frame.at(8u);
    const u32 temporary = frame.at(4u);
    call_set(rt, ctx, 0x08AAB5DCu, {text});
    u32 chain = call_set(rt, ctx, 0x08AABA8Cu, {text, 0x08CA9CB0u});
    chain = call_set(rt, ctx, 0x08AABA8Cu, {text, call_set(rt, ctx, 0x08A5D454u, {object})});
    chain = call_set(rt, ctx, 0x08AABA8Cu, {chain, 0x08CA9CBCu});
    const u32 member = word(rt, object + 0x14u);
    if (member == 0u) {
        call_set(rt, ctx, 0x08AABA8Cu, {text, 0x08CA9CC0u});
    } else {
        call_virtual_at(rt, ctx, member, 0xCu, {temporary, member});
        call_set(rt, ctx, 0x08AAB710u, {text, temporary});
        release_string(rt, ctx, temporary, 0x08D74FD0u, 0x08B8542Cu, frame.at(1u));
    }
    call_set(rt, ctx, 0x08AABA8Cu, {text, 0x08CA9CC8u});
    call_set(rt, ctx, 0x08B88F44u, {result, call_set(rt, ctx, 0x08AAB540u, {text})});
    release_string(rt, ctx, text, 0x08D74FD0u, 0x08B8542Cu, frame.at(0u));
    ctx.gpr[2] = result;
    ctx.gpr[17] = word(rt, frame.at(0x14u));
    ctx.gpr[19] = word(rt, frame.at(0x1Cu));
    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
}
// func_08A37998(self): initialises self — func_08B85EB8 builds the text 0x08CAD1C4 at frame +4 (through frame +1),
// self->+0's virtual slot 0x108 runs with (self, &text), the text is released, func_08A76A94's new object is retained
// (func_08A5BA08) and installed at self->+0x38 with the old one released (func_08A5B930), then
// func_08B8850C(self, 0x08CF6F14, 0x08A37C7C) and four func_08B87108(self, key, handler) registrations. v0 is the last
// call's.
void func_08A37998(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    const u32 slot = word(rt, word(rt, self) + 0x108u);
    call_set(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CAD1C4u, frame.at(1u)});
    call_set(rt, ctx, slot, {self, frame.at(4u)});
    release_string(rt, ctx, frame.at(4u), 0x08D74FD0u, 0x08B8542Cu, frame.at(0u));
    const u32 object = call_set(rt, ctx, 0x08A76A94u, {});
    if (object != 0u) call_set(rt, ctx, 0x08A5BA08u, {object});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call_set(rt, ctx, 0x08A5B930u, {previous});
    put(rt, self + 0x38u, object);
    call_set(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A37C7Cu});
    call_set(rt, ctx, 0x08B87108u, {self, 0x08CAD1D0u, 0x08A37634u});
    call_set(rt, ctx, 0x08B87108u, {self, 0x08CAD1D8u, 0x08A3763Cu});
    call_set(rt, ctx, 0x08B87108u, {self, 0x08CAD1E0u, 0x08A37644u});
    call_set(rt, ctx, 0x08B87108u, {self, 0x08CAD1E8u, 0x08A3764Cu});
    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
    ctx.gpr[17] = word(rt, frame.at(0x14u));
}
// func_08A39FA4(self): initialises self — func_08B85EB8 builds the text 0x08CAD480 at frame +4 (through frame +1),
// self->+0's virtual slot 0x108 runs with (self, &text), the text is released, func_08A76A94's new object is retained
// (func_08A5BA08) and installed at self->+0x38 with the old one released (func_08A5B930), then
// func_08B8850C(self, 0x08CF6F14, 0x08A39D6C) and four func_08B87108(self, key, handler) registrations. v0 is the last
// call's.
void func_08A39FA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    const u32 slot = word(rt, word(rt, self) + 0x108u);
    call_set(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CAD480u, frame.at(1u)});
    call_set(rt, ctx, slot, {self, frame.at(4u)});
    release_string(rt, ctx, frame.at(4u), 0x08D74FD0u, 0x08B8542Cu, frame.at(0u));
    const u32 object = call_set(rt, ctx, 0x08A76A94u, {});
    if (object != 0u) call_set(rt, ctx, 0x08A5BA08u, {object});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call_set(rt, ctx, 0x08A5B930u, {previous});
    put(rt, self + 0x38u, object);
    call_set(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A39D6Cu});
    call_set(rt, ctx, 0x08B87108u, {self, 0x08CAD4B4u, 0x08A39C4Cu});
    call_set(rt, ctx, 0x08B87108u, {self, 0x08CAD4BCu, 0x08A3A1F8u});
    call_set(rt, ctx, 0x08B87108u, {self, 0x08CAD4C0u, 0x08A3A0F0u});
    call_set(rt, ctx, 0x08B87108u, {self, 0x08CAD4C4u, 0x08A39B70u});
    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
    ctx.gpr[17] = word(rt, frame.at(0x14u));
}
// func_08A7481C(result, object) -> result: the text built at frame +8 (func_08AAB5DC) receives 0x08CB0C40,
// func_08A5D454(object), 0x08CB0C50 and then either 0x08CB0C54 or the object's virtual slot 0xC (func_08AAB710 appends
// it), plus 0x08CB0C5C; func_08AAB540's characters are copied into result (func_08B88F44) and both texts are released.
// v0 = result.
void func_08A7481C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); G[17] = frame.at(8u); G[19] = G[4]; G[4] = G[17]; G[18] = frame.at(4u); G[16] = G[5]; call_here(rt, ctx, 0x08AAB5DCu); G[5] = 0x08CB0C40u; G[4] = G[17]; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A5D454u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[2]; G[5] = 0x08CB0C50u; call_here(rt, ctx, 0x08AABA8Cu); G[2] = word(rt, G[16] + 0x14u); G[4] = G[18]; G[5] = 0x08CB0C54u; if (G[2] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08AABA8Cu); G[3] = 0x08D70000u; G[18] = 0x08D74FD0u; } else { G[3] = word(rt, G[2]); G[5] = G[2]; G[2] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); G[5] = G[18]; G[4] = G[17]; call_here(rt, ctx, 0x08AAB710u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D70000u; G[18] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[18]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(1u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } G[5] = 0x08CB0C5Cu; G[4] = G[17]; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[17]; call_here(rt, ctx, 0x08AAB540u); G[5] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08B88F44u); G[3] = word(rt, frame.at(8u)); G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[18]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[19]; G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); } }
// func_08A7B770(result, object) -> result: the text built at frame +8 (func_08AAB5DC) receives 0x08CB12E0,
// func_08A5D454(object), 0x08CB12F0 and then either 0x08CB12F4 or the object's virtual slot 0xC (func_08AAB710 appends
// it), plus 0x08CB12FC; func_08AAB540's characters are copied into result (func_08B88F44) and both texts are released.
// v0 = result.
void func_08A7B770(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 result = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x1Cu), ctx.gpr[19]);
    put(rt, frame.at(0x20u), ctx.gpr[31]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    const u32 text = frame.at(8u);
    const u32 temporary = frame.at(4u);
    call_set(rt, ctx, 0x08AAB5DCu, {text});
    u32 chain = call_set(rt, ctx, 0x08AABA8Cu, {text, 0x08CB12E0u});
    chain = call_set(rt, ctx, 0x08AABA8Cu, {text, call_set(rt, ctx, 0x08A5D454u, {object})});
    chain = call_set(rt, ctx, 0x08AABA8Cu, {chain, 0x08CB12F0u});
    const u32 member = word(rt, object + 0x14u);
    if (member == 0u) {
        call_set(rt, ctx, 0x08AABA8Cu, {text, 0x08CB12F4u});
    } else {
        call_virtual_at(rt, ctx, member, 0xCu, {temporary, member});
        call_set(rt, ctx, 0x08AAB710u, {text, temporary});
        release_string(rt, ctx, temporary, 0x08D74FD0u, 0x08B8542Cu, frame.at(1u));
    }
    call_set(rt, ctx, 0x08AABA8Cu, {text, 0x08CB12FCu});
    call_set(rt, ctx, 0x08B88F44u, {result, call_set(rt, ctx, 0x08AAB540u, {text})});
    release_string(rt, ctx, text, 0x08D74FD0u, 0x08B8542Cu, frame.at(0u));
    ctx.gpr[2] = result;
    ctx.gpr[17] = word(rt, frame.at(0x14u));
    ctx.gpr[19] = word(rt, frame.at(0x1Cu));
    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
}
// func_08A91F88(result, object) -> result: the text built at frame +8 (func_08AAB5DC) receives 0x08CB1EF4,
// func_08A5D454(object), 0x08CB1F04 and then either 0x08CB1F08 or the object's virtual slot 0xC (func_08AAB710 appends
// it), plus 0x08CB1F10; func_08AAB540's characters are copied into result (func_08B88F44) and both texts are released.
// v0 = result.
void func_08A91F88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 result = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x1Cu), ctx.gpr[19]);
    put(rt, frame.at(0x20u), ctx.gpr[31]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    const u32 text = frame.at(8u);
    const u32 temporary = frame.at(4u);
    call_set(rt, ctx, 0x08AAB5DCu, {text});
    u32 chain = call_set(rt, ctx, 0x08AABA8Cu, {text, 0x08CB1EF4u});
    chain = call_set(rt, ctx, 0x08AABA8Cu, {text, call_set(rt, ctx, 0x08A5D454u, {object})});
    chain = call_set(rt, ctx, 0x08AABA8Cu, {chain, 0x08CB1F04u});
    const u32 member = word(rt, object + 0x14u);
    if (member == 0u) {
        call_set(rt, ctx, 0x08AABA8Cu, {text, 0x08CB1F08u});
    } else {
        call_virtual_at(rt, ctx, member, 0xCu, {temporary, member});
        call_set(rt, ctx, 0x08AAB710u, {text, temporary});
        release_string(rt, ctx, temporary, 0x08D74FD0u, 0x08B8542Cu, frame.at(1u));
    }
    call_set(rt, ctx, 0x08AABA8Cu, {text, 0x08CB1F10u});
    call_set(rt, ctx, 0x08B88F44u, {result, call_set(rt, ctx, 0x08AAB540u, {text})});
    release_string(rt, ctx, text, 0x08D74FD0u, 0x08B8542Cu, frame.at(0u));
    ctx.gpr[2] = result;
    ctx.gpr[17] = word(rt, frame.at(0x14u));
    ctx.gpr[19] = word(rt, frame.at(0x1Cu));
    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
}
// func_0881F2D8(owner, unused, count, source): the same initialisation as func_0881F1DC with the built object's field
// +0x24 — with count > 0 the source object's virtual slot 0x3C runs on the source object and its result is stored there,
// otherwise the field is assigned into a second frame slot (func_08A85B1C) that owner takes over (func_08A5BAD8) unless
// it is the slot itself, and that slot is destroyed. v0 is the last call's.
void func_0881F2D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x0881BD98u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C98F48u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C98EFCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); put(rt, G[17] + 0x24u, G[2]); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0881BD98u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C98F48u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = word(rt, G[16] + 0x24u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
// func_0881F3D4(owner, unused, count, source): the same initialisation as func_0881F1DC with the built object's field
// +0x28 — with count > 0 the source object's virtual slot 0x3C runs on the source object and its result is stored there,
// otherwise the field is assigned into a second frame slot (func_08A85B1C) that owner takes over (func_08A5BAD8) unless
// it is the slot itself, and that slot is destroyed. v0 is the last call's.
void func_0881F3D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x0881BD98u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C98F48u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C98EFCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); put(rt, G[17] + 0x28u, G[2]); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0881BD98u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C98F48u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = word(rt, G[16] + 0x28u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
// func_0881F4D0(owner, unused, count, source): the same initialisation as func_0881F1DC with the built object's field
// +0x2C — with count > 0 the source object's virtual slot 0x3C runs on the source object and its result is stored there,
// otherwise the field is assigned into a second frame slot (func_08A85B1C) that owner takes over (func_08A5BAD8) unless
// it is the slot itself, and that slot is destroyed. v0 is the last call's.
void func_0881F4D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x0881BD98u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C98F48u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C98EFCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); put(rt, G[17] + 0x2Cu, G[2]); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0881BD98u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C98F48u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = word(rt, G[16] + 0x2Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
// func_08A37258(self): initialises self — func_08B85EB8 builds the text 0x08CAD0CC at frame +4 (through frame +1),
// self->+0's virtual slot 0x108 runs with (self, &text), the text is released, func_08A76A94's new object is retained
// (func_08A5BA08) and installed at self->+0x38 with the old one released (func_08A5B930), then
// func_08B8850C(self, 0x08CF6F14, 0x08A370FC), func_08B8A004(self, 0x08CF6F24, 0x08A36DD8) and three
// func_08B87108(self, key, handler) registrations. v0 is the last call's.
void func_08A37258(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    const u32 slot = word(rt, word(rt, self) + 0x108u);
    call_set(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CAD0CCu, frame.at(1u)});
    call_set(rt, ctx, slot, {self, frame.at(4u)});
    release_string(rt, ctx, frame.at(4u), 0x08D74FD0u, 0x08B8542Cu, frame.at(0u));
    const u32 object = call_set(rt, ctx, 0x08A76A94u, {});
    if (object != 0u) call_set(rt, ctx, 0x08A5BA08u, {object});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call_set(rt, ctx, 0x08A5B930u, {previous});
    put(rt, self + 0x38u, object);
    call_set(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A370FCu});
    call_set(rt, ctx, 0x08B8A004u, {self, 0x08CF6F24u, 0x08A36DD8u});
    call_set(rt, ctx, 0x08B87108u, {self, 0x08CAD100u, 0x08A37510u});
    call_set(rt, ctx, 0x08B87108u, {self, 0x08CAD108u, 0x08A37010u});
    call_set(rt, ctx, 0x08B87108u, {self, 0x08CAD110u, 0x08A373A4u});
    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
    ctx.gpr[17] = word(rt, frame.at(0x14u));
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_229
} // namespace gt::game

#define HOT229(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_229::name, gt::ReturnKind::kind)
// HOT229(0x0881F1DCu, func_0881F1DC, Word);  // no comparable synthetic case yet
HOT229(0x0880AFACu, func_0880AFAC, Word);
HOT229(0x08A1917Cu, func_08A1917C, Word);
HOT229(0x08A37998u, func_08A37998, Word);
HOT229(0x08A39FA4u, func_08A39FA4, Word);
// HOT229(0x08A7481Cu, func_08A7481C, Word);  // no comparable synthetic case yet
HOT229(0x08A7B770u, func_08A7B770, Word);
HOT229(0x08A91F88u, func_08A91F88, Word);
// HOT229(0x0881F2D8u, func_0881F2D8, Word);  // no comparable synthetic case yet
// HOT229(0x0881F3D4u, func_0881F3D4, Word);  // no comparable synthetic case yet
// HOT229(0x0881F4D0u, func_0881F4D0, Word);  // no comparable synthetic case yet
HOT229(0x08A37258u, func_08A37258, Word);
