// Hot batch 224: sixty-two- to sixty-seven-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_224 {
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
    if (!(value >= -2247483648.0f && value < 2247483648.0f)) return 0x7FFFFFFF;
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Flag setter, the shape shared by nine functions below: a2 == 0 looks up a record and sets the object's byte flag from
// whether the record's flag is set (through 08A85B1C); a2 == 1 looks the object up again and stores the result of the
// record's method at +0x3C as the flag; any other a2 returns with v0 = 1.
struct FlagSetter {
    std::uint32_t lookup;       // routine that fills the out-pointer with a record
    std::uint32_t lookup_null;  // assert string when the looked-up pointer is 0
    std::uint32_t method_null;  // assert string when the record is 0 (a2 == 1)
    std::uint32_t flag;         // byte offset of the flag in the object
};
void flag_setter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const FlagSetter &setter) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    const std::uint32_t object = G[4];
    if (G[6] == 0u) {
        const std::uint32_t out = frame.at(4u);
        G[4] = out;
        call_here(rt, ctx, setter.lookup);
        const std::uint32_t record = word(rt, frame.at(4u));
        if (record == 0u) { G[4] = setter.lookup_null; call_here(rt, ctx, 0x08A5BB7Cu); }
        const std::uint32_t flag_set = load8(record + setter.flag) != 0u ? 1u : 0u;
        const std::uint32_t slot = frame.at(8u);
        G[4] = slot;
        G[5] = flag_set;
        call_here(rt, ctx, 0x08A85B1Cu);
        G[5] = word(rt, frame.at(8u));
        if (object != slot) { G[4] = object; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = out;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 1u;
        if (G[6] == 1u) {
            G[4] = frame.at(0u);
            call_here(rt, ctx, setter.lookup);
            const std::uint32_t owner = word(rt, frame.at(0u));
            if (owner == 0u) { G[4] = setter.lookup_null; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t record = word(rt, G[7]);
            if (record == 0u) { G[4] = setter.method_null; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t method = word(rt, word(rt, record) + 0x3Cu);
            G[4] = record;
            call_here(rt, ctx, method);
            store8(owner + setter.flag, G[2] != 0u ? 1u : 0u);
            G[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}

// Drops the two counts a retain took (+4 and +8 of `owner`). A count that reaches zero calls the object's destructor
// (vtable +8 for the first count, +0xC for the second).
void release_owner(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t owner) {
    if (owner == 0u) return;
    const std::uint32_t first = word(rt, owner + 4u);
    put(rt, owner + 4u, first - 1u);
    if (first == 1u) { G[4] = owner; call_here(rt, ctx, word(rt, word(rt, owner) + 8u)); }
    const std::uint32_t second = word(rt, owner + 8u);
    put(rt, owner + 8u, second - 1u);
    if (second == 1u) { G[4] = owner; call_here(rt, ctx, word(rt, word(rt, owner) + 0xCu)); }
}

// Retain, call a routine picked from the object, release: retains the owner at +0x2C (count +4), calls the routine at
// +0x30 (or the one it points to, when the +0x34 bit 0 is set) with a0 = (+0x28 >> 1 arithmetic offset) and a1/a2 as
// set here, then releases the owner and returns the word at +0x1C.
void retain_call_release(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x8u), G[31]);
    put(rt, frame.at(0x4u), G[17]);
    const std::uint32_t self = G[4];
    const std::uint32_t owner = word(rt, self + 0x2Cu);
    if (owner != 0u) put(rt, owner + 4u, word(rt, owner + 4u) + 1u);
    const std::uint32_t flags = word(rt, self + 0x34u);
    put(rt, self + 0x18u, G[5]);
    store8(self + 0xEu, 0u);
    put(rt, self + 0x1Cu, 0u);
    const std::uint32_t base = word(rt, self + 0x28u);
    const std::uint32_t half = base + sra(flags, 1);
    const std::uint32_t target = (flags & 1u) != 0u ? word(rt, word(rt, half) + word(rt, self + 0x30u)) : word(rt, self + 0x30u);
    G[4] = half;
    G[5] = base;
    G[6] = flags;
    call_here(rt, ctx, target);
    put(rt, self + 0x18u, 0u);
    const std::uint32_t result = word(rt, self + 0x1Cu);
    release_owner(rt, ctx, owner);
    G[2] = result;
}


// Flag setter (object +0x1FC flag, lookup 0897E844); see flag_setter.
void func_08980280(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    flag_setter(rt, ctx, FlagSetter{0x0897E844u, 0x08CA3400u, 0x08CA3390u, 0x1FCu});
}
// Retain, call, release on a0 (see retain_call_release).
void func_08BAF170(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x8u), G[31]); put(rt, frame.at(0x4u), G[17]); G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[6] = word(rt, G[16] + 0x34u); put(rt, G[16] + 0x18u, G[5]); G[2] = G[6] & 1u; store8(G[16] + 0xEu, 0u); put(rt, G[16] + 0x1Cu, 0u); G[5] = word(rt, G[16] + 0x28u); if (G[2] != 0u) { G[2] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[6]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[6]) >> 1); call_here(rt, ctx, G[3]); put(rt, G[16] + 0x18u, 0u); G[16] = word(rt, G[16] + 0x1Cu); if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[17]; call_here(rt, ctx, G[2]); } } } G[2] = G[16]; G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } }
// Looks up a record (0884D660) and runs 0884D3D8 on it; then calls 08897574 on the handle when a2 > 0, or 088977D4
// and 08A85B1C (out-slot) otherwise. The out-slot is released by 08A5B9EC.
void func_0884DDA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x14u), G[17]); G[20] = frame.at(4u); G[21] = G[4]; G[4] = G[20]; G[19] = G[7]; G[18] = G[6]; call_here(rt, ctx, 0x0884D660u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C9D198u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884D3D8u); G[17] = G[2]; G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; if (static_cast<std::int32_t>(G[18]) > 0) { G[16] = word(rt, G[19]); G[4] = 0x08C9D158u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08897574u); } else { call_here(rt, ctx, 0x088977D4u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[21]; if (G[21] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[20] = word(rt, frame.at(0x20u)); G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
// Reads two fields of the object, calls through a table entry for a1 (08BE9070 fills an out-word), and checks the
// out-word against the constant 0x08D74FD0 (asserts with 08B60804 / 08B8542C when it differs).
void func_08BEB8D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[20] = G[6]; G[16] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[16] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[2] = word(rt, G[2]); } call_here(rt, ctx, G[2]); G[17] = word(rt, G[16] + 0x28u); G[19] = G[2]; G[3] = G[17] & 1u; G[2] = G[19] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); if (G[3] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[16] + 0x24u); G[2] += G[3]; G[18] = word(rt, G[2]); } else { G[18] = word(rt, G[16] + 0x24u); } G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[20]; call_here(rt, ctx, 0x08BE9070u); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); G[5] = G[16]; G[4] = G[19] + G[4]; call_here(rt, ctx, G[18]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[20] = word(rt, frame.at(0x20u)); G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); } }
// Retain, call, release on a0, like retain_call_release but a1 and a2 swapped (no a1 stash, no clear of +0x18).
void func_08BAF588(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x8u), G[31]); put(rt, frame.at(0x4u), G[17]); G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[5] = word(rt, G[16] + 0x34u); store8(G[16] + 0xEu, 0u); G[2] = G[5] & 1u; put(rt, G[16] + 0x1Cu, 0u); G[6] = word(rt, G[16] + 0x28u); if (G[2] != 0u) { G[2] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); call_here(rt, ctx, G[3]); G[16] = word(rt, G[16] + 0x1Cu); if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[17]; call_here(rt, ctx, G[2]); } } } G[2] = G[16]; G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } }
// Float flag setter: a2 <= 0 (signed) looks up a record, passes its float at +0x1AC to 08A87EEC and sets the object's
// slot; otherwise the owner (a0 deref) gets +0x1B4 = 1 and two floats at +0x1AC / +0x130 from the method's f0.
void func_08981620(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) <= 0) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0897E844u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x1ACu); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x0897E844u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA3390u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[17] + 0xF0u; G[2] = 1u; store8(G[3] + 0xC4u, G[2]); G[4] = frame.at(0u); put_float(rt, G[3] + 0xBCu, ctx.fpr[0]); put_float(rt, G[3] + 0x40u, ctx.fpr[0]); call_here(rt, ctx, 0x08A5B9ECu); } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
// Flag setter (object +0x129 flag, lookup 0897E844); see flag_setter.
void func_08980D9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    flag_setter(rt, ctx, FlagSetter{0x0897E844u, 0x08CA3400u, 0x08CA3390u, 0x129u});
}
// Flag setter (object +0x128 flag, lookup 0897E844); see flag_setter.
void func_08980E98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    flag_setter(rt, ctx, FlagSetter{0x0897E844u, 0x08CA3400u, 0x08CA3390u, 0x128u});
}
// Flag setter (object +0x129 flag, lookup 089896CC); see flag_setter.
void func_0898BBBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    flag_setter(rt, ctx, FlagSetter{0x089896CCu, 0x08CA39F0u, 0x08CA39E8u, 0x129u});
}
// Flag setter (object +0x128 flag, lookup 089896CC); see flag_setter.
void func_0898BCB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    flag_setter(rt, ctx, FlagSetter{0x089896CCu, 0x08CA39F0u, 0x08CA39E8u, 0x128u});
}
// Flag setter (object +0x169 flag, lookup 0898E170); see flag_setter.
void func_0898EBD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    flag_setter(rt, ctx, FlagSetter{0x0898E170u, 0x08CA3CB8u, 0x08CA3C7Cu, 0x169u});
}
// Flag setter (object +0x168 flag, lookup 0898E170); see flag_setter.
void func_0898ECCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    flag_setter(rt, ctx, FlagSetter{0x0898E170u, 0x08CA3CB8u, 0x08CA3C7Cu, 0x168u});
}
// Flag setter (object +0x46 flag, lookup 089C5850); see flag_setter.
void func_089C6E98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    flag_setter(rt, ctx, FlagSetter{0x089C5850u, 0x08CA63A0u, 0x08CA6304u, 0x46u});
}
// Flag setter (object +0x47 flag, lookup 089C5850); see flag_setter.
void func_089C6F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    flag_setter(rt, ctx, FlagSetter{0x089C5850u, 0x08CA63A0u, 0x08CA6304u, 0x47u});
}
// Retain, call, release on a0 (see retain_call_release).
void func_08BC0090(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x8u), G[31]); put(rt, frame.at(0x4u), G[17]); G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[6] = word(rt, G[16] + 0x34u); put(rt, G[16] + 0x18u, G[5]); G[2] = G[6] & 1u; store8(G[16] + 0xEu, 0u); put(rt, G[16] + 0x1Cu, 0u); G[5] = word(rt, G[16] + 0x28u); if (G[2] != 0u) { G[2] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[6]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[6]) >> 1); call_here(rt, ctx, G[3]); put(rt, G[16] + 0x18u, 0u); G[16] = word(rt, G[16] + 0x1Cu); if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[17]; call_here(rt, ctx, G[2]); } } } G[2] = G[16]; G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } }
// Retain, call, release on a0 (see retain_call_release).
void func_08BD3824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x8u), G[31]); put(rt, frame.at(0x4u), G[17]); G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[6] = word(rt, G[16] + 0x34u); put(rt, G[16] + 0x18u, G[5]); G[2] = G[6] & 1u; store8(G[16] + 0xEu, 0u); put(rt, G[16] + 0x1Cu, 0u); G[5] = word(rt, G[16] + 0x28u); if (G[2] != 0u) { G[2] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[6]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[6]) >> 1); call_here(rt, ctx, G[3]); put(rt, G[16] + 0x18u, 0u); G[16] = word(rt, G[16] + 0x1Cu); if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[17]; call_here(rt, ctx, G[2]); } } } G[2] = G[16]; G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } }
// Retain, call, release on a0 (see retain_call_release).
void func_08BD696C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x8u), G[31]); put(rt, frame.at(0x4u), G[17]); G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[6] = word(rt, G[16] + 0x34u); put(rt, G[16] + 0x18u, G[5]); G[2] = G[6] & 1u; store8(G[16] + 0xEu, 0u); put(rt, G[16] + 0x1Cu, 0u); G[5] = word(rt, G[16] + 0x28u); if (G[2] != 0u) { G[2] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[6]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[6]) >> 1); call_here(rt, ctx, G[3]); put(rt, G[16] + 0x18u, 0u); G[16] = word(rt, G[16] + 0x1Cu); if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[17]; call_here(rt, ctx, G[2]); } } } G[2] = G[16]; G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } }
// Retain, call, release on a0 (see retain_call_release).
void func_08BD6F70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x8u), G[31]); put(rt, frame.at(0x4u), G[17]); G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[6] = word(rt, G[16] + 0x34u); put(rt, G[16] + 0x18u, G[5]); G[2] = G[6] & 1u; store8(G[16] + 0xEu, 0u); put(rt, G[16] + 0x1Cu, 0u); G[5] = word(rt, G[16] + 0x28u); if (G[2] != 0u) { G[2] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[6]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[6]) >> 1); call_here(rt, ctx, G[3]); put(rt, G[16] + 0x18u, 0u); G[16] = word(rt, G[16] + 0x1Cu); if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[17]; call_here(rt, ctx, G[2]); } } } G[2] = G[16]; G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } }
// Retain, call, release on a0 (see retain_call_release).
void func_08BE09C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x8u), G[31]); put(rt, frame.at(0x4u), G[17]); G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[6] = word(rt, G[16] + 0x34u); put(rt, G[16] + 0x18u, G[5]); G[2] = G[6] & 1u; store8(G[16] + 0xEu, 0u); put(rt, G[16] + 0x1Cu, 0u); G[5] = word(rt, G[16] + 0x28u); if (G[2] != 0u) { G[2] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[6]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[6]) >> 1); call_here(rt, ctx, G[3]); put(rt, G[16] + 0x18u, 0u); G[16] = word(rt, G[16] + 0x1Cu); if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[17]; call_here(rt, ctx, G[2]); } } } G[2] = G[16]; G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } }
// Retain, call, release on a0 (see retain_call_release).
void func_08BE0FC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x8u), G[31]); put(rt, frame.at(0x4u), G[17]); G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[6] = word(rt, G[16] + 0x34u); put(rt, G[16] + 0x18u, G[5]); G[2] = G[6] & 1u; store8(G[16] + 0xEu, 0u); put(rt, G[16] + 0x1Cu, 0u); G[5] = word(rt, G[16] + 0x28u); if (G[2] != 0u) { G[2] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[6]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[6]) >> 1); call_here(rt, ctx, G[3]); put(rt, G[16] + 0x18u, 0u); G[16] = word(rt, G[16] + 0x1Cu); if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[17]; call_here(rt, ctx, G[2]); } } } G[2] = G[16]; G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_0884E370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x14u), G[17]); G[20] = frame.at(4u); G[21] = G[4]; G[4] = G[20]; G[19] = G[7]; G[18] = G[6]; call_here(rt, ctx, 0x0884D660u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C9D198u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884D3D8u); G[17] = G[2]; G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; if (static_cast<std::int32_t>(G[18]) > 0) { G[16] = word(rt, G[19]); G[4] = 0x08C9D158u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08897088u); } else { call_here(rt, ctx, 0x0889707Cu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[21]; if (G[21] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[20] = word(rt, frame.at(0x20u)); G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_0884E5F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x14u), G[17]); G[20] = frame.at(4u); G[21] = G[4]; G[4] = G[20]; G[19] = G[7]; G[18] = G[6]; call_here(rt, ctx, 0x0884D660u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C9D198u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884D3D8u); G[17] = G[2]; G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; if (static_cast<std::int32_t>(G[18]) > 0) { G[16] = word(rt, G[19]); G[4] = 0x08C9D158u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x0889703Cu); } else { call_here(rt, ctx, 0x08897030u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[21]; if (G[21] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[20] = word(rt, frame.at(0x20u)); G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_0884E8DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x14u), G[17]); G[20] = frame.at(4u); G[21] = G[4]; G[4] = G[20]; G[19] = G[7]; G[18] = G[6]; call_here(rt, ctx, 0x0884D660u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C9D198u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884D3D8u); G[17] = G[2]; G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; if (static_cast<std::int32_t>(G[18]) > 0) { G[16] = word(rt, G[19]); G[4] = 0x08C9D158u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08897130u); } else { call_here(rt, ctx, 0x08897118u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[21]; if (G[21] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[20] = word(rt, frame.at(0x20u)); G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_088561B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x14u), G[17]); G[20] = frame.at(4u); G[21] = G[4]; G[4] = G[20]; G[19] = G[7]; G[18] = G[6]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C9E188u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[17] = G[2]; G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; if (static_cast<std::int32_t>(G[18]) > 0) { G[16] = word(rt, G[19]); G[4] = 0x08C9E14Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088A5950u); } else { call_here(rt, ctx, 0x088A5944u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[21]; if (G[21] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[20] = word(rt, frame.at(0x20u)); G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_088562A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x14u), G[17]); G[20] = frame.at(4u); G[21] = G[4]; G[4] = G[20]; G[19] = G[7]; G[18] = G[6]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C9E188u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[17] = G[2]; G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; if (static_cast<std::int32_t>(G[18]) > 0) { G[16] = word(rt, G[19]); G[4] = 0x08C9E14Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088A5968u); } else { call_here(rt, ctx, 0x088A595Cu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[21]; if (G[21] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[20] = word(rt, frame.at(0x20u)); G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_088573F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x14u), G[17]); G[20] = frame.at(4u); G[21] = G[4]; G[4] = G[20]; G[19] = G[7]; G[18] = G[6]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C9E188u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[17] = G[2]; G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; if (static_cast<std::int32_t>(G[18]) > 0) { G[16] = word(rt, G[19]); G[4] = 0x08C9E14Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088A5D3Cu); } else { call_here(rt, ctx, 0x088A75F8u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[21]; if (G[21] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[20] = word(rt, frame.at(0x20u)); G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08BF6CB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[20] = G[6]; G[16] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[16] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[2] = word(rt, G[2]); } call_here(rt, ctx, G[2]); G[17] = word(rt, G[16] + 0x28u); G[19] = G[2]; G[3] = G[17] & 1u; G[2] = G[19] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); if (G[3] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[16] + 0x24u); G[2] += G[3]; G[18] = word(rt, G[2]); } else { G[18] = word(rt, G[16] + 0x24u); } G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[20]; call_here(rt, ctx, 0x08BE9070u); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); G[5] = G[16]; G[4] = G[19] + G[4]; call_here(rt, ctx, G[18]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[20] = word(rt, frame.at(0x20u)); G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08BFC2B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[20] = G[6]; G[16] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[16] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[2] = word(rt, G[2]); } call_here(rt, ctx, G[2]); G[17] = word(rt, G[16] + 0x28u); G[19] = G[2]; G[3] = G[17] & 1u; G[2] = G[19] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); if (G[3] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[16] + 0x24u); G[2] += G[3]; G[18] = word(rt, G[2]); } else { G[18] = word(rt, G[16] + 0x24u); } G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[20]; call_here(rt, ctx, 0x08BE9070u); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); G[5] = G[16]; G[4] = G[19] + G[4]; call_here(rt, ctx, G[18]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[20] = word(rt, frame.at(0x20u)); G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08C038E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[20] = G[6]; G[16] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[16] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[2] = word(rt, G[2]); } call_here(rt, ctx, G[2]); G[17] = word(rt, G[16] + 0x28u); G[19] = G[2]; G[3] = G[17] & 1u; G[2] = G[19] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); if (G[3] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[16] + 0x24u); G[2] += G[3]; G[18] = word(rt, G[2]); } else { G[18] = word(rt, G[16] + 0x24u); } G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[20]; call_here(rt, ctx, 0x08BE9070u); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); G[5] = G[16]; G[4] = G[19] + G[4]; call_here(rt, ctx, G[18]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[20] = word(rt, frame.at(0x20u)); G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08C05EC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[20] = G[6]; G[16] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[16] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[2] = word(rt, G[2]); } call_here(rt, ctx, G[2]); G[17] = word(rt, G[16] + 0x28u); G[19] = G[2]; G[3] = G[17] & 1u; G[2] = G[19] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); if (G[3] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[16] + 0x24u); G[2] += G[3]; G[18] = word(rt, G[2]); } else { G[18] = word(rt, G[16] + 0x24u); } G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[20]; call_here(rt, ctx, 0x08BE9070u); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); G[5] = G[16]; G[4] = G[19] + G[4]; call_here(rt, ctx, G[18]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[20] = word(rt, frame.at(0x20u)); G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08C06220(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[20] = G[6]; G[16] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[16] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[2] = word(rt, G[2]); } call_here(rt, ctx, G[2]); G[17] = word(rt, G[16] + 0x28u); G[19] = G[2]; G[3] = G[17] & 1u; G[2] = G[19] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); if (G[3] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[16] + 0x24u); G[2] += G[3]; G[18] = word(rt, G[2]); } else { G[18] = word(rt, G[16] + 0x24u); } G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[20]; call_here(rt, ctx, 0x08BE9070u); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); G[5] = G[16]; G[4] = G[19] + G[4]; call_here(rt, ctx, G[18]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[20] = word(rt, frame.at(0x20u)); G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08C07C6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[20] = G[6]; G[16] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[16] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[2] = word(rt, G[2]); } call_here(rt, ctx, G[2]); G[17] = word(rt, G[16] + 0x28u); G[19] = G[2]; G[3] = G[17] & 1u; G[2] = G[19] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); if (G[3] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[16] + 0x24u); G[2] += G[3]; G[18] = word(rt, G[2]); } else { G[18] = word(rt, G[16] + 0x24u); } G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[20]; call_here(rt, ctx, 0x08BE9070u); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); G[5] = G[16]; G[4] = G[19] + G[4]; call_here(rt, ctx, G[18]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[20] = word(rt, frame.at(0x20u)); G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08C09090(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[20] = G[6]; G[16] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[16] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[2] = word(rt, G[2]); } call_here(rt, ctx, G[2]); G[17] = word(rt, G[16] + 0x28u); G[19] = G[2]; G[3] = G[17] & 1u; G[2] = G[19] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); if (G[3] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[16] + 0x24u); G[2] += G[3]; G[18] = word(rt, G[2]); } else { G[18] = word(rt, G[16] + 0x24u); } G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[20]; call_here(rt, ctx, 0x08BE9070u); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); G[5] = G[16]; G[4] = G[19] + G[4]; call_here(rt, ctx, G[18]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[20] = word(rt, frame.at(0x20u)); G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08C37434(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[20] = G[6]; G[16] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[16] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[2] = word(rt, G[2]); } call_here(rt, ctx, G[2]); G[17] = word(rt, G[16] + 0x28u); G[19] = G[2]; G[3] = G[17] & 1u; G[2] = G[19] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); if (G[3] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[16] + 0x24u); G[2] += G[3]; G[18] = word(rt, G[2]); } else { G[18] = word(rt, G[16] + 0x24u); } G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[20]; call_here(rt, ctx, 0x08BE9070u); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); G[5] = G[16]; G[4] = G[19] + G[4]; call_here(rt, ctx, G[18]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[20] = word(rt, frame.at(0x20u)); G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08981718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) <= 0) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0897E844u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x1B0u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x0897E844u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA3390u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[17] + 0xF0u; G[2] = 1u; store8(G[3] + 0xC4u, G[2]); G[4] = frame.at(0u); put_float(rt, G[3] + 0xC0u, ctx.fpr[0]); put_float(rt, G[3] + 0x44u, ctx.fpr[0]); call_here(rt, ctx, 0x08A5B9ECu); } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_0898C440(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) <= 0) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x089896CCu); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA39F0u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x1ACu); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x089896CCu); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA39F0u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA39E8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[17] + 0xF0u; G[2] = 1u; store8(G[3] + 0xC4u, G[2]); G[4] = frame.at(0u); put_float(rt, G[3] + 0xBCu, ctx.fpr[0]); put_float(rt, G[3] + 0x40u, ctx.fpr[0]); call_here(rt, ctx, 0x08A5B9ECu); } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_0898C538(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) <= 0) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x089896CCu); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA39F0u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x1B0u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x089896CCu); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA39F0u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA39E8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[17] + 0xF0u; G[2] = 1u; store8(G[3] + 0xC4u, G[2]); G[4] = frame.at(0u); put_float(rt, G[3] + 0xC0u, ctx.fpr[0]); put_float(rt, G[3] + 0x44u, ctx.fpr[0]); call_here(rt, ctx, 0x08A5B9ECu); } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_0898F454(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) <= 0) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0898E170u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x1ECu); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x0898E170u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA3C7Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[17] + 0x130u; G[2] = 1u; store8(G[3] + 0xC4u, G[2]); G[4] = frame.at(0u); put_float(rt, G[3] + 0xBCu, ctx.fpr[0]); put_float(rt, G[3] + 0x40u, ctx.fpr[0]); call_here(rt, ctx, 0x08A5B9ECu); } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_0898F54C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) <= 0) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0898E170u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x1F0u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x0898E170u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA3C7Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[17] + 0x130u; G[2] = 1u; store8(G[3] + 0xC4u, G[2]); G[4] = frame.at(0u); put_float(rt, G[3] + 0xC0u, ctx.fpr[0]); put_float(rt, G[3] + 0x44u, ctx.fpr[0]); call_here(rt, ctx, 0x08A5B9ECu); } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_08BC0F50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x8u), G[31]); put(rt, frame.at(0x4u), G[17]); G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[5] = word(rt, G[16] + 0x34u); store8(G[16] + 0xEu, 0u); G[2] = G[5] & 1u; put(rt, G[16] + 0x1Cu, 0u); G[6] = word(rt, G[16] + 0x28u); if (G[2] != 0u) { G[2] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); call_here(rt, ctx, G[3]); G[16] = word(rt, G[16] + 0x1Cu); if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[17]; call_here(rt, ctx, G[2]); } } } G[2] = G[16]; G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } }
// Call and release of a ref-counted holder at +0x2C of a0. The holder's +4 count is raised around the call to entry +0x30
// (or to the entry read through a2 + (a1 >> 1) when a1 bit 0 is set), made with a0 = a2 + (a1 >> 1). Then +4 drops; on the
// last reference the holder's vtable +8 runs, and on the last +8 reference its vtable +0xC. Returns the word at +0x1C,
// read after the call. Named: none (no evidence beyond the shape).
void func_08BD0364(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x8u), G[31]);
    put(rt, frame.at(0x4u), G[17]);
    const std::uint32_t self = G[4];
    const std::uint32_t holder = word(rt, self + 0x2Cu);
    if (holder != 0u) {
        put(rt, holder + 4u, word(rt, holder + 4u) + 1u);
    }
    const std::uint32_t flags = word(rt, self + 0x34u);
    store8(self + 0xEu, 0u);
    put(rt, self + 0x1Cu, 0u);
    const std::uint32_t base = word(rt, self + 0x28u);
    const std::uint32_t this_ptr = base + sra(flags, 1);
    const std::uint32_t entry = word(rt, self + 0x30u);
    const std::uint32_t target = (flags & 1u) != 0u ? word(rt, word(rt, this_ptr) + entry) : entry;
    G[4] = this_ptr;
    G[5] = flags;
    G[6] = base;
    call_here(rt, ctx, target);
    const std::uint32_t result = word(rt, self + 0x1Cu);
    if (holder != 0u) {
        const std::uint32_t count = word(rt, holder + 4u);
        put(rt, holder + 4u, count - 1u);
        if (count == 1u) {
            G[4] = holder;
            call_here(rt, ctx, word(rt, word(rt, holder) + 8u));
            const std::uint32_t count2 = word(rt, holder + 8u);
            put(rt, holder + 8u, count2 - 1u);
            if (count2 == 1u) {
                G[4] = holder;
                call_here(rt, ctx, word(rt, word(rt, holder) + 0xCu));
            }
        }
    }
    G[2] = result;
    G[16] = word(rt, frame.at(0x0u));
    G[17] = word(rt, frame.at(0x4u));
}
// Call and release of a ref-counted holder at +0x2C of a0. The holder's +4 count is raised around the call to entry +0x30
// (or to the entry read through a2 + (a1 >> 1) when a1 bit 0 is set), made with a0 = a2 + (a1 >> 1). Then +4 drops; on the
// last reference the holder's vtable +8 runs, and on the last +8 reference its vtable +0xC. Returns the word at +0x1C,
// read after the call. Named: none (no evidence beyond the shape).
void func_08BD3DE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x8u), G[31]); put(rt, frame.at(0x4u), G[17]); G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[5] = word(rt, G[16] + 0x34u); store8(G[16] + 0xEu, 0u); G[2] = G[5] & 1u; put(rt, G[16] + 0x1Cu, 0u); G[6] = word(rt, G[16] + 0x28u); if (G[2] != 0u) { G[2] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); call_here(rt, ctx, G[3]); G[16] = word(rt, G[16] + 0x1Cu); if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[17]; call_here(rt, ctx, G[2]); } } } G[2] = G[16]; G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } }
// Call and release of a ref-counted holder at +0x2C of a0. The holder's +4 count is raised around the call to entry +0x30
// (or to the entry read through a2 + (a1 >> 1) when a1 bit 0 is set), made with a0 = a2 + (a1 >> 1). Then +4 drops; on the
// last reference the holder's vtable +8 runs, and on the last +8 reference its vtable +0xC. Returns the word at +0x1C,
// read after the call. Named: none (no evidence beyond the shape).
void func_08BE1430(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x8u), G[31]);
    put(rt, frame.at(0x4u), G[17]);
    const std::uint32_t self = G[4];
    const std::uint32_t holder = word(rt, self + 0x2Cu);
    if (holder != 0u) {
        put(rt, holder + 4u, word(rt, holder + 4u) + 1u);
    }
    const std::uint32_t flags = word(rt, self + 0x34u);
    store8(self + 0xEu, 0u);
    put(rt, self + 0x1Cu, 0u);
    const std::uint32_t base = word(rt, self + 0x28u);
    const std::uint32_t this_ptr = base + sra(flags, 1);
    const std::uint32_t entry = word(rt, self + 0x30u);
    const std::uint32_t target = (flags & 1u) != 0u ? word(rt, word(rt, this_ptr) + entry) : entry;
    G[4] = this_ptr;
    G[5] = flags;
    G[6] = base;
    call_here(rt, ctx, target);
    const std::uint32_t result = word(rt, self + 0x1Cu);
    if (holder != 0u) {
        const std::uint32_t count = word(rt, holder + 4u);
        put(rt, holder + 4u, count - 1u);
        if (count == 1u) {
            G[4] = holder;
            call_here(rt, ctx, word(rt, word(rt, holder) + 8u));
            const std::uint32_t count2 = word(rt, holder + 8u);
            put(rt, holder + 8u, count2 - 1u);
            if (count2 == 1u) {
                G[4] = holder;
                call_here(rt, ctx, word(rt, word(rt, holder) + 0xCu));
            }
        }
    }
    G[2] = result;
    G[16] = word(rt, frame.at(0x0u));
    G[17] = word(rt, frame.at(0x4u));
}
// Call and release of a ref-counted holder at +0x2C of a0. The holder's +4 count is raised around the call to entry +0x30
// (or to the entry read through a2 + (a1 >> 1) when a1 bit 0 is set), made with a0 = a2 + (a1 >> 1). Then +4 drops; on the
// last reference the holder's vtable +8 runs, and on the last +8 reference its vtable +0xC. Returns the word at +0x1C,
// read after the call. Named: none (no evidence beyond the shape).
void func_08BE16D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x8u), G[31]); put(rt, frame.at(0x4u), G[17]); G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[5] = word(rt, G[16] + 0x34u); store8(G[16] + 0xEu, 0u); G[2] = G[5] & 1u; put(rt, G[16] + 0x1Cu, 0u); G[6] = word(rt, G[16] + 0x28u); if (G[2] != 0u) { G[2] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); call_here(rt, ctx, G[3]); G[16] = word(rt, G[16] + 0x1Cu); if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[17]; call_here(rt, ctx, G[2]); } } } G[2] = G[16]; G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_224
} // namespace gt::game

