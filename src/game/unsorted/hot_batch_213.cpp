// Hot batch 213: forty-eight-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_213 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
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

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::initializer_list<std::uint32_t> arguments) {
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

using u32 = std::uint32_t;
using s32 = std::int32_t;
// Where a stream reader keeps its pieces in the 0x30-byte frame: the value the stream writes, the descriptor that carries
// the type tag, and the temporary string (pointer, then -1, then the value's address).
struct StreamSlots {
    u32 value;
    u32 descriptor;
    u32 text;
};
constexpr StreamSlots kWordSlots{4u, 8u, 0xCu};
constexpr StreamSlots kByteSlots{1u, 4u, 8u};
constexpr StreamSlots kWideSlots{4u, 0xCu, 0x10u};
constexpr u32 kEmptyRepresentation = 0x08D74FD0u;
// A `std::string` representation shared by every empty string: 0x08B60804 drops a reference at data - 4, 0x08B8542C frees
// the representation at zero or below.
void release_text(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 data) {
    const u32 representation = data - 0xCu;
    if (representation != kEmptyRepresentation) {
        const s32 remaining = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (remaining <= 0) call_set(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
    }
}
// Reads one value from the stream object a1 into `slots.value` of `frame`: its virtual +8 gets the descriptor (tag `tag`),
// then the temporary string is released and the descriptor reset to the plain-text tag 0x08CCD990.
void read_stream(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, const StreamSlots &slots, u32 tag,
                 bool vtable_in_a2 = true) {
    const u32 stream = ctx.gpr[5];
    const u32 descriptor = frame.at(slots.descriptor);
    const u32 vtable = word(rt, stream);
    put(rt, frame.at(slots.text), kEmptyRepresentation + 0xCu);
    put(rt, frame.at(slots.text + 4u), 0xFFFFFFFFu);
    put(rt, frame.at(slots.text + 8u), frame.at(slots.value));
    put(rt, descriptor, tag);
    ctx.gpr[2] = word(rt, vtable + 8u);
    if (vtable_in_a2) call_set(rt, ctx, ctx.gpr[2], {stream, descriptor, vtable});
    else call_set(rt, ctx, ctx.gpr[2], {stream, descriptor});
    const u32 data = word(rt, frame.at(slots.text));
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, descriptor, 0x08CCD990u);
    release_text(rt, ctx, frame, data);
}
// A boolean setter: reads a byte from the stream a1 and replaces bit `bit` of the word at self + offset by (byte != 0).
void set_flag_from_bool_stream(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, unsigned bit) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    read_stream(rt, ctx, frame, kByteSlots, 0x08CCD9C0u);
    const u32 flag = rt.memory().load8(frame.at(1u)) != 0u ? 1u : 0u;
    const u32 flags = word(rt, self + offset);
    ctx.gpr[2] = flag;
    ctx.gpr[3] = (flags & ~(1u << bit)) | (flag << bit);
    put(rt, self + offset, ctx.gpr[3]);
}
// One entry of the five-step registration chain of the 0x08B9BFC0 family: `factory()` makes an object, whose value (+8) comes
// from `value_source()` and whose table (+4) is `table`.
struct Registration {
    u32 factory;
    u32 value_source;
    u32 table;
};
void register_chain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const Registration (&chain)[5]) {
    GuestFrame frame(ctx, 0x10u);
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    // Only the pair (a0 == 1, a1 == 0xFFFF) registers; v0 holds the constant the original compared against.
    ctx.gpr[2] = 1u;
    if (a0 != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (a1 != 0xFFFFu) return;
    for (const Registration &entry : chain) {
        const u32 object = call_set(rt, ctx, entry.factory, {a0, a1});
        const u32 value = call_set(rt, ctx, entry.value_source, {a0, a1});
        put(rt, object + 8u, value);
        ctx.gpr[2] = entry.table;
        put(rt, object + 4u, entry.table);
    }
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Calls 0x08AB85F0 and 0x08AB856C on the frame's buffer and 0x088755B4 / 0x088757B0 on a0 and the results, then calls
// 0x08873260u when the last result is non-zero, and releases the string in the buffer (empty string 0x08D75298) with 0x08B60804 / 0x08B93554.
void func_08877724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088755B4u); G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[5] = 0x08CA0074u; G[4] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x088757B0u); G[4] = G[2]; G[6] = G[16]; G[5] = G[18]; if (G[2] != 0u) call_here(rt, ctx, 0x08873260u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088FBE8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static constexpr Registration kChain[5] = {{0x08B9BFC0u, 0x08B9BF48u, 0x08CA0D30u}, {0x08B9BED0u, 0x08B9BFC0u, 0x08CA0D3Cu}, {0x08BB9194u, 0x08B9BF48u, 0x08CA0D58u},
                                               {0x08BBD4A4u, 0x08B9BF48u, 0x08CA0D64u}, {0x08BBD42Cu, 0x08BBD4A4u, 0x08CA0D70u}};
    register_chain(rt, ctx, kChain);
}
// Reads a wide string from the stream a1 (tag 0x08CCDA08), then calls 0x08974698 with self and the string's address.
void func_08975F1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x40u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[19] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[3] = word(rt, G[5]); put(rt, frame.at(0x10u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x14u), G[2]); G[2] = 0x08CCDA08u; put(rt, frame.at(0xCu), G[2]); put(rt, frame.at(0x18u), G[19]); G[2] = word(rt, G[3] + 8u); G[5] = frame.at(0xCu); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x10u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[18]; G[5] = G[19]; call_here(rt, ctx, 0x08974698u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08ACBDF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x70u); G[16] = 0x08D70000u; G[17] = G[4]; G[4] = 0x08D69170u; G[19] = frame.at(0xCu); G[18] = G[5]; call_here(rt, ctx, 0x08B31990u); G[4] = 0x08D69170u; G[5] = 2u; bool ok = true; if (G[2] == 0u) { call_here(rt, ctx, 0x08B327ACu); ok = G[2] != 0u; G[2] = 0u; } if (ok) { G[4] = G[17]; G[5] = G[19]; call_here(rt, ctx, 0x08ACB910u); if (G[2] == 0u) G[2] = 0u; else { G[2] = 4u; G[5] = G[18]; G[4] = frame.at(0u); G[6] = 8u; put(rt, frame.at(0x3Cu), G[2]); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); if (G[18] != 0u) call_here(rt, ctx, 0x08B7C830u); G[4] = G[17]; G[5] = G[19]; put(rt, frame.at(0x40u), frame.at(0u)); call_here(rt, ctx, 0x08ACBC78u); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08BEBBF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[17] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) G[2] = word(rt, word(rt, G[4]) + G[6]); call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[17] + 0x28u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[16] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x24u); G[2] = word(rt, G[16]) + G[3]; G[17] = word(rt, G[2]); } else { G[17] = word(rt, G[17] + 0x24u); G[16] = G[3] + G[4]; } G[5] = G[18]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08BE9098u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, G[17]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x08AB85F0 and 0x08AB856C on the frame's buffer and 0x088755B4 / 0x088757B0 on a0 and the results, then calls
// 0x088730B0u when the last result is non-zero, and releases the string in the buffer (empty string 0x08D75298) with 0x08B60804 / 0x08B93554.
void func_088777E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088755B4u); G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[5] = 0x08CA0074u; G[4] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x088757B0u); G[4] = G[2]; G[6] = G[16]; G[5] = G[18]; if (G[2] != 0u) call_here(rt, ctx, 0x088730B0u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x08AB85F0 and 0x08AB856C on the frame's buffer and 0x088755B4 / 0x088757B0 on a0 and the results, then calls
// 0x08873194u when the last result is non-zero, and releases the string in the buffer (empty string 0x08D75298) with 0x08B60804 / 0x08B93554.
void func_088778A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088755B4u); G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[5] = 0x08CA0074u; G[4] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x088757B0u); G[4] = G[2]; G[6] = G[16]; G[5] = G[18]; if (G[2] != 0u) call_here(rt, ctx, 0x08873194u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089004E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static constexpr Registration kChain[5] = {{0x08B9BFC0u, 0x08B9BF48u, 0x08CA1264u}, {0x08B9BED0u, 0x08B9BFC0u, 0x08CA1270u}, {0x08BB9194u, 0x08B9BF48u, 0x08CA128Cu},
                                               {0x08BBD4A4u, 0x08B9BF48u, 0x08CA1298u}, {0x08BBD42Cu, 0x08BBD4A4u, 0x08CA12A4u}};
    register_chain(rt, ctx, kChain);
}
void func_08906670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static constexpr Registration kChain[5] = {{0x08B9BFC0u, 0x08B9BF48u, 0x08CA166Cu}, {0x08B9BED0u, 0x08B9BFC0u, 0x08CA1678u}, {0x08BB9194u, 0x08B9BF48u, 0x08CA1694u},
                                               {0x08BBD4A4u, 0x08B9BF48u, 0x08CA16A0u}, {0x08BBD42Cu, 0x08BBD4A4u, 0x08CA16ACu}};
    register_chain(rt, ctx, kChain);
}
void func_08ACBEB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x70u); G[16] = 0x08D70000u; G[17] = G[4]; G[4] = 0x08D69170u; G[19] = frame.at(0xCu); G[18] = G[5]; call_here(rt, ctx, 0x08B31990u); G[4] = 0x08D69170u; G[5] = 2u; bool ok = true; if (G[2] == 0u) { call_here(rt, ctx, 0x08B327ACu); ok = G[2] != 0u; G[2] = 0u; } if (ok) { G[4] = G[17]; G[5] = G[19]; call_here(rt, ctx, 0x08ACB910u); if (G[2] == 0u) G[2] = 0u; else { G[2] = 2u; G[5] = G[18]; G[4] = frame.at(0u); G[6] = 8u; put(rt, frame.at(0x3Cu), G[2]); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); if (G[18] != 0u) call_here(rt, ctx, 0x08B7C830u); G[4] = G[17]; G[5] = G[19]; put(rt, frame.at(0x40u), frame.at(0u)); call_here(rt, ctx, 0x08ACBC78u); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Calls the method in the object at a0: its +0x14 slot, or the virtual that +0x14 names through the pointer at +0x18 when +0x18 is odd, on
// *a1 with the object pointer advanced by +0x18 / 2. Then calls the method at +0x24 (or the one through +0x24 when +0x28 is odd) on the
// pointer the first call returned, with a2 and the frame slot.
void func_08C08D5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[18] = G[6]; G[17] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[17] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) G[2] = word(rt, word(rt, G[4]) + G[6]); call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[17] + 0x28u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[16] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x24u); G[2] = word(rt, G[16]) + G[3]; G[17] = word(rt, G[2]); } else { G[17] = word(rt, G[17] + 0x24u); G[16] = G[3] + G[4]; } G[5] = G[18]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08BEFE08u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, G[17]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls the method in the object at a0: its +0x14 slot, or the virtual that +0x14 names through the pointer at +0x18 when +0x18 is odd, on
// *a1 with the object pointer advanced by +0x18 / 2. Then calls the method at +0x24 (or the one through +0x24 when +0x28 is odd) on the
// pointer the first call returned, with a2 and the frame slot.
void func_08C13170(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[18] = G[6]; G[17] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[17] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) G[2] = word(rt, word(rt, G[4]) + G[6]); call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[17] + 0x28u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[16] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x24u); G[2] = word(rt, G[16]) + G[3]; G[17] = word(rt, G[2]); } else { G[17] = word(rt, G[17] + 0x24u); G[16] = G[3] + G[4]; } G[5] = G[18]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08BEFE08u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, G[17]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Resets the object at a0: calls 0x0888B208 and 0x088DAFBC on its members (+0x5B8, +0x5AC), calls 0x08891534 on +0x3F80 when
// a1 & 0xFF is 1, clears the two records at +0x608 (stride 0x1C38) with 0x0888AB4C, then sets four halfwords at +0x3E84 to -1 and
// four bytes at +0x3E8C to 0, and clears the words and bytes at +0x3E78, +0x3FD4, +0x3FDB. v0 = 0, v1 = self + 0x3E8C.
void func_088618E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[16] = G[5] & 0xFFu; G[4] = word(rt, G[4] + 0x5B8u); call_here(rt, ctx, 0x0888B208u); G[4] = word(rt, G[17] + 0x5ACu); G[5] = word(rt, G[17] + 0x5B8u); call_here(rt, ctx, 0x088DAFBCu); G[2] = 1u; if (G[16] == G[2]) { G[4] = G[17] + 0x3F80u; call_here(rt, ctx, 0x08891534u); } G[18] = 0u; G[19] = 2u; G[16] = G[17] + 0x608u; do { G[4] = G[16]; G[5] = 0u; G[18] += 1u; call_here(rt, ctx, 0x0888AB4Cu); G[16] += 0x1C38u; } while (G[18] != G[19]); G[4] = 0u; G[6] = 0xFFFFFFFFu; G[5] = 4u; G[3] = G[17] + 0x3E84u; do { G[2] = G[4] + G[17]; G[4] += 1u; store16(G[3], G[6]); G[3] += 2u; store8(G[2] + 0x3E8Cu, 0u); } while (G[4] != G[5]); put(rt, G[17] + 0x3E78u, 0u); G[2] = 0u; put(rt, G[17] + 0x3FD4u, G[2]); store8(G[17] + 0x3FDBu, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_088756F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; bool tail = false; { GuestFrame frame(ctx, 0x20u); G[19] = G[4]; G[17] = G[6]; G[16] = G[5]; if (G[5] != 0u) { G[2] = sext(load8(G[5]), 8); if (G[2] == 0u) G[16] = 0u; } bool have = false; if (G[17] != 0u) { G[2] = sext(load8(G[17]), 8); G[18] = 0u; if (G[2] != 0u) have = true; else G[17] = 0u; } if (!have) { G[4] = word(rt, G[19]); call_here(rt, ctx, 0x0886B2F4u); G[18] = G[2]; } if (G[16] == 0u) { G[2] = G[18]; if (G[18] == 0u) tail = true; } else { G[4] = G[18]; if (G[18] == 0u) tail = true; else { G[5] = G[16]; call_here(rt, ctx, 0x0886A950u); if (G[2] == 0u) tail = true; else G[2] = G[18]; } } if (tail) { G[4] = word(rt, G[19]); G[5] = G[16]; G[6] = G[17]; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (tail) jump(ctx, 0x0886B9A4u); }
// Fills a string in a frame slot through 0x08AB85F0 and 0x08AB856C, then looks up the object 0x088756F0 returns: when there is
// one, its virtual +0x1C runs on it. Last, the string's representation loses a reference (0x08B60804); at zero or below
// 0x08B93554 frees it. The representation's address is the value minus 0xC; 0x08D75298 is the shared empty one.
void func_088798D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[6] = G[2]; G[4] = G[17]; G[5] = 0u; call_here(rt, ctx, 0x088756F0u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x1Cu); call_here(rt, ctx, G[3]); } G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; }
// Compares a 64-bit value (high word at +0x3C, low word at +0x38 of the block at [a0+0x130]) with 1000 times the signed byte
// at a1 + a0 + 0x78, and returns a nonzero difference only in the cases below; otherwise 0. The byte -1 and a zero 64-bit
// value return 0 at once. For any other byte, 0x088D9C70 runs first (its v0 / v1 are the callee's low / high words), and the
// 64-bit sum of its result and the byte's product decides: if the pair is below the sum the result is (low - low) and
// otherwise the difference is zero unless the low words also compare.
void func_088DB208(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 block = word(rt, self + 0x130u);
    const u32 storedLow = word(rt, block + 0x38u);
    const u32 storedHigh = word(rt, block + 0x3Cu);
    const u32 entry = ctx.gpr[5] + self;
    u32 difference = 0u;
    if ((storedLow | storedHigh) != 0u) {
        const u32 factor = sext(load8(entry + 0x78u), 8);
        if (factor != 0xFFFFFFFFu) {
            ctx.gpr[2] = 0xFFFFFFFFu;
            ctx.gpr[3] = factor;
            const u32 nowLow = call_set(rt, ctx, 0x088D9C70u, {self, entry});
            const u32 nowHigh = ctx.gpr[3];
            // factor (sign-extended to 64 bits) times 1000: multu, mtlo, madd.
            const std::uint64_t product = static_cast<std::uint64_t>(factor) * 1000u;
            const std::uint64_t upper = ((product >> 32) << 32 | (product >> 32))
                + static_cast<std::uint64_t>(std::int64_t{1000} * (static_cast<s32>(factor) >> 31));
            ctx.lo = static_cast<u32>(upper);
            ctx.hi = static_cast<u32>(upper >> 32);
            const u32 targetLow = storedLow + static_cast<u32>(product);
            const u32 carry = targetLow < storedLow ? 1u : 0u;
            const u32 targetHigh = storedHigh + ctx.lo + carry;
            if (nowHigh < targetHigh || (nowHigh == targetHigh && nowLow < targetLow)) difference = targetLow - nowLow;
        }
    }
    ctx.gpr[2] = difference;
    ctx.gpr[3] = difference;
}
// Sets the byte at self+0x5C to 1, then tears down the parts of the object: 0x08B28C74 on self+0x30, 0x08B2E224 and 0x08B2E28C
// on the word at +0x2C, and 0x08B35254 on each nonzero word at +0x28, +0xC and +0x10. 0x08B344E0 runs on the 0x08CF6D34 string,
// then the words at +0 and +4 are released through 0x08C7AC80 when nonzero and cleared. Tail call 0x08B3457C.
void func_08A514DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; G[16] = G[4]; store8(G[4] + 0x5Cu, G[2]); G[4] += 0x30u; call_here(rt, ctx, 0x08B28C74u); G[4] = word(rt, G[16] + 0x2Cu); call_here(rt, ctx, 0x08B2E224u); G[4] = word(rt, G[16] + 0x2Cu); call_here(rt, ctx, 0x08B2E28Cu); G[4] = word(rt, G[16] + 0x28u); if (G[4] != 0u) call_here(rt, ctx, 0x08B35254u); G[4] = word(rt, G[16] + 0xCu); if (G[4] != 0u) call_here(rt, ctx, 0x08B35254u); G[17] = 0x08CF0000u; G[4] = word(rt, G[16] + 0x10u); if (G[4] != 0u) call_here(rt, ctx, 0x08B35254u); G[4] = 0x08CF6D34u; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16]); if (G[4] != 0u) { call_here(rt, ctx, 0x08C7AC80u); put(rt, G[16], 0u); } G[4] = word(rt, G[16] + 4u); if (G[4] != 0u) { call_here(rt, ctx, 0x08C7AC80u); put(rt, G[16] + 4u, 0u); } G[4] = 0x08CF6D34u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3457Cu); }
// Calls the virtual +0x4C of the object whose pointer is stored at [a3] (0x08A5BB7C when the pointer is null), then does the same
// for the object at [self+0x14], and divides the word at [self+0x14] by the second result (divu: zero divisor gives lo = -1,
// hi = dividend). The quotient goes to 0x08A5FA8C with a0 = the frame slot; when the caller's a1 is not that slot, 0x08A5BAD8
// runs with a0 = a1 and a1 = the slot's word; 0x08A5B9EC finishes with a0 = the frame slot.
void func_08A5FE6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[18] = G[4]; G[4] = 0x08CB00F8u; G[19] = G[5]; G[17] = G[7]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17]); G[4] = 0x08CB00F8u; G[17] = word(rt, G[18] + 0x14u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); if (G[2] == 0u) { ctx.lo = 0xFFFFFFFFu; ctx.hi = G[17]; } else { ctx.lo = G[17] / G[2]; ctx.hi = G[17] % G[2]; } G[4] = frame.at(0u); G[2] = ctx.lo; G[5] = G[2]; call_here(rt, ctx, 0x08A5FA8Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
namespace {
// `object->vtable[slot](object)` after the emitter's null check (`text` is reported when object is 0); returns v0.
u32 call_virtual_guarded(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 object, u32 slot, u32 text) {
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {text});
    const u32 target = word(rt, word(rt, object) + slot);
    ctx.gpr[4] = object;
    return call_indirect(rt, ctx, target, {object});
}
// `divu`: lo the quotient, hi the remainder; a zero divisor gives lo = 0xFFFFFFFF and hi = the dividend.
void divide_unsigned(psprecomp::AllegrexContext &ctx, u32 dividend, u32 divisor) {
    if (divisor == 0u) { ctx.lo = 0xFFFFFFFFu; ctx.hi = dividend; return; }
    ctx.lo = dividend / divisor;
    ctx.hi = dividend % divisor;
}
// Shared body of 0x08A7372C, 0x08A964A0, 0x08AB060C, 0x08AB1D90: the object at *a3 is asked (vtable `slot`) for a divisor, the
// field at self+0x14 (a byte or a halfword, signed or not) is divided by it, the quotient goes to func_08A85B1C with a0 = sp,
// then func_08A5BAD8(a1, *sp) when a1 is not sp, and func_08A5B9EC(sp) closes it. The field is read between the two calls.
void divide_family(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot, u32 text, bool byte_field, bool signed_divide) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 slot_address = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    call_virtual_guarded(rt, ctx, word(rt, slot_address), slot, text);
    const u32 raw = byte_field ? static_cast<u32>(load8(self + 0x14u)) : static_cast<u32>(load16(self + 0x14u));
    const u32 numerator = signed_divide ? sext(raw, byte_field ? 8u : 16u) : raw;
    const u32 divisor = call_virtual_guarded(rt, ctx, word(rt, slot_address), slot, text);
    if (signed_divide) divide(ctx, numerator, divisor);
    else divide_unsigned(ctx, numerator, divisor);
    const u32 quotient = ctx.lo;
    call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0u), quotient});
    if (arg != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {arg, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
} // namespace
// Divides the halfword at self+0x14 (signed) by the result of *a3's vtable +0x38 (the family of divide_family).
void func_08A7372C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { divide_family(rt, ctx, 0x38u, 0x08CB0BA8u, false, true); }
// Divides the signed byte at self+0x14 by the result of *a3's vtable +0x34 (divide_family).
void func_08A964A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { divide_family(rt, ctx, 0x34u, 0x08CB21E8u, true, true); }
// Divides the unsigned halfword at self+0x14 by the result of *a3's vtable +0x48 (divide_family, unsigned division).
void func_08AB060C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { divide_family(rt, ctx, 0x48u, 0x08CB3A78u, false, false); }
// Divides the unsigned byte at self+0x14 by the result of *a3's vtable +0x44 (divide_family, unsigned division).
void func_08AB1D90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { divide_family(rt, ctx, 0x44u, 0x08CB3AF0u, true, false); }
// Copy constructor of a class with virtual bases: the three vtable displacements of the source (words at -0xC of its vtables)
// place the copied fields in the destination, the destination's own vtable is written, and func_08C54A7C runs on the base
// found through the new vtable (a1 = the caller's a2).
void func_08C5518C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[2] = G[5]; G[21] = G[2] + 8u; G[19] = G[2] + 4u; G[18] = G[2] + 0xCu; G[17] = G[2] + 0x10u; G[16] = G[4]; G[20] = G[16] + 8u; G[3] = word(rt, G[5] + 4u); G[10] = word(rt, G[5]); G[5] = word(rt, G[5] + 0xCu); G[4] = word(rt, G[3] - 0xCu); put(rt, G[16] + 4u, 0u); G[4] = G[16] + G[4]; G[3] = word(rt, G[5] - 0xCu); G[7] = word(rt, G[10] - 0xCu); G[5] = word(rt, G[2] + 8u); G[8] = word(rt, G[2] + 0x10u); G[9] = word(rt, G[2] + 0x14u); G[3] = G[20] + G[3]; G[7] = G[16] + G[7]; put(rt, G[4], G[5]); G[5] = G[6]; put(rt, G[3], G[8]); put(rt, G[16], G[10]); put(rt, G[7], G[9]); G[3] = word(rt, G[16]); G[6] = word(rt, G[2] + 0x18u); G[4] = word(rt, G[3] - 0xCu); put(rt, G[16] + 8u, G[6]); G[4] = G[16] + G[4]; call_here(rt, ctx, 0x08C54A7Cu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_213
} // namespace gt::game

#define HOT213(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_213::name, gt::ReturnKind::kind)
// HOT213(0x08877724u, func_08877724, Word);  // no comparable synthetic case yet
HOT213(0x088FBE8Cu, func_088FBE8C, Word);
// HOT213(0x08975F1Cu, func_08975F1C, Word);  // no comparable synthetic case yet
// HOT213(0x08ACBDF0u, func_08ACBDF0, Word);  // no comparable synthetic case yet
// HOT213(0x08BEBBF8u, func_08BEBBF8, Word);  // no comparable synthetic case yet
// HOT213(0x088777E4u, func_088777E4, Word);  // no comparable synthetic case yet
// HOT213(0x088778A4u, func_088778A4, Word);  // no comparable synthetic case yet
HOT213(0x089004E4u, func_089004E4, Word);
HOT213(0x08906670u, func_08906670, Word);
// HOT213(0x08ACBEB0u, func_08ACBEB0, Word);  // no comparable synthetic case yet
// HOT213(0x08C08D5Cu, func_08C08D5C, Word);  // no comparable synthetic case yet
// HOT213(0x08C13170u, func_08C13170, Word);  // no comparable synthetic case yet
// HOT213(0x088618E8u, func_088618E8, Word);  // no comparable synthetic case yet
// HOT213(0x088756F0u, func_088756F0, Word);  // no comparable synthetic case yet
// HOT213(0x088798D0u, func_088798D0, Word);  // no comparable synthetic case yet
HOT213(0x088DB208u, func_088DB208, Word);
// HOT213(0x08A514DCu, func_08A514DC, Word);  // no comparable synthetic case yet
// HOT213(0x08A5FE6Cu, func_08A5FE6C, Word);  // no comparable synthetic case yet
// HOT213(0x08A7372Cu, func_08A7372C, Word);  // no comparable synthetic case yet
// HOT213(0x08A964A0u, func_08A964A0, Word);  // no comparable synthetic case yet
// HOT213(0x08AB060Cu, func_08AB060C, Word);  // no comparable synthetic case yet
// HOT213(0x08AB1D90u, func_08AB1D90, Word);  // no comparable synthetic case yet
// HOT213(0x08C5518Cu, func_08C5518C, Word);  // no comparable synthetic case yet
