// Hot batch 299: seventy-seven and seventy-eight-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (script bridges, a millisecond setter, list erasure and a deferred call queue).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_299 {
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

// A `jal` with a0.. loaded from `arguments` first; v0 / v1 / f0 as the callee left them.
std::uint32_t call_args(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target,
                        std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Runs only when a2 >= 4. Gets a node from 0x08817FCC (out pointer at sp+0), then calls methods on the objects at
// a3+0, +4, +8 (vtable +0x44; the +8 one only when non-null) and +0xC (vtable +0x3C), with each null an assert, and
// passes the results to 0x08818264 with the a2-based values and the 0x08817A54 result.
void func_0881829C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a1 = ctx.gpr[5];
    const std::uint32_t count = ctx.gpr[6];
    const std::uint32_t parts = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x28u), ctx.gpr[31]);
    put(rt, frame.at(0x24u), ctx.gpr[21]);
    put(rt, frame.at(0x20u), ctx.gpr[20]);
    put(rt, frame.at(0x1Cu), ctx.gpr[19]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    if (static_cast<std::int32_t>(count) < 4) return;
    auto check = [&](std::uint32_t object, std::uint32_t text) {
        if (object == 0u) call_args(rt, ctx, 0x08A5BB7Cu, {text});
    };
    // `lw v1, 0(object); lw v0, offset(v1); jalr v0`
    auto method = [&](std::uint32_t object, std::uint32_t offset) {
        const std::uint32_t table = word(rt, object);
        const std::uint32_t target = word(rt, table + offset);
        ctx.gpr[3] = table;
        ctx.gpr[2] = target;
        return call_args(rt, ctx, target, {object});
    };
    call_args(rt, ctx, 0x08817FCCu, {frame.at(0u), a1, 0u, parts});
    const std::uint32_t node = word(rt, frame.at(0u));
    check(node, 0x08C98D6Cu);
    const std::uint32_t first = call_args(rt, ctx, 0x08817A54u, {node});
    call_args(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    const std::uint32_t object0 = word(rt, parts);
    check(object0, 0x08C98D34u);
    const std::uint32_t second = method(object0, 0x44u);
    const std::uint32_t object1 = word(rt, parts + 4u);
    check(object1, 0x08C98D34u);
    const std::uint32_t third = method(object1, 0x44u);
    const std::uint32_t object2 = word(rt, parts + 8u);
    std::uint32_t fourth = 0u;
    if (object2 != 0u) fourth = method(object2, 0x44u);
    const std::uint32_t object3 = word(rt, parts + 0xCu);
    check(object3, 0x08C98D34u);
    const std::uint32_t fifth = method(object3, 0x3Cu);
    call_args(rt, ctx, 0x08818264u, {first, word(rt, first), second, third, fourth, fifth});
}

// Runs only when a2 >= 2. Gets an object from the table at a3 (0x088248E4 writes its pointer to sp+8; a null is an
// assert), calls its vtable +0x3C, and when the result is not -1 links a 0x0885C2C0 entry into the object at a0 and
// 0x088547C4 with 0x08854678 and 0x0885C978; then 0x08A97A6C with (index + 1 != 0) and 0x08A5BAD8 / 0x08A5B9EC.
void func_08827758(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x24u), G[21]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x28u), G[31]);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    G[6] = static_cast<std::int32_t>(G[6]) < 2 ? 1u : 0u;
    const std::uint32_t handle = G[4];
    const std::uint32_t table = G[7];
    if (G[6] == 0u) {
        const std::uint32_t out = frame.at(8u);
        G[4] = out;
        call_here(rt, ctx, 0x088248E4u);
        std::uint32_t object = word(rt, frame.at(8u));
        if (object == 0u) { G[4] = 0x08C99B4Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[4] = out;
        const std::uint32_t key = word(rt, object + 0x14u);
        call_here(rt, ctx, 0x08A5B9ECu);
        object = word(rt, table);
        if (object == 0u) { G[4] = 0x08C99B24u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[3] = word(rt, object);
        G[2] = word(rt, G[3] + 0x3Cu);
        G[4] = object;
        call_here(rt, ctx, G[2]);
        G[5] = G[2];
        G[4] = key;
        call_here(rt, ctx, 0x0885C2C0u);
        const std::uint32_t index = G[2];
        G[2] = 0xFFFFFFFFu;
        const std::uint32_t slot = frame.at(4u);
        if (index != G[2]) {
            G[5] = table + 4u;
            G[4] = slot;
            call_here(rt, ctx, 0x088547C4u);
            object = word(rt, frame.at(4u));
            if (object == 0u) { G[4] = 0x08C9A184u; call_here(rt, ctx, 0x08A5BB7Cu); }
            G[4] = object;
            call_here(rt, ctx, 0x08854678u);
            const std::uint32_t found = G[2];
            G[4] = slot;
            call_here(rt, ctx, 0x08A5B9ECu);
            G[4] = key;
            G[5] = index;
            G[6] = found;
            call_here(rt, ctx, 0x0885C978u);
        }
        G[5] = index + 1u;
        G[5] = G[5] != 0u ? 1u : 0u;
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A97A6Cu);
        G[5] = word(rt, frame.at(0u));
        if (handle != frame.at(0u)) {
            G[4] = handle;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    G[21] = word(rt, frame.at(0x24u));
    G[18] = word(rt, frame.at(0x18u));
    G[20] = word(rt, frame.at(0x20u));
    G[19] = word(rt, frame.at(0x1Cu));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}
void func_088331F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x10u), G[16]); G[18] = G[4]; G[17] = G[5]; put_float(rt, frame.at(0x20u), F[20]); if (static_cast<std::int32_t>(G[6]) > 0) { G[16] = word(rt, G[7]); if (G[16] == 0u) { G[4] = 0x08C9A2B4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x54u); G[18] = frame.at(8u); call_here(rt, ctx, G[2]); G[5] = G[17]; G[4] = G[18]; F[20] = F[0]; call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) { G[4] = 0x08C9A2F8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EDF8u); G[1] = 0x447A0000u; F[0] = 1000.0f; F[0] = F[20] * F[0]; F[1] = std::bit_cast<float>(static_cast<std::uint32_t>(trunc_w_s(F[0]))); put_float(rt, G[2] + 0x648u, F[1]); } else { G[17] = frame.at(4u); G[4] = G[17]; call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08C9A2F8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EDECu); F[0] = float_at(rt, G[2] + 0x648u); G[1] = 0x447A0000u; F[12] = 1000.0f; G[4] = frame.at(0u); F[1] = static_cast<float>(std::bit_cast<std::int32_t>(F[0])); F[12] = F[1] / F[12]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(0u)); if (G[18] != frame.at(0u)) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } F[20] = float_at(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } } }

