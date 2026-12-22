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
// Reads a wide string from the stream a1 (tag 0x08CCDA08), then calls 0x08974698 with self and the string's address.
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
// Reads a byte from the stream a1 into bit 0 of the word at self + 0x150 (the flag helper).
// Reads a byte from the stream a1 (tag 0x08CCD9C0) and sets bit 0 of the word at self + 0x150 to (byte != 0).
void func_089EC1B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_bool_stream(rt, ctx, 0x150u, 0u); }
// Initialises the object at a0 (vtable 0x08CD55E8) from the handle at a1: the pointer read from *a1 goes to +0xC, a2 goes through
// 0x08A6972C into +0x10, a3 to +0x14, t0 through 0x08B88F44 into +0x18, t1 to +0x1C, and the byte at +0x20 is cleared.
void func_08AAEB30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 handle = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    const u32 t1 = ctx.gpr[9];
    call_here(rt, ctx, 0x08A5B828u);
    put(rt, self, 0x08CD55E8u);
    const u32 first = word(rt, handle);
    put(rt, self + 0xCu, first);
    if (first != 0u) call_set(rt, ctx, 0x08A5BA08u, {first, first});
    call_set(rt, ctx, 0x08A6972Cu, {self + 0x10u, a2});
    put(rt, self + 0x14u, a3);
    call_set(rt, ctx, 0x08B88F44u, {self + 0x18u, t0});
    put(rt, self + 0x1Cu, t1);
    store8(self + 0x20u, 0u);
}
void func_08ACBDF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x70u); G[16] = 0x08D70000u; G[17] = G[4]; G[4] = 0x08D69170u; G[19] = frame.at(0xCu); G[18] = G[5]; call_here(rt, ctx, 0x08B31990u); G[4] = 0x08D69170u; G[5] = 2u; bool ok = true; if (G[2] == 0u) { call_here(rt, ctx, 0x08B327ACu); ok = G[2] != 0u; G[2] = 0u; } if (ok) { G[4] = G[17]; G[5] = G[19]; call_here(rt, ctx, 0x08ACB910u); if (G[2] == 0u) G[2] = 0u; else { G[2] = 4u; G[5] = G[18]; G[4] = frame.at(0u); G[6] = 8u; put(rt, frame.at(0x3Cu), G[2]); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); if (G[18] != 0u) call_here(rt, ctx, 0x08B7C830u); G[4] = G[17]; G[5] = G[19]; put(rt, frame.at(0x40u), frame.at(0u)); call_here(rt, ctx, 0x08ACBC78u); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08BEBBF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[17] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) G[2] = word(rt, word(rt, G[4]) + G[6]); call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[17] + 0x28u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[16] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x24u); G[2] = word(rt, G[16]) + G[3]; G[17] = word(rt, G[2]); } else { G[17] = word(rt, G[17] + 0x24u); G[16] = G[3] + G[4]; } G[5] = G[18]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08BE9098u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, G[17]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x08AB85F0 and 0x08AB856C on the frame's buffer and 0x088755B4 / 0x088757B0 on a0 and the results, then calls
// 0x088730B0u when the last result is non-zero, and releases the string in the buffer (empty string 0x08D75298) with 0x08B60804 / 0x08B93554.
void func_088777E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088755B4u); G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[5] = 0x08CA0074u; G[4] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x088757B0u); G[4] = G[2]; G[6] = G[16]; G[5] = G[18]; if (G[2] != 0u) call_here(rt, ctx, 0x088730B0u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x08AB85F0 and 0x08AB856C on the frame's buffer and 0x088755B4 / 0x088757B0 on a0 and the results, then calls
// 0x08873194u when the last result is non-zero, and releases the string in the buffer (empty string 0x08D75298) with 0x08B60804 / 0x08B93554.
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
// Reads a byte from the stream a1, then calls 0x089666F8 with self and 3 (or 0 when the byte is 0).
// Reads a byte from the stream a1 (tag 0x08CCD9C0), then calls 0x089666F8(self, byte == 0 ? 0 : 3).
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
// Reads a byte from the stream a1 into bit 1 of the word at self + 0x1A0 (the flag helper).
void func_08A0AC10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    set_flag_from_bool_stream(rt, ctx, 0x1A0u, 1u);
}
void func_08A0A7AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_bool_stream(rt, ctx, 0x1A0u, 0u); }
// Initialises the object at a0 (vtable 0x08CD55E8) from the handle at a1: the pointer read from *a1 goes to +0xC, a2 goes through
// 0x08A6972C into +0x10, a3 to +0x14, t0 through 0x08B88F44 into +0x18, t1 to +0x1C, and the byte at +0x20 is cleared.
void func_08AAEBF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 handle = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    const u32 t1 = ctx.gpr[9];
    call_here(rt, ctx, 0x08A5B828u);
    put(rt, self, 0x08CD55E8u);
    const u32 first = word(rt, handle);
    put(rt, self + 0xCu, first);
    if (first != 0u) call_set(rt, ctx, 0x08A5BA08u, {first, first});
    call_set(rt, ctx, 0x08A6972Cu, {self + 0x10u, a2});
    put(rt, self + 0x14u, a3);
    call_set(rt, ctx, 0x08B88F44u, {self + 0x18u, t0});
    put(rt, self + 0x1Cu, t1);
    store8(self + 0x20u, 0u);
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
// Scans the table at a0 + 0x354 in 8-byte steps (up to 0x1E entries): calls 0x088A5EE0 on each entry and 0x088A6164 on it, and
// returns the index of the first entry whose key pair (a2, a3) and last word (t0) match, or -1 when a key pair is (-1, -1) or none does.
void func_0881AD9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 wanted_key1 = ctx.gpr[6];
    const u32 wanted_key2 = ctx.gpr[7];
    const u32 wanted_last = ctx.gpr[8];
    u32 probe = ctx.gpr[4] + 0x354u;
    u32 index = 0u;
    for (;;) {
        const u32 key1 = call_set(rt, ctx, 0x088A5EE0u, {probe});
        const u32 key2 = ctx.gpr[3];
        const u32 current = probe;
        probe += 8u;
        const u32 match = call_set(rt, ctx, 0x088A6164u, {current});
        ctx.gpr[3] = 0xFFFFFFFFu;
        if (key1 == wanted_key1 && key2 == wanted_key2 && match == wanted_last) break;
        index += 1u;
        if (key1 == 0xFFFFFFFFu && key2 == 0xFFFFFFFFu) {
            index = 0xFFFFFFFFu;
            break;
        }
        if (index == 0x1Eu) {
            index = 0xFFFFFFFFu;
            break;
        }
    }
    ctx.gpr[2] = index;
}
// When a1 > 0: writes the byte at 0x08C88340 to the frame and calls 0x08B36018; then calls the virtual at +0x50 of the object
// that the word at a2 points to (0x08A5BB7C first if that word is 0), feeds the result and the frame buffer to 0x0892FFE0 and
// 0x089301B8, and releases the frame string with 0x08A85B1C, 0x08A5BAD8 and 0x08A5B9EC.
void func_0883DB94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x120u);
    const u32 self = ctx.gpr[4];
    const u32 slot = ctx.gpr[6];
    const u32 buffer = frame.at(4u);
    ctx.gpr[4] = frame.at(5u);
    ctx.gpr[6] = 0xFFu;
    if (static_cast<s32>(ctx.gpr[5]) > 0) {
        ctx.gpr[2] = 0x08C90000u;
        ctx.gpr[5] = 0u;
        store8(buffer, load8(0x08C88340u));
        call_here(rt, ctx, 0x08B36018u);
        ctx.gpr[4] = 0x08C9BD48u;
        const u32 object = word(rt, slot);
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 vtable = word(rt, object);
        ctx.gpr[2] = word(rt, vtable + 0x50u);
        ctx.gpr[4] = object;
        call_here(rt, ctx, ctx.gpr[2]);
        ctx.gpr[5] = ctx.gpr[3];
        ctx.gpr[6] = buffer;
        ctx.gpr[7] = 0x100u;
        ctx.gpr[4] = ctx.gpr[2];
        call_here(rt, ctx, 0x0892FFE0u);
        ctx.gpr[4] = buffer;
        call_here(rt, ctx, 0x089301B8u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A85B1Cu);
        ctx.gpr[4] = self;
        if (self != frame.at(0u)) {
            ctx.gpr[5] = word(rt, frame.at(0u));
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Sets up the object at a0 from the source a1: vtable 0x08CBD788, a buffer from 0x08B62344(8) that 0x08893F7C and 0x08893C40 fill,
// stored at +0x14; the global string 0x08D751A8 (made with 0x08B6441C / 0x08B64494 while the byte at 0x08D751A0 is 0) goes to +0x18.
void func_088455D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, self, 0x08CBD788u);
    const u32 buffer = call_set(rt, ctx, 0x08B62344u, {8u});
    call_set(rt, ctx, 0x08893F7Cu, {buffer});
    call_set(rt, ctx, 0x08893C40u, {buffer, source});
    put(rt, self + 0x14u, buffer);
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = 0x08D70000u;
    if (sext(load8(0x08D751A0u), 8) == 0u) {
        const u32 present = call_set(rt, ctx, 0x08B6441Cu, {0x08D751A0u, 0u});
        if (present != 0u) {
            put(rt, 0x08D751A8u, 0x08CBEC38u);
            call_set(rt, ctx, 0x08B64494u, {0x08D751A0u, 0x08D70000u});
        }
    }
    put(rt, self + 0x18u, 0x08D751A8u);
}
// Resets the object at a0: calls 0x0888B208 and 0x088DAFBC on its members (+0x5B8, +0x5AC), calls 0x08891534 on +0x3F80 when
// a1 & 0xFF is 1, clears the two records at +0x608 (stride 0x1C38) with 0x0888AB4C, then sets four halfwords at +0x3E84 to -1 and
// four bytes at +0x3E8C to 0, and clears the words and bytes at +0x3E78, +0x3FD4, +0x3FDB. v0 = 0, v1 = self + 0x3E8C.
void func_088618E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[16] = G[5] & 0xFFu; G[4] = word(rt, G[4] + 0x5B8u); call_here(rt, ctx, 0x0888B208u); G[4] = word(rt, G[17] + 0x5ACu); G[5] = word(rt, G[17] + 0x5B8u); call_here(rt, ctx, 0x088DAFBCu); G[2] = 1u; if (G[16] == G[2]) { G[4] = G[17] + 0x3F80u; call_here(rt, ctx, 0x08891534u); } G[18] = 0u; G[19] = 2u; G[16] = G[17] + 0x608u; do { G[4] = G[16]; G[5] = 0u; G[18] += 1u; call_here(rt, ctx, 0x0888AB4Cu); G[16] += 0x1C38u; } while (G[18] != G[19]); G[4] = 0u; G[6] = 0xFFFFFFFFu; G[5] = 4u; G[3] = G[17] + 0x3E84u; do { G[2] = G[4] + G[17]; G[4] += 1u; store16(G[3], G[6]); G[3] += 2u; store8(G[2] + 0x3E8Cu, 0u); } while (G[4] != G[5]); put(rt, G[17] + 0x3E78u, 0u); G[2] = 0u; put(rt, G[17] + 0x3FD4u, G[2]); store8(G[17] + 0x3FDBu, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Copies the record at a0 to a1: words at +0x0, +0x4, +0x10, +0x14, +0x18 (to +0x0, +0x4, +0xC, +0x10, +0x14), bytes at +0x8..+0xB,
// the 16 bytes at +0x22 to +0x18, the word at +0x1C to +0x28, and the bytes at +0x20, +0x21 to +0x2C, +0x2D. v0 = a1 + 0x30, v1 = byte +0x21.
void func_08866830(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 src = ctx.gpr[4];
    const u32 dst = ctx.gpr[5];
    put(rt, dst, word(rt, src));
    put(rt, dst + 4u, word(rt, src + 4u));
    for (u32 i = 8u; i <= 0xBu; ++i) store8(dst + i, load8(src + i));
    const u32 w10 = word(rt, src + 0x10u);
    const u32 w14 = word(rt, src + 0x14u);
    put(rt, dst + 0xCu, w10);
    put(rt, dst + 0x10u, w14);
    put(rt, dst + 0x14u, word(rt, src + 0x18u));
    std::uint8_t block[16];
    for (u32 i = 0; i < 16u; ++i) block[i] = load8(src + 0x22u + i);
    for (u32 i = 0; i < 16u; ++i) store8(dst + 0x18u + i, block[i]);
    put(rt, dst + 0x28u, word(rt, src + 0x1Cu));
    store8(dst + 0x2Cu, load8(src + 0x20u));
    const u32 flag_byte = static_cast<u32>(load8(src + 0x21u));
    store8(dst + 0x2Du, flag_byte);
    ctx.gpr[2] = dst + 0x30u;
    ctx.gpr[3] = flag_byte;
}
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
// func_088C8070 with other constants:
void func_088CA680(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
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
        G[1] = 0x3D4CCCCDu;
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
// func_089B35BC with other constants:
void func_089FC944(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    const std::uint32_t s1 = G[17];
    {
        GuestFrame frame(ctx, 0x20u);
        G[2] = 1u;
        G[3] = G[5];
        if (G[4] == 1u) {
            G[16] = 0x08CB0000u;
            G[4] = 0x08CF5B74u;
            G[7] = 0x089FC8D0u;
            G[8] = 0x089FD2B4u;
            G[9] = 0x089FC8F4u;
            G[2] = 0xFFFFu;
            G[5] = 0x08CA8720u;
            G[6] = 0x6Cu;
            G[17] = 0x08CF0000u;
            if (G[3] == G[2]) {
                call_here(rt, ctx, 0x08A92114u);
                G[6] = 0x089FD478u;
                G[7] = 0x089FD434u;
                G[5] = 0x08CA8720u;
                G[4] = 0x08CF5B64u;
                call_here(rt, ctx, 0x0897D534u);
                G[3] = 0x08C90000u;
                G[2] = 0x08C8DAFCu;
                G[9] = word(rt, G[2] + 4u);
                G[8] = word(rt, 0x08C8DAFCu);
                G[4] = 0x08CF5B90u;
                G[5] = 0x08CA8730u;
                G[7] = 0x08CF5B64u;
                G[6] = frame.at(0u);
                put(rt, frame.at(0u), G[8]);
                put(rt, frame.at(4u), G[9]);
                call_here(rt, ctx, 0x08C0ECD0u);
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
// Calls each element of the vector at self+0x14..+0x18 through the element's virtual +0xCC with (element, sp, 1, &slot), the
// element read through a1 (null reports 0x08CB2328); func_08A76AA0 runs first and func_08A5B9EC(sp) last.
void func_08A9ABA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 element_pointer = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    call_set(rt, ctx, 0x08A76AA0u, {frame.at(0u), element_pointer});
    const s32 count = static_cast<s32>(word(rt, self + 0x18u) - word(rt, self + 0x14u)) >> 2;
    for (s32 i = 0; i < count; ++i) {
        const u32 element = word(rt, element_pointer);
        if (element == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB2328u});
        const u32 method = word(rt, word(rt, element) + 0xCCu);
        const u32 slot = word(rt, self + 0x14u) + static_cast<u32>(i) * 4u;
        ctx.gpr[2] = method;
        call_set(rt, ctx, method, {element, frame.at(0u), 1u, slot});
    }
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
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
// Object byte +0x34 (signed) that is not negative: func_08C7AB38(byte), func_08C7A988(0x2710), the byte becomes -1, and the
// handle at 0x08D41AD0+0x474 is released (func_08C7AA20). The halfword +0x30 then drops one of the counters at +0x48C (0x1000)
// or +0x488 (0x1001) before func_08C7AA08 releases the handle again. Otherwise the byte is returned unchanged.
void func_08AEC800(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 base = 0x08D41AD0u;
    GuestFrame frame(ctx, 0x10u);
    const s32 index = static_cast<s32>(sext(load8(self + 0x34u), 8));
    ctx.gpr[2] = static_cast<u32>(index);
    if (index < 0) return;
    call_set(rt, ctx, 0x08C7AB38u, {static_cast<u32>(index)});
    call_set(rt, ctx, 0x08C7A988u, {0x2710u});
    store8(self + 0x34u, 0xFFu);
    call_set(rt, ctx, 0x08C7AA20u, {word(rt, base + 0x474u), 1u, 0u});
    const s32 kind = static_cast<s32>(sext(load16(self + 0x30u), 16));
    if (kind == 0x1000) put(rt, base + 0x48Cu, word(rt, base + 0x48Cu) - 1u);
    else if (kind == 0x1001) put(rt, base + 0x488u, word(rt, base + 0x488u) - 1u);
    call_set(rt, ctx, 0x08C7AA08u, {word(rt, base + 0x474u), 1u});
}
// Two 0x210-byte scratch blocks (sp and sp+0xF8) are cleared by func_08B0E0CC and matched by func_08B0EA48 against self and a1;
// when both match, self gets the 7 flag at +0x7C and the pair at +0xA0, func_08B0DE3C runs, the result is self+0xA8, and
// func_08B0EA58 releases the pieces. The result is 4 unless both matches; then func_08B0DDF0 releases the blocks.
// Builds two records with 0x08B0E0CC on frame temporaries, looks up the first from self (0x08B0EA48) and, when found, the second
// from source. With both found it sets the first's kind to 7, stores the second at +0xA0, calls 0x08B0DE3C on the first and
// 0x08B0EA58 on the second (its +0xA8 becomes the result); then 0x08B0EA58 on the first. Releases both temporaries with
// 0x08B0DDF0. Returns 4, or the +0xA8 word of the second when that branch ran.
void func_08B0EFAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16]; const u32 s1 = G[17]; const u32 s2 = G[18]; const u32 s3 = G[19];
    {
        GuestFrame frame(ctx, 0x210u);
        const u32 self = G[4];
        const u32 source = G[5];
        const u32 first_temp = frame.at(0u);
        const u32 second_temp = frame.at(0xF8u);
        G[18] = second_temp;
        G[16] = self;
        G[19] = 4u;
        G[17] = source;
        G[4] = first_temp;
        call_here(rt, ctx, 0x08B0E0CCu);
        G[4] = second_temp;
        call_here(rt, ctx, 0x08B0E0CCu);
        G[4] = first_temp;
        G[5] = self;
        call_here(rt, ctx, 0x08B0EA48u);
        const u32 first = G[2];
        G[16] = first;
        G[4] = second_temp;
        G[5] = source;
        u32 result = 4u;
        if (first != 0u) {
            call_here(rt, ctx, 0x08B0EA48u);
            const u32 second = G[2];
            G[17] = second;
            G[4] = first;
            if (second != 0u) {
                G[2] = 7u;
                put(rt, first + 0x7Cu, 7u);
                put(rt, first + 0xA0u, second);
                call_here(rt, ctx, 0x08B0DE3Cu);
                G[4] = second;
                G[19] = word(rt, first + 0xA8u);
                result = G[19];
                call_here(rt, ctx, 0x08B0EA58u);
                G[4] = first;
            }
            call_here(rt, ctx, 0x08B0EA58u);
        }
        G[4] = second_temp;
        call_here(rt, ctx, 0x08B0DDF0u);
        G[4] = first_temp;
        call_here(rt, ctx, 0x08B0DDF0u);
        G[2] = result;
    }
    G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3;
}
// Reads a string-like value through func_08C74A68 and func_08C4E950 at the 0x08D68B00 table, releases the temporary
// (func_08B60804, and func_08C74884 when the count drops to zero), and returns the value's +0x14 field (0 when the value is
// the table's end sentinel).
void func_08B1E528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, 0x08B344E0u, {0x08D68B00u});
    call_set(rt, ctx, 0x08C74A68u, {frame.at(4u), self, frame.at(1u)});
    const u32 found = call_set(rt, ctx, 0x08C4E950u, {0x08D68AE8u, frame.at(4u)});
    const u32 data = word(rt, frame.at(4u));
    const u32 representation = data - 0xCu;
    const u32 result = found != 0x08D68AECu ? word(rt, found + 0x14u) : 0u;
    if (representation != 0x08D77498u) {
        const s32 remaining = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (remaining <= 0) call_set(rt, ctx, 0x08C74884u, {representation, frame.at(0u)});
    }
    call_set(rt, ctx, 0x08B3457Cu, {0x08D68B00u});
    ctx.gpr[2] = result;
}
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
// Copies the 6-byte key at a1 into the frame and loops over the 15 entries of 0x98 bytes from self+0x9C0: each entry whose two
// words match the key is passed to func_08B36018 (a0 = entry, a1 = 0, a2 = 0x98). func_08B344E0 runs first on self+0x8FC and
// func_08B3457C last.
void func_08B2F5D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 key = word(rt, source);
    const u32 byte4 = static_cast<u32>(load8(source + 4u));
    const u32 byte5 = static_cast<u32>(load8(source + 5u));
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0u), key);
    store8(frame.at(4u), byte4);
    store8(frame.at(5u), byte5);
    ctx.gpr[6] = byte5;
    call_set(rt, ctx, 0x08B344E0u, {self + 0x8FCu});
    u32 cursor = self;
    u32 entry = self + 0x9C0u;
    u32 index = 1u;
    do {
        ++index;
        if (word(rt, cursor + 0x9C0u) == word(rt, frame.at(0u)) && word(rt, cursor + 0x9C4u) == word(rt, frame.at(4u))) {
            call_set(rt, ctx, 0x08B36018u, {entry, 0u, 0x98u});
        }
        entry += 0x98u;
        cursor += 0x98u;
    } while (index != 0x10u);
    call_set(rt, ctx, 0x08B3457Cu, {self + 0x8FCu});
}
// Clears both out-words, then reads tokens through func_08B38A84 / func_08B38A14: a comma path stores the word at a1 into a2 and
// calls func_08B388FC; a final token of 0x7D returns 5, anything else returns 0xE.
void func_08B38B40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out_a = ctx.gpr[5];
    const u32 out_b = ctx.gpr[6];
    u32 result = 0xEu;
    GuestFrame frame(ctx, 0x10u);
    put(rt, out_a, 0u);
    put(rt, out_b, 0u);
    if (call_set(rt, ctx, 0x08B38A84u, {self}) != 0u) {
        const s32 token = static_cast<s32>(call_set(rt, ctx, 0x08B38A14u, {self}));
        if (token != -1) {
            ctx.gpr[5] = out_b;
            bool proceed = true;
            if (token == 0x2C) {
                proceed = call_set(rt, ctx, 0x08B38A84u, {self, out_b}) != 0u;
            } else {
                put(rt, out_b, word(rt, out_a));
                call_set(rt, ctx, 0x08B388FCu, {self, out_b});
            }
            if (proceed) {
                const s32 kind = static_cast<s32>(call_set(rt, ctx, 0x08B38A14u, {self}));
                if (kind == 0x7D) result = 5u;
            }
        }
    }
    ctx.gpr[2] = result;
}
// Calls the object's virtual +0xA4 and, when that is nonzero, its +0xA0: if that one is 0, func_08B3F478 fills sp, func_08B4043C
// checks it, and func_08B40950 runs with (self, sp, a1, a2, a3, flags & 0xFF). Otherwise the result is 0.
void func_08B429D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    const u32 arg3 = ctx.gpr[7];
    const u32 flags = ctx.gpr[8] & 0xFFu;
    GuestFrame frame(ctx, 0x70u);
    u32 result = 0u;
    if (call_indirect(rt, ctx, word(rt, word(rt, self) + 0xA4u), {self}) != 0u
        && call_indirect(rt, ctx, word(rt, word(rt, self) + 0xA0u), {self}) == 0u) {
        call_set(rt, ctx, 0x08B3F478u, {frame.at(0u)});
        if (call_set(rt, ctx, 0x08B4043Cu, {self, frame.at(0u)}) != 0u) {
            result = call_set(rt, ctx, 0x08B40950u, {self, frame.at(0u), arg1, arg2, arg3, flags});
        }
    }
    ctx.gpr[2] = result;
}
// Constructor of the 0x08CDAAB8 object: its base +0x48 / +0x76 parts go through func_08B28DCC and func_08B3FA98, a status from
// func_08B2E05C is stored at +0x4890..+0x4898, eight entries of 0x16 bytes from +0x489C get func_08B3FA98, func_08B1FDA4 runs
// on +0x2C, the 6 bytes at +0x70 are cleared, and func_08B36018 (a0 = +0x8D, a1 = 0, a2 = 0x4800) is tail-called.
void func_08B47588(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        call_set(rt, ctx, 0x08B485C8u, {self});
        put(rt, self, 0x08CDAAB8u);
        call_set(rt, ctx, 0x08B28DCCu, {self + 0x48u});
        call_set(rt, ctx, 0x08B3FA98u, {self + 0x76u});
        store8(self + 0x8Cu, 0u);
        const u32 status = call_set(rt, ctx, 0x08B2E05Cu, {self + 0x76u});
        put(rt, self + 0x4890u, status);
        put(rt, self + 0x4894u, ctx.gpr[3]);
        put(rt, self + 0x4898u, 0xFFFFFFFFu);
        u32 entry = self + 0x489Cu;
        u32 remaining = 7u;
        do {
            call_set(rt, ctx, 0x08B3FA98u, {entry});
            --remaining;
            entry += 0x16u;
        } while (remaining != 0xFFFFFFFFu);
        call_set(rt, ctx, 0x08B1FDA4u, {self + 0x2Cu});
        store8(self + 0x70u, 0u);
        store8(self + 0x71u, 0u);
        store8(self + 0x72u, 0u);
        store8(self + 0x73u, 0u);
        store8(self + 0x74u, 0u);
        store8(self + 0x75u, 0u);
    }
    ctx.gpr[4] = self + 0x8Du;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0x4800u;
    jump(ctx, 0x08B36018u);
}
void func_08B92790(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[5] - 1u; G[2] = (G[3] >> 31) + G[3]; G[10] = G[4]; G[3] = G[5] << 3; G[4] = (static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u); G[8] = G[5]; ctx.fpr[1] = float_at(rt, G[7]); G[9] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[5] = G[3] + G[10]; G[12] = word(rt, G[7] + 4u); if (G[4] != 0u) { G[2] = G[9] << 3; for (;;) { G[5] = G[10] + G[2]; ctx.fpr[0] = float_at(rt, G[5]); G[3] = G[9] - 1u; G[2] = G[3] >> 31; G[4] = (G[8] << 3) + G[10]; G[2] += G[3]; G[11] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); bool move = false; if (ctx.fpr[0] < ctx.fpr[1]) move = true; else if (ctx.fpr[1] < ctx.fpr[0]) { G[2] = G[8] << 3; G[5] = G[2] + G[10]; break; } else { G[7] = word(rt, G[5] + 4u); G[2] = (static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[12]) ? 1u : 0u); if (G[2] != 0u) move = true; else { G[5] = G[4]; break; } } if (move) { G[7] = word(rt, G[5] + 4u); G[3] = word(rt, G[5]); G[2] = (static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[9]) ? 1u : 0u); G[8] = G[9]; put(rt, G[4] + 4u, G[7]); G[9] = G[11]; put(rt, G[4], G[3]); if (G[2] == 0u) break; G[2] = G[9] << 3; } } } put_float(rt, G[5], ctx.fpr[1]); put(rt, G[5] + 4u, G[12]); }
// Allocates a 0x28-byte object through func_08B35DA0 and copies the 0x20-byte record at a2 into it (the shared handle at
// record+8 gets one more reference, word-by-word and the flags at +0x1C / +0xC), then func_08B5C078(object, a1) and returns the object.
void func_08BBE958(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out_arg = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call_set(rt, ctx, 0x08B35DA0u, {0x28u});
    const u32 slot = object + 8u;
    if (slot != 0u) {
        call_set(rt, ctx, 0x08B9432Cu, {slot, source});
        put(rt, object + 0xCu, word(rt, source + 4u));
        const u32 shared = word(rt, source + 8u);
        put(rt, object + 0x10u, shared);
        if (shared != 0u) put(rt, shared + 8u, word(rt, shared + 8u) + 1u);
        store16(slot + 0x1Cu, load16(source + 0x1Cu));
        store8(slot + 0xCu, load8(source + 0xCu));
        put(rt, slot + 0x10u, word(rt, source + 0x10u));
        put(rt, slot + 0x14u, word(rt, source + 0x14u));
        put(rt, slot + 0x18u, word(rt, source + 0x18u));
    }
    call_set(rt, ctx, 0x08B5C078u, {object, out_arg});
    ctx.gpr[2] = object;
}
// Copies the 0x20-byte record at a2 (words +4/+8, floats +0xC..+0x1C) into each 0x40-byte slot from a0 up to a1, then calls
// func_089FB570 on each half of the slot (+0x20 and +0x30 against the record's +0x20 and +0x30).
void func_08BE7828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dest_begin = ctx.gpr[4];
    const u32 dest_end = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    if (dest_end == dest_begin) return;
    u32 cursor = dest_begin;
    do {
        const u32 w4 = word(rt, source + 4u);
        const u32 w8 = word(rt, source + 8u);
        const float f0 = float_at(rt, source + 0xCu);
        const float f1 = float_at(rt, source + 0x10u);
        const float f2 = float_at(rt, source + 0x14u);
        const float f3 = float_at(rt, source + 0x18u);
        const float f4 = float_at(rt, source + 0x1Cu);
        put(rt, cursor + 4u, w4);
        put(rt, cursor + 8u, w8);
        put_float(rt, cursor + 0xCu, f0);
        put_float(rt, cursor + 0x10u, f1);
        put_float(rt, cursor + 0x14u, f2);
        put_float(rt, cursor + 0x18u, f3);
        put_float(rt, cursor + 0x1Cu, f4);
        call_set(rt, ctx, 0x089FB570u, {cursor + 0x20u, source + 0x20u});
        call_set(rt, ctx, 0x089FB570u, {cursor + 0x30u, source + 0x30u});
        cursor += 0x40u;
    } while (dest_end != cursor);
}
// Calls func_08C3E840 on its arguments, then for the range a1..a2 (step 8) with a float below the base's float at +4 moves the
// base's pair into the slot and calls func_08C3E6F0(base, 0, count, sp) with the slot's pair on the stack. Ends by tail-calling
// func_08C3ED78(base, a1).
void func_08C3EE20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 limit = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x30u);
        call_set(rt, ctx, 0x08C3E840u, {base, first, limit});
        if (first < limit) {
            const u32 count = static_cast<u32>(static_cast<s32>(first - base) >> 3);
            u32 slot = first;
            do {
                ctx.gpr[4] = base;
                ctx.gpr[5] = 0u;
                ctx.gpr[6] = count;
                ctx.gpr[7] = frame.at(0u);
                const float f1 = float_at(rt, slot + 4u);
                const float f0 = float_at(rt, base + 4u);
                if (f1 < f0) {
                    const u32 element = word(rt, slot);
                    put_float(rt, frame.at(4u), f1);
                    put(rt, frame.at(0u), element);
                    const u32 w0 = word(rt, base);
                    const u32 w1 = word(rt, base + 4u);
                    put(rt, slot, w0);
                    put(rt, slot + 4u, w1);
                    call_set(rt, ctx, 0x08C3E6F0u, {base, 0u, count, frame.at(0u)});
                }
                slot += 8u;
            } while (slot < limit);
        }
    }
    ctx.gpr[4] = base;
    ctx.gpr[5] = first;
    jump(ctx, 0x08C3ED78u);
}
void func_08C4929C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[5] - 1u; G[3] = (G[2] >> 31) + G[2]; G[13] = G[4]; G[2] = G[5] << 1; G[4] = (static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u); G[10] = G[5]; G[7] = sext(G[7], 16); G[5] = word(rt, G[8]); G[11] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[12] = G[2] + G[13]; G[15] = word(rt, G[8] + 4u); if (G[4] != 0u) { G[3] = G[7] << 4; G[2] = G[7] << 8; G[14] = G[2] - G[3]; G[8] = G[5] << 2; for (;;) { G[2] = G[11] << 1; G[12] = G[2] + G[13]; G[9] = sext(load16(G[12]), 16); G[3] = word(rt, G[15]); G[5] = G[11] - 1u; G[4] = G[9] << 4; G[2] = G[9] << 8; G[2] -= G[4]; G[2] = G[3] + G[2]; G[3] = G[14] + G[3]; G[2] += G[8]; G[3] += G[8]; ctx.fpr[1] = float_at(rt, G[2] + 0x98u); ctx.fpr[0] = float_at(rt, G[3] + 0x98u); G[2] = G[5] >> 31; G[4] = (G[10] << 1) + G[13]; const bool stop = ctx.fpr[0] <= ctx.fpr[1]; G[2] += G[5]; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); if (stop) { G[12] = G[4]; break; } G[10] = G[11]; G[11] = G[2]; G[2] = (static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[10]) ? 1u : 0u); store16(G[4], G[9]); if (G[2] == 0u) break; } } store16(G[12], G[7]); }
// Copy constructor of a class with virtual bases: the three vtable displacements of the source (words at -0xC of its vtables)
// place the copied fields in the destination, the destination's own vtable is written, and func_08C54A7C runs on the base
// found through the new vtable (a1 = the caller's a2).
void func_08C5518C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[2] = G[5]; G[21] = G[2] + 8u; G[19] = G[2] + 4u; G[18] = G[2] + 0xCu; G[17] = G[2] + 0x10u; G[16] = G[4]; G[20] = G[16] + 8u; G[3] = word(rt, G[5] + 4u); G[10] = word(rt, G[5]); G[5] = word(rt, G[5] + 0xCu); G[4] = word(rt, G[3] - 0xCu); put(rt, G[16] + 4u, 0u); G[4] = G[16] + G[4]; G[3] = word(rt, G[5] - 0xCu); G[7] = word(rt, G[10] - 0xCu); G[5] = word(rt, G[2] + 8u); G[8] = word(rt, G[2] + 0x10u); G[9] = word(rt, G[2] + 0x14u); G[3] = G[20] + G[3]; G[7] = G[16] + G[7]; put(rt, G[4], G[5]); G[5] = G[6]; put(rt, G[3], G[8]); put(rt, G[16], G[10]); put(rt, G[7], G[9]); G[3] = word(rt, G[16]); G[6] = word(rt, G[2] + 0x18u); G[4] = word(rt, G[3] - 0xCu); put(rt, G[16] + 8u, G[6]); G[4] = G[16] + G[4]; call_here(rt, ctx, 0x08C54A7Cu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
// Checks that room (0x3FFFFFFC minus the object's displacement, minus a2) covers a3, else reports through func_08B5ADDC. Otherwise
// func_08C74B68 runs, and for a3 != 0 a byte (a3 == 1, stored at word(self) + a1) or func_08B36018 fills the run with the byte
// of t0 (sign-extended). Returns self.
// Writes `length` bytes of `value` (t0, sign-extended from a byte) at the buffer of object a0 plus position a1. The room left is
// 0x3FFFFFFC minus (the buffer's size word at -0xC minus a2); when the length (a3) exceeds it, calls 0x08B5ADDC. A non-zero length
// first calls 0x08C74B68, then stores one byte directly or calls 0x08B36018(destination, value, length) for longer runs.
// Returns the object (a0).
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
HOT213(0x088CA680u, func_088CA680, Word);
HOT213(0x088DB208u, func_088DB208, Word);
HOT213(0x088EBFDCu, func_088EBFDC, Word);
HOT213(0x088EED18u, func_088EED18, Word);
HOT213(0x088EEDD8u, func_088EEDD8, Word);
HOT213(0x088F7A88u, func_088F7A88, Float);
HOT213(0x0893A55Cu, func_0893A55C, Word);
HOT213(0x0894A01Cu, func_0894A01C, Word);
HOT213(0x08984AFCu, func_08984AFC, Word);
HOT213(0x089B35BCu, func_089B35BC, Word);
HOT213(0x089FC944u, func_089FC944, Word);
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