#define HOT224(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_224::name, gt::ReturnKind::kind)
HOT224(0x08980280u, func_08980280, Word);
HOT224(0x08BAF170u, func_08BAF170, Word);
// HOT224(0x0884DDA8u, func_0884DDA8, Word);  // no comparable synthetic case yet
// HOT224(0x08BEB8D8u, func_08BEB8D8, Word);  // no comparable synthetic case yet
HOT224(0x08BAF588u, func_08BAF588, Word);
// HOT224(0x08981620u, func_08981620, Word);  // no comparable synthetic case yet
HOT224(0x08980D9Cu, func_08980D9C, Word);
HOT224(0x08980E98u, func_08980E98, Word);
HOT224(0x0898BBBCu, func_0898BBBC, Word);
HOT224(0x0898BCB8u, func_0898BCB8, Word);
HOT224(0x0898EBD0u, func_0898EBD0, Word);
HOT224(0x0898ECCCu, func_0898ECCC, Word);
HOT224(0x089C6E98u, func_089C6E98, Word);
HOT224(0x089C6F94u, func_089C6F94, Word);
HOT224(0x08BC0090u, func_08BC0090, Word);
HOT224(0x08BD3824u, func_08BD3824, Word);
HOT224(0x08BD696Cu, func_08BD696C, Word);
HOT224(0x08BD6F70u, func_08BD6F70, Word);
HOT224(0x08BE09C0u, func_08BE09C0, Word);
HOT224(0x08BE0FC4u, func_08BE0FC4, Word);
// HOT224(0x0884E370u, func_0884E370, Word);  // no comparable synthetic case yet
// HOT224(0x0884E5F4u, func_0884E5F4, Word);  // no comparable synthetic case yet
// HOT224(0x0884E8DCu, func_0884E8DC, Word);  // no comparable synthetic case yet
// HOT224(0x088561B0u, func_088561B0, Word);  // no comparable synthetic case yet
// HOT224(0x088562A8u, func_088562A8, Word);  // no comparable synthetic case yet
// HOT224(0x088573F8u, func_088573F8, Word);  // no comparable synthetic case yet
// HOT224(0x08BF6CB4u, func_08BF6CB4, Word);  // no comparable synthetic case yet
// HOT224(0x08BFC2B4u, func_08BFC2B4, Word);  // no comparable synthetic case yet
// HOT224(0x08C038E4u, func_08C038E4, Word);  // no comparable synthetic case yet
// HOT224(0x08C05EC0u, func_08C05EC0, Word);  // no comparable synthetic case yet
// HOT224(0x08C06220u, func_08C06220, Word);  // no comparable synthetic case yet
// HOT224(0x08C07C6Cu, func_08C07C6C, Word);  // no comparable synthetic case yet
// HOT224(0x08C09090u, func_08C09090, Word);  // no comparable synthetic case yet
// HOT224(0x08C37434u, func_08C37434, Word);  // no comparable synthetic case yet
// HOT224(0x08981718u, func_08981718, Word);  // no comparable synthetic case yet
// HOT224(0x0898C440u, func_0898C440, Word);  // no comparable synthetic case yet
// HOT224(0x0898C538u, func_0898C538, Word);  // no comparable synthetic case yet
// HOT224(0x0898F454u, func_0898F454, Word);  // no comparable synthetic case yet
// HOT224(0x0898F54Cu, func_0898F54C, Word);  // no comparable synthetic case yet
HOT224(0x08BC0F50u, func_08BC0F50, Word);
HOT224(0x08BD0364u, func_08BD0364, Word);
HOT224(0x08BD3DE4u, func_08BD3DE4, Word);
HOT224(0x08BE1430u, func_08BE1430, Word);
HOT224(0x08BE16D0u, func_08BE16D0, Word);