// Runs the loop of the 0x08C2BA70 / 0x08B5F100 / 0x08B5F444 pair over the list at a0 from a1 up to a2 (the end
// pointer): each step takes a node, calls 0x08B60804 and 0x08B8542C (when the node is not the guard 0x08D74FD0 and
// the count is not positive), 0x08A69D68 and 0x08A5BC54, then decrements the count at +0x14. When a0's tail
// (+0xC) is a1 and a2 is a0+4, it finishes with 0x08C2BA70 instead.
void func_08C2BD64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x30u), G[30]); put(rt, frame.at(0x2Cu), G[23]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[22] = G[6]; G[20] = G[4]; G[2] = word(rt, G[4] + 0xCu); G[19] = G[5]; bool all = false; if (G[2] == G[5]) { G[23] = G[4] + 4u; all = G[6] == G[23]; } if (all) { G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08C2BA70u); put(rt, G[20] + 0x10u, G[23]); put(rt, G[20] + 0x14u, 0u); put(rt, G[20] + 0xCu, G[23]); put(rt, G[20] + 8u, 0u); } else { G[2] = 0x08D70000u; if (G[22] != G[5]) { G[30] = 0x08D74FD0u; G[21] = G[5]; G[23] = G[20] + 4u; do { G[4] = G[19]; call_here(rt, ctx, 0x08B5F100u); G[4] = G[21]; G[5] = G[23]; G[19] = G[2]; call_here(rt, ctx, 0x08B5F444u); G[16] = G[2]; G[2] = word(rt, G[2] + 0x1Cu); G[5] = 0xFFFFFFFFu; G[21] = G[19]; G[17] = G[2] - 0xCu; G[4] = G[2] - 4u; G[18] = G[16] + 0x10u; if (G[17] != G[30]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[18]; call_here(rt, ctx, 0x08A69D68u); G[4] = G[16]; G[5] = 0x24u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[2] = word(rt, G[20] + 0x14u); G[2] -= 1u; put(rt, G[20] + 0x14u, G[2]); } while (G[22] != G[19]); } } G[22] = word(rt, frame.at(0x28u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[30] = word(rt, frame.at(0x30u)); G[23] = word(rt, frame.at(0x2Cu)); G[21] = word(rt, frame.at(0x24u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }

// Entry list step (see the function body). Runs when *a0 is set: calls 0x08B34888 on *a0+0x6C and 0x08BD5D54 for
// the node, and if the node is not the list sentinel (*a0 + 0x98): when its byte 0x14 is set, allocates a 0x14-byte
// entry (vtable 0x08CC55F8), links it at node+0x18 and bumps the count at +0x20; otherwise calls the handler from
// the a2 pair (direct for an even index, through the receiver's table for an odd one). Ends with 0x08BBCFA0(a0).
// Returns 1 when a handler was called or an entry was linked, else 0.
void func_08BD5F20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x14u), G[21]);
    put(rt, frame.at(0x10u), G[20]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x18u), G[31]);

    const std::uint32_t slot = G[4];
    const std::uint32_t arg_a1 = G[5];
    const std::uint32_t receiver = G[7];
    const std::uint32_t tag = word(rt, G[6]);
    const std::uint32_t index = word(rt, G[6] + 4u);
    std::uint32_t handled = 0u;

    const std::uint32_t head = word(rt, slot);
    if (head != 0u) {
        G[4] = head + 0x6Cu;
        call_here(rt, ctx, 0x08B34888u);
        G[4] = word(rt, slot);
        G[5] = arg_a1;
        call_here(rt, ctx, 0x08BD5D54u);
        const std::uint32_t node = G[2];
        if (node != word(rt, slot) + 0x98u) {
            if (load8(node + 0x14u) != 0u) {
                G[4] = 0x14u;
                call_here(rt, ctx, 0x08B62344u);
                const std::uint32_t block = G[2];
                put(rt, block, 0x08CC55F8u);
                const std::uint32_t list = node + 0x18u;
                put(rt, block + 8u, receiver);
                put(rt, block + 0x10u, index);
                put(rt, block + 0xCu, tag);
                put(rt, block + 4u, 0u);
                const std::uint32_t previous = word(rt, list + 4u);
                put(rt, list + 4u, block);
                if (previous != 0u) put(rt, previous + 4u, block);
                else put(rt, node + 0x18u, block);
                handled = 1u;
                put(rt, list + 8u, word(rt, list + 8u) + 1u);
            } else {
                const std::uint32_t shifted = sra(index, 1);
                const std::uint32_t receiver_slot = receiver + shifted;
                std::uint32_t target = tag;
                if ((index & 1u) != 0u) target = word(rt, word(rt, receiver_slot) + tag);
                G[3] = shifted;
                G[4] = receiver_slot;
                G[2] = target;
                handled = 1u;
                call_here(rt, ctx, target);
            }
        }
        G[4] = slot;
        call_here(rt, ctx, 0x08BBCFA0u);
    }
    G[2] = handled;
    G[21] = word(rt, frame.at(0x14u));
    G[20] = word(rt, frame.at(0x10u));
    G[19] = word(rt, frame.at(0xCu));
    G[18] = word(rt, frame.at(0x8u));
    G[17] = word(rt, frame.at(0x4u));
    G[16] = word(rt, frame.at(0x0u));
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_299
} // namespace gt::game

#define HOT299(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_299::name, gt::ReturnKind::kind)
HOT299(0x0881829Cu, func_0881829C, Word);
HOT299(0x08827758u, func_08827758, Word);
// HOT299(0x088331F4u, func_088331F4, Word);  // no comparable synthetic case yet
HOT299(0x08C2BD64u, func_08C2BD64, Word);
HOT299(0x08BD5F20u, func_08BD5F20, Word);
