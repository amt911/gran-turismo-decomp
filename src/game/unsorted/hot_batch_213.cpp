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

void func_08877724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088755B4u); G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[5] = 0x08CA0074u; G[4] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x088757B0u); G[4] = G[2]; G[6] = G[16]; G[5] = G[18]; if (G[2] != 0u) call_here(rt, ctx, 0x08873260u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088ED12C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08CC3970u;
        const u32 first = word(rt, self + 0x120u);
        put(rt, self, 0x08CC3970u);
        ctx.gpr[4] = first;
        if (first != 0u) call_set(rt, ctx, 0x08B61FC0u, {first});
        const u32 second = word(rt, self + 0x544u);
        if (second != 0u) call_set(rt, ctx, 0x08B61FC0u, {second});
        const u32 first_owned = word(rt, self + 0x118u);
        if (first_owned != 0u) {
            call_set(rt, ctx, 0x088EF034u, {first_owned});
            call_set(rt, ctx, 0x08B64654u, {first_owned});
        }
        const u32 listener = word(rt, self + 0x114u);
        if (listener != 0u) {
            const u32 vtable = word(rt, listener);
            const u32 target = word(rt, vtable + 4u);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = target;
            call_set(rt, ctx, target, {listener});
        }
        const u32 second_owned = word(rt, self + 0xACu);
        if (second_owned != 0u) {
            call_set(rt, ctx, 0x088EF428u, {second_owned});
            call_set(rt, ctx, 0x08B64654u, {second_owned});
        }
        call_set(rt, ctx, 0x08B28DC4u, {self + 0x1C8u});
        call_set(rt, ctx, 0x08B28DC4u, {self + 0xECu});
        ctx.gpr[4] = self + 0xC4u;
    }
    jump(ctx, 0x08B28DC4u);
}
void func_088FBE8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    static constexpr Registration kChain[5] = {{0x08B9BFC0u, 0x08B9BF48u, 0x08CA0D30u}, {0x08B9BED0u, 0x08B9BFC0u, 0x08CA0D3Cu}, {0x08BB9194u, 0x08B9BF48u, 0x08CA0D58u},
                                               {0x08BBD4A4u, 0x08B9BF48u, 0x08CA0D64u}, {0x08BBD42Cu, 0x08BBD4A4u, 0x08CA0D70u}};
    register_chain(rt, ctx, kChain);
}
void func_08971A00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    read_stream(rt, ctx, frame, kByteSlots, 0x08CCD9C0u);
    ctx.gpr[2] = load8(frame.at(1u));
    call_set(rt, ctx, 0x089666F8u, {self, ctx.gpr[2] == 0u ? 0u : 3u});
}
void func_08975F1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x40u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[19] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[3] = word(rt, G[5]); put(rt, frame.at(0x10u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x14u), G[2]); G[2] = 0x08CCDA08u; put(rt, frame.at(0xCu), G[2]); put(rt, frame.at(0x18u), G[19]); G[2] = word(rt, G[3] + 8u); G[5] = frame.at(0xCu); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x10u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[18]; G[5] = G[19]; call_here(rt, ctx, 0x08974698u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_089CFDA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 first_argument = ctx.gpr[5];
    const u32 mode = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    const u32 text_a = frame.at(8u);
    const u32 text_b = frame.at(0xCu);
    const u32 text_c = frame.at(0x10u);
    ctx.gpr[2] = 2u;
    if (mode == 2u) {
        call_set(rt, ctx, 0x089CD62Cu, {text_a, first_argument, mode, source});
        const u32 first = word(rt, source);
        put(rt, frame.at(4u), first);
        call_set(rt, ctx, 0x089AB244u, {text_b, frame.at(4u)});
        const u32 second = word(rt, source + 4u);
        put(rt, frame.at(0u), second);
        call_set(rt, ctx, 0x08969188u, {text_c, frame.at(0u)});
        const u32 object = word(rt, text_a);
        ctx.gpr[4] = 0x08CA69B8u;
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA69B8u});
        call_set(rt, ctx, 0x089CFD28u, {object, word(rt, text_b), word(rt, text_c)});
        call_set(rt, ctx, 0x08A5B9ECu, {text_c});
        call_set(rt, ctx, 0x08A5B9ECu, {text_b});
        call_set(rt, ctx, 0x08A5B9ECu, {text_a});
    }
}
void func_089EC0F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_bool_stream(rt, ctx, 0x150u, 1u); }
void func_089EC1B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = load8(frame.at(1u)); G[3] = word(rt, G[18] + 0x150u); G[2] = G[2] != 0u ? 1u : 0u; G[3] = (G[3] & 0xFFFFFFFEu) | (G[2] << 0); put(rt, G[18] + 0x150u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AAEB30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = G[9]; G[20] = G[8]; G[19] = G[7]; G[18] = G[6]; G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x08A5B828u); G[2] = 0x08CD55E8u; put(rt, G[17], G[2]); G[5] = 0u; G[2] = 0u; G[16] = word(rt, G[16]); G[3] = G[17] + 0xCu; if (G[16] != 0u) { G[2] = G[16]; G[5] = G[16]; } G[4] = G[2]; put(rt, G[3], G[2]); if (G[5] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[5] = G[18]; G[4] = G[17] + 0x10u; call_here(rt, ctx, 0x08A6972Cu); put(rt, G[17] + 0x14u, G[19]); G[5] = G[20]; G[4] = G[17] + 0x18u; call_here(rt, ctx, 0x08B88F44u); put(rt, G[17] + 0x1Cu, G[21]); store8(G[17] + 0x20u, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08ACBDF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x70u); G[16] = 0x08D70000u; G[17] = G[4]; G[4] = 0x08D69170u; G[19] = frame.at(0xCu); G[18] = G[5]; call_here(rt, ctx, 0x08B31990u); G[4] = 0x08D69170u; G[5] = 2u; bool ok = true; if (G[2] == 0u) { call_here(rt, ctx, 0x08B327ACu); ok = G[2] != 0u; G[2] = 0u; } if (ok) { G[4] = G[17]; G[5] = G[19]; call_here(rt, ctx, 0x08ACB910u); if (G[2] == 0u) G[2] = 0u; else { G[2] = 4u; G[5] = G[18]; G[4] = frame.at(0u); G[6] = 8u; put(rt, frame.at(0x3Cu), G[2]); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); if (G[18] != 0u) call_here(rt, ctx, 0x08B7C830u); G[4] = G[17]; G[5] = G[19]; put(rt, frame.at(0x40u), frame.at(0u)); call_here(rt, ctx, 0x08ACBC78u); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08BEBBF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[17] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) G[2] = word(rt, word(rt, G[4]) + G[6]); call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[17] + 0x28u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[16] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x24u); G[2] = word(rt, G[16]) + G[3]; G[17] = word(rt, G[2]); } else { G[17] = word(rt, G[17] + 0x24u); G[16] = G[3] + G[4]; } G[5] = G[18]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08BE9098u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, G[17]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088777E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088755B4u); G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[5] = 0x08CA0074u; G[4] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x088757B0u); G[4] = G[2]; G[6] = G[16]; G[5] = G[18]; if (G[2] != 0u) call_here(rt, ctx, 0x088730B0u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088778A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088755B4u); G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[5] = 0x08CA0074u; G[4] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x088757B0u); G[4] = G[2]; G[6] = G[16]; G[5] = G[18]; if (G[2] != 0u) call_here(rt, ctx, 0x08873194u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088ED1EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08CC3970u;
        const u32 first = word(rt, self + 0x120u);
        put(rt, self, 0x08CC3970u);
        ctx.gpr[4] = first;
        if (first != 0u) call_set(rt, ctx, 0x08B61FC0u, {first});
        const u32 second = word(rt, self + 0x544u);
        if (second != 0u) call_set(rt, ctx, 0x08B61FC0u, {second});
        const u32 first_owned = word(rt, self + 0x118u);
        if (first_owned != 0u) {
            call_set(rt, ctx, 0x088EF034u, {first_owned});
            call_set(rt, ctx, 0x08B64654u, {first_owned});
        }
        const u32 listener = word(rt, self + 0x114u);
        if (listener != 0u) {
            const u32 vtable = word(rt, listener);
            const u32 target = word(rt, vtable + 4u);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = target;
            call_set(rt, ctx, target, {listener});
        }
        const u32 second_owned = word(rt, self + 0xACu);
        if (second_owned != 0u) {
            call_set(rt, ctx, 0x088EF428u, {second_owned});
            call_set(rt, ctx, 0x08B64654u, {second_owned});
        }
        call_set(rt, ctx, 0x08B28DC4u, {self + 0x1C8u});
        call_set(rt, ctx, 0x08B28DC4u, {self + 0xECu});
        ctx.gpr[4] = self + 0xC4u;
    }
    jump(ctx, 0x08B28DC4u);
}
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
void func_08971F10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = load8(frame.at(1u)); G[5] = 3u; G[4] = G[18]; if (G[2] == 0u) G[5] = 0u; call_here(rt, ctx, 0x089666F8u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08975FDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    read_stream(rt, ctx, frame, kWideSlots, 0x08CCDA08u, false);
    call_set(rt, ctx, 0x08974618u, {self, frame.at(4u)});
}
void func_089E6460(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 first_argument = ctx.gpr[5];
    const u32 mode = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    const u32 text_a = frame.at(8u);
    const u32 text_b = frame.at(0xCu);
    const u32 text_c = frame.at(0x10u);
    ctx.gpr[2] = 2u;
    if (mode == 2u) {
        call_set(rt, ctx, 0x089E5E50u, {text_a, first_argument, mode, source});
        const u32 first = word(rt, source);
        put(rt, frame.at(4u), first);
        call_set(rt, ctx, 0x089AB244u, {text_b, frame.at(4u)});
        const u32 second = word(rt, source + 4u);
        put(rt, frame.at(0u), second);
        call_set(rt, ctx, 0x08969188u, {text_c, frame.at(0u)});
        const u32 object = word(rt, text_a);
        ctx.gpr[4] = 0x08CA7A10u;
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA7A10u});
        call_set(rt, ctx, 0x089E63F0u, {object, word(rt, text_b), word(rt, text_c)});
        call_set(rt, ctx, 0x08A5B9ECu, {text_c});
        call_set(rt, ctx, 0x08A5B9ECu, {text_b});
        call_set(rt, ctx, 0x08A5B9ECu, {text_a});
    }
}
void func_08A0AC10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = load8(frame.at(1u)); G[3] = word(rt, G[18] + 0x1A0u); G[2] = G[2] != 0u ? 1u : 0u; G[3] = (G[3] & 0xFFFFFFFDu) | (G[2] << 1); put(rt, G[18] + 0x1A0u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A0A7AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_bool_stream(rt, ctx, 0x1A0u, 0u); }
void func_08AAEBF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = G[9]; G[20] = G[8]; G[19] = G[7]; G[18] = G[6]; G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x08A5B828u); G[2] = 0x08CD55E8u; put(rt, G[17], G[2]); G[5] = 0u; G[2] = 0u; G[16] = word(rt, G[16]); G[3] = G[17] + 0xCu; if (G[16] != 0u) { G[2] = G[16]; G[5] = G[16]; } G[4] = G[2]; put(rt, G[3], G[2]); if (G[5] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[5] = G[18]; G[4] = G[17] + 0x10u; call_here(rt, ctx, 0x08A6972Cu); put(rt, G[17] + 0x14u, G[19]); G[5] = G[20]; G[4] = G[17] + 0x18u; call_here(rt, ctx, 0x08B88F44u); put(rt, G[17] + 0x1Cu, G[21]); store8(G[17] + 0x20u, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08ACBEB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x70u); G[16] = 0x08D70000u; G[17] = G[4]; G[4] = 0x08D69170u; G[19] = frame.at(0xCu); G[18] = G[5]; call_here(rt, ctx, 0x08B31990u); G[4] = 0x08D69170u; G[5] = 2u; bool ok = true; if (G[2] == 0u) { call_here(rt, ctx, 0x08B327ACu); ok = G[2] != 0u; G[2] = 0u; } if (ok) { G[4] = G[17]; G[5] = G[19]; call_here(rt, ctx, 0x08ACB910u); if (G[2] == 0u) G[2] = 0u; else { G[2] = 2u; G[5] = G[18]; G[4] = frame.at(0u); G[6] = 8u; put(rt, frame.at(0x3Cu), G[2]); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); if (G[18] != 0u) call_here(rt, ctx, 0x08B7C830u); G[4] = G[17]; G[5] = G[19]; put(rt, frame.at(0x40u), frame.at(0u)); call_here(rt, ctx, 0x08ACBC78u); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C08D5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[18] = G[6]; G[17] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[17] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) G[2] = word(rt, word(rt, G[4]) + G[6]); call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[17] + 0x28u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[16] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x24u); G[2] = word(rt, G[16]) + G[3]; G[17] = word(rt, G[2]); } else { G[17] = word(rt, G[17] + 0x24u); G[16] = G[3] + G[4]; } G[5] = G[18]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08BEFE08u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, G[17]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C13170(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[18] = G[6]; G[17] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[17] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) G[2] = word(rt, word(rt, G[4]) + G[6]); call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[17] + 0x28u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[16] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x24u); G[2] = word(rt, G[16]) + G[3]; G[17] = word(rt, G[2]); } else { G[17] = word(rt, G[17] + 0x24u); G[16] = G[3] + G[4]; } G[5] = G[18]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08BEFE08u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, G[17]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0881AD9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; const std::uint32_t s7 = G[23]; { GuestFrame frame(ctx, 0x30u); G[23] = G[8]; G[22] = 0x1Eu; G[21] = G[7]; G[20] = G[6]; G[19] = 0u; G[18] = G[4] + 0x354u; for (;;) { G[4] = G[18]; call_here(rt, ctx, 0x088A5EE0u); G[16] = G[2]; G[4] = G[18]; G[17] = G[3]; G[18] += 8u; call_here(rt, ctx, 0x088A6164u); G[3] = 0xFFFFFFFFu; if (G[20] == G[16] && G[21] == G[17] && G[2] == G[23]) { G[2] = G[19]; break; } G[2] = G[19]; G[19] += 1u; if (G[16] == G[3] && G[17] == G[3]) { G[19] = 0xFFFFFFFFu; G[2] = G[19]; break; } if (G[19] == G[22]) { G[19] = 0xFFFFFFFFu; G[2] = G[19]; break; } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; G[23] = s7; }
void func_0883DB94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x120u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = frame.at(5u); G[16] = G[6]; G[6] = 0xFFu; if (static_cast<std::int32_t>(G[5]) > 0) { G[2] = 0x08C90000u; G[3] = load8(0x08C88340u); G[5] = 0u; store8(frame.at(4u), G[3]); call_here(rt, ctx, 0x08B36018u); G[4] = 0x08C9BD48u; G[16] = word(rt, G[16]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[3]; G[6] = G[18]; G[7] = 0x100u; G[4] = G[2]; call_here(rt, ctx, 0x0892FFE0u); G[4] = G[18]; call_here(rt, ctx, 0x089301B8u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088455D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CBD788u; put(rt, G[17], G[2]); G[4] = 8u; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08893F7Cu); G[4] = G[16]; G[5] = G[18]; call_here(rt, ctx, 0x08893C40u); put(rt, G[17] + 0x14u, G[16]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D751A0u), 8); G[16] = 0x08D751A0u; G[18] = 0x08D751A8u; G[4] = G[16]; G[17] += 0x14u; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D751A8u; G[4] = G[16]; if (G[2] != 0u) { G[2] = 0x08CBEC38u; put(rt, 0x08D751A8u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[17] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088618E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[16] = G[5] & 0xFFu; G[4] = word(rt, G[4] + 0x5B8u); call_here(rt, ctx, 0x0888B208u); G[4] = word(rt, G[17] + 0x5ACu); G[5] = word(rt, G[17] + 0x5B8u); call_here(rt, ctx, 0x088DAFBCu); G[2] = 1u; if (G[16] == G[2]) { G[4] = G[17] + 0x3F80u; call_here(rt, ctx, 0x08891534u); } G[18] = 0u; G[19] = 2u; G[16] = G[17] + 0x608u; do { G[4] = G[16]; G[5] = 0u; G[18] += 1u; call_here(rt, ctx, 0x0888AB4Cu); G[16] += 0x1C38u; } while (G[18] != G[19]); G[4] = 0u; G[6] = 0xFFFFFFFFu; G[5] = 4u; G[3] = G[17] + 0x3E84u; do { G[2] = G[4] + G[17]; G[4] += 1u; store16(G[3], G[6]); G[3] += 2u; store8(G[2] + 0x3E8Cu, 0u); } while (G[4] != G[5]); put(rt, G[17] + 0x3E78u, 0u); G[2] = 0u; put(rt, G[17] + 0x3FD4u, G[2]); store8(G[17] + 0x3FDBu, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08866830(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[3] = G[4] + 0x22u; G[8] = G[5] + 0x18u; put(rt, G[5], G[2]); G[11] = G[4] + 0x1Cu; G[12] = G[5] + 0x28u; G[7] = word(rt, G[4] + 4u); G[2] = G[5] + 0x30u; put(rt, G[5] + 4u, G[7]); G[6] = sext(load8(G[4] + 8u), 8); store8(G[5] + 8u, G[6]); G[7] = sext(load8(G[4] + 9u), 8); store8(G[5] + 9u, G[7]); G[6] = sext(load8(G[4] + 0xAu), 8); store8(G[5] + 0xAu, G[6]); G[9] = sext(load8(G[4] + 0xBu), 8); store8(G[5] + 0xBu, G[9]); G[6] = word(rt, G[4] + 0x10u); G[7] = word(rt, G[4] + 0x14u); put(rt, G[5] + 0xCu, G[6]); put(rt, G[5] + 0x10u, G[7]); G[9] = word(rt, G[4] + 0x18u); put(rt, G[5] + 0x14u, G[9]); G[6] = (load8(G[3]) | (load8(G[3] + 1u) << 8) | (load8(G[3] + 2u) << 16) | (load8(G[3] + 3u) << 24)); G[7] = (load8((G[3] + 4u)) | (load8((G[3] + 4u) + 1u) << 8) | (load8((G[3] + 4u) + 2u) << 16) | (load8((G[3] + 4u) + 3u) << 24)); G[10] = (load8((G[3] + 8u)) | (load8((G[3] + 8u) + 1u) << 8) | (load8((G[3] + 8u) + 2u) << 16) | (load8((G[3] + 8u) + 3u) << 24)); G[9] = (load8((G[3] + 0xCu)) | (load8((G[3] + 0xCu) + 1u) << 8) | (load8((G[3] + 0xCu) + 2u) << 16) | (load8((G[3] + 0xCu) + 3u) << 24)); store8(G[8], G[6]); store8(G[8] + 1u, G[6] >> 8); store8(G[8] + 2u, G[6] >> 16); store8(G[8] + 3u, G[6] >> 24); store8((G[8] + 4u), G[7]); store8((G[8] + 4u) + 1u, G[7] >> 8); store8((G[8] + 4u) + 2u, G[7] >> 16); store8((G[8] + 4u) + 3u, G[7] >> 24); store8((G[8] + 8u), G[10]); store8((G[8] + 8u) + 1u, G[10] >> 8); store8((G[8] + 8u) + 2u, G[10] >> 16); store8((G[8] + 8u) + 3u, G[10] >> 24); store8((G[8] + 0xCu), G[9]); store8((G[8] + 0xCu) + 1u, G[9] >> 8); store8((G[8] + 0xCu) + 2u, G[9] >> 16); store8((G[8] + 0xCu) + 3u, G[9] >> 24); G[3] = (load8(G[11]) | (load8(G[11] + 1u) << 8) | (load8(G[11] + 2u) << 16) | (load8(G[11] + 3u) << 24)); store8(G[12], G[3]); store8(G[12] + 1u, G[3] >> 8); store8(G[12] + 2u, G[3] >> 16); store8(G[12] + 3u, G[3] >> 24); G[6] = load8(G[4] + 0x20u); store8(G[5] + 0x2Cu, G[6]); G[3] = load8(G[4] + 0x21u); store8(G[5] + 0x2Du, G[3]); }
void func_088756F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; bool tail = false; { GuestFrame frame(ctx, 0x20u); G[19] = G[4]; G[17] = G[6]; G[16] = G[5]; if (G[5] != 0u) { G[2] = sext(load8(G[5]), 8); if (G[2] == 0u) G[16] = 0u; } bool have = false; if (G[17] != 0u) { G[2] = sext(load8(G[17]), 8); G[18] = 0u; if (G[2] != 0u) have = true; else G[17] = 0u; } if (!have) { G[4] = word(rt, G[19]); call_here(rt, ctx, 0x0886B2F4u); G[18] = G[2]; } if (G[16] == 0u) { G[2] = G[18]; if (G[18] == 0u) tail = true; } else { G[4] = G[18]; if (G[18] == 0u) tail = true; else { G[5] = G[16]; call_here(rt, ctx, 0x0886A950u); if (G[2] == 0u) tail = true; else G[2] = G[18]; } } if (tail) { G[4] = word(rt, G[19]); G[5] = G[16]; G[6] = G[17]; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (tail) jump(ctx, 0x0886B9A4u); }
// Fills a string in a frame slot through 0x08AB85F0 and 0x08AB856C, then looks up the object 0x088756F0 returns: when there is
// one, its virtual +0x1C runs on it. Last, the string's representation loses a reference (0x08B60804); at zero or below
// 0x08B93554 frees it. The representation's address is the value minus 0xC; 0x08D75298 is the shared empty one.
void func_088798D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[6] = G[2]; G[4] = G[17]; G[5] = 0u; call_here(rt, ctx, 0x088756F0u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x1Cu); call_here(rt, ctx, G[3]); } G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; }
// Sets up the object at self: *self = the 0x08CC10C8 vtable, self+0x70 = a new 0x14-byte object (0x08B62344), which 0x08881248
// initialises. Then the byte at 0x08D75DE8 (signed) picks the table kept at 0x08D75DF0: when it is zero, 0x08B6441C decides
// whether that table becomes 0x08CC1100 (0x08B64494 runs then). The object's +4 gets the table. Tail call 0x0886AAA4 with a0 = self.
void func_0887EB44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    const std::uint32_t s3 = G[19];
    {
        GuestFrame frame(ctx, 0x20u);
        constexpr std::uint32_t kFlagByte = 0x08D75DE8u;
        constexpr std::uint32_t kTable = 0x08D75DF0u;
        const std::uint32_t self = G[4];
        G[17] = self;
        call_here(rt, ctx, 0x0886AD04u);
        G[2] = 0x08CC10C8u;
        G[4] = 0x14u;
        put(rt, self, G[2]);
        call_here(rt, ctx, 0x08B62344u);
        const std::uint32_t object = G[2];
        G[16] = object;
        G[4] = object;
        call_here(rt, ctx, 0x08881248u);
        put(rt, self + 0x70u, object);
        G[3] = 0x08D70000u;
        G[2] = 0x08D70000u;
        G[5] = sext(load8(kFlagByte), 8);
        G[18] = kFlagByte;
        G[19] = kTable;
        G[4] = kFlagByte;
        const std::uint32_t slot = self + 0x70u;
        G[16] = slot;
        if (G[5] == 0u) {
            call_here(rt, ctx, 0x08B6441Cu);
            G[5] = 0x08D70000u;
            G[19] = kTable;
            G[4] = kFlagByte;
            if (G[2] != 0u) {
                G[2] = 0x08CC1100u;
                put(rt, kTable, G[2]);
                call_here(rt, ctx, 0x08B64494u);
            }
        }
        G[5] = word(rt, slot);
        put(rt, slot + 4u, G[19]);
        G[4] = self;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
    jump(ctx, 0x0886AAA4u);
}
// Moves the vector at self+0x10 by the vector at self+0x34, scaled by a factor k: k is f12 relative to the pair at self+4 and
// self+0x18 (0 when those are equal), and the value f12 goes to self+4. 0x08B4A560 gets k as its f12 and the 0x08B4AC0C call
// gets self+8 as its a0 and a1 and self+0x2C as its a2; the scaled vector is stored at self+0x34 / self+0x38 first.
// f20 is saved and restored; the tail call goes to 0x088AB798.
void func_088AC5AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const float f20 = ctx.fpr[20];
    {
        GuestFrame frame(ctx, 0x20u);
        const std::uint32_t self = G[4];
        const std::uint32_t member = self + 0x2Cu;
        const float new_value = ctx.fpr[12];
        G[16] = self;
        G[17] = member;
        G[4] = member;
        ctx.fpr[2] = new_value;
        ctx.fpr[20] = 0.0f;
        ctx.fpr[1] = float_at(rt, self + 4u);
        ctx.fpr[0] = float_at(rt, self + 0x18u);
        ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[1];
        const bool degenerate = ctx.fpr[0] == ctx.fpr[20];
        ctx.fpr[1] = ctx.fpr[12] - ctx.fpr[1];
        if (!degenerate) ctx.fpr[20] = ctx.fpr[1] / ctx.fpr[0];
        ctx.fpr[12] = ctx.fpr[20];
        put_float(rt, self + 4u, new_value);
        call_here(rt, ctx, 0x08B4A560u);
        ctx.fpr[0] = float_at(rt, self + 0x34u);
        ctx.fpr[1] = float_at(rt, self + 0x38u);
        G[4] = self + 8u;
        ctx.fpr[0] = psp_mul(ctx.fpr[20], ctx.fpr[0]);
        ctx.fpr[1] = psp_mul(ctx.fpr[20], ctx.fpr[1]);
        G[6] = member;
        G[5] = G[4];
        put_float(rt, self + 0x34u, ctx.fpr[0]);
        put_float(rt, self + 0x38u, ctx.fpr[1]);
        call_here(rt, ctx, 0x08B4AC0Cu);
        G[4] = self;
        ctx.fpr[0] = float_at(rt, self + 0x10u);
        ctx.fpr[1] = float_at(rt, self + 0x14u);
        ctx.fpr[2] = float_at(rt, self + 0x34u);
        ctx.fpr[3] = float_at(rt, self + 0x38u);
        G[5] = self + 4u;
        ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[2];
        ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[3];
        G[6] = 1u;
        put_float(rt, self + 0x10u, ctx.fpr[0]);
        put_float(rt, self + 0x14u, ctx.fpr[1]);
    }
    G[16] = s0;
    G[17] = s1;
    ctx.fpr[20] = f20;
    jump(ctx, 0x088AB798u);
}
// Looks up the index of a0's key through 0x088B16A4 and reads the entry at self[index] + 0x2CC. When the caller's out
// pointer (a2) is set and the entry exists, the entry's bytes are copied to out: +0xB, +0xC, +0xD -> 0..2, +0x18 -> 3 (0x64
// when it is zero), +0x13 -> 5, +0x9, +0xA, +0x14, +0x15, +0x16, +0x17 -> 8, 9, 0xA, 0xC, 0xD, 0xE. Returns the index.
void func_088B16E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        const std::uint32_t out = G[6];
        G[16] = self;
        G[4] = G[5];
        G[17] = out;
        call_here(rt, ctx, 0x088B16A4u);
        const std::uint32_t index = G[2];
        G[5] = index;
        G[2] = (index << 2) + self;
        if (out != 0u) {
            const std::uint32_t entry = word(rt, G[2] + 0x2CCu);
            G[4] = entry;
            if (entry != 0u) {
                store8(out + 0u, load8(entry + 0xBu));
                store8(out + 1u, load8(entry + 0xCu));
                store8(out + 2u, load8(entry + 0xDu));
                const std::uint32_t flag = load8(entry + 0x18u);
                store8(out + 3u, flag != 0u ? flag : 0x64u);
                store8(out + 5u, load8(entry + 0x13u));
                store8(out + 8u, load8(entry + 9u));
                store8(out + 9u, load8(entry + 0xAu));
                store8(out + 0xAu, load8(entry + 0x14u));
                store8(out + 0xCu, load8(entry + 0x15u));
                store8(out + 0xDu, load8(entry + 0x16u));
                store8(out + 0xEu, load8(entry + 0x17u));
            }
        }
        G[2] = index;
    }
    G[16] = s0;
    G[17] = s1;
}
// Stores the amount a1 at self+4 and advances the cursor at self+0x18 by it. Then, when the count at self+0x14 is not zero, each
// of the count slots from the cursor (a word each) is patched: a slot holding a nonzero offset gets the amount added and
// points at a block of 0x40-byte records (count from the slot's value), whose +4 and +8 are negated and +0x24 gets pi
// added. A zero slot becomes zero. Returns with v0 = the cursor (or 0 after the loop).
void func_088C75C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t object = G[4];
    G[2] = word(rt, object + 4u);
    if (G[2] != 0u) return;
    const std::uint32_t amount = G[5];
    const std::uint32_t base = word(rt, object + 0x18u);
    const std::uint32_t count = word(rt, object + 0x14u);
    put(rt, object + 4u, amount);
    const std::uint32_t cursor = base + amount;
    put(rt, object + 0x18u, cursor);
    G[2] = cursor;
    G[6] = count;
    if (count == 0u) return;
    G[5] = cursor;
    std::uint32_t index = 0u;
    do {
        const std::uint32_t slot_value = word(rt, G[5]);
        G[3] = slot_value;
        if (slot_value != 0u) {
            const std::uint32_t patched = slot_value + word(rt, object + 4u);
            put(rt, G[5], patched);
            G[2] = patched;
            G[3] = word(rt, patched);
            if (G[3] == 0u) {
                put(rt, G[5], 0u);
            } else {
                G[2] = patched + 0x40u;
                if (static_cast<std::int32_t>(G[3]) > 0) {
                    G[1] = 0x40490FDBu;
                    ctx.fpr[3] = std::bit_cast<float>(G[1]);
                    std::uint32_t record = G[2];
                    std::uint32_t done = 0u;
                    do {
                        ctx.fpr[0] = float_at(rt, record + 4u);
                        ctx.fpr[1] = float_at(rt, record + 8u);
                        ctx.fpr[2] = float_at(rt, record + 0x24u);
                        ctx.fpr[0] = -ctx.fpr[0];
                        ctx.fpr[1] = -ctx.fpr[1];
                        ctx.fpr[2] = ctx.fpr[2] + ctx.fpr[3];
                        done += 1u;
                        put_float(rt, record + 4u, ctx.fpr[0]);
                        put_float(rt, record + 8u, ctx.fpr[1]);
                        put_float(rt, record + 0x24u, ctx.fpr[2]);
                        record += 0x40u;
                    } while (G[3] != done);
                    G[6] = done;
                }
            }
            G[6] = word(rt, object + 0x14u);
        }
        index += 1u;
        G[7] = index;
        G[2] = index < G[6] ? 1u : 0u;
        G[5] += 4u;
    } while (G[2] != 0u);
}
// Copies the four floats of the vector at a0 to a frame slot and calls 0x08B4A8D4 on it, then 0x08B4A744, whose result's
// square root is f0. 0x08B4A6A0 gets 1 / sqrt as f12 on the slot; the slot's floats are then stored again to the frame
// slots at +0..+0xC (x, y from the first pass, z and w from the second), 0x08B4A6A0 runs again with f12 = 0.3, and
// 0x08B4A890 gets the caller's a1 as a0 and a1 and the frame's +0 as a2.
void func_088C8070(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x30u);
        const std::uint32_t vector_in = G[4];
        const std::uint32_t out = G[5];
        const std::uint32_t slot = frame.at(0x10u);
        G[17] = out;
        G[6] = out;
        G[16] = slot;
        G[5] = slot;
        ctx.fpr[3] = float_at(rt, vector_in + 0xCu);
        ctx.fpr[2] = float_at(rt, vector_in + 8u);
        ctx.fpr[1] = float_at(rt, vector_in + 4u);
        ctx.fpr[0] = float_at(rt, vector_in);
        G[4] = slot;
        put_float(rt, frame.at(0x18u), ctx.fpr[2]);
        put_float(rt, frame.at(0x1Cu), ctx.fpr[3]);
        put_float(rt, frame.at(0x14u), ctx.fpr[1]);
        put_float(rt, frame.at(0x10u), ctx.fpr[0]);
        call_here(rt, ctx, 0x08B4A8D4u);
        G[4] = slot;
        call_here(rt, ctx, 0x08B4A744u);
        ctx.fpr[0] = std::sqrt(ctx.fpr[0]);
        G[1] = 0x3F800000u;
        ctx.fpr[12] = std::bit_cast<float>(G[1]);
        G[4] = slot;
        ctx.fpr[12] = ctx.fpr[12] / ctx.fpr[0];
        call_here(rt, ctx, 0x08B4A6A0u);
        ctx.fpr[0] = float_at(rt, frame.at(0x10u));
        ctx.fpr[1] = float_at(rt, frame.at(0x14u));
        G[4] = frame.at(0u);
        put_float(rt, frame.at(0u), ctx.fpr[0]);
        G[1] = 0x3E99999Au;
        ctx.fpr[12] = std::bit_cast<float>(G[1]);
        ctx.fpr[0] = float_at(rt, frame.at(0x18u));
        put_float(rt, frame.at(4u), ctx.fpr[1]);
        ctx.fpr[1] = float_at(rt, frame.at(0x1Cu));
        put_float(rt, frame.at(8u), ctx.fpr[0]);
        put_float(rt, frame.at(0xCu), ctx.fpr[1]);
        call_here(rt, ctx, 0x08B4A6A0u);
        G[4] = out;
        G[5] = out;
        G[6] = frame.at(0u);
        call_here(rt, ctx, 0x08B4A890u);
    }
    G[16] = s0;
    G[17] = s1;
}
// Compares a 64-bit value (high word at +0x3C, low word at +0x38 of the block at [a0+0x130]) with 1000 times the signed byte
// at a1 + a0 + 0x78, and returns a nonzero difference only in the cases below; otherwise 0. The byte -1 and a zero 64-bit
// value return 0 at once. For any other byte, 0x088D9C70 runs first (its v0 / v1 are the callee's low / high words), and the
// 64-bit sum of its result and the byte's product decides: if the pair is below the sum the result is (low - low) and
// otherwise the difference is zero unless the low words also compare.
void func_088DB208(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    const std::uint32_t s3 = G[19];
    {
        GuestFrame frame(ctx, 0x20u);
        G[3] = word(rt, G[4] + 0x130u);
        G[18] = word(rt, G[3] + 0x38u);
        G[19] = word(rt, G[3] + 0x3Cu);
        G[2] = G[18] | G[19];
        G[5] += G[4];
        bool zero = true;
        if (G[2] != 0u) {
            G[3] = sext(load8(G[5] + 0x78u), 8);
            G[2] = 0xFFFFFFFFu;
            G[16] = G[3];
            G[17] = sra(G[3], 31);
            if (G[3] != G[2]) {
                call_here(rt, ctx, 0x088D9C70u);
                G[4] = 0x3E8u;
                {
                    const std::uint64_t product = static_cast<std::uint64_t>(G[16]) * G[4];
                    ctx.lo = static_cast<std::uint32_t>(product);
                    ctx.hi = static_cast<std::uint32_t>(product >> 32);
                }
                G[9] = G[3];
                G[8] = G[2];
                G[3] = ctx.hi;
                G[2] = ctx.lo;
                ctx.lo = G[3];
                {
                    const std::uint64_t sum = ((static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo)
                        + static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[4])) * static_cast<std::int32_t>(G[17]));
                    ctx.lo = static_cast<std::uint32_t>(sum);
                    ctx.hi = static_cast<std::uint32_t>(sum >> 32);
                }
                G[6] = G[18] + G[2];
                G[4] = G[6] < G[18] ? 1u : 0u;
                G[3] = ctx.lo;
                G[7] = G[19] + G[3];
                G[7] = G[4] + G[7];
                G[2] = G[9] < G[7] ? 1u : 0u;
                G[3] = G[6] - G[8];
                if (G[2] != 0u) {
                    zero = false;
                } else if (G[9] == G[7]) {
                    G[2] = G[8] < G[6] ? 1u : 0u;
                    if (G[2] != 0u) zero = false;
                }
            }
        }
        if (zero) G[3] = 0u;
        G[2] = G[3];
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
}
// Asks 0x08B0979C for an object, then 0x08B099A4 for a count n (returned in v0). The object at self+0x538 gets its first
// virtual (+0xA4) called on it; if that returns nonzero, self+0x560 is set to 0. Otherwise its virtual +0xB4 decides: nonzero
// takes the count stored at self+0x560, zero calls 0x08B0A998 (with a0 = 0x1D and a1 = n * 64) when that count is below
// n * 60. The count at self+0x560 then becomes its old value + 1 and v0 returns 3 (first branch), 0, or 2 (the 0x08B0A998 case).
void func_088EBFDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        G[16] = self;
        call_here(rt, ctx, 0x08B0979Cu);
        G[4] = G[2];
        G[5] = 0u;
        call_here(rt, ctx, 0x08B099A4u);
        const std::uint32_t count = G[2];
        G[5] = count << 6;
        G[2] = count << 2;
        const std::uint32_t limit = G[5] - G[2];
        G[17] = limit;
        G[4] = word(rt, self + 0x538u);
        G[3] = word(rt, G[4]);
        G[2] = word(rt, G[3] + 0xA4u);
        call_here(rt, ctx, G[2]);
        G[6] = 0u;
        G[3] = 3u;
        if (G[2] == 0u) {
            G[4] = word(rt, self + 0x538u);
            G[3] = word(rt, G[4]);
            G[2] = word(rt, G[3] + 0xB4u);
            call_here(rt, ctx, G[2]);
            G[3] = 0u;
            if (G[2] == 0u) {
                G[6] = word(rt, self + 0x560u);
                G[4] = 0x1Du;
                G[2] = limit < G[6] ? 1u : 0u;
                G[3] = 2u;
                if (G[2] != 0u) {
                    call_here(rt, ctx, 0x08B0A998u);
                    G[6] = word(rt, self + 0x560u);
                    G[3] = 0u;
                }
            } else {
                G[6] = word(rt, self + 0x560u);
            }
        }
        G[2] = G[6] + 1u;
        put(rt, self + 0x560u, G[2]);
        G[2] = G[3];
    }
    G[16] = s0;
    G[17] = s1;
}
// Copies a 0x40-byte block (four 16-byte steps) inside the object at a0, but only when the word at a0 is not zero (otherwise
// v0 = 0 and v1 = a0 + 8 and nothing else changes). The byte at +0x88 picks the direction: nonzero copies +8 to +0x48,
// zero copies +0x48 to +8. Each step reads its 16 bytes before it writes them; word-wise when both addresses are
// word-aligned, byte-wise otherwise (the same bytes either way). Afterwards v0..a1 hold the last step's words.
void func_088EED18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = G[4];
    G[2] = word(rt, self);
    G[3] = self + 8u;
    if (G[2] == 0u) return;
    const bool flagged = load8(self + 0x88u) != 0u;
    const std::uint32_t source = flagged ? self + 8u : self + 0x48u;
    const std::uint32_t dest = flagged ? self + 0x48u : self + 8u;
    const std::uint32_t end = source + 0x40u;
    const bool aligned = ((source | dest) & 3u) == 0u;
    const auto read_word = [&rt, aligned](std::uint32_t address) -> std::uint32_t {
        if (aligned) return word(rt, address);
        std::uint32_t value = 0u;
        for (unsigned b = 0; b < 4u; ++b) value |= static_cast<std::uint32_t>(load8(address + b)) << (8u * b);
        return value;
    };
    const auto write_word = [&rt, aligned](std::uint32_t address, std::uint32_t value) {
        if (aligned) {
            put(rt, address, value);
            return;
        }
        for (unsigned b = 0; b < 4u; ++b) store8(address + b, value >> (8u * b));
    };
    std::uint32_t from = source;
    std::uint32_t to = dest;
    std::uint32_t words[4] = {0u, 0u, 0u, 0u};
    do {
        for (unsigned i = 0; i < 4u; ++i) words[i] = read_word(from + 4u * i);
        for (unsigned i = 0; i < 4u; ++i) write_word(to + 4u * i, words[i]);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    G[2] = words[0];
    G[3] = words[1];
    G[4] = words[2];
    G[5] = words[3];
    G[6] = to;
    G[7] = from;
    G[8] = end;
}
// Copies a 0x40-byte block (four 16-byte steps) between the object at a0 and the block its word +0 points to, but only when
// that pointer is not zero (otherwise v1 = 0, a2 = 0 and nothing else changes). The byte at +0x88 picks the direction:
// nonzero copies from the pointer to +8, zero copies from +8 to the pointer. Each step reads its 16 bytes before it writes
// them; word-wise when both addresses are word-aligned, byte-wise otherwise (the same bytes either way). Afterwards
// v0..a1 hold the last step's words.
void func_088EEDD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = G[4];
    G[3] = word(rt, self);
    G[6] = G[3];
    if (G[3] == 0u) return;
    const std::uint32_t pointer = G[3];
    const bool flagged = load8(self + 0x88u) != 0u;
    const std::uint32_t source = flagged ? pointer : self + 8u;
    const std::uint32_t dest = flagged ? self + 8u : pointer;
    const std::uint32_t end = source + 0x40u;
    const bool aligned = ((source | dest) & 3u) == 0u;
    const auto read_word = [&rt, aligned](std::uint32_t address) -> std::uint32_t {
        if (aligned) return word(rt, address);
        std::uint32_t value = 0u;
        for (unsigned b = 0; b < 4u; ++b) value |= static_cast<std::uint32_t>(load8(address + b)) << (8u * b);
        return value;
    };
    const auto write_word = [&rt, aligned](std::uint32_t address, std::uint32_t value) {
        if (aligned) {
            put(rt, address, value);
            return;
        }
        for (unsigned b = 0; b < 4u; ++b) store8(address + b, value >> (8u * b));
    };
    std::uint32_t from = source;
    std::uint32_t to = dest;
    std::uint32_t words[4] = {0u, 0u, 0u, 0u};
    do {
        for (unsigned i = 0; i < 4u; ++i) words[i] = read_word(from + 4u * i);
        for (unsigned i = 0; i < 4u; ++i) write_word(to + 4u * i, words[i]);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    G[2] = words[0];
    G[3] = words[1];
    G[4] = words[2];
    G[5] = words[3];
    G[6] = to;
    G[7] = from;
    G[8] = end;
}
// Reduces the point (f12, f13) to a ratio of its smaller to its larger absolute coordinate; a zero larger coordinate returns
// f0 = 0 at once. Index bits: 4 when |x| < |y|, 1 when x < 0, 2 when y < 0. 0x08B65F0C runs once, then f0 = (word at
// 0x08CDD7C4 + 4 * index) + ratio * (word at 0x08CDD7A4 + 4 * index) as floats.
void func_088F7A88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.fpr[1] = std::fabs(ctx.fpr[12]);
        ctx.fpr[3] = ctx.fpr[12];
        ctx.fpr[12] = std::fabs(ctx.fpr[13]);
        const bool steep = ctx.fpr[1] < ctx.fpr[12];
        ctx.fpr[0] = 0.0f;
        bool zero = false;
        if (steep) {
            G[17] = 4u;
            if (ctx.fpr[12] == ctx.fpr[0]) zero = true;
            else ctx.fpr[12] = ctx.fpr[1] / ctx.fpr[12];
        } else {
            G[17] = 0u;
            if (ctx.fpr[1] == ctx.fpr[0]) zero = true;
            else ctx.fpr[12] = ctx.fpr[12] / ctx.fpr[1];
        }
        if (!zero) {
            if (ctx.fpr[3] < ctx.fpr[0]) G[17] |= 1u;
            if (ctx.fpr[13] < ctx.fpr[0]) G[17] |= 2u;
            G[16] = 0x08CE0000u;
            call_here(rt, ctx, 0x08B65F0Cu);
            G[2] = 0x08CE0000u;
            G[17] <<= 2;
            G[16] = 0x08CDD7C4u;
            G[2] = 0x08CDD7A4u;
            G[16] = G[17] + G[16];
            G[17] = G[17] + G[2];
            ctx.fpr[1] = float_at(rt, G[17]);
            ctx.fpr[2] = float_at(rt, G[16]);
            ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]);
            ctx.fpr[0] = ctx.fpr[2] + ctx.fpr[0];
        }
    }
    G[16] = s0;
    G[17] = s1;
}
void func_0893A55C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 wanted_first = ctx.gpr[5];
    const u32 wanted_second = ctx.gpr[6];
    const s32 count = static_cast<s32>(word(rt, self + 8u));
    ctx.gpr[2] = 0xFFFFFFFFu;
    if (count <= 0) return;
    // The first index whose three keys equal (any, wanted_first, wanted_second); a key of -1 means unused.
    for (u32 index = 0u; static_cast<s32>(index) != count; ++index) {
        const u32 first = word(rt, call_set(rt, ctx, 0x0893A104u, {self, index}));
        if (first == 0xFFFFFFFFu) continue;
        if (word(rt, call_set(rt, ctx, 0x0893A0D0u, {self, index})) != wanted_first) continue;
        if (word(rt, call_set(rt, ctx, 0x0893A3A4u, {self, index})) != wanted_second) continue;
        ctx.gpr[2] = index;
        return;
    }
    ctx.gpr[2] = 0xFFFFFFFFu;
}
// Reads the object at [a0+8]. Its signed byte +0x510 chooses one of three paths: nonzero (path 0, a1 = 0); zero with the float at
// +0x6C4 above 0.2778 or the float at +0x534 above 0 (path 1, a1 = 1); otherwise path 2, which does nothing. Paths 0 and 1 call
// 0x0895DCAC on the object when the byte at +0x5F8 is zero (path 1) or nonzero (path 0); then 0x0895BBC4 with the word at
// [a0+0xC] + 0x270, and when it answers nonzero the byte at +0x5F9 becomes 2. Paths 0 and 1 without a call return unchanged.
void func_0894A01C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        G[17] = self;
        const std::uint32_t object = word(rt, self + 8u);
        G[16] = object;
        G[2] = sext(load8(object + 0x510u), 8);
        G[3] = load8(object + 0x5F8u);
        int path = 2;
        if (G[2] != 0u) {
            path = 0;
        } else {
            ctx.fpr[2] = float_at(rt, object + 0x6C4u);
            G[1] = 0x3E8E38E4u;
            ctx.fpr[0] = std::bit_cast<float>(G[1]);
            const bool above_low = ctx.fpr[0] < ctx.fpr[2];
            ctx.fpr[0] = 0.0f;
            if (above_low) {
                path = 1;
            } else {
                ctx.fpr[1] = float_at(rt, object + 0x534u);
                if (ctx.fpr[0] < ctx.fpr[1]) {
                    path = 1;
                } else {
                    G[1] = 0xBE8E38E4u;
                    ctx.fpr[0] = std::bit_cast<float>(G[1]);
                    path = ctx.fpr[2] < ctx.fpr[0] ? 0 : 2;
                }
            }
        }
        bool call = false;
        if (path == 1) {
            G[5] = 1u;
            call = G[3] == 0u;
        } else if (path == 0) {
            G[5] = 0u;
            call = G[3] != 0u;
        }
        if (call) {
            G[4] = G[17];
            call_here(rt, ctx, 0x0895DCACu);
            G[4] = word(rt, G[17] + 0xCu) + 0x270u;
            call_here(rt, ctx, 0x0895BBC4u);
            const bool answered = G[2] != 0u;
            G[2] = 2u;
            if (answered) store8(object + 0x5F9u, G[2]);
        }
    }
    G[16] = s0;
    G[17] = s1;
}
// Reads a value from the stream a1 into a frame byte: the stream's virtual +8 runs with (stream, descriptor, vtable), the
// descriptor holding the 0x08CCD9C0 tag. The read text is then released (0x08B60804 drops its reference and 0x08B8542C
// frees it at zero or below; nothing is freed for the shared empty string 0x08D74FD0), and the byte is stored at a0 + 0x34
// and + 0x35, with +0xC4 set to 1.
void func_08984AFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x30u);
        constexpr std::uint32_t kEmptyText = 0x08D74FD0u;
        const std::uint32_t self = G[4];
        const std::uint32_t stream = G[5];
        const std::uint32_t value = frame.at(1u);
        const std::uint32_t descriptor = frame.at(4u);
        const std::uint32_t text = frame.at(8u);
        G[16] = kEmptyText;
        G[18] = self;
        G[2] = kEmptyText + 0xCu;
        G[3] = value;
        G[4] = stream;
        G[6] = word(rt, stream);
        put(rt, text, G[2]);
        G[2] = 0xFFFFFFFFu;
        put(rt, text + 4u, G[2]);
        G[2] = 0x08CCD9C0u;
        put(rt, text + 8u, G[3]);
        put(rt, descriptor, G[2]);
        G[2] = word(rt, G[6] + 8u);
        G[5] = descriptor;
        call_here(rt, ctx, G[2]);
        const std::uint32_t data = word(rt, text);
        G[3] = data;
        G[2] = 0x08CCD990u;
        const std::uint32_t representation = data - 0xCu;
        G[17] = representation;
        G[5] = 0xFFFFFFFFu;
        put(rt, descriptor, G[2]);
        G[4] = data - 4u;
        if (representation != G[16]) {
            call_here(rt, ctx, 0x08B60804u);
            G[4] = representation;
            G[5] = frame.at(0u);
            if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
        }
        G[3] = load8(value);
        G[2] = 1u;
        store8(self + 0xC4u, G[2]);
        store8(self + 0x35u, G[3]);
        store8(self + 0x34u, G[3]);
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Only the case a0 == 1 with a1 == 0xFFFF does anything: 0x08A92114 runs, then 0x0897D534, then the pair of words at
// 0x08C8C914 (+0 and +4) are copied to a frame slot and 0x08BFD208 takes the slot as its a2. The other arguments are the
// table and string addresses the original sets up before each call; nothing else changes.
void func_089B35BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x20u);
        G[2] = 1u;
        G[3] = G[5];
        if (G[4] == 1u) {
            G[16] = 0x08CA0000u;
            G[4] = 0x08CF4B78u;
            G[7] = 0x089B3418u;
            G[8] = 0x089B3CD8u;
            G[9] = 0x089B343Cu;
            G[2] = 0xFFFFu;
            G[5] = 0x08CA5630u;
            G[6] = 0x130u;
            G[17] = 0x08CF0000u;
            if (G[3] == G[2]) {
                call_here(rt, ctx, 0x08A92114u);
                G[6] = 0x089B437Cu;
                G[7] = 0x089B3A58u;
                G[5] = 0x08CA5630u;
                G[4] = 0x08CF4B68u;
                call_here(rt, ctx, 0x0897D534u);
                G[3] = 0x08C90000u;
                G[2] = 0x08C8C914u;
                G[9] = word(rt, G[2] + 4u);
                G[8] = word(rt, 0x08C8C914u);
                G[4] = 0x08CF4B94u;
                G[5] = 0x08CA563Cu;
                G[7] = 0x08CF4B68u;
                G[6] = frame.at(0u);
                put(rt, frame.at(0u), G[8]);
                put(rt, frame.at(4u), G[9]);
                call_here(rt, ctx, 0x08BFD208u);
            }
        }
    }
    G[16] = s0;
    G[17] = s1;
}
// Reads a value from the stream a1 into a frame byte, exactly as 08984AFC does (tag 0x08CCD9C0, text released through
// 0x08B60804 / 0x08B8542C, the shared empty string 0x08D74FD0 is never freed). Then the byte is tested: when it is nonzero,
// 0x089BCF5C runs with a0 = the object (a0 at entry).
void func_089BE26C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x30u);
        constexpr std::uint32_t kEmptyText = 0x08D74FD0u;
        const std::uint32_t self = G[4];
        const std::uint32_t stream = G[5];
        const std::uint32_t value = frame.at(1u);
        const std::uint32_t descriptor = frame.at(4u);
        const std::uint32_t text = frame.at(8u);
        G[16] = kEmptyText;
        G[18] = self;
        G[2] = kEmptyText + 0xCu;
        G[3] = value;
        G[4] = stream;
        G[6] = word(rt, stream);
        put(rt, text, G[2]);
        G[2] = 0xFFFFFFFFu;
        put(rt, text + 4u, G[2]);
        G[2] = 0x08CCD9C0u;
        put(rt, text + 8u, G[3]);
        put(rt, descriptor, G[2]);
        G[2] = word(rt, G[6] + 8u);
        G[5] = descriptor;
        call_here(rt, ctx, G[2]);
        const std::uint32_t data = word(rt, text);
        G[3] = data;
        G[2] = 0x08CCD990u;
        const std::uint32_t representation = data - 0xCu;
        G[17] = representation;
        G[5] = 0xFFFFFFFFu;
        put(rt, descriptor, G[2]);
        G[4] = data - 4u;
        if (representation != G[16]) {
            call_here(rt, ctx, 0x08B60804u);
            G[4] = representation;
            G[5] = frame.at(0u);
            if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
        }
        G[2] = load8(value);
        G[4] = G[18];
        if (G[2] != 0u) call_here(rt, ctx, 0x089BCF5Cu);
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Reads a value from the stream a1 into a frame byte, exactly as 08984AFC does (tag 0x08CCD9C0, text released through
// 0x08B60804 / 0x08B8542C, the shared empty string 0x08D74FD0 is never freed). Then bit 4 of the word at a0 + 0x150 becomes
// (byte != 0), the other bits stay.
void func_089EBE18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x30u);
        constexpr std::uint32_t kEmptyText = 0x08D74FD0u;
        const std::uint32_t self = G[4];
        const std::uint32_t stream = G[5];
        const std::uint32_t value = frame.at(1u);
        const std::uint32_t descriptor = frame.at(4u);
        const std::uint32_t text = frame.at(8u);
        G[16] = kEmptyText;
        G[18] = self;
        G[2] = kEmptyText + 0xCu;
        G[3] = value;
        G[4] = stream;
        G[6] = word(rt, stream);
        put(rt, text, G[2]);
        G[2] = 0xFFFFFFFFu;
        put(rt, text + 4u, G[2]);
        G[2] = 0x08CCD9C0u;
        put(rt, text + 8u, G[3]);
        put(rt, descriptor, G[2]);
        G[2] = word(rt, G[6] + 8u);
        G[5] = descriptor;
        call_here(rt, ctx, G[2]);
        const std::uint32_t data = word(rt, text);
        G[3] = data;
        G[2] = 0x08CCD990u;
        const std::uint32_t representation = data - 0xCu;
        G[17] = representation;
        G[5] = 0xFFFFFFFFu;
        put(rt, descriptor, G[2]);
        G[4] = data - 4u;
        if (representation != G[16]) {
            call_here(rt, ctx, 0x08B60804u);
            G[4] = representation;
            G[5] = frame.at(0u);
            if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
        }
        G[2] = load8(value);
        G[3] = word(rt, self + 0x150u);
        G[2] = G[2] != 0u ? 1u : 0u;
        G[3] = (G[3] & 0xFFFFFFEFu) | (G[2] << 4);
        put(rt, self + 0x150u, G[3]);
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
void func_089EBF78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_bool_stream(rt, ctx, 0x150u, 3u); }
void func_089EC038(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_bool_stream(rt, ctx, 0x150u, 2u); }
// When the object's word +0xA4 is set, 0x08A4DD4C runs first. A 0x30-byte record is then built in the frame: 0x08B10204 fills
// the 0x40-byte buffer at sp+0x40 from a1 (a2 = 1), and its three 16-byte steps are copied to sp+0 plus the buffer's tail
// (+8, +0, +4). When the frame word at sp+0x20 is nonzero, 0x08A4DD6C runs on it and the word is stored at object +0xA4.
// v0 = 0.
void func_08A4DDB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x90u);
        G[18] = G[4];
        G[2] = word(rt, G[4] + 0xA4u);
        G[17] = G[5];
        if (G[2] != 0u) call_here(rt, ctx, 0x08A4DD4Cu);
        G[16] = frame.at(0x40u);
        G[6] = 1u;
        G[5] = G[17];
        G[4] = G[16];
        call_here(rt, ctx, 0x08B10204u);
        std::uint32_t from = G[16];
        std::uint32_t to = frame.at(0u);
        const std::uint32_t stop = frame.at(0x70u);
        std::uint32_t last = 0u;
        do {
            const std::uint32_t w0 = word(rt, from);
            const std::uint32_t w1 = word(rt, from + 4u);
            const std::uint32_t w2 = word(rt, from + 8u);
            last = word(rt, from + 0xCu);
            put(rt, to, w0);
            put(rt, to + 4u, w1);
            put(rt, to + 8u, w2);
            put(rt, to + 0xCu, last);
            from += 0x10u;
            to += 0x10u;
        } while (from != stop);
        G[5] = last;
        G[6] = to;
        const std::uint32_t tail0 = word(rt, stop);
        const std::uint32_t tail1 = word(rt, stop + 4u);
        const std::uint32_t tail2 = word(rt, stop + 8u);
        put(rt, to + 8u, tail2);
        put(rt, to, tail0);
        put(rt, to + 4u, tail1);
        G[3] = tail0;
        G[4] = tail1;
        G[2] = tail2;
        G[16] = word(rt, frame.at(0x20u));
        if (G[16] != 0u) {
            G[4] = G[16];
            call_here(rt, ctx, 0x08A4DD6Cu);
            put(rt, G[18] + 0xA4u, G[16]);
        }
        G[2] = 0u;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Builds a 0x50-byte frame, calls 0x08A4DEC8 on the frame with a1 = the object (a0) and a2 = the flag (a3 & 0xFF, inverted),
