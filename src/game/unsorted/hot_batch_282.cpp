// Hot batch 282: seventy-two-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (a shared-count release loop, table destructors, a slot scan and stream defaults).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <utility>

namespace gt::game {
namespace hot_batch_282 {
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

void func_08AC0F08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { int tail = 0; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x18u), G[31]); G[21] = G[4]; G[4] = 0u; G[20] = G[9] & 0xFFu; G[19] = G[7]; G[18] = G[8]; G[16] = G[6]; call_here(rt, ctx, 0x08B0EA48u); G[17] = G[2]; G[6] = G[2] + 0xF8u; G[5] = G[16]; G[4] = G[2]; if (G[2] != 0u) { store8(G[6] + 0x30u, 0u); G[2] = word(rt, G[19]); G[3] = word(rt, G[19] + 4u); store8(G[6] + 0x14u, G[20]); put(rt, G[6] + 0x28u, G[2]); G[2] = 1u; put(rt, G[6] + 0x2Cu, G[3]); store8(G[17] + 0x68u, G[2]); put(rt, G[17] + 0x7Cu, 0u); G[7] = word(rt, G[18] + 0xCu); G[2] = word(rt, G[18]); G[3] = word(rt, G[18] + 4u); G[6] = word(rt, G[18] + 8u); put(rt, G[17] + 0x6Cu, G[2]); put(rt, G[17] + 0x70u, G[3]); put(rt, G[17] + 0x74u, G[6]); put(rt, G[17] + 0x78u, G[7]); call_here(rt, ctx, 0x08B0DE84u); G[4] = G[21]; G[5] = G[17]; tail = 1; } else { G[25] = word(rt, G[18] + 8u); G[5] = 0u; G[2] = G[18] + 8u; if (G[25] != 0u) { G[4] = word(rt, G[2] + 4u); tail = 2; } } G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } if (tail == 1) jump(ctx, 0x08B0E560u); else if (tail == 2) jump(ctx, G[25]); } }
// Object in a0: counter at +0x6C, flag byte at +0x5A, entry at +0x10 whose +0x10 is a slot list. Returns 0 or 1 in v0.
void func_08AE3708(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x8u), G[31]);
    put(rt, frame.at(0x4u), G[17]);

    const std::uint32_t self = G[4];
    G[16] = self;
    const std::uint32_t counter = word(rt, self + 0x6Cu);
    std::uint32_t result = 1u;

    if (static_cast<std::int32_t>(counter) < 0) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            G[4] = word(rt, 0x08CDFB40u);
            G[5] = 0x08C9145Cu;
            G[6] = 0x275u;
            G[7] = 0x08C91508u;
            call_here(rt, ctx, 0x08AD83B8u);
        }
    } else if (sext(load8(self + 0x5Au), 8) != 0u) {
        put(rt, self + 0x6Cu, counter - 1u);
    } else {
        const std::uint32_t entry = word(rt, self + 0x10u);
        const std::uint32_t slots = word(rt, entry + 0x10u);
        G[17] = slots;
        const std::uint32_t index = sext(load16(slots + 0xEAu), 16);
        G[4] = index;
        G[5] = counter + self;
        bool slot = true;
        std::uint32_t cursor = counter;
        if (static_cast<std::int32_t>(index) >= 0) {
            call_here(rt, ctx, 0x08AE1D20u);
            const std::uint32_t limit = word(rt, slots + 0xECu);
            slot = static_cast<std::int32_t>(limit) < static_cast<std::int32_t>(G[2]);
            if (slot) {
                ctx.fpr[2] = float_at(rt, slots + 0xF0u);
                ctx.fpr[0] = float_at(rt, 0x08CB6124u);
                ctx.fpr[2] = ctx.fpr[2] * ctx.fpr[0];
                const std::uint32_t share = static_cast<std::uint32_t>(trunc_w_s(ctx.fpr[2]));
                ctx.fpr[1] = std::bit_cast<float>(share);
                put(rt, self + 0x4Cu, word(rt, self + 0x4Cu) - share);
                put(rt, entry + 0xCu, word(rt, entry + 0xCu) | 0x100u);
                cursor = word(rt, self + 0x6Cu);
                G[5] = cursor + self;
            }
        }
        if (slot) {
            const std::uint32_t cell = cursor + self;
            const std::uint8_t byte = load8(cell + 0x70u);
            const std::uint32_t tag = sext(byte, 8);
            bool take = static_cast<std::int32_t>(tag) < 0;
            if (!take) {
                store8(cell + 0x70u, static_cast<std::uint32_t>(byte) - 1u);
                take = static_cast<std::int32_t>(tag) > 0;
            }
            if (take) {
                put(rt, self + 0x48u, word(rt, (cursor << 2) + self + 0x74u));
            } else {
                put(rt, self + 0x6Cu, cursor - 1u);
            }
            result = 1u;
        } else {
            result = 0u;
        }
    }

    G[2] = result;
    G[4] = result;
    G[17] = word(rt, frame.at(0x4u));
    G[16] = word(rt, frame.at(0x0u));
}
void func_08B41834(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { bool tail = false; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x8u), G[31]); G[2] = G[8] < 0x18u ? 1u : 0u; G[17] = G[4]; G[16] = G[7]; if (G[2] == 0u) { G[3] = word(rt, G[7] + 0xCu); G[2] = G[8] - 0x18u; if (G[3] == G[2]) { G[4] = word(rt, G[5] + 0x10u); G[5] = 0x18u; call_here(rt, ctx, 0x08B47B54u); G[4] = G[17] + 0x454u; G[8] = word(rt, G[4] + 0x480u); G[5] = G[2]; G[9] = load16(G[16] + 8u); if (G[8] != 0u) { G[3] = G[4]; G[6] = G[4]; G[7] = 0u; bool found = false; do { G[2] = load8(G[3] + 0x400u); G[3] += 1u; if (G[2] != 0u) { G[2] = word(rt, G[6] + 0x200u); if (G[9] == G[2]) { G[2] = G[7] << 2; found = static_cast<std::int32_t>(G[7]) >= 0; break; } } G[7] += 1u; G[6] += 4u; } while (G[8] != G[7]); if (found) { G[2] += G[4]; G[2] = word(rt, G[2]); if (G[2] != 0u) { G[4] = word(rt, G[2]); if (G[4] != 0u) { G[2] = load8(G[4] + 0x15u); G[6] = word(rt, G[16] + 0x10u); if (G[2] == 0u) { G[7] = word(rt, G[16] + 0x14u); tail = true; } else { G[7] = word(rt, G[16] + 0x14u); G[3] = word(rt, G[4] + 0x1Cu); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[7]) ? 1u : 0u; if (G[2] != 0u) tail = true; else if (G[3] == G[7]) { G[2] = word(rt, G[4] + 0x18u); G[2] = G[2] < G[6] ? 1u : 0u; if (G[2] != 0u) tail = true; } } } } } } } } G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } if (tail) jump(ctx, 0x08B3E670u); } }
// Creates the object at self+8 when absent (0x44 bytes, vtable 0x08CDBAB8, fields zeroed), then writes bytes 0x2E and
// 0x2C at +0x11/+0x12, the 4 bytes at 0x08C95FF4 at +0x30/+0x34, the pointer 0x08C95DF8 at +0x08/+0x14/+0x1C/+0x24 and
// zeroes the rest; copies the 11 bytes of the table at 0x08CE0E18 to +0x38. v0 = table + 10.
void func_08B60910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[31]);
    const std::uint32_t self = G[4];
    G[16] = self;
    std::uint32_t object = word(rt, self + 8u);
    if (object == 0u) {
        G[4] = 0x44u;
        call_here(rt, ctx, 0x08B62344u);
        object = G[2];
        store8(object + 0x11u, 0u);
        store8(object + 0x12u, 0u);
        put(rt, object + 0x30u, 0u);
        put(rt, object + 0x34u, 0u);
        put(rt, object, 0x08CDBAB8u);
        put(rt, object + 0x4u, 0u);
        put(rt, object + 0x8u, 0u);
        put(rt, object + 0xCu, 0u);
        store8(object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
        put(rt, object + 0x18u, 0u);
        put(rt, object + 0x1Cu, 0u);
        put(rt, object + 0x20u, 0u);
        put(rt, object + 0x24u, 0u);
        put(rt, object + 0x28u, 0u);
        put(rt, object + 0x2Cu, 0u);
        store8(object + 0x43u, 0u);
        put(rt, self + 8u, object);
    }
    store8(object + 0x11u, 0x2Eu);
    const std::uint32_t text = load8(0x08C95FF4u) | (load8(0x08C95FF5u) << 8) | (load8(0x08C95FF6u) << 16) | (load8(0x08C95FF7u) << 24);
    const std::uint32_t addr_08C95DF8 = 0x08C95DF8u;
    store8(object + 0x12u, 0x2Cu);
    put(rt, object + 0x30u, text);
    put(rt, object + 0x24u, addr_08C95DF8);
    put(rt, object + 0x34u, text);
    put(rt, object + 0x8u, addr_08C95DF8);
    put(rt, object + 0xCu, 0u);
    put(rt, object + 0x14u, addr_08C95DF8);
    put(rt, object + 0x18u, 0u);
    put(rt, object + 0x1Cu, addr_08C95DF8);
    put(rt, object + 0x20u, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);

    const std::uint32_t table = word(rt, 0x08CE0E18u);
    std::uint32_t i = 0u;
    do {
        const std::uint8_t value = load8(table + i);
        store8(object + 0x38u + i, value);
        i += 1u;
    } while (i != 0xBu);
    G[2] = table + i - 1u;
    G[16] = word(rt, frame.at(0x0u));
}
// Same as the function above with vtable 0x08CDBAC8 for the new object (0x44 bytes, fields zeroed); copies 11 table
// bytes to +0x38. v0 = table + 10.
void func_08B60C98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[31]);
    const std::uint32_t self = G[4];
    G[16] = self;
    std::uint32_t object = word(rt, self + 8u);
    if (object == 0u) {
        G[4] = 0x44u;
        call_here(rt, ctx, 0x08B62344u);
        object = G[2];
        store8(object + 0x11u, 0u);
        store8(object + 0x12u, 0u);
        put(rt, object + 0x30u, 0u);
        put(rt, object + 0x34u, 0u);
        put(rt, object, 0x08CDBAC8u);
        put(rt, object + 0x4u, 0u);
        put(rt, object + 0x8u, 0u);
        put(rt, object + 0xCu, 0u);
        store8(object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
        put(rt, object + 0x18u, 0u);
        put(rt, object + 0x1Cu, 0u);
        put(rt, object + 0x20u, 0u);
        put(rt, object + 0x24u, 0u);
        put(rt, object + 0x28u, 0u);
        put(rt, object + 0x2Cu, 0u);
        store8(object + 0x43u, 0u);
        put(rt, self + 8u, object);
    }
    store8(object + 0x11u, 0x2Eu);
    const std::uint32_t text = load8(0x08C95FF4u) | (load8(0x08C95FF5u) << 8) | (load8(0x08C95FF6u) << 16) | (load8(0x08C95FF7u) << 24);
    const std::uint32_t addr_08C95DF8 = 0x08C95DF8u;
    store8(object + 0x12u, 0x2Cu);
    put(rt, object + 0x30u, text);
    put(rt, object + 0x24u, addr_08C95DF8);
    put(rt, object + 0x34u, text);
    put(rt, object + 0x8u, addr_08C95DF8);
    put(rt, object + 0xCu, 0u);
    put(rt, object + 0x14u, addr_08C95DF8);
    put(rt, object + 0x18u, 0u);
    put(rt, object + 0x1Cu, addr_08C95DF8);
    put(rt, object + 0x20u, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);

    const std::uint32_t table = word(rt, 0x08CE0E18u);
    std::uint32_t i = 0u;
    do {
        const std::uint8_t value = load8(table + i);
        store8(object + 0x38u + i, value);
        i += 1u;
    } while (i != 0xBu);
    G[2] = table + i - 1u;
    G[16] = word(rt, frame.at(0x0u));
}
// Walks the entries from a0 up to a1 (0x10 bytes each). For the object pointers at +0xC and then +4: drops the count at
// object+4 and, when it was 1, calls vtable slot 8 on it, then drops the count at object+8 and calls slot 0xC when it
// was 1. v0 is left as the last write (1, or the last callee's result) and restored registers as the asm does.
void func_08B8F680(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); G[19] = G[5]; G[17] = G[4]; if (G[5] != G[4]) { G[18] = 1u; do { G[16] = word(rt, G[17] + 0xCu); G[3] = G[16] + 4u; if (G[16] != 0u) { G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[18]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[18]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } G[16] = word(rt, G[17] + 0x4u); G[3] = G[16] + 4u; if (G[16] != 0u) { G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[18]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[18]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } G[17] += 0x10u; } while (G[17] != G[19]); } G[19] = word(rt, frame.at(0xCu)); G[17] = word(rt, frame.at(0x4u)); G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); }  } }
void func_08BDD140(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[2] = 0x08CC5EE0u; G[21] = G[4] + 0x148u; G[18] = G[4]; put(rt, G[4], G[2]); if (G[21] != 0u && G[21] != G[4] + 0x1CCu) { G[16] = G[18] + 0x1CCu; G[17] = G[18] + 0x1A0u; G[19] = 3u; do { G[2] = word(rt, G[17]); G[16] -= 0x2Cu; G[19] -= 1u; G[3] = word(rt, G[2]); G[4] = G[16]; G[17] -= 0x2Cu; call_here(rt, ctx, G[3]); } while (G[19] != 0u); } G[20] = G[18] + 0xC4u; G[2] = G[18] + 0x40u; if (G[20] != 0u && G[20] != G[21]) { G[16] = G[21]; G[17] = G[18] + 0x11Cu; G[19] = 3u; do { G[2] = word(rt, G[17]); G[16] -= 0x2Cu; G[19] -= 1u; G[3] = word(rt, G[2]); G[4] = G[16]; G[17] -= 0x2Cu; call_here(rt, ctx, G[3]); } while (G[19] != 0u); } G[2] = G[18] + 0x40u; if (G[2] != 0u && G[2] != G[20]) { G[16] = G[20]; G[17] = G[18] + 0x98u; G[19] = 3u; do { G[2] = word(rt, G[17]); G[16] -= 0x2Cu; G[19] -= 1u; G[3] = word(rt, G[2]); G[4] = G[16]; G[17] -= 0x2Cu; call_here(rt, ctx, G[3]); } while (G[19] != 0u); } G[4] = G[18]; call_here(rt, ctx, 0x08925F98u); G[4] = G[18]; G[21] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x8u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } jump(ctx, 0x08B64654u); } }
// Four floats of the vector at a1 (+0xC, +0, +4, +8) fill a 0x20-byte object (vtable 0x08CCDDB0) and a 0x18-byte one
// (vtable 0x08CB6ED0), which are linked through the frame words; calls in the asm's order. Returns a0 in v0.
void func_08BE9708(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x20u), G[31]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put_float(rt, frame.at(0x3Cu), ctx.fpr[23]);
    put_float(rt, frame.at(0x38u), ctx.fpr[22]);
    put_float(rt, frame.at(0x34u), ctx.fpr[21]);
    put_float(rt, frame.at(0x30u), ctx.fpr[20]);

    const std::uint32_t vector = G[5];
    const std::uint32_t owner = G[4];
    const std::uint32_t words = frame.at(0x4u);
    const std::uint32_t slot = frame.at(0xCu);
    G[19] = owner;
    G[18] = words;
    G[17] = slot;

    ctx.fpr[20] = float_at(rt, vector + 0xCu);
    ctx.fpr[21] = float_at(rt, vector);
    ctx.fpr[22] = float_at(rt, vector + 4u);
    ctx.fpr[23] = float_at(rt, vector + 8u);

    G[5] = 4u;
    G[4] = 0x20u;
    call_here(rt, ctx, 0x08A5BC20u);
    G[4] = G[2];
    G[16] = G[2];
    call_here(rt, ctx, 0x08A5B828u);
    const std::uint32_t first = G[16];
    put(rt, first, 0x08CCDDB0u);
    put_float(rt, first + 0x1Cu, ctx.fpr[20]);
    put_float(rt, first + 0x14u, ctx.fpr[22]);
    put_float(rt, first + 0x18u, ctx.fpr[23]);
    put_float(rt, first + 0x10u, ctx.fpr[21]);
    put(rt, frame.at(0u), first);
    G[4] = words;
    G[5] = frame.at(0u);
    call_here(rt, ctx, 0x08A5BAB8u);

    G[5] = 4u;
    G[4] = 0x18u;
    call_here(rt, ctx, 0x08A5BC20u);
    G[4] = G[2];
    G[16] = G[2];
    call_here(rt, ctx, 0x08A76ACCu);
    const std::uint32_t second = G[16];
    put(rt, second, 0x08CB6ED0u);
    G[4] = second + 0x14u;
    G[5] = words;
    call_here(rt, ctx, 0x08A9B764u);
    G[5] = frame.at(8u);
    put(rt, second + 0xCu, 0u);
    G[4] = slot;
    put(rt, frame.at(8u), second);
    call_here(rt, ctx, 0x08A76AB4u);
    G[4] = words;
    call_here(rt, ctx, 0x08A5B9ECu);
    G[4] = owner;
    G[5] = slot;
    call_here(rt, ctx, 0x08A76ABCu);
    G[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);

    G[2] = owner;
    ctx.fpr[23] = float_at(rt, frame.at(0x3Cu));
    ctx.fpr[22] = float_at(rt, frame.at(0x38u));
    ctx.fpr[21] = float_at(rt, frame.at(0x34u));
    ctx.fpr[20] = float_at(rt, frame.at(0x30u));
    G[19] = word(rt, frame.at(0x1Cu));
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_282
} // namespace gt::game

#define HOT282(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_282::name, gt::ReturnKind::kind)
// HOT282(0x08AC0F08u, func_08AC0F08, Word);  // no comparable synthetic case yet
HOT282(0x08AE3708u, func_08AE3708, Word);
HOT282(0x08B41834u, func_08B41834, Word);
HOT282(0x08B60910u, func_08B60910, Word);
HOT282(0x08B60C98u, func_08B60C98, Word);
HOT282(0x08B8F680u, func_08B8F680, Word);
// HOT282(0x08BDD140u, func_08BDD140, Word);  // no comparable synthetic case yet
HOT282(0x08BE9708u, func_08BE9708, Word);
