// Hot batch 311: one-hundred to one-hundred-five-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (script bindings, digest and record accessors, a character-at getter, a counter
// collector, a record copy, a layout setter and buffered stream copies).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <utility>

namespace gt::game {
namespace hot_batch_311 {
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08A4B318(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xB0u); put(rt, frame.at(0xA0u), G[20]); put(rt, frame.at(0x94u), G[17]); put(rt, frame.at(0xA4u), G[31]); put(rt, frame.at(0x9Cu), G[19]); put(rt, frame.at(0x98u), G[18]); put(rt, frame.at(0x90u), G[16]); G[5] = static_cast<std::int32_t>(G[5]) < 2 ? 1u : 0u; G[20] = G[4]; G[17] = G[6]; if (G[5] == 0u) { G[16] = word(rt, G[6]); if (G[16] == 0u) { G[4] = 0x08CAED38u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(8u); call_here(rt, ctx, G[2]); G[16] = word(rt, G[17] + 4u); G[19] = word(rt, frame.at(8u)); if (G[16] == 0u) { G[4] = 0x08CAED38u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0xDCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17] + 4u); G[18] = G[2]; if (G[16] == 0u) { G[4] = 0x08CAED38u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0xD8u); G[16] = frame.at(0x50u); call_here(rt, ctx, G[2]); G[7] = G[2]; G[6] = G[18]; G[5] = G[19]; G[4] = G[16]; call_here(rt, ctx, 0x08B0F6F0u); G[6] = frame.at(0x10u); G[7] = frame.at(0x80u); do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[5] = word(rt, G[16] + 4u); G[2] = word(rt, G[16] + 8u); G[3] = word(rt, G[16]); put(rt, G[6] + 4u, G[5]); G[16] = frame.at(4u); G[4] = G[16]; put(rt, G[6] + 8u, G[2]); put(rt, G[6], G[3]); G[5] = word(rt, frame.at(0x10u)); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(4u)); if (G[20] != G[16]) { G[4] = G[20]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(8u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B8542Cu); } } } G[20] = word(rt, frame.at(0xA0u)); G[17] = word(rt, frame.at(0x94u)); G[19] = word(rt, frame.at(0x9Cu)); G[18] = word(rt, frame.at(0x98u)); G[16] = word(rt, frame.at(0x90u)); }  } }
void func_08A4B4A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xB0u); put(rt, frame.at(0xA0u), G[20]); put(rt, frame.at(0x94u), G[17]); put(rt, frame.at(0xA4u), G[31]); put(rt, frame.at(0x9Cu), G[19]); put(rt, frame.at(0x98u), G[18]); put(rt, frame.at(0x90u), G[16]); G[5] = static_cast<std::int32_t>(G[5]) < 2 ? 1u : 0u; G[20] = G[4]; G[17] = G[6]; if (G[5] == 0u) { G[16] = word(rt, G[6]); if (G[16] == 0u) { G[4] = 0x08CAED38u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(8u); call_here(rt, ctx, G[2]); G[16] = word(rt, G[17] + 4u); G[19] = word(rt, frame.at(8u)); if (G[16] == 0u) { G[4] = 0x08CAED38u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0xDCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17] + 4u); G[18] = G[2]; if (G[16] == 0u) { G[4] = 0x08CAED38u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0xD8u); G[16] = frame.at(0x50u); call_here(rt, ctx, G[2]); G[7] = G[2]; G[6] = G[18]; G[5] = G[19]; G[4] = G[16]; call_here(rt, ctx, 0x08B0EF1Cu); G[6] = frame.at(0x10u); G[7] = frame.at(0x80u); do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[5] = word(rt, G[16] + 4u); G[2] = word(rt, G[16] + 8u); G[3] = word(rt, G[16]); put(rt, G[6] + 4u, G[5]); G[16] = frame.at(4u); G[4] = G[16]; put(rt, G[6] + 8u, G[2]); put(rt, G[6], G[3]); G[5] = word(rt, frame.at(0x10u)); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(4u)); if (G[20] != G[16]) { G[4] = G[20]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(8u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B8542Cu); } } } G[20] = word(rt, frame.at(0xA0u)); G[17] = word(rt, frame.at(0x94u)); G[19] = word(rt, frame.at(0x9Cu)); G[18] = word(rt, frame.at(0x98u)); G[16] = word(rt, frame.at(0x90u)); }  } }
void func_0881DF14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); G[22] = G[4]; G[17] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0881BD98u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C98F48u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[4] = G[18]; G[20] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[17]); if (G[16] == 0u) { G[4] = 0x08C98EFCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x50u); G[21] = frame.at(8u); call_here(rt, ctx, G[2]); G[16] = G[2]; G[17] = G[3]; G[4] = G[21]; call_here(rt, ctx, 0x08A98A70u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08930458u); G[19] = G[2]; G[4] = G[20]; G[6] = G[16]; G[7] = G[17]; call_here(rt, ctx, 0x0881A840u); G[17] = G[2]; if (static_cast<std::int32_t>(G[19]) > 0) { G[18] = 0u; G[20] = 0x08CA0000u; do { G[2] = load8(G[17] + 2u); G[2] &= 0xFu; bool has = static_cast<std::int32_t>(G[2]) > 0; G[2] = word(rt, frame.at(8u)); if (has) { G[4] = 0x08C99264u; G[16] = G[2] + 0x14u; if (G[2] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = G[18]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[3] = word(rt, G[16] + 4u); G[2] = word(rt, G[16] + 8u); G[4] = G[16]; G[5] = G[3]; G[6] = frame.at(0u); if (G[3] == G[2]) { call_here(rt, ctx, 0x08B8A03Cu); } else { G[4] = G[3]; G[5] = frame.at(0u); if (G[3] != 0u) { call_here(rt, ctx, 0x08A76ABCu); G[3] = word(rt, G[16] + 4u); } G[3] += 4u; put(rt, G[16] + 4u, G[3]); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] += 1u; G[17] += 1u; } while (G[19] != G[18]); } G[5] = word(rt, frame.at(8u)); if (G[22] != G[21]) { G[4] = G[22]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[21]; call_here(rt, ctx, 0x08A5B9ECu); } G[22] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x14u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); }  } }
// Only when a2 == 1: call chain on the record behind a3 with a compare; the call on the stack buffer at sp+4
// runs when a2 != 1 or when that compare is false.
void func_08A6DF48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x20u), G[31]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x10u), G[16]);

    G[2] = 1u;
    const std::uint32_t self = G[4];
    const std::uint32_t text = G[5];
    bool nul = true;
    if (G[6] == G[2]) {
        const std::uint32_t slot_c = frame.at(0xCu);
        const std::uint32_t entry = word(rt, G[7]);
        if (entry == 0u) { G[4] = 0x08CB06B8u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[3] = word(rt, entry);
        G[2] = word(rt, G[3] + 0x3Cu);
        G[4] = entry;
        call_here(rt, ctx, G[2]);
        const std::uint32_t r19 = G[2];
        const std::uint32_t next = word(rt, text);
        if (next == 0u) { G[4] = 0x08CB06B8u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[3] = word(rt, next);
        G[5] = next;
        G[2] = word(rt, G[3] + 0xCu);
        G[4] = slot_c;
        call_here(rt, ctx, G[2]);
        G[4] = word(rt, slot_c);
        G[2] = word(rt, G[4] - 0xCu);
        G[2] = r19 < G[2] ? 1u : 0u;
        if (G[2] != 0u) {
            nul = false;
            G[2] = word(rt, G[4] - 0xCu + 8u);
            const bool shared = static_cast<std::int32_t>(G[2]) >= 0;
            G[2] = G[4] + r19;
            if (shared) {
                G[4] = slot_c;
                call_here(rt, ctx, 0x08B88FF8u);
                G[4] = word(rt, slot_c);
                G[2] = G[4] + r19;
            }
            G[5] = load8(G[2]);
            const std::uint32_t slot8 = frame.at(8u);
            G[4] = slot8;
            call_here(rt, ctx, 0x08A85B1Cu);
            G[5] = word(rt, frame.at(8u));
            if (self != slot8) { G[4] = self; call_here(rt, ctx, 0x08A5BAD8u); }
            G[4] = slot8;
            call_here(rt, ctx, 0x08A5B9ECu);
            G[4] = word(rt, slot_c);
        }
        G[2] = 0x08D74FD0u;
        const std::uint32_t item = G[4] - 0xCu;
        if (item != G[2]) {
            G[4] -= 4u;
            G[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            if (static_cast<std::int32_t>(G[2]) <= 0) {
                G[4] = item;
                G[5] = frame.at(0u);
                call_here(rt, ctx, 0x08B8542Cu);
            }
        }
    }
    if (nul) {
        const std::uint32_t buf4 = frame.at(4u);
        G[4] = buf4;
        call_here(rt, ctx, 0x08A76AA0u);
        G[5] = word(rt, frame.at(4u));
        if (self != buf4) { G[4] = self; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = buf4;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[19] = word(rt, frame.at(0x1Cu));
    G[16] = word(rt, frame.at(0x10u));
}
void func_08832E2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); G[20] = G[4]; G[19] = 0u; G[17] = G[5]; if (static_cast<std::int32_t>(G[6]) > 0) { G[16] = word(rt, G[7]); if (G[16] == 0u) { G[4] = 0x08C9A2B4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[19] = G[2]; } G[18] = frame.at(4u); G[5] = G[17]; G[4] = G[18]; call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9A2F8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EE58u); G[4] = 0x14Cu; G[16] = G[2]; call_here(rt, ctx, 0x08B62344u); G[4] = G[2]; G[6] = 0x14Cu; G[5] = 0u; G[17] = G[2]; call_here(rt, ctx, 0x08B36018u); G[4] = G[16]; G[5] = G[19]; call_here(rt, ctx, 0x088936F8u); G[6] = G[2]; G[7] = G[17]; G[8] = G[2] + 0x140u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[8]); G[2] = word(rt, G[6] + 8u); G[3] = word(rt, G[6]); G[5] = word(rt, G[6] + 4u); G[18] = frame.at(8u); put(rt, G[7] + 8u, G[2]); G[4] = G[18]; put(rt, G[7], G[3]); put(rt, G[7] + 4u, G[5]); call_here(rt, ctx, 0x088221F4u); G[16] = word(rt, frame.at(8u)); G[8] = 0x08830000u; if (G[16] == 0u) { G[4] = 0x08C9B1D4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[5] = G[16]; G[6] = G[17]; G[8] = 0x08829350u; G[4] = frame.at(0u); G[7] = 0xFFFFFFFFu; G[9] = 0u; call_here(rt, ctx, 0x08A52AB8u); G[5] = word(rt, frame.at(0u)); if (G[20] != frame.at(0u)) { G[4] = G[20]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_08865A04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[30]); put(rt, frame.at(0x1Cu), G[23]); put(rt, frame.at(0x18u), G[22]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0xCu), G[19]); G[30] = G[9]; G[23] = G[8]; G[22] = G[7]; G[20] = G[4]; G[18] = G[5]; G[17] = G[6]; G[2] = word(rt, G[4]); G[16] = G[2] + 0x3F80u; G[4] = G[16]; call_here(rt, ctx, 0x08891608u); bool ok = G[2] != 0u; G[2] = 0u; if (ok) { G[4] = G[16]; call_here(rt, ctx, 0x08891544u); ok = G[2] != 0u; G[2] = 0u; } if (ok) { G[4] = G[16]; call_here(rt, ctx, 0x088915C8u); G[4] = G[2]; call_here(rt, ctx, 0x0888FDE4u); G[21] = G[2]; G[2] = static_cast<std::int32_t>(G[2]) < 3 ? 1u : 0u; G[5] = G[21]; if (G[2] != 0u) { G[21] = 3u; G[5] = 3u; } G[3] = word(rt, G[20]); if (G[18] == 0u) G[18] = word(rt, G[3] + 0x68u); if (G[17] == 0u) G[17] = word(rt, G[3] + 0x6Cu); if (G[22] == 0u) G[22] = word(rt, G[3] + 0x70u); if (G[23] == 0u) G[23] = word(rt, G[3] + 0x74u); if (G[30] == 0u) G[30] = word(rt, G[3] + 0x88u); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[21])) * static_cast<std::int32_t>(G[17]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(p >> 32); } G[17] = ctx.lo; G[2] = word(rt, G[3] + 0x7Cu); G[9] = word(rt, G[3] + 0x80u); G[16] = word(rt, G[3] + 0x78u); G[19] = word(rt, G[3] + 0x84u); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])) * static_cast<std::int32_t>(G[5]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(p >> 32); } G[2] = ctx.lo; G[4] = G[20]; G[5] = G[21]; G[6] = G[17]; G[7] = G[22]; G[8] = G[2]; G[16] -= G[2]; G[18] -= G[17]; call_here(rt, ctx, 0x088646E4u); G[7] = G[19]; G[4] = G[20]; G[5] = G[21]; G[6] = G[23]; call_here(rt, ctx, 0x088659D0u); G[6] = G[16]; G[4] = G[20]; G[5] = G[18]; call_here(rt, ctx, 0x088635CCu); G[4] = G[20]; G[5] = G[30]; call_here(rt, ctx, 0x088638A8u); G[2] = word(rt, G[20]); G[5] = G[18]; G[6] = G[17]; G[4] = word(rt, G[2] + 0x5ACu); G[7] = G[22]; G[8] = G[23]; G[9] = G[30]; G[10] = G[21]; call_here(rt, ctx, 0x088D88A8u); G[4] = word(rt, G[20]); G[4] += 0x3F80u; call_here(rt, ctx, 0x088921D8u); G[2] = 1u; } G[30] = word(rt, frame.at(0x20u)); G[23] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x18u)); G[20] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); G[21] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0xCu)); }  } }
void func_08A4037C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CADA50u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[2] = 0x08D74FD0u; G[3] = word(rt, frame.at(0x4u)); G[5] = 0xFFFFFFFFu; G[16] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x08A40294u; call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CADA94u; G[6] = 0x08A3F7ACu; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08CADA9Cu; G[6] = 0x08A3FC30u; G[7] = 0x08A40A54u; call_here(rt, ctx, 0x08B878E8u); G[4] = G[18]; G[5] = 0x08CADAA8u; G[6] = 0x08A3FCB0u; G[7] = 0u; call_here(rt, ctx, 0x08B8D51Cu); G[4] = G[18]; G[5] = 0x08CADAB0u; G[6] = 0x08A3FD58u; G[7] = 0u; call_here(rt, ctx, 0x08B8D51Cu); G[4] = G[18]; G[5] = 0x08CADAB8u; G[6] = 0x08A3FE08u; G[7] = 0u; call_here(rt, ctx, 0x08B8D51Cu); G[4] = G[18]; G[5] = 0x08CADAC0u; G[6] = 0x08A3F6C4u; call_here(rt, ctx, 0x08B86FB0u); G[4] = G[18]; G[5] = 0x08CADAD8u; G[6] = 0x08A3F258u; call_here(rt, ctx, 0x08B86FB0u);  G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); }  } }
void func_08844EF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08C9C948u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[2] = 0x08D74FD0u; G[3] = word(rt, frame.at(0x4u)); G[5] = 0xFFFFFFFFu; G[16] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x08845494u; call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08C9C9A0u; G[6] = 0x0884463Cu; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08C9C9ACu; G[6] = 0x08844644u; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08C9C9B8u; G[6] = 0x08844924u; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08C9C9C0u; G[6] = 0x08844C88u; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08C9C9CCu; G[6] = 0x08844D1Cu; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08C9C9D4u; G[6] = 0x08844828u; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08C9C9E0u; G[6] = 0x088451C0u; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08C9C9F8u; G[6] = 0x0884509Cu; call_here(rt, ctx, 0x08B87108u);  G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); }  } }
// Method at +0x108 of the record in a0 (with a stack buffer), a compare-and-cleanup chain, then a table of nine calls.
void func_089F4360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x14u), G[17]);

    const std::uint32_t object = G[4];
    const std::uint32_t out = frame.at(4u);
    G[5] = 0x08CA8158u;
    G[6] = frame.at(1u);
    G[2] = word(rt, object);
    G[4] = out;
    const std::uint32_t method = word(rt, G[2] + 0x108u);
    call_here(rt, ctx, 0x08B85EB8u);
    G[5] = out;
    G[4] = object;
    call_here(rt, ctx, method);

    G[2] = 0x08D74FD0u;
    G[3] = word(rt, frame.at(4u));
    G[5] = 0xFFFFFFFFu;
    const std::uint32_t item = G[3] - 0xCu;
    G[4] = G[3] - 4u;
    if (item != G[2]) {
        call_here(rt, ctx, 0x08B60804u);
        G[4] = item;
        G[5] = frame.at(0u);
        if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    call_here(rt, ctx, 0x089DF9E4u);
    const std::uint32_t result = G[2];
    G[4] = result;
    if (result != 0u) call_here(rt, ctx, 0x08A5BA08u);
    G[2] = word(rt, object + 0x38u);
    G[4] = G[2];
    if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u);
    put(rt, object + 0x38u, result);

    G[4] = object;
    G[5] = 0x08CF6F14u;
    G[6] = 0x089F3C90u;
    call_here(rt, ctx, 0x08B8850Cu);
    static constexpr std::uint32_t kPairs[][2] = {
        {0x08CA81D8u, 0x089F2A10u},
        {0x08CA81E8u, 0x089F2A98u},
        {0x08CA81F8u, 0x089F2B20u},
        {0x08CA8208u, 0x089F2BA8u},
        {0x08CA8218u, 0x089F2C30u},
        {0x08CA8228u, 0x089F2CB8u},
        {0x08CA8238u, 0x089F2D40u},
        {0x08CA8248u, 0x089F2558u},
    };
    for (const auto &pair : kPairs) {
        G[4] = object;
        G[5] = pair[0];
        G[6] = pair[1];
        call_here(rt, ctx, 0x08B87108u);
    }
    G[18] = word(rt, frame.at(0x18u));
    G[16] = word(rt, frame.at(0x10u));
    G[17] = word(rt, frame.at(0x14u));
}
// Method at +0x108 of the record in a0 (with a stack buffer), a compare-and-cleanup chain, then a table of nine calls.
void func_08A1BCC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x14u), G[17]);

    const std::uint32_t object = G[4];
    const std::uint32_t out = frame.at(4u);
    G[5] = 0x08CAA104u;
    G[6] = frame.at(1u);
    G[2] = word(rt, object);
    G[4] = out;
    const std::uint32_t method = word(rt, G[2] + 0x108u);
    call_here(rt, ctx, 0x08B85EB8u);
    G[5] = out;
    G[4] = object;
    call_here(rt, ctx, method);

    G[2] = 0x08D74FD0u;
    G[3] = word(rt, frame.at(4u));
    G[5] = 0xFFFFFFFFu;
    const std::uint32_t item = G[3] - 0xCu;
    G[4] = G[3] - 4u;
    if (item != G[2]) {
        call_here(rt, ctx, 0x08B60804u);
        G[4] = item;
        G[5] = frame.at(0u);
        if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    call_here(rt, ctx, 0x08A76A94u);
    const std::uint32_t result = G[2];
    G[4] = result;
    if (result != 0u) call_here(rt, ctx, 0x08A5BA08u);
    G[2] = word(rt, object + 0x38u);
    G[4] = G[2];
    if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u);
    put(rt, object + 0x38u, result);

    G[4] = object;
    G[5] = 0x08CF6F14u;
    G[6] = 0x08A1C020u;
    call_here(rt, ctx, 0x08B8850Cu);
    static constexpr std::uint32_t kPairs[][2] = {
        {0x08CAA134u, 0x08A1B720u},
        {0x08CAA144u, 0x08A1B7B4u},
        {0x08CAA154u, 0x08A1B848u},
        {0x08CAA160u, 0x08A1B8DCu},
        {0x08CAA16Cu, 0x08A1B970u},
        {0x08CAA178u, 0x08A1BA04u},
        {0x08CAA184u, 0x08A1BA98u},
        {0x08CAA194u, 0x08A1BC30u},
    };
    for (const auto &pair : kPairs) {
        G[4] = object;
        G[5] = pair[0];
        G[6] = pair[1];
        call_here(rt, ctx, 0x08B87108u);
    }
    G[18] = word(rt, frame.at(0x18u));
    G[16] = word(rt, frame.at(0x10u));
    G[17] = word(rt, frame.at(0x14u));
}
// Method at +0x108 of the record in a0 (with a stack buffer), a compare-and-cleanup chain, then a table of nine calls.
void func_08A823E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x14u), G[17]);

    const std::uint32_t object = G[4];
    const std::uint32_t out = frame.at(4u);
    G[5] = 0x08CB1628u;
    G[6] = frame.at(1u);
    G[2] = word(rt, object);
    G[4] = out;
    const std::uint32_t method = word(rt, G[2] + 0x108u);
    call_here(rt, ctx, 0x08B85EB8u);
    G[5] = out;
    G[4] = object;
    call_here(rt, ctx, method);

    G[2] = 0x08D74FD0u;
    G[3] = word(rt, frame.at(4u));
    G[5] = 0xFFFFFFFFu;
    const std::uint32_t item = G[3] - 0xCu;
    G[4] = G[3] - 4u;
    if (item != G[2]) {
        call_here(rt, ctx, 0x08B60804u);
        G[4] = item;
        G[5] = frame.at(0u);
        if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    call_here(rt, ctx, 0x08A76A94u);
    const std::uint32_t result = G[2];
    G[4] = result;
    if (result != 0u) call_here(rt, ctx, 0x08A5BA08u);
    G[2] = word(rt, object + 0x38u);
    G[4] = G[2];
    if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u);
    put(rt, object + 0x38u, result);

    G[4] = object;
    G[5] = 0x08CF6F14u;
    G[6] = 0x08A81508u;
    call_here(rt, ctx, 0x08B8850Cu);
    G[4] = object;
    G[5] = 0x08CF6F24u;
    G[6] = 0x08A81548u;
    call_here(rt, ctx, 0x08B8A004u);
    static constexpr std::uint32_t kPairs[][2] = {
        {0x08CB162Cu, 0x08A81838u},
        {0x08CB1634u, 0x08A81F34u},
        {0x08CB163Cu, 0x08A815B8u},
        {0x08CB1644u, 0x08A82014u},
        {0x08CB164Cu, 0x08A82170u},
        {0x08CB1654u, 0x08A81E4Cu},
    };
    for (const auto &pair : kPairs) {
        G[4] = object;
        G[5] = pair[0];
        G[6] = pair[1];
        call_here(rt, ctx, 0x08B87108u);
    }
    G[4] = object;
    G[5] = 0x08CB165Cu;
    G[6] = 0x08A8163Cu;
    G[7] = 0u;
    call_here(rt, ctx, 0x08B8D51Cu);
    G[18] = word(rt, frame.at(0x18u));
    G[16] = word(rt, frame.at(0x10u));
    G[17] = word(rt, frame.at(0x14u));
}
// Only when a2 == 3: record and helper calls on a3, a stack-buffer call chain, then cleanup. Otherwise v0 = 3.
void func_08A71370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x30u), G[31]);
    put(rt, frame.at(0x2Cu), G[23]);
    put(rt, frame.at(0x28u), G[22]);
    put(rt, frame.at(0x24u), G[21]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x10u), G[16]);

    G[2] = 3u;
    const std::uint32_t subject = G[4];
    const std::uint32_t value = G[5];
    const std::uint32_t list = G[7];
    if (G[6] == G[2]) {
        const std::uint32_t slot8 = frame.at(8u);
        G[4] = slot8;
        G[5] = list;
        call_here(rt, ctx, 0x08A76ABCu);
        const std::uint32_t entry = word(rt, list + 4u);
        if (entry == 0u) { G[4] = 0x08CB098Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[3] = word(rt, entry);
        G[2] = word(rt, G[3] + 0x3Cu);
        G[4] = entry;
        call_here(rt, ctx, G[2]);
        const std::uint32_t first = G[2];
        const std::uint32_t entry2 = word(rt, list + 8u);
        if (entry2 == 0u) { G[4] = 0x08CB098Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[3] = word(rt, entry2);
        G[2] = word(rt, G[3] + 0x3Cu);
        G[4] = entry2;
        call_here(rt, ctx, G[2]);
        const std::uint32_t result = G[2];
        G[5] = 0u;
        if (result != 0u) {
            G[4] = result;
            const std::uint32_t buf = frame.at(4u);
            call_here(rt, ctx, 0x08B6461Cu);
            const std::uint32_t r19 = G[2];
            G[5] = value;
            G[4] = buf;
            call_here(rt, ctx, 0x08A71E70u);
            std::uint32_t handle = word(rt, frame.at(4u));
            if (handle == 0u) { G[4] = 0x08CB09F4u; call_here(rt, ctx, 0x08A5BB7Cu); }
            G[3] = word(rt, handle);
            G[6] = result;
            G[4] = handle;
            G[2] = word(rt, G[3] + 0x110u);
            G[5] = r19;
            call_here(rt, ctx, G[2]);
            handle = G[2];
            G[4] = buf;
            call_here(rt, ctx, 0x08A5B9ECu);
            const std::uint32_t node = word(rt, frame.at(8u));
            if (node == 0u) { G[4] = 0x08CB098Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
            G[2] = word(rt, node);
            G[5] = first;
            G[4] = node;
            G[3] = word(rt, G[2] + 0xE0u);
            G[6] = r19;
            G[7] = handle;
            call_here(rt, ctx, G[3]);
            G[5] = handle;
            if (r19 != 0u) { G[4] = r19; call_here(rt, ctx, 0x08B61FC0u); G[5] = handle; }
        }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A85B1Cu);
        G[5] = word(rt, frame.at(0u));
        if (subject != frame.at(0u)) { G[4] = subject; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot8;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    G[20] = word(rt, frame.at(0x20u));
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[23] = word(rt, frame.at(0x2Cu));
    G[22] = word(rt, frame.at(0x28u));
    G[21] = word(rt, frame.at(0x24u));
    G[19] = word(rt, frame.at(0x1Cu));
    G[16] = word(rt, frame.at(0x10u));
}
// Only when a2 == 3: record and helper calls on a3, a stack-buffer call chain, then cleanup. Otherwise v0 = 3.
void func_08A71F70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x30u), G[31]);
    put(rt, frame.at(0x2Cu), G[23]);
    put(rt, frame.at(0x28u), G[22]);
    put(rt, frame.at(0x24u), G[21]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x10u), G[16]);

    G[2] = 3u;
    const std::uint32_t subject = G[4];
    const std::uint32_t value = G[5];
    const std::uint32_t list = G[7];
    if (G[6] == G[2]) {
        const std::uint32_t slot8 = frame.at(8u);
        G[4] = slot8;
        G[5] = list;
        call_here(rt, ctx, 0x08A76ABCu);
        const std::uint32_t entry = word(rt, list + 4u);
        if (entry == 0u) { G[4] = 0x08CB0A60u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[3] = word(rt, entry);
        G[2] = word(rt, G[3] + 0x3Cu);
        G[4] = entry;
        call_here(rt, ctx, G[2]);
        const std::uint32_t first = G[2];
        const std::uint32_t entry2 = word(rt, list + 8u);
        if (entry2 == 0u) { G[4] = 0x08CB0A60u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[3] = word(rt, entry2);
        G[2] = word(rt, G[3] + 0x3Cu);
        G[4] = entry2;
        call_here(rt, ctx, G[2]);
        const std::uint32_t result = G[2];
        G[5] = 0u;
        if (result != 0u) {
            G[4] = result;
            const std::uint32_t buf = frame.at(4u);
            call_here(rt, ctx, 0x08B6461Cu);
            const std::uint32_t r19 = G[2];
            G[5] = value;
            G[4] = buf;
            call_here(rt, ctx, 0x08A71E70u);
            std::uint32_t handle = word(rt, frame.at(4u));
            if (handle == 0u) { G[4] = 0x08CB0A94u; call_here(rt, ctx, 0x08A5BB7Cu); }
            G[3] = word(rt, handle);
            G[6] = result;
            G[4] = handle;
            G[2] = word(rt, G[3] + 0x110u);
            G[5] = r19;
            call_here(rt, ctx, G[2]);
            handle = G[2];
            G[4] = buf;
            call_here(rt, ctx, 0x08A5B9ECu);
            const std::uint32_t node = word(rt, frame.at(8u));
            if (node == 0u) { G[4] = 0x08CB0A60u; call_here(rt, ctx, 0x08A5BB7Cu); }
            G[2] = word(rt, node);
            G[5] = first;
            G[4] = node;
            G[3] = word(rt, G[2] + 0xE0u);
            G[6] = r19;
            G[7] = handle;
            call_here(rt, ctx, G[3]);
            G[5] = handle;
            if (r19 != 0u) { G[4] = r19; call_here(rt, ctx, 0x08B61FC0u); G[5] = handle; }
        }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A85B1Cu);
        G[5] = word(rt, frame.at(0u));
        if (subject != frame.at(0u)) { G[4] = subject; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot8;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    G[20] = word(rt, frame.at(0x20u));
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[23] = word(rt, frame.at(0x2Cu));
    G[22] = word(rt, frame.at(0x28u));
    G[21] = word(rt, frame.at(0x24u));
    G[19] = word(rt, frame.at(0x1Cu));
    G[16] = word(rt, frame.at(0x10u));
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_311
} // namespace gt::game

#define HOT311(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_311::name, gt::ReturnKind::kind)
HOT311(0x08A4B318u, func_08A4B318, Word);
HOT311(0x08A4B4A8u, func_08A4B4A8, Word);
HOT311(0x0881DF14u, func_0881DF14, Word);
HOT311(0x08A6DF48u, func_08A6DF48, Word);
// HOT311(0x08832E2Cu, func_08832E2C, Word);  // no comparable synthetic case yet
HOT311(0x08865A04u, func_08865A04, Word);
// HOT311(0x08A4037Cu, func_08A4037C, Word);  // no comparable synthetic case yet
// HOT311(0x08844EF0u, func_08844EF0, Word);  // no comparable synthetic case yet
HOT311(0x089F4360u, func_089F4360, Word);
HOT311(0x08A1BCC4u, func_08A1BCC4, Word);
HOT311(0x08A823E4u, func_08A823E4, Word);
HOT311(0x08A71370u, func_08A71370, Word);
HOT311(0x08A71F70u, func_08A71F70, Word);