// then sets the object's word +0x70 to -1 and chooses by the word at +0x58 (bit 0x1000): set calls 0x08B36358 (a1 = a1 of the
// caller, a2 = a2 of the caller), clear calls 0x08B35F60 and then 0x08A4E084 with its result as a2. Last 0x08A4E6F4 runs on the
// object with a2 = the inverted flag and a1 = 0, then 0x08A4DF28 on the frame; v0 = the first call's result.
void func_08A4E634(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    const std::uint32_t s2 = G[18];
    const std::uint32_t s3 = G[19];
    {
        GuestFrame frame(ctx, 0x50u);
        G[7] &= 0xFFu;
        G[19] = G[7] ^ 1u;
        G[17] = G[4];
        G[4] = frame.at(0u);
        G[18] = G[5];
        G[5] = G[17];
        G[16] = G[6];
        G[6] = G[19];
        call_here(rt, ctx, 0x08A4DEC8u);
        G[2] = 0xFFFFFFFFu;
        G[3] = word(rt, G[17] + 0x58u);
        G[5] = G[18];
        G[6] = G[16];
        G[3] &= 0x1000u;
        G[4] = frame.at(0u);
        put(rt, G[17] + 0x70u, G[2]);
        if (G[3] != 0u) {
            call_here(rt, ctx, 0x08B36358u);
            G[16] = G[2];
        } else {
            G[4] = G[18];
            call_here(rt, ctx, 0x08B35F60u);
            G[6] = G[2];
            G[4] = frame.at(0u);
            G[5] = G[18];
            call_here(rt, ctx, 0x08A4E084u);
            G[16] = G[2];
        }
        G[6] = G[19];
        G[4] = G[17];
        G[5] = 0u;
        call_here(rt, ctx, 0x08A4E6F4u);
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A4DF28u);
        G[2] = G[16];
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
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
void func_08A7372C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[18] = G[4]; G[4] = 0x08CB0BA8u; G[19] = G[5]; G[17] = G[7]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17]); G[4] = 0x08CB0BA8u; G[17] = sext(load16(G[18] + 0x14u), 16); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); { const std::int32_t dividend = static_cast<std::int32_t>(G[17]); const std::int32_t divisor = static_cast<std::int32_t>(G[2]); if (divisor == 0) { ctx.lo = dividend >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = static_cast<std::uint32_t>(dividend); } else if (dividend == static_cast<std::int32_t>(0x80000000u) && divisor == -1) { ctx.lo = 0x80000000u; ctx.hi = 0u; } else { ctx.lo = static_cast<std::uint32_t>(dividend / divisor); ctx.hi = static_cast<std::uint32_t>(dividend % divisor); } } G[4] = frame.at(0u); G[2] = ctx.lo; G[5] = G[2]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A964A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[18] = G[4]; G[4] = 0x08CB21E8u; G[19] = G[5]; G[17] = G[7]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17]); G[4] = 0x08CB21E8u; G[17] = sext(load8(G[18] + 0x14u), 8); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); { const std::int32_t dividend = static_cast<std::int32_t>(G[17]); const std::int32_t divisor = static_cast<std::int32_t>(G[2]); if (divisor == 0) { ctx.lo = dividend >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = static_cast<std::uint32_t>(dividend); } else if (dividend == static_cast<std::int32_t>(0x80000000u) && divisor == -1) { ctx.lo = 0x80000000u; ctx.hi = 0u; } else { ctx.lo = static_cast<std::uint32_t>(dividend / divisor); ctx.hi = static_cast<std::uint32_t>(dividend % divisor); } } G[4] = frame.at(0u); G[2] = ctx.lo; G[5] = G[2]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08AB060C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[18] = G[4]; G[4] = 0x08CB3A78u; G[19] = G[5]; G[17] = G[7]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17]); G[4] = 0x08CB3A78u; G[17] = load16(G[18] + 0x14u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); if (G[2] == 0u) { ctx.lo = 0xFFFFFFFFu; ctx.hi = G[17]; } else { ctx.lo = G[17] / G[2]; ctx.hi = G[17] % G[2]; } G[4] = frame.at(0u); G[2] = ctx.lo; G[5] = G[2]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08AB1D90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[18] = G[4]; G[4] = 0x08CB3AF0u; G[19] = G[5]; G[17] = G[7]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17]); G[4] = 0x08CB3AF0u; G[17] = load8(G[18] + 0x14u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); if (G[2] == 0u) { ctx.lo = 0xFFFFFFFFu; ctx.hi = G[17]; } else { ctx.lo = G[17] / G[2]; ctx.hi = G[17] % G[2]; } G[4] = frame.at(0u); G[2] = ctx.lo; G[5] = G[2]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A9ABA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4] + 0x14u; G[16] = G[4]; G[4] = frame.at(0u); G[20] = G[5]; call_here(rt, ctx, 0x08A76AA0u); G[3] = word(rt, G[16] + 0x14u); G[2] = word(rt, G[19] + 4u); G[2] -= G[3]; G[18] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 2); G[17] = 0u; if (static_cast<std::int32_t>(G[18]) > 0) { G[21] = 0x08CB0000u; do { G[16] = word(rt, G[20]); G[4] = 0x08CB2328u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[3] = word(rt, G[19]); G[7] = G[17] << 2; G[8] = word(rt, G[2] + 0xCCu); G[17] += 1u; G[4] = G[16]; G[7] = G[3] + G[7]; G[5] = frame.at(0u); G[6] = 1u; call_here(rt, ctx, G[8]); } while (G[18] != G[17]); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08ABF30C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 table = self + 0x1Cu;
    const u32 tail = table + 0x100u;
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, self, 0x08CD6390u);
        ctx.fpr[0] = 1.0f;
        put_float(rt, self + 8u, 1.0f);
        put(rt, self + 4u, 0u);
        for (u32 row = 0u; row < 0x10u; ++row) {
            for (u32 column = 0u; column < 4u; ++column) put(rt, table + 0x10u * row + 4u * column, 0u);
        }
        call_set(rt, ctx, 0x08B28DCCu, {tail});
        call_set(rt, ctx, 0x08ABF694u, {self + 0x144u});
        put(rt, self + 0x154u, 0u);
        call_set(rt, ctx, 0x08B344E0u, {tail});
        for (u32 row = 0u; row < 0x10u; ++row) put(rt, table + 0x10u * row, value);
        ctx.gpr[2] = tail;
        ctx.gpr[4] = tail;
    }
    jump(ctx, 0x08B3457Cu);
}
void func_08AEC800(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = 0x08D40000u; G[17] = 0x08D41AD0u; G[16] = G[4]; G[2] = sext(load8(G[4] + 0x34u), 8); G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08C7AB38u); G[4] = 0x2710u; call_here(rt, ctx, 0x08C7A988u); G[3] = 0xFFFFFFFFu; store8(G[16] + 0x34u, G[3]); G[5] = 1u; G[6] = 0u; G[4] = word(rt, G[17] + 0x474u); call_here(rt, ctx, 0x08C7AA20u); G[4] = sext(load16(G[16] + 0x30u), 16); if (G[4] == 0x1000u) { G[2] = word(rt, G[17] + 0x48Cu) - 1u; put(rt, G[17] + 0x48Cu, G[2]); } else if (G[4] == 0x1001u) { G[2] = word(rt, G[17] + 0x488u) - 1u; put(rt, G[17] + 0x488u, G[2]); } G[2] = 0x08D41AD0u; G[4] = word(rt, G[2] + 0x474u); G[5] = 1u; call_here(rt, ctx, 0x08C7AA08u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B0EFAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x210u); G[18] = frame.at(0xF8u); G[16] = G[4]; G[4] = frame.at(0u); G[19] = 4u; G[17] = G[5]; call_here(rt, ctx, 0x08B0E0CCu); G[4] = G[18]; call_here(rt, ctx, 0x08B0E0CCu); G[5] = G[16]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B0EA48u); G[16] = G[2]; G[5] = G[17]; G[4] = G[18]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B0EA48u); G[17] = G[2]; G[4] = G[16]; if (G[2] != 0u) { G[2] = 7u; put(rt, G[16] + 0x7Cu, G[2]); put(rt, G[16] + 0xA0u, G[17]); call_here(rt, ctx, 0x08B0DE3Cu); G[4] = G[17]; G[19] = word(rt, G[16] + 0xA8u); call_here(rt, ctx, 0x08B0EA58u); G[4] = G[16]; } call_here(rt, ctx, 0x08B0EA58u); } G[4] = G[18]; call_here(rt, ctx, 0x08B0DDF0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B0DDF0u); G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B1E528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = 0x08D70000u; G[17] = frame.at(4u); G[16] = G[4]; G[4] = 0x08D68B00u; call_here(rt, ctx, 0x08B344E0u); G[5] = G[16]; G[4] = G[17]; G[6] = frame.at(1u); call_here(rt, ctx, 0x08C74A68u); G[4] = 0x08D68AE8u; G[5] = G[17]; call_here(rt, ctx, 0x08C4E950u); G[3] = G[2]; G[2] = word(rt, frame.at(4u)); G[5] = 0xFFFFFFFFu; G[4] = G[2] - 4u; G[16] = G[2] - 0xCu; G[2] = 0x08D68AECu; G[17] = 0u; if (G[3] != G[2]) G[17] = word(rt, G[3] + 0x14u); G[2] = 0x08D77498u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08C74884u); } G[4] = 0x08D68B00u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B29798(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    u32 data = ctx.gpr[5];
    u32 length = ctx.gpr[6];
    const u32 stream = frame.at(0u);
    // XORs `data` with the key stream the callee leaves at frame + 0 (0x40 bytes per block); the last block may be shorter.
    for (;;) {
        call_set(rt, ctx, 0x08B2936Cu, {self, stream});
        call_set(rt, ctx, 0x08B29348u, {self});
        ctx.gpr[2] = length < 0x41u ? 1u : 0u;
        if (length < 0x41u) {
            for (u32 index = 0u; index < length; ++index) {
                ctx.gpr[2] = stream + index;
                store8(data + index, load8(data + index) ^ load8(stream + index));
            }
            return;
        }
        for (u32 index = 0u; index < 0x40u; ++index) {
            ctx.gpr[2] = load8(data + index) ^ load8(stream + index);
            store8(data + index, ctx.gpr[2]);
        }
        data += 0x40u;
        length -= 0x40u;
    }
}
void func_08B2F5D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[20] = G[4] + 0x8FCu; G[9] = 0u; G[19] = 0x10u; G[18] = 1u; G[16] = G[4]; G[4] = G[20]; G[17] = G[16] + 0x9C0u; G[2] = (load8(G[5]) | (load8(G[5] + 1u) << 8) | (load8(G[5] + 2u) << 16) | (load8(G[5] + 3u) << 24)); G[6] = load8(G[5] + 5u); G[3] = load8(G[5] + 4u); put(rt, frame.at(4u), G[9]); put(rt, frame.at(0u), G[2]); store8(frame.at(4u), G[3]); store8(frame.at(5u), G[6]); call_here(rt, ctx, 0x08B344E0u); do { G[3] = word(rt, G[16] + 0x9C0u); G[2] = word(rt, frame.at(0u)); G[18] += 1u; if (G[3] == G[2]) { G[3] = word(rt, G[16] + 0x9C4u); G[2] = word(rt, frame.at(4u)); G[4] = G[17]; G[5] = 0u; G[6] = 0x98u; if (G[3] == G[2]) call_here(rt, ctx, 0x08B36018u); } G[17] += 0x98u; G[16] += 0x98u; } while (G[18] != G[19]); G[4] = G[20]; call_here(rt, ctx, 0x08B3457Cu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08B38B40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[6]; G[16] = G[4]; put(rt, G[5], 0u); put(rt, G[6], 0u); call_here(rt, ctx, 0x08B38A84u); G[4] = G[16]; G[3] = 0xEu; if (G[2] != 0u) { call_here(rt, ctx, 0x08B38A14u); G[3] = G[2]; G[2] = 0xFFFFFFFFu; bool fail = false; if (G[3] == G[2]) { G[2] = 0x2Cu; fail = true; } else { G[2] = 0x2Cu; G[5] = G[17]; G[4] = G[16]; if (G[3] != G[2]) { G[2] = word(rt, G[18]); put(rt, G[17], G[2]); call_here(rt, ctx, 0x08B388FCu); } else { call_here(rt, ctx, 0x08B38A84u); if (G[2] == 0u) fail = true; } } if (!fail) { G[4] = G[16]; call_here(rt, ctx, 0x08B38A14u); G[4] = G[2]; G[2] = 0xFFFFFFFFu; G[3] = 5u; if (G[4] != G[2]) { G[2] = 0x7Du; if (G[4] != G[2]) G[3] = 0xEu; } else G[3] = 0xEu; } else G[3] = 0xEu; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B429D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x70u); G[20] = G[7]; G[19] = G[6]; G[18] = G[8] & 0xFFu; G[17] = G[5]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xA4u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[4] = G[16]; bool ok = false; if (G[2] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xA0u); call_here(rt, ctx, G[2]); G[4] = frame.at(0u); if (G[2] == 0u) { call_here(rt, ctx, 0x08B3F478u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B4043Cu); G[4] = G[16]; G[6] = G[17]; G[7] = G[19]; G[8] = G[20]; G[9] = G[18]; G[5] = frame.at(0u); if (G[2] != 0u) { call_here(rt, ctx, 0x08B40950u); ok = true; } } } if (!ok) G[2] = 0u; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08B47588(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 0xFFFFFFFFu; G[18] = G[4]; G[17] = 7u; call_here(rt, ctx, 0x08B485C8u); G[2] = 0x08CDAAB8u; put(rt, G[18], G[2]); G[4] = G[18] + 0x48u; call_here(rt, ctx, 0x08B28DCCu); G[4] = G[18] + 0x76u; call_here(rt, ctx, 0x08B3FA98u); store8(G[18] + 0x8Cu, 0u); call_here(rt, ctx, 0x08B2E05Cu); G[16] = G[18] + 0x489Cu; put(rt, G[18] + 0x4890u, G[2]); G[2] = 0xFFFFFFFFu; put(rt, G[18] + 0x4894u, G[3]); put(rt, G[18] + 0x4898u, G[2]); do { G[4] = G[16]; G[17] -= 1u; call_here(rt, ctx, 0x08B3FA98u); G[16] += 0x16u; } while (G[17] != G[19]); G[4] = G[18] + 0x2Cu; call_here(rt, ctx, 0x08B1FDA4u); G[2] = G[18] + 0x70u; store8(G[18] + 0x70u, 0u); G[4] = G[18] + 0x8Du; G[5] = 0u; store8(G[2] + 5u, 0u); G[6] = 0x4800u; store8(G[2] + 1u, 0u); store8(G[2] + 2u, 0u); store8(G[2] + 3u, 0u); store8(G[2] + 4u, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B36018u); }
void func_08B92790(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[5] - 1u; G[2] = (G[3] >> 31) + G[3]; G[10] = G[4]; G[3] = G[5] << 3; G[4] = (static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u); G[8] = G[5]; ctx.fpr[1] = float_at(rt, G[7]); G[9] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[5] = G[3] + G[10]; G[12] = word(rt, G[7] + 4u); if (G[4] != 0u) { G[2] = G[9] << 3; for (;;) { G[5] = G[10] + G[2]; ctx.fpr[0] = float_at(rt, G[5]); G[3] = G[9] - 1u; G[2] = G[3] >> 31; G[4] = (G[8] << 3) + G[10]; G[2] += G[3]; G[11] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); bool move = false; if (ctx.fpr[0] < ctx.fpr[1]) move = true; else if (ctx.fpr[1] < ctx.fpr[0]) { G[2] = G[8] << 3; G[5] = G[2] + G[10]; break; } else { G[7] = word(rt, G[5] + 4u); G[2] = (static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[12]) ? 1u : 0u); if (G[2] != 0u) move = true; else { G[5] = G[4]; break; } } if (move) { G[7] = word(rt, G[5] + 4u); G[3] = word(rt, G[5]); G[2] = (static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[9]) ? 1u : 0u); G[8] = G[9]; put(rt, G[4] + 4u, G[7]); G[9] = G[11]; put(rt, G[4], G[3]); if (G[2] == 0u) break; G[2] = G[9] << 3; } } } put_float(rt, G[5], ctx.fpr[1]); put(rt, G[5] + 4u, G[12]); }
void func_08BBE958(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[4] = 0x28u; G[19] = G[5]; G[16] = G[6]; call_here(rt, ctx, 0x08B35DA0u); G[17] = G[2] + 8u; G[18] = G[2]; if (G[17] != 0u) { G[4] = G[17]; G[5] = G[16]; call_here(rt, ctx, 0x08B9432Cu); G[2] = word(rt, G[16] + 4u); G[3] = word(rt, G[16] + 8u); put(rt, G[18] + 0xCu, G[2]); put(rt, G[18] + 0x10u, G[3]); if (G[3] != 0u) { G[3] += 8u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[2] = load16(G[16] + 0x1Cu); G[4] = word(rt, G[16] + 0x10u); G[5] = word(rt, G[16] + 0x14u); G[6] = word(rt, G[16] + 0x18u); G[3] = load8(G[16] + 0xCu); store16(G[17] + 0x1Cu, G[2]); store8(G[17] + 0xCu, G[3]); put(rt, G[17] + 0x10u, G[4]); put(rt, G[17] + 0x14u, G[5]); put(rt, G[17] + 0x18u, G[6]); } G[5] = G[19]; G[4] = G[18]; call_here(rt, ctx, 0x08B5C078u); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08BE7828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[20] = G[5]; G[17] = G[6]; if (G[5] != G[4]) { G[16] = G[4]; G[18] = G[4]; G[21] = G[6] + 0x20u; G[19] = G[6] + 0x30u; do { G[2] = word(rt, G[17] + 4u); G[3] = word(rt, G[17] + 8u); ctx.fpr[0] = float_at(rt, G[17] + 0xCu); ctx.fpr[1] = float_at(rt, G[17] + 0x10u); ctx.fpr[2] = float_at(rt, G[17] + 0x14u); ctx.fpr[3] = float_at(rt, G[17] + 0x18u); ctx.fpr[4] = float_at(rt, G[17] + 0x1Cu); G[4] = G[16] + 0x20u; put(rt, G[16] + 4u, G[2]); G[5] = G[21]; G[18] += 0x40u; put(rt, G[16] + 8u, G[3]); put_float(rt, G[16] + 0xCu, ctx.fpr[0]); put_float(rt, G[16] + 0x10u, ctx.fpr[1]); put_float(rt, G[16] + 0x14u, ctx.fpr[2]); put_float(rt, G[16] + 0x18u, ctx.fpr[3]); put_float(rt, G[16] + 0x1Cu, ctx.fpr[4]); call_here(rt, ctx, 0x089FB570u); G[4] = G[16] + 0x30u; G[5] = G[19]; G[16] = G[18]; call_here(rt, ctx, 0x089FB570u); } while (G[20] != G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08C3EE20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[19] = G[6]; G[18] = G[5]; G[17] = G[4]; call_here(rt, ctx, 0x08C3E840u); G[2] = G[18] < G[19] ? 1u : 0u; G[4] = G[17]; if (G[2] != 0u) { G[2] = G[18] - G[17]; G[20] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 3); G[3] = G[18]; G[16] = G[18]; do { ctx.fpr[1] = float_at(rt, G[3] + 4u); ctx.fpr[0] = float_at(rt, G[17] + 4u); G[4] = G[17]; G[5] = 0u; G[6] = G[20]; G[7] = frame.at(0u); if (ctx.fpr[1] < ctx.fpr[0]) { G[2] = word(rt, G[3]); put_float(rt, frame.at(4u), ctx.fpr[1]); G[8] = word(rt, G[17]); put(rt, frame.at(0u), G[2]); G[3] = word(rt, G[17] + 4u); put(rt, G[16], G[8]); put(rt, G[16] + 4u, G[3]); call_here(rt, ctx, 0x08C3E6F0u); } G[16] += 8u; G[2] = G[16] < G[19] ? 1u : 0u; G[3] = G[16]; } while (G[2] != 0u); G[4] = G[17]; } G[5] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08C3ED78u); }
void func_08C4929C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[5] - 1u; G[3] = (G[2] >> 31) + G[2]; G[13] = G[4]; G[2] = G[5] << 1; G[4] = (static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u); G[10] = G[5]; G[7] = sext(G[7], 16); G[5] = word(rt, G[8]); G[11] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[12] = G[2] + G[13]; G[15] = word(rt, G[8] + 4u); if (G[4] != 0u) { G[3] = G[7] << 4; G[2] = G[7] << 8; G[14] = G[2] - G[3]; G[8] = G[5] << 2; for (;;) { G[2] = G[11] << 1; G[12] = G[2] + G[13]; G[9] = sext(load16(G[12]), 16); G[3] = word(rt, G[15]); G[5] = G[11] - 1u; G[4] = G[9] << 4; G[2] = G[9] << 8; G[2] -= G[4]; G[2] = G[3] + G[2]; G[3] = G[14] + G[3]; G[2] += G[8]; G[3] += G[8]; ctx.fpr[1] = float_at(rt, G[2] + 0x98u); ctx.fpr[0] = float_at(rt, G[3] + 0x98u); G[2] = G[5] >> 31; G[4] = (G[10] << 1) + G[13]; const bool stop = ctx.fpr[0] <= ctx.fpr[1]; G[2] += G[5]; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); if (stop) { G[12] = G[4]; break; } G[10] = G[11]; G[11] = G[2]; G[2] = (static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[10]) ? 1u : 0u); store16(G[4], G[9]); if (G[2] == 0u) break; } } store16(G[12], G[7]); }
void func_08C5518C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[2] = G[5]; G[21] = G[2] + 8u; G[19] = G[2] + 4u; G[18] = G[2] + 0xCu; G[17] = G[2] + 0x10u; G[16] = G[4]; G[20] = G[16] + 8u; G[3] = word(rt, G[5] + 4u); G[10] = word(rt, G[5]); G[5] = word(rt, G[5] + 0xCu); G[4] = word(rt, G[3] - 0xCu); put(rt, G[16] + 4u, 0u); G[4] = G[16] + G[4]; G[3] = word(rt, G[5] - 0xCu); G[7] = word(rt, G[10] - 0xCu); G[5] = word(rt, G[2] + 8u); G[8] = word(rt, G[2] + 0x10u); G[9] = word(rt, G[2] + 0x14u); G[3] = G[20] + G[3]; G[7] = G[16] + G[7]; put(rt, G[4], G[5]); G[5] = G[6]; put(rt, G[3], G[8]); put(rt, G[16], G[10]); put(rt, G[7], G[9]); G[3] = word(rt, G[16]); G[6] = word(rt, G[2] + 0x18u); G[4] = word(rt, G[3] - 0xCu); put(rt, G[16] + 8u, G[6]); G[4] = G[16] + G[4]; call_here(rt, ctx, 0x08C54A7Cu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08C74FAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = sext(G[8], 8); G[18] = G[5]; G[17] = G[4]; G[2] = word(rt, G[4]); G[3] = word(rt, G[2] - 0xCu); G[2] = 0x3FFFFFFCu; G[3] -= G[6]; G[2] -= G[3]; G[2] = G[2] < G[7] ? 1u : 0u; G[16] = G[7]; if (G[2] != 0u) { G[4] = 0x08CB58B8u; call_here(rt, ctx, 0x08B5ADDCu); } else { call_here(rt, ctx, 0x08C74B68u); G[2] = 1u; if (G[16] != 0u) { G[3] = word(rt, G[17]); G[5] = sext(G[19], 8); G[4] = G[3] + G[18]; if (G[16] == G[2]) store8(G[4], G[5]); else { G[6] = G[16]; call_here(rt, ctx, 0x08B36018u); } } G[2] = G[17]; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_213
} // namespace gt::game

#define HOT213(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_213::name, gt::ReturnKind::kind)
// HOT213(0x08877724u, func_08877724, Word);  // no comparable synthetic case yet
HOT213(0x088ED12Cu, func_088ED12C, Word);
HOT213(0x088FBE8Cu, func_088FBE8C, Word);
HOT213(0x08971A00u, func_08971A00, Word);
// HOT213(0x08975F1Cu, func_08975F1C, Word);  // no comparable synthetic case yet
HOT213(0x089CFDA0u, func_089CFDA0, Word);
HOT213(0x089EC0F8u, func_089EC0F8, Word);
HOT213(0x089EC1B8u, func_089EC1B8, Word);
HOT213(0x08AAEB30u, func_08AAEB30, Word);
// HOT213(0x08ACBDF0u, func_08ACBDF0, Word);  // no comparable synthetic case yet
// HOT213(0x08BEBBF8u, func_08BEBBF8, Word);  // no comparable synthetic case yet
// HOT213(0x088777E4u, func_088777E4, Word);  // no comparable synthetic case yet
// HOT213(0x088778A4u, func_088778A4, Word);  // no comparable synthetic case yet
HOT213(0x088ED1ECu, func_088ED1EC, Word);
HOT213(0x089004E4u, func_089004E4, Word);
HOT213(0x08906670u, func_08906670, Word);
HOT213(0x08971F10u, func_08971F10, Word);
HOT213(0x08975FDCu, func_08975FDC, Word);
HOT213(0x089E6460u, func_089E6460, Word);
HOT213(0x08A0AC10u, func_08A0AC10, Word);
HOT213(0x08A0A7ACu, func_08A0A7AC, Word);
HOT213(0x08AAEBF0u, func_08AAEBF0, Word);
// HOT213(0x08ACBEB0u, func_08ACBEB0, Word);  // no comparable synthetic case yet
// HOT213(0x08C08D5Cu, func_08C08D5C, Word);  // no comparable synthetic case yet
// HOT213(0x08C13170u, func_08C13170, Word);  // no comparable synthetic case yet
HOT213(0x0881AD9Cu, func_0881AD9C, Word);
HOT213(0x0883DB94u, func_0883DB94, Word);
HOT213(0x088455D4u, func_088455D4, Word);
// HOT213(0x088618E8u, func_088618E8, Word);  // no comparable synthetic case yet
HOT213(0x08866830u, func_08866830, Word);
// HOT213(0x088756F0u, func_088756F0, Word);  // no comparable synthetic case yet
// HOT213(0x088798D0u, func_088798D0, Word);  // no comparable synthetic case yet
HOT213(0x0887EB44u, func_0887EB44, Word);
HOT213(0x088AC5ACu, func_088AC5AC, Word);
HOT213(0x088B16E0u, func_088B16E0, Word);
HOT213(0x088C75C4u, func_088C75C4, Word);
HOT213(0x088C8070u, func_088C8070, Word);
HOT213(0x088DB208u, func_088DB208, Word);
HOT213(0x088EBFDCu, func_088EBFDC, Word);
HOT213(0x088EED18u, func_088EED18, Word);
HOT213(0x088EEDD8u, func_088EEDD8, Word);
HOT213(0x088F7A88u, func_088F7A88, Float);
HOT213(0x0893A55Cu, func_0893A55C, Word);
HOT213(0x0894A01Cu, func_0894A01C, Word);
HOT213(0x08984AFCu, func_08984AFC, Word);
HOT213(0x089B35BCu, func_089B35BC, Word);
HOT213(0x089BE26Cu, func_089BE26C, Word);
HOT213(0x089EBE18u, func_089EBE18, Word);
HOT213(0x089EBF78u, func_089EBF78, Word);
HOT213(0x089EC038u, func_089EC038, Word);
HOT213(0x08A4DDB8u, func_08A4DDB8, Word);
HOT213(0x08A4E634u, func_08A4E634, Word);
// HOT213(0x08A514DCu, func_08A514DC, Word);  // no comparable synthetic case yet
// HOT213(0x08A5FE6Cu, func_08A5FE6C, Word);  // no comparable synthetic case yet
// HOT213(0x08A7372Cu, func_08A7372C, Word);  // no comparable synthetic case yet
// HOT213(0x08A964A0u, func_08A964A0, Word);  // no comparable synthetic case yet
// HOT213(0x08AB060Cu, func_08AB060C, Word);  // no comparable synthetic case yet
// HOT213(0x08AB1D90u, func_08AB1D90, Word);  // no comparable synthetic case yet
HOT213(0x08A9ABA0u, func_08A9ABA0, Word);
HOT213(0x08ABF30Cu, func_08ABF30C, Word);
HOT213(0x08AEC800u, func_08AEC800, Word);
HOT213(0x08B0EFACu, func_08B0EFAC, Word);
HOT213(0x08B1E528u, func_08B1E528, Word);
HOT213(0x08B29798u, func_08B29798, Word);
HOT213(0x08B2F5D0u, func_08B2F5D0, Word);
HOT213(0x08B38B40u, func_08B38B40, Word);
HOT213(0x08B429D0u, func_08B429D0, Word);
HOT213(0x08B47588u, func_08B47588, Word);
HOT213(0x08B92790u, func_08B92790, Word);
HOT213(0x08BBE958u, func_08BBE958, Word);
HOT213(0x08BE7828u, func_08BE7828, Word);
HOT213(0x08C3EE20u, func_08C3EE20, Word);
HOT213(0x08C4929Cu, func_08C4929C, Word);
// HOT213(0x08C5518Cu, func_08C5518C, Word);  // no comparable synthetic case yet
HOT213(0x08C74FACu, func_08C74FAC, Word);
