// Hot batch 212: forty-seven-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_212 {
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
constexpr StreamSlots kByteSlots{1u, 4u, 8u};
constexpr u32 kEmptyRepresentation = 0x08D74FD0u;
// A `std::string` representation shared by every empty string: 0x08B60804 drops a reference at data - 4, 0x08B8542C frees
// the representation at zero or below.
void release_text(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 data, u32 empty = kEmptyRepresentation,
                  u32 free_function = 0x08B8542Cu) {
    const u32 representation = data - 0xCu;
    if (representation != empty) {
        const s32 remaining = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (remaining <= 0) call_set(rt, ctx, free_function, {representation, frame.at(0u)});
    }
}
// Reads one value from the stream object a1 into `slots.value` of `frame`: its virtual +8 gets the descriptor (tag `tag`),
// then the temporary string is released and the descriptor reset to the plain-text tag 0x08CCD990.
void read_stream(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, const StreamSlots &slots, u32 tag) {
    const u32 stream = ctx.gpr[5];
    const u32 descriptor = frame.at(slots.descriptor);
    const u32 vtable = word(rt, stream);
    put(rt, frame.at(slots.text), kEmptyRepresentation + 0xCu);
    put(rt, frame.at(slots.text + 4u), 0xFFFFFFFFu);
    put(rt, frame.at(slots.text + 8u), frame.at(slots.value));
    put(rt, descriptor, tag);
    ctx.gpr[2] = word(rt, vtable + 8u);
    call_set(rt, ctx, ctx.gpr[2], {stream, descriptor, vtable});
    const u32 data = word(rt, frame.at(slots.text));
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, descriptor, 0x08CCD990u);
    release_text(rt, ctx, frame, data);
}
// A flag setter: reads a byte from the stream a1 and replaces bit `bit` of the word at self + offset by its lowest bit.
void set_flag_from_stream(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, unsigned bit) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    read_stream(rt, ctx, frame, kByteSlots, 0x08CCD9C0u);
    const u32 flags = word(rt, self + offset);
    const u32 value = rt.memory().load8(frame.at(1u));
    ctx.gpr[3] = value;
    ctx.gpr[2] = (flags & ~(1u << bit)) | ((value & 1u) << bit);
    put(rt, self + offset, ctx.gpr[2]);
}

// A byte setter: the stream's byte goes to self + `offset`, and the byte at self + 0xC4 becomes 1.
void store_byte_from_stream(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    read_stream(rt, ctx, frame, kByteSlots, 0x08CCD9C0u);
    ctx.gpr[3] = rt.memory().load8(frame.at(1u));
    ctx.gpr[2] = 1u;
    rt.memory().store8(self + 0xC4u, 1u);
    rt.memory().store8(self + offset, static_cast<std::uint8_t>(ctx.gpr[3]));
}
// `std::string::copy`-like tail call: when `position` is inside the string (size() is the virtual +0xD8) the count is clamped
// as the original does, then 0x08B79A88 (memcpy) continues with the text at self + `text_offset` + position as destination.
void copy_out(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 text_offset) {
    const u32 self = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 count = ctx.gpr[7];
    {
        GuestFrame frame(ctx, 0x20u);
        const auto size = [&]() {
            const u32 vtable = word(rt, self);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = word(rt, vtable + 0xD8u);
            return call_set(rt, ctx, ctx.gpr[2], {self});
        };
        const u32 length = size();
        ctx.gpr[2] = position < length ? 1u : 0u;
        if (position >= length) return;
        const u32 remaining = size() - position;
        ctx.gpr[2] = count < remaining ? 1u : 0u;
        if (count < remaining) count = size() - position;
        ctx.gpr[4] = self + text_offset + position;
        ctx.gpr[5] = source;
        ctx.gpr[6] = count;
    }
    jump(ctx, 0x08B79A88u);
}
// Builds two string temporaries from the same range through `build`, looks each one up with `text_of` and combines the two
// results. Nothing happens for a count of zero or less.
void convert_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 build, u32 message, u32 text_of, u32 combine) {
    GuestFrame frame(ctx, 0x30u);
    const u32 second_argument = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 third_argument = ctx.gpr[7];
    const u32 first_temporary = frame.at(4u);
    const u32 second_temporary = frame.at(0u);
    if (static_cast<s32>(count) <= 0) return;
    call_set(rt, ctx, build, {first_temporary, second_argument, count, third_argument});
    u32 object = word(rt, first_temporary);
    ctx.gpr[4] = message;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 first = call_set(rt, ctx, text_of, {object});
    call_set(rt, ctx, 0x08A5B9ECu, {first_temporary});
    call_set(rt, ctx, build, {second_temporary, third_argument, count, third_argument});
    object = word(rt, second_temporary);
    ctx.gpr[4] = message;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 second = call_set(rt, ctx, text_of, {object});
    call_set(rt, ctx, 0x08A5B9ECu, {second_temporary});
    call_set(rt, ctx, combine, {first, second});
}
// Reads a string temporary through the 0x08AB85F0 / 0x08AB856C / 0x08B77BFC chain and, when the object at frame + 0xC holds
// more than nothing, applies `apply` (via 0x088756F0) to a0; the temporary's shared representation is released afterwards.
void apply_text(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 apply) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 text = frame.at(4u);
    call_set(rt, ctx, 0x08AB85F0u, {text});
    const u32 first = call_set(rt, ctx, 0x08AB856Cu, {text});
    const u32 converted = call_set(rt, ctx, 0x08B77BFCu, {first});
    const u32 length = call_set(rt, ctx, 0x08AB856Cu, {text});
    ctx.gpr[2] = word(rt, frame.at(0xCu));
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = length;
    if (static_cast<s32>(ctx.gpr[2]) > 0) {
        const u32 value = call_set(rt, ctx, 0x088756F0u, {self, 0u, length});
        call_set(rt, ctx, apply, {self, value, converted});
    }
    const u32 data = word(rt, text);
    ctx.gpr[2] = 0x08D75298u;
    release_text(rt, ctx, frame, data, 0x08D75298u, 0x08B93554u);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08844828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_pair(rt, ctx, 0x088447E8u, 0x08C9C948u, 0x08844634u, 0x08893C40u); }
void func_08879354(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_text(rt, ctx, 0x088753A0u); }
void func_0892A1F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[16] = G[5]; G[7] = word(rt, G[4] + 4u); G[6] = word(rt, G[4]); G[5] = word(rt, G[5]); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7] - G[6]) >> 1); G[3] = G[5] < G[2] ? 1u : 0u; store16(frame.at(0u), 0u); if (G[3] != 0u) { G[5] = G[6] + (G[5] << 1); G[6] = G[7]; call_here(rt, ctx, 0x08BDDAD8u); } else { G[6] = G[5] - G[2]; G[5] = G[7]; G[7] = frame.at(0u); call_here(rt, ctx, 0x08BDDD68u); } G[2] = word(rt, G[16]); if (G[2] != 0u) { G[7] = 0u; G[6] = 0u; do { G[2] = word(rt, G[16] + 4u); G[4] = word(rt, G[17]); G[7] += 1u; G[2] = G[6] + G[2]; G[5] = load8(G[2]); G[4] = G[6] + G[4]; store8(G[4], G[5]); G[3] = load8(G[2] + 1u); store8(G[4] + 1u, G[3]); G[2] = word(rt, G[16]); G[2] = G[7] < G[2] ? 1u : 0u; G[6] += 2u; } while (G[2] != 0u); } } G[16] = s0; G[17] = s1; }
void func_08984A40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_byte_from_stream(rt, ctx, 0x34u); }
void func_08999370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x12Cu, 0u); }
void func_089A62D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x138u, 5u); }
void func_089BE400(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x60u, 3u); }
void func_089D3FAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x14Cu, 4u); }
void func_089D41E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x14Cu, 1u); }
void func_089DF454(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[18] + 0x140u); G[3] = load8(frame.at(1u)); G[2] = (G[2] & 0xFFFFFFFBu) | ((G[3] & 1u) << 2); put(rt, G[18] + 0x140u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A5DAB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_out(rt, ctx, 0x18u); }
void func_08C5D020(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { G[2] = 0x08CE0000u; GuestFrame frame(ctx, 0x20u); G[6] = G[6] != 0u ? 1u : 0u; G[2] = 0x08CDB798u; G[17] = G[5]; G[5] = 0u; G[16] = G[4]; put(rt, G[4] + 4u, G[6]); put(rt, G[4], G[2]); put(rt, G[4] + 8u, 0u); call_here(rt, ctx, 0x08B60DB8u); G[2] = 0x08CDB930u; G[5] = 0x08CB0000u; put(rt, G[16], G[2]); G[5] = 0x08CB57E4u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[5] = G[17]; G[4] = frame.at(0u); G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); G[4] = G[16]; G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08B60DB8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B61BC8u); } } } G[16] = s0; G[17] = s1; }
void func_08845910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_pair(rt, ctx, 0x088458D0u, 0x08C9CA90u, 0x08845798u, 0x08894098u); }
void func_08847088(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = frame.at(4u); G[4] = G[18]; G[17] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C9CBBCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[18]; G[19] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); G[5] = G[17]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08C9CBBCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[16] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; G[5] = G[16]; call_here(rt, ctx, 0x088D4824u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_0884DA48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_pair(rt, ctx, 0x0884D660u, 0x08C9D198u, 0x0884D3D8u, 0x08897470u); }
void func_08A2D378(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_pair(rt, ctx, 0x08A2D338u, 0x08CAC2A8u, 0x08A2D1B8u, 0x08B09298u); }
void func_088795B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B77BFCu); G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[6] = G[2]; G[2] = word(rt, frame.at(0xCu)); G[4] = G[17]; G[5] = 0u; if (static_cast<std::int32_t>(G[2]) > 0) { call_here(rt, ctx, 0x088756F0u); G[5] = G[2]; G[4] = G[17]; G[6] = G[18]; call_here(rt, ctx, 0x088758FCu); } G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0892A2C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[16] = G[5]; G[7] = word(rt, G[4] + 4u); G[6] = word(rt, G[4]); G[5] = word(rt, G[5]); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7] - G[6]) >> 1); G[3] = G[5] < G[2] ? 1u : 0u; store16(frame.at(0u), 0u); if (G[3] != 0u) { G[5] = G[6] + (G[5] << 1); G[6] = G[7]; call_here(rt, ctx, 0x08BDDBA0u); } else { G[6] = G[5] - G[2]; G[5] = G[7]; G[7] = frame.at(0u); call_here(rt, ctx, 0x08BDE864u); } G[2] = word(rt, G[16]); if (G[2] != 0u) { G[7] = 0u; G[6] = 0u; do { G[2] = word(rt, G[16] + 4u); G[4] = word(rt, G[17]); G[7] += 1u; G[2] = G[6] + G[2]; G[5] = load8(G[2]); G[4] = G[6] + G[4]; store8(G[4], G[5]); G[3] = load8(G[2] + 1u); store8(G[4] + 1u, G[3]); G[2] = word(rt, G[16]); G[2] = G[7] < G[2] ? 1u : 0u; G[6] += 2u; } while (G[2] != 0u); } } G[16] = s0; G[17] = s1; }
void func_08984BBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_byte_from_stream(rt, ctx, 0xA8u); }
void func_08984DE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[3] = load8(frame.at(1u)); G[2] = 1u; store8(G[18] + 0xC4u, G[2]); store8(G[18] + 0x37u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089DF5CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[18] + 0x140u); G[3] = load8(frame.at(1u)); G[2] = (G[2] & 0xFFFFFFFEu) | (G[3] & 1u); put(rt, G[18] + 0x140u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089D3EF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[18] + 0x14Cu); G[3] = load8(frame.at(1u)); G[2] = (G[2] & 0xFFFFFFDFu) | ((G[3] & 1u) << 5); put(rt, G[18] + 0x14Cu, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089E40F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x1B0u, 5u); }
void func_089E4908(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x1B0u, 5u); }
void func_089D44EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x14Cu, 3u); }
void func_089DF928(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x140u, 3u); }
void func_08A034A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[18] + 0x110u); G[3] = load8(frame.at(1u)); G[2] = (G[2] & 0xFFFFFFF7u) | ((G[3] & 1u) << 3); put(rt, G[18] + 0x110u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089E403C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[18] + 0x1B0u); G[3] = load8(frame.at(1u)); G[2] = (G[2] & 0xFFFFFFEFu) | ((G[3] & 1u) << 4); put(rt, G[18] + 0x1B0u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089E41B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[18] + 0x1B0u); G[3] = load8(frame.at(1u)); G[2] = (G[2] & 0xFFFFFFEFu) | ((G[3] & 1u) << 4); put(rt, G[18] + 0x1B0u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089DF510(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[18] + 0x140u); G[3] = load8(frame.at(1u)); G[2] = (G[2] & 0xFFFFFFFDu) | ((G[3] & 1u) << 1); put(rt, G[18] + 0x140u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A031D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0x110u, 1u); }
void func_08A0311C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[18] + 0x110u); G[3] = load8(frame.at(1u)); G[2] = (G[2] & 0xFFFFFFFBu) | ((G[3] & 1u) << 2); put(rt, G[18] + 0x110u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A5F674(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; bool tail = false; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[7]; G[17] = G[5]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD8u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[2] = G[17] < G[2] ? 1u : 0u; G[4] = G[16]; if (G[2] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); call_here(rt, ctx, G[2]); G[2] -= G[17]; G[2] = G[18] < G[2] ? 1u : 0u; G[4] = G[16]; if (G[2] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); call_here(rt, ctx, G[2]); G[18] = G[2] - G[17]; } G[4] = G[16] + 0x14u + G[17]; G[5] = G[19]; G[6] = G[18]; tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (tail) jump(ctx, 0x08B79A88u); }
void func_08A72F34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; bool tail = false; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[7]; G[17] = G[5]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD8u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[2] = G[17] < G[2] ? 1u : 0u; G[4] = G[16]; if (G[2] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); call_here(rt, ctx, G[2]); G[2] -= G[17]; G[2] = G[18] < G[2] ? 1u : 0u; G[4] = G[16]; if (G[2] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); call_here(rt, ctx, G[2]); G[18] = G[2] - G[17]; } G[4] = G[16] + 0x14u + G[17]; G[5] = G[19]; G[6] = G[18]; tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (tail) jump(ctx, 0x08B79A88u); }
void func_08A82D30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; bool tail = false; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[7]; G[17] = G[5]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD8u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[2] = G[17] < G[2] ? 1u : 0u; G[4] = G[16]; if (G[2] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); call_here(rt, ctx, G[2]); G[2] -= G[17]; G[2] = G[18] < G[2] ? 1u : 0u; G[4] = G[16]; if (G[2] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); call_here(rt, ctx, G[2]); G[18] = G[2] - G[17]; } G[4] = G[16] + 0x18u + G[17]; G[5] = G[19]; G[6] = G[18]; tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (tail) jump(ctx, 0x08B79A88u); }
void func_08A85704(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_out(rt, ctx, 0x14u); }
void func_08A87A38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_out(rt, ctx, 0x14u); }
void func_08A8ABD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; bool tail = false; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[7]; G[17] = G[5]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD8u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[2] = G[17] < G[2] ? 1u : 0u; G[4] = G[16]; if (G[2] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); call_here(rt, ctx, G[2]); G[2] -= G[17]; G[2] = G[18] < G[2] ? 1u : 0u; G[4] = G[16]; if (G[2] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); call_here(rt, ctx, G[2]); G[18] = G[2] - G[17]; } G[4] = G[16] + 0x18u + G[17]; G[5] = G[19]; G[6] = G[18]; tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (tail) jump(ctx, 0x08B79A88u); }
void func_08A95CA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_out(rt, ctx, 0x14u); }
void func_08A975C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_out(rt, ctx, 0x14u); }
void func_08AAFE14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_out(rt, ctx, 0x14u); }
void func_08AB1598(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; bool tail = false; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[7]; G[17] = G[5]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD8u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[2] = G[17] < G[2] ? 1u : 0u; G[4] = G[16]; if (G[2] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); call_here(rt, ctx, G[2]); G[2] -= G[17]; G[2] = G[18] < G[2] ? 1u : 0u; G[4] = G[16]; if (G[2] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); call_here(rt, ctx, G[2]); G[18] = G[2] - G[17]; } G[4] = G[16] + 0x14u + G[17]; G[5] = G[19]; G[6] = G[18]; tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (tail) jump(ctx, 0x08B79A88u); }
void func_08C5D104(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { G[2] = 0x08CE0000u; GuestFrame frame(ctx, 0x20u); G[6] = G[6] != 0u ? 1u : 0u; G[2] = 0x08CDB798u; G[17] = G[5]; G[5] = 0u; G[16] = G[4]; put(rt, G[4] + 4u, G[6]); put(rt, G[4], G[2]); put(rt, G[4] + 8u, 0u); call_here(rt, ctx, 0x08B60DB8u); G[2] = 0x08CDB930u; G[5] = 0x08CB0000u; put(rt, G[16], G[2]); G[5] = 0x08CB57E4u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[5] = G[17]; G[4] = frame.at(0u); G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); G[4] = G[16]; G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08B60DB8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B61BC8u); } } } G[16] = s0; G[17] = s1; }
void func_0885DDD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] += 0x3E90u; G[10] = 0u; G[25] = 0u; G[12] = 0u; G[14] = 0u; G[24] = 0u; G[9] = 0u; G[11] = G[6]; G[15] = G[7]; G[13] = 0xC0u; G[5] = G[4] + G[9]; bool found = false; for (;;) { G[2] = word(rt, G[5]); if (G[2] == G[11]) { G[2] = word(rt, G[5] + 4u); if (G[2] == G[15]) { G[10] = G[5]; G[24] = 0u; found = true; break; } } G[3] = sext(load16(G[5] + 0xAu), 16); G[2] = static_cast<std::int32_t>(G[12]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; G[8] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[14]) ? 1u : 0u; if (G[2] != 0u) { G[10] = G[5]; G[12] = G[3]; G[24] = 1u; } else if (G[8] == 0u) { G[25] = G[5]; G[14] = G[3]; } G[9] += 0x18u; G[5] = G[4] + G[9]; if (G[9] == G[13]) break; } if (!found && G[10] == 0u) { G[10] = G[25]; G[24] = 1u; } put(rt, G[10], G[6]); put(rt, G[10] + 4u, G[7]); store16(G[10] + 0xAu, 0u); if (G[24] != 0u) { store16(G[10] + 0x10u, 0u); store16(G[10] + 0x12u, 0u); put(rt, G[10] + 0xCu, 0u); } G[2] = G[10]; }
void func_08876E04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(8u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[17]; G[6] = G[16]; G[5] = frame.at(4u); G[7] = 1u; call_here(rt, ctx, 0x088755E4u); G[2] = word(rt, frame.at(0x10u)); G[16] = 0x08CA0000u; if (static_cast<std::int32_t>(G[2]) > 0) { G[5] = 0x08CA0070u; G[4] = G[17]; G[6] = 0x08CA0074u; call_here(rt, ctx, 0x088756F0u); G[4] = G[17]; if (G[2] != 0u) { G[5] = 0x08CA0074u; call_here(rt, ctx, 0x088757B0u); ctx.fpr[0] = float_at(rt, frame.at(4u)); if (G[2] != 0u) put_float(rt, G[2] + 0x44u, ctx.fpr[0]); } } G[4] = word(rt, frame.at(8u)); G[2] = 0x08D75298u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B93554u); } } } G[16] = s0; G[17] = s1; }
void func_088818A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { G[2] = 0x08C90000u; GuestFrame frame(ctx, 0x60u); G[6] = 0x08C89898u; G[7] = frame.at(0u); G[19] = G[4]; G[8] = G[6] + 0x30u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[8]); G[2] = word(rt, G[6] + 4u); G[3] = word(rt, G[6]); G[17] = 0u; put(rt, G[7] + 4u, G[2]); G[16] = frame.at(0u); G[18] = 0xEu; put(rt, G[7], G[3]); G[5] = word(rt, G[16]); for (;;) { G[4] = G[19]; G[16] += 4u; call_here(rt, ctx, 0x08B7B8C4u); if (G[2] == 0u) break; G[17] += 1u; if (G[17] == G[18]) { G[17] = 0xFFFFFFFFu; break; } G[5] = word(rt, G[16]); } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08895AC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5] + 0x20u; G[16] = G[4]; G[17] = word(rt, G[4] + 0x1Cu); put(rt, G[4] + 4u, G[6]); G[4] = G[17]; put(rt, G[16], G[5]); put(rt, G[16] + 8u, 0u); put(rt, G[16] + 0xCu, 0u); call_here(rt, ctx, 0x0892B440u); G[4] = G[17] + 0x20u; call_here(rt, ctx, 0x0892B440u); put(rt, G[17] + 0x40u, 0u); G[4] = word(rt, G[16]); put(rt, G[16] + 0x24u, 0u); store8(G[16] + 0x18u, 0u); call_here(rt, ctx, 0x08894B60u); G[4] = 0u; G[3] = __builtin_bswap32(0x4D4E504Cu); G[5] = __builtin_bswap32(0x64u); G[6] = G[16] + 0x28u; put(rt, G[2] + 0x1Cu, G[4]); put(rt, G[2], G[3]); put(rt, G[2] + 4u, G[5]); put(rt, G[2] + 8u, G[4]); put(rt, G[2] + 0xCu, G[4]); put(rt, G[2] + 0x10u, G[4]); put(rt, G[2] + 0x18u, G[4]); put(rt, G[16] + 0x28u, G[18]); put(rt, G[6] + 4u, G[18]); put(rt, G[6] + 0xCu, 0u); store8(G[6] + 8u, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088A748C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = word(rt, G[4]); G[7] = G[5] + 4u; G[3] = sext(load8(G[6] + 8u), 8); G[4] = word(rt, G[6] + 4u); G[2] = G[3] << 9; G[3] <<= 7; G[2] -= G[3]; G[2] += 0x30u; G[6] += G[2]; G[8] = G[6] + 8u; G[2] = G[8] | G[7]; G[4] = __builtin_bswap32(G[4]); G[2] &= 3u; put(rt, G[5], G[4]); G[9] = G[6] + 0x188u; const bool unaligned = G[2] != 0u; if (unaligned) G[6] = G[9]; do { G[2] = word(rt, G[8]); G[3] = word(rt, G[8] + 4u); G[4] = word(rt, G[8] + 8u); G[5] = word(rt, G[8] + 0xCu); G[8] += 0x10u; if (unaligned) { store8(G[7], G[2]); store8(G[7] + 1u, G[2] >> 8); store8(G[7] + 2u, G[2] >> 16); store8(G[7] + 3u, G[2] >> 24); store8((G[7] + 4u), G[3]); store8((G[7] + 4u) + 1u, G[3] >> 8); store8((G[7] + 4u) + 2u, G[3] >> 16); store8((G[7] + 4u) + 3u, G[3] >> 24); store8((G[7] + 8u), G[4]); store8((G[7] + 8u) + 1u, G[4] >> 8); store8((G[7] + 8u) + 2u, G[4] >> 16); store8((G[7] + 8u) + 3u, G[4] >> 24); store8((G[7] + 0xCu), G[5]); store8((G[7] + 0xCu) + 1u, G[5] >> 8); store8((G[7] + 0xCu) + 2u, G[5] >> 16); store8((G[7] + 0xCu) + 3u, G[5] >> 24); } else { put(rt, G[7], G[2]); put(rt, G[7] + 4u, G[3]); put(rt, G[7] + 8u, G[4]); put(rt, G[7] + 0xCu, G[5]); } G[7] += 0x10u; } while (G[8] != G[9]); }
void func_088AB4A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[4]; bool hit = true; if (G[5] == 0u) { G[2] = load8(G[4] + 0x43Au); if (G[2] != 0u) { G[5] = word(rt, G[3] + 0x3E8u); G[4] = (G[6] << 2) + 0x08C89D08u; } else { G[2] = load8(G[4] + 0x43Bu); G[4] = G[6] << 2; if (G[2] == 0u) hit = false; else { G[5] = word(rt, G[3] + 0x3DCu); G[4] += 0x08C89CF8u; } } } else { G[2] = load8(G[4] + 0x439u); bool own = false; if (G[2] != 0u) { G[2] = word(rt, G[4] + 0x3D4u); own = G[5] == G[2]; } if (own) { G[5] = word(rt, G[3] + 0x3CCu); G[4] = (G[6] << 2) + 0x08C89CF8u; } else { G[2] = load8(G[5] + 0x439u); if (G[2] == 0u) hit = false; else { G[2] = word(rt, G[5] + 0x3D4u); G[4] = G[6] << 2; if (G[3] != G[2]) hit = false; else { G[5] = word(rt, G[5] + 0x3D0u); G[4] += 0x08C89D08u; } } } } if (hit) { G[3] = word(rt, G[4]); G[2] = 1u << (G[5] & 31u); G[3] &= G[2]; G[2] = G[3] != 0u ? 1u : 0u; } else G[2] = 0u; }
void func_088B3FC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 8u; G[17] = G[5]; G[16] = G[4]; put(rt, G[4], 0u); put(rt, G[4] + 4u, 0u); put(rt, G[18] + 4u, 0u); G[2] = word(rt, G[4]); put(rt, G[4] + 8u, 0u); G[4] = G[2]; store16(G[16] + 0x10u, 0u); store8(G[16] + 0x12u, 0u); store8(G[16] + 0x13u, 0u); if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); G[4] = G[17]; put(rt, G[16] + 4u, 0u); put(rt, G[16], 0u); if (G[17] != 0u) { put(rt, G[16] + 4u, G[17]); call_here(rt, ctx, 0x08B6461Cu); put(rt, G[16], G[2]); } G[2] = word(rt, G[16] + 8u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); G[4] = ((G[17] + 0x1Fu) >> 5) << 2; put(rt, G[18] + 4u, 0u); put(rt, G[16] + 8u, 0u); if (G[17] != 0u) { put(rt, G[18] + 4u, G[17]); call_here(rt, ctx, 0x08B6461Cu); put(rt, G[16] + 8u, G[2]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088BC000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[4] + 0x24u); G[2] = word(rt, G[4] + 8u); G[3] = word(rt, G[4] + 0x18u); ctx.fpr[2] = float_at(rt, G[5] + 0x24u); ctx.fpr[1] = float_at(rt, G[2] + 0x4F4u); ctx.fpr[0] = float_at(rt, G[3] + 0x34u); const bool up = ctx.fpr[2] < ctx.fpr[12]; put_float(rt, G[5] + 0x34u, ctx.fpr[12]); ctx.fpr[3] = ctx.fpr[2]; ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[0]); if (up) { ctx.fpr[2] = ctx.fpr[1] + ctx.fpr[2]; const bool over = ctx.fpr[12] < ctx.fpr[2]; put_float(rt, G[5] + 0x24u, ctx.fpr[2]); if (over) { ctx.fpr[2] = ctx.fpr[12]; put_float(rt, G[5] + 0x24u, ctx.fpr[12]); } ctx.fpr[2] = ctx.fpr[2] - ctx.fpr[3]; } else if (!(ctx.fpr[12] < ctx.fpr[2])) ctx.fpr[2] = ctx.fpr[2] - ctx.fpr[3]; else { ctx.fpr[2] = ctx.fpr[2] - ctx.fpr[1]; const bool under = ctx.fpr[2] < ctx.fpr[12]; put_float(rt, G[5] + 0x24u, ctx.fpr[2]); if (under) { ctx.fpr[2] = ctx.fpr[12]; put_float(rt, G[5] + 0x24u, ctx.fpr[12]); } ctx.fpr[2] = ctx.fpr[2] - ctx.fpr[3]; } ctx.fpr[0] = float_at(rt, G[5] + 4u); ctx.fpr[1] = 0.0f; ctx.fpr[0] = ctx.fpr[2] - ctx.fpr[0]; const bool pos = ctx.fpr[1] < ctx.fpr[0]; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[0]); G[1] = 0x3A83126Fu; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); if (pos) ctx.fpr[1] = ctx.fpr[2] - ctx.fpr[0]; else ctx.fpr[1] = ctx.fpr[2] + ctx.fpr[0]; ctx.fpr[0] = ctx.fpr[1] + ctx.fpr[3]; put_float(rt, G[5] + 4u, ctx.fpr[1]); put_float(rt, G[5] + 0x24u, ctx.fpr[0]); }
void func_088C5834(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; const float f21 = ctx.fpr[21]; const float f22 = ctx.fpr[22]; { GuestFrame frame(ctx, 0x60u); ctx.fpr[20] = ctx.fpr[13]; G[18] = G[5]; ctx.fpr[20] = -ctx.fpr[20]; G[16] = G[4]; G[4] = frame.at(0u); ctx.fpr[22] = ctx.fpr[14]; ctx.fpr[21] = ctx.fpr[12]; G[17] = G[6]; call_here(rt, ctx, 0x089545BCu); G[2] = word(rt, G[18]); G[3] = word(rt, G[18] + 4u); G[6] = word(rt, G[16]); put_float(rt, frame.at(0u), ctx.fpr[21]); G[4] = G[16]; put(rt, frame.at(0x34u), G[3]); put_float(rt, frame.at(4u), ctx.fpr[22]); put_float(rt, frame.at(8u), ctx.fpr[20]); put(rt, frame.at(0x30u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0u); call_here(rt, ctx, G[2]); G[3] = load8(frame.at(0x2Cu)); ctx.fpr[0] = 0.0f; put(rt, G[17], G[3]); if (G[3] == 0u) { G[2] = word(rt, frame.at(0x30u)); G[3] = word(rt, frame.at(0x34u)); ctx.fpr[0] = float_at(rt, frame.at(0xCu)); put(rt, G[18], G[2]); put(rt, G[18] + 4u, G[3]); } } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; ctx.fpr[21] = f21; ctx.fpr[22] = f22; }
void func_088CC058(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[6]; G[16] = frame.at(0x10u); G[4] = G[16]; ctx.fpr[3] = float_at(rt, G[5] + 0xCu); ctx.fpr[2] = float_at(rt, G[5] + 8u); ctx.fpr[1] = float_at(rt, G[5] + 4u); ctx.fpr[0] = float_at(rt, G[5]); G[5] = G[16]; put_float(rt, frame.at(0x18u), ctx.fpr[2]); put_float(rt, frame.at(0x1Cu), ctx.fpr[3]); put_float(rt, frame.at(0x14u), ctx.fpr[1]); put_float(rt, frame.at(0x10u), ctx.fpr[0]); call_here(rt, ctx, 0x08B4A8D4u); G[4] = G[16]; call_here(rt, ctx, 0x08B4A744u); ctx.fpr[0] = std::sqrt(ctx.fpr[0]); G[1] = 0x3F800000u; ctx.fpr[12] = std::bit_cast<float>(G[1]); G[4] = G[16]; ctx.fpr[12] = ctx.fpr[12] / ctx.fpr[0]; call_here(rt, ctx, 0x08B4A6A0u); ctx.fpr[0] = float_at(rt, frame.at(0x10u)); ctx.fpr[1] = float_at(rt, frame.at(0x14u)); G[4] = frame.at(0u); put_float(rt, frame.at(0u), ctx.fpr[0]); G[1] = 0x3E99999Au; ctx.fpr[12] = std::bit_cast<float>(G[1]); ctx.fpr[0] = float_at(rt, frame.at(0x18u)); put_float(rt, frame.at(4u), ctx.fpr[1]); ctx.fpr[1] = float_at(rt, frame.at(0x1Cu)); put_float(rt, frame.at(8u), ctx.fpr[0]); put_float(rt, frame.at(0xCu), ctx.fpr[1]); call_here(rt, ctx, 0x08B4A6A0u); G[4] = G[17]; G[5] = G[17]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08B4A890u); } G[16] = s0; G[17] = s1; }
void func_088EF93C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC3A50u; G[18] = G[4] + 0xCCu; G[16] = G[4]; G[17] = G[16] + 0xDCu; G[3] = word(rt, G[4] + 0xDCu); put(rt, G[16], G[2]); G[4] = G[3]; if (G[3] != 0u) call_here(rt, ctx, 0x08B61FC0u); put(rt, G[17] + 4u, 0u); G[17] = G[16] + 0xD4u; G[2] = word(rt, G[16] + 0xD4u); put(rt, G[16] + 0xDCu, 0u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0xD4u, 0u); G[3] = word(rt, G[18] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xCCu); call_here(rt, ctx, G[2]); put(rt, G[18] + 4u, 0u); put(rt, G[16] + 0xCCu, 0u); } G[4] = G[16] + 0xBCu; call_here(rt, ctx, 0x088AFB14u); G[2] = 0x08CC3AA8u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B64654u); }
void func_088F3084(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[5] + 0xCu); G[6] = G[4]; G[4] = word(rt, G[4] + 4u); G[2] <<= 6; ctx.fpr[2] = float_at(rt, G[5] + 8u); G[4] += G[2]; G[3] = load8(G[4] + 3u); ctx.fpr[0] = float_at(rt, G[4] + 0x10u); ctx.fpr[1] = float_at(rt, G[4] + 0xCu); G[2] = G[3] << 6; G[3] <<= 3; G[2] -= G[3]; ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[0]); G[2] += G[6]; ctx.fpr[2] = -ctx.fpr[2]; ctx.fpr[3] = float_at(rt, G[2] + 0x4Cu); ctx.fpr[0] = float_at(rt, G[6] + 0x1BCu); G[2] = load8(G[6] + 0x38u); G[1] = 0x3F800000u; ctx.fpr[4] = std::bit_cast<float>(G[1]); ctx.fpr[2] = ctx.fpr[0] / ctx.fpr[2]; ctx.fpr[3] = psp_mul(ctx.fpr[1], ctx.fpr[3]); if (G[2] != 0u) { if (!(ctx.fpr[2] < ctx.fpr[4])) ctx.fpr[2] = ctx.fpr[4]; ctx.fpr[0] = float_at(rt, G[6] + 0x1B8u); ctx.fpr[1] = float_at(rt, G[6] + 0x1B4u); ctx.fpr[0] = psp_mul(ctx.fpr[2], ctx.fpr[0]); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; ctx.fpr[1] = psp_mul(ctx.fpr[3], ctx.fpr[0]); } else { G[1] = 0x437F0000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[1] = psp_mul(ctx.fpr[3], ctx.fpr[0]); } ctx.fpr[0] = float_at(rt, G[6] + 0x19Cu); G[5] = word(rt, G[4] + 4u); G[2] = 0xFF000000u; ctx.fpr[0] = psp_mul(ctx.fpr[1], ctx.fpr[0]); G[3] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[3]); G[4] = G[3] << 24; G[3] = static_cast<std::int32_t>(G[3]) < 0x100 ? 1u : 0u; if (G[3] != 0u) G[2] = G[4]; G[2] = G[5] | G[2]; }
void func_08920470(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[6] = G[7]; G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x089261BCu); if (G[2] != 0u) { G[4] = word(rt, G[16] + 0x5C8u); G[5] = 0u; G[6] = 0u; G[7] = 0u; call_here(rt, ctx, 0x08918298u); G[4] = word(rt, G[17] + 0x1E0u); G[5] = 0u; tail = true; } else { G[3] = word(rt, G[17] + 0x1E0u); G[7] = G[17] + 0x10u; G[2] = word(rt, G[3] + 0x1FB4u); G[8] = G[2] + 0x1E0u; G[6] = G[2] + 0x10u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[8]); G[4] = word(rt, G[17] + 0x1E0u); G[2] = 1u; G[3] = load8(G[4] + 0x1FC5u); if (G[3] == G[2]) store8(G[4] + 0x1FC5u, 0u); } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x089281E4u); }
void func_08936944(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; const std::uint32_t s7 = G[23]; { GuestFrame frame(ctx, 0x30u); G[2] = 0x08CE0000u; G[23] = G[4]; G[22] = 0x08CA0000u; G[21] = 9u; G[20] = G[5]; G[19] = 0xFFFFFFFFu; G[18] = 0x08CDDE0Cu; G[17] = 0u; G[16] = word(rt, G[18]); for (;;) { G[4] = 0x08CA1F38u; G[18] += 4u; G[5] = G[16]; call_here(rt, ctx, 0x08B35FD8u); G[5] = G[16]; G[4] = G[20]; if (G[2] == 0u) G[19] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] == 0u) { put(rt, G[23] + 8u, G[17]); break; } G[17] += 1u; if (G[17] == G[21]) { G[2] = 0xFFFFFFFFu; put(rt, G[23] + 8u, G[19] == G[2] ? 0u : G[19]); break; } G[16] = word(rt, G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; G[23] = s7; }
void func_0894F514(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = word(rt, G[4] + 8u); G[3] = word(rt, G[4] + 0xCu); G[1] = 0x3E0E38E4u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[5] = load8(G[6] + 0x5F8u); ctx.fpr[5] = 0.0f; G[1] = 0x3F800000u; ctx.fpr[6] = std::bit_cast<float>(G[1]); G[2] = G[5] << 2; ctx.fpr[12] = ctx.fpr[12] + ctx.fpr[0]; ctx.fpr[2] = float_at(rt, G[6] + 0x6C4u); G[2] += G[3]; if (G[5] == 0u) ctx.fpr[2] = -ctx.fpr[2]; ctx.fpr[3] = float_at(rt, G[6] + 0x580u); ctx.fpr[0] = float_at(rt, G[6] + 0x57Cu); G[1] = 0x3F800000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[4] = ctx.fpr[0] + ctx.fpr[3]; const bool empty = ctx.fpr[4] <= ctx.fpr[5]; ctx.fpr[12] = ctx.fpr[2] - ctx.fpr[12]; if (!empty) { ctx.fpr[1] = float_at(rt, G[2] + 0x2F0u); ctx.fpr[0] = float_at(rt, G[6] + 0x6ACu); G[1] = 0xBFB1C71Du; ctx.fpr[2] = std::bit_cast<float>(G[1]); ctx.fpr[3] = psp_mul(ctx.fpr[3], ctx.fpr[1]); ctx.fpr[1] = psp_mul(ctx.fpr[4], ctx.fpr[1]); ctx.fpr[2] = ctx.fpr[12] / ctx.fpr[2]; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[3]; ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[1]; ctx.fpr[1] = ctx.fpr[0] + ctx.fpr[2]; if (ctx.fpr[6] < ctx.fpr[1]) ctx.fpr[1] = ctx.fpr[6]; else if (ctx.fpr[1] < ctx.fpr[5]) ctx.fpr[1] = ctx.fpr[5]; } ctx.fpr[0] = ctx.fpr[1]; }
void func_089724D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_flag_from_stream(rt, ctx, 0xE0u, 13u); }
void func_089727C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    read_stream(rt, ctx, frame, kByteSlots, 0x08CCD9C0u);
    const u32 value = load8(frame.at(1u));
    call_set(rt, ctx, 0x0896A7B0u, {self, value ^ 1u});
}
void func_089729F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[18] + 0xE0u); G[3] = load8(frame.at(1u)); G[2] = (G[2] & 0xFFFBFFFFu) | ((G[3] & 1u) << 18); put(rt, G[18] + 0xE0u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089739EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[18] + 0xE0u); G[3] = load8(frame.at(1u)); G[2] = (G[2] & 0xFFF7FFFFu) | ((G[3] & 1u) << 19); put(rt, G[18] + 0xE0u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0897E2E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store8(G[4] + 0x205u, 0u); G[2] = 0x08D70000u; G[3] = 0xAu; G[5] = word(rt, 0x08D69524u); if (G[5] == G[3]) { G[2] = static_cast<std::int32_t>(G[5]) < 0xB ? 1u : 0u; G[1] = 0x40C00000u; } else { G[2] = static_cast<std::int32_t>(G[5]) < 0xB ? 1u : 0u; const bool lo = G[2] != 0u; G[2] = static_cast<std::int32_t>(G[5]) < 0xD ? 1u : 0u; if (lo) G[1] = G[5] == 0u ? 0x40E00000u : 0x41340000u; else G[1] = G[2] != 0u ? 0x40A00000u : 0x41340000u; } ctx.fpr[0] = std::bit_cast<float>(G[1]); put_float(rt, G[4] + 0x238u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[4] + 0x200u); G[1] = 0x3F000000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[2] = float_at(rt, G[4] + 0x238u); ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[0]); G[3] = word(rt, G[4] + 0x1ECu); G[2] = 3u; put(rt, G[4] + 0x234u, 0u); ctx.fpr[2] = psp_mul(ctx.fpr[2], ctx.fpr[1]); put_float(rt, G[4] + 0x238u, ctx.fpr[2]); if (G[3] == G[2]) { G[2] = 0x14u; store8(G[4] + 0x206u, G[2]); } else store8(G[4] + 0x206u, 0u); }
void func_0898A0CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = G[4] + 0xF0u; G[2] = G[4]; G[19] = frame.at(4u); G[4] = 0x08CA39B4u; put(rt, G[18] + 0xACu, 0u); G[17] = word(rt, G[2] + 0x1E0u); G[16] = G[5]; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = G[16]; G[6] = frame.at(1u); G[4] = G[19]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[17]; G[5] = G[19]; call_here(rt, ctx, 0x089CC2C4u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = 1u; store8(G[18] + 0xC4u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_089A0610(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD978u; put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(0x8u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[5] = word(rt, frame.at(4u)); G[4] = G[18]; G[5] = G[5] < 1u ? 1u : 0u; call_here(rt, ctx, 0x0899D5C0u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089A6160(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[18] + 0x138u); G[3] = load8(frame.at(1u)); G[2] = (G[2] & 0xFFFFFF7Fu) | ((G[3] & 1u) << 7); put(rt, G[18] + 0x138u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089B8DA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = G[6]; G[16] = G[6]; G[19] = G[7]; G[17] = G[5]; call_here(rt, ctx, 0x08A5BA28u); G[6] = G[16]; G[2] = word(rt, G[16] + 0x48u); G[5] = G[17]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x089B8BB4u); G[4] = G[16]; G[5] = G[18]; if (G[17] != 0u) { call_here(rt, ctx, 0x089BA6CCu); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089BAA60u); G[4] = G[16]; G[5] = 0u; call_here(rt, ctx, 0x089BA6CCu); } G[6] = G[19]; G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x089B8C6Cu); G[4] = word(rt, G[18] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x190u); G[5] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08A5B970u); }
void func_089C946C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = 0x08CF0000u; G[16] = G[4]; G[4] = 0x08CF4E98u; G[19] = G[16] + 0x48u; G[18] = G[16] + 0x4Cu; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[19] + 0xCu); G[16] = G[4]; if (G[4] != G[18]) { G[20] = 0x08CA0000u; do { G[17] = word(rt, G[4] + 0x14u); G[4] = 0x08CA638Cu; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[17]; call_here(rt, ctx, 0x089F0AFCu); G[4] = G[16]; call_here(rt, ctx, 0x08B5F100u); G[16] = G[2]; G[4] = G[2]; } while (G[18] != G[2]); } G[5] = word(rt, G[19] + 8u); G[4] = G[19]; call_here(rt, ctx, 0x08C01C34u); put(rt, G[19] + 0x10u, G[18]); G[4] = 0x08CF4E98u; put(rt, G[19] + 0x14u, 0u); put(rt, G[19] + 0xCu, G[18]); put(rt, G[19] + 8u, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; jump(ctx, 0x08B3457Cu); }
void func_08A01014(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = 0u; G[18] = G[5]; G[16] = word(rt, G[4] + 0xF4u); G[17] = G[6]; while (G[16] != 0u) { G[2] = word(rt, G[16] + 0xE0u); G[4] = G[16]; G[5] = 0u; G[2] &= 0x1000u; G[6] = 0u; G[7] = frame.at(0u); G[8] = frame.at(4u); if (G[2] == 0u) { G[19] += 1u; call_here(rt, ctx, 0x0896A35Cu); ctx.fpr[0] = float_at(rt, G[18]); ctx.fpr[1] = float_at(rt, frame.at(0u)); ctx.fpr[2] = float_at(rt, frame.at(4u)); if (ctx.fpr[0] < ctx.fpr[1]) ctx.fpr[0] = ctx.fpr[1]; put_float(rt, G[18], ctx.fpr[0]); ctx.fpr[0] = float_at(rt, G[17]); if (ctx.fpr[0] < ctx.fpr[2]) ctx.fpr[0] = ctx.fpr[2]; put_float(rt, G[17], ctx.fpr[0]); } G[4] = G[16]; call_here(rt, ctx, 0x08968A38u); G[16] = G[2]; } G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A0AA60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD978u; put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(0x8u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[18] + 0x1A0u); G[3] = word(rt, frame.at(4u)); G[2] = (G[2] & 0xFFFFFF3Fu) | ((G[3] & 3u) << 6); put(rt, G[18] + 0x1A0u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A10F4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[18] + 0x60u); G[3] = load8(frame.at(1u)); G[2] = (G[2] & 0xFFFEFFFFu) | ((G[3] & 1u) << 16); put(rt, G[18] + 0x60u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A110C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(1u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x8u), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD9C0u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(0x4u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[18] + 0x60u); G[3] = load8(frame.at(1u)); G[2] = (G[2] & 0xFFFDFFFFu) | ((G[3] & 1u) << 17); put(rt, G[18] + 0x60u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A26124(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08D70000u; G[6] = frame.at(1u); G[18] = frame.at(8u); G[17] = G[4]; G[16] = frame.at(4u); G[4] = G[16]; G[3] = word(rt, 0x08D6950Cu); G[2] = 0x08CDEBF8u; G[3] = (G[3] << 2) + G[2]; G[5] = word(rt, G[3]); call_here(rt, ctx, 0x08B85EB8u); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[17]; if (G[17] != G[18]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A5CEB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[20] = G[4]; G[19] = G[8]; G[18] = G[7]; G[17] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08A5BBD4u); G[6] = G[16]; G[7] = G[17]; G[8] = G[18]; G[9] = G[19]; G[5] = G[20]; G[4] = frame.at(4u); if (G[2] != 0u) { call_here(rt, ctx, 0x08A5CD48u); G[4] = word(rt, frame.at(4u)); G[5] = 1u; call_here(rt, ctx, 0x08B097A4u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08A5FF2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[18] = G[4]; G[4] = 0x08CB00F8u; G[19] = G[5]; G[17] = G[7]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17]); G[4] = 0x08CB00F8u; G[17] = word(rt, G[18] + 0x14u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); if (G[2] == 0u) { ctx.lo = 0xFFFFFFFFu; ctx.hi = G[17]; } else { ctx.lo = G[17] / G[2]; ctx.hi = G[17] % G[2]; } G[4] = frame.at(0u); G[5] = ctx.hi; call_here(rt, ctx, 0x08A5FA8Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A629FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CCB980u; put(rt, G[16], G[2]); G[17] = G[16] + 0x24u; put(rt, G[16] + 0x14u, 0u); put(rt, G[16] + 0x18u, 0u); put(rt, G[16] + 0x1Cu, 0u); call_here(rt, ctx, 0x08A5CB28u); G[5] = 0u; put(rt, G[16] + 0x20u, G[2]); G[6] = 0u; G[7] = 1u; put(rt, G[17] + 4u, 0u); G[4] = 0u; put(rt, G[17] + 8u, 0u); put(rt, G[16] + 0x24u, 0u); put(rt, G[16] + 0x30u, 0u); put(rt, G[16] + 0x34u, 0u); put(rt, G[16] + 0x38u, 0u); call_here(rt, ctx, 0x08A72818u); G[4] = G[16] + 0x4Cu; put(rt, G[16] + 0x3Cu, G[2]); put(rt, G[16] + 0x40u, 0u); put(rt, G[16] + 0x44u, 0u); put(rt, G[16] + 0x48u, 0u); call_here(rt, ctx, 0x08A76AA0u); G[4] = G[16] + 0x54u; G[5] = 0x08CF6ED8u; put(rt, G[16] + 0x50u, 0u); call_here(rt, ctx, 0x08A5BAB8u); G[2] = 0x08D00000u; G[3] = load8(0x08CFF20Cu); G[4] = G[17]; G[5] = 0xAu; store8(G[16] + 0x58u, G[3]); } G[16] = s0; G[17] = s1; jump(ctx, 0x08C22DDCu); }
void func_08A737EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[18] = G[4]; G[4] = 0x08CB0BA8u; G[19] = G[5]; G[17] = G[7]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17]); G[4] = 0x08CB0BA8u; G[17] = sext(load16(G[18] + 0x14u), 16); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); { const std::int32_t dividend = static_cast<std::int32_t>(G[17]); const std::int32_t divisor = static_cast<std::int32_t>(G[2]); if (divisor == 0) { ctx.lo = dividend >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = static_cast<std::uint32_t>(dividend); } else if (dividend == static_cast<std::int32_t>(0x80000000u) && divisor == -1) { ctx.lo = 0x80000000u; ctx.hi = 0u; } else { ctx.lo = static_cast<std::uint32_t>(dividend / divisor); ctx.hi = static_cast<std::uint32_t>(dividend % divisor); } } G[4] = frame.at(0u); G[5] = ctx.hi; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A8E0E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x24u; G[16] = G[5] & 0xFFu; call_here(rt, ctx, 0x08B62344u); G[8] = G[2]; G[3] = word(rt, G[17] + 0x50u); G[7] = G[2] + 4u; store8(G[2] + 0x20u, G[16]); G[16] = G[17] + 0x44u; G[4] = G[16]; G[5] = word(rt, G[3] + 0x1Cu); G[2] = word(rt, G[3] + 0x18u); store8(G[8] + 0x21u, 0u); G[6] = frame.at(0u); put(rt, G[8] + 0x1Cu, G[5]); put(rt, G[8] + 0x10u, G[7]); put(rt, G[8] + 0x18u, G[2]); put(rt, G[8] + 0x14u, 0u); put(rt, G[8] + 4u, 0u); put(rt, G[8] + 8u, 0u); put(rt, G[8] + 0xCu, G[7]); G[3] = word(rt, G[16] + 4u); G[2] = word(rt, G[16] + 8u); put(rt, frame.at(0u), G[8]); G[5] = G[3]; if (G[3] == G[2]) { call_here(rt, ctx, 0x08C2ABE4u); G[3] = word(rt, G[16] + 4u); } else { if (G[3] != 0u) { put(rt, G[3], G[8]); G[3] = word(rt, G[16] + 4u); } G[3] += 4u; put(rt, G[16] + 4u, G[3]); } G[2] = word(rt, G[3] - 4u); put(rt, G[17] + 0x50u, G[2]); } G[16] = s0; G[17] = s1; }
void func_08A907CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[16] = word(rt, G[4] + 0x30u); G[4] = 0x08CB1E08u; put(rt, frame.at(0u), G[5]); G[17] = G[16]; if (G[16] == 0u) { call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[18] + 0x30u); } G[2] = word(rt, G[17] + 0x1Cu); G[3] = word(rt, G[17] + 0x20u); G[4] = 0x08CB1E08u; G[3] -= G[2]; G[17] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 2); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[7] = G[16] + 0x1Cu; G[3] = word(rt, G[7] + 4u); G[2] = word(rt, G[7] + 8u); G[6] = frame.at(0u); G[4] = G[7]; G[5] = G[3]; if (G[3] == G[2]) call_here(rt, ctx, 0x08C2C09Cu); else { G[2] = word(rt, frame.at(0u)); if (G[3] != 0u) { put(rt, G[3], G[2]); G[3] = word(rt, G[7] + 4u); } G[3] += 4u; put(rt, G[7] + 4u, G[3]); } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A96560(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[18] = G[4]; G[4] = 0x08CB21E8u; G[19] = G[5]; G[17] = G[7]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17]); G[4] = 0x08CB21E8u; G[17] = sext(load8(G[18] + 0x14u), 8); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); { const std::int32_t dividend = static_cast<std::int32_t>(G[17]); const std::int32_t divisor = static_cast<std::int32_t>(G[2]); if (divisor == 0) { ctx.lo = dividend >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = static_cast<std::uint32_t>(dividend); } else if (dividend == static_cast<std::int32_t>(0x80000000u) && divisor == -1) { ctx.lo = 0x80000000u; ctx.hi = 0u; } else { ctx.lo = static_cast<std::uint32_t>(dividend / divisor); ctx.hi = static_cast<std::uint32_t>(dividend % divisor); } } G[4] = frame.at(0u); G[5] = ctx.hi; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A9C650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 0x4Cu; G[16] = G[4]; G[4] = G[18]; G[17] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[4] = 0x08CB25E0u; G[2] = word(rt, G[16] + 0x74u); G[16] = G[2] + 0x14u; if (G[2] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = G[17]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A6D2D4u); G[3] = word(rt, G[16] + 4u); G[2] = word(rt, G[16] + 8u); G[4] = G[16]; G[5] = G[3]; G[6] = frame.at(0u); if (G[3] == G[2]) call_here(rt, ctx, 0x08B8A03Cu); else { G[4] = G[3]; G[5] = frame.at(0u); if (G[3] != 0u) { call_here(rt, ctx, 0x08A76ABCu); G[3] = word(rt, G[16] + 4u); } G[3] += 4u; put(rt, G[16] + 4u, G[3]); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08B3457Cu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AB06CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[18] = G[4]; G[4] = 0x08CB3A78u; G[19] = G[5]; G[17] = G[7]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17]); G[4] = 0x08CB3A78u; G[17] = load16(G[18] + 0x14u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); if (G[2] == 0u) { ctx.lo = 0xFFFFFFFFu; ctx.hi = G[17]; } else { ctx.lo = G[17] / G[2]; ctx.hi = G[17] % G[2]; } G[4] = frame.at(0u); G[5] = ctx.hi; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08AB1E50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[18] = G[4]; G[4] = 0x08CB3AF0u; G[19] = G[5]; G[17] = G[7]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17]); G[4] = 0x08CB3AF0u; G[17] = load8(G[18] + 0x14u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); if (G[2] == 0u) { ctx.lo = 0xFFFFFFFFu; ctx.hi = G[17]; } else { ctx.lo = G[17] / G[2]; ctx.hi = G[17] % G[2]; } G[4] = frame.at(0u); G[5] = ctx.hi; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08AC4794(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; std::uint32_t tail = 0x08AB9ED0u; { GuestFrame frame(ctx, 0x20u); G[20] = G[8]; G[19] = G[7]; G[18] = G[6]; G[17] = G[5] + 8u; G[16] = G[5]; if (G[5] != 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[17]; if (G[18] != 0u) { G[2] = load8(G[16] + 0x25B4u) ^ 1u; store8(G[18], G[2]); } if (G[19] != 0u) { ctx.fpr[0] = float_at(rt, G[16] + 0x25E4u); G[1] = 0x37BE37C6u; ctx.fpr[2] = std::bit_cast<float>(G[1]); ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[0]))); ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[2]); put_float(rt, G[19], ctx.fpr[1]); } if (G[20] != 0u) put(rt, G[20], 0u); tail = 0x08B3457Cu; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, tail); }
void func_08AE0BAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[16] = G[5]; G[5] = 0x08C9121Cu; G[20] = G[9]; G[19] = G[8]; G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x08ADDCD4u); G[3] = G[2]; G[2] = 0u; if (G[3] != 0u) { if (G[16] != 0u) { G[2] = sext(load8(G[3] + 0x10u), 8); put(rt, G[16], G[2]); } if (G[17] != 0u) { G[2] = sext(load16(G[3] + 0x12u), 16); put(rt, G[17], G[2]); } if (G[18] != 0u) { G[2] = word(rt, G[3] + 0x14u); put(rt, G[18], G[2]); } if (G[19] != 0u) { G[2] = word(rt, G[3] + 0x18u); put(rt, G[19], G[2]); } G[2] = 1u; if (G[20] != 0u) { G[2] = load8(G[3] + 0x11u); put(rt, G[20], G[2]); G[2] = 1u; } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// Virtual call on the object in t1 (vtable +0x40) with a1 = 0; the other argument registers and the caller's two stack
// slots stay as they are. Its result becomes t1, and the function tail-calls 0x08B52B00 with self + 0x2C as a0.
void func_08AFA4B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 a1 = G[5];
    const u32 a2 = G[6];
    const u32 a3 = G[7];
    const u32 t0 = G[8];
    const u32 object = G[9];
    const u32 t2 = G[10];
    const u32 t3 = G[11];
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 stack0 = word(rt, frame.at(0x30u));
        const u32 stack1 = word(rt, frame.at(0x34u));
        G[3] = word(rt, object);
        G[2] = word(rt, G[3] + 0x40u);
        G[4] = object;
        G[5] = 0u;
        G[6] = a2;
        G[7] = a3;
        G[8] = t0;
        G[9] = object;
        G[10] = t2;
        G[11] = t3;
        call_here(rt, ctx, G[2]);
        G[9] = G[2];
        put(rt, frame.at(0x30u), stack0);
        put(rt, frame.at(0x34u), stack1);
        G[4] = self + 0x2Cu;
        G[5] = a1;
        G[6] = a2;
        G[7] = a3;
        G[8] = t0;
        G[10] = t2;
        G[11] = t3;
    }
    jump(ctx, 0x08B52B00u);
}
// Builds the float pair from the flag at self + 0xE2 (bit 2 set: (0, 1, 0, 1), clear: (1, 0, 0, 1)) for 0x08B5A838,
// then calls 0x08B569A0, 0x08C45F08 (the pair it returns goes to a 0x08 record), 0x08C46184, 0x08B566BC, 0x08B053E8 on
// self + 0xD8 and 0x08B56940.
void func_08B05444(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    {
        GuestFrame frame(ctx, 0x70u);
        const bool flagged = (load16(self + 0xE2u) & 4u) != 0u;
        ctx.fpr[12] = flagged ? 0.0f : 1.0f;
        ctx.fpr[13] = flagged ? 1.0f : 0.0f;
        ctx.fpr[14] = 0.0f;
        ctx.fpr[15] = 1.0f;
        call_here(rt, ctx, 0x08B5A838u);
        call_here(rt, ctx, 0x08B569A0u);
        G[4] = self;
        G[5] = self + 0x20u;
        call_here(rt, ctx, 0x08C45F08u);
        const u32 first = G[2];
        const u32 second = G[3];
        G[5] = first;
        G[6] = second;
        G[4] = frame.at(8u);
        put(rt, frame.at(0x50u), first);
        put(rt, frame.at(0x54u), second);
        put(rt, frame.at(0u), first);
        put(rt, frame.at(4u), second);
        call_here(rt, ctx, 0x08C46184u);
        G[4] = frame.at(8u);
        call_here(rt, ctx, 0x08B566BCu);
        G[4] = word(rt, self + 0xD8u);
        call_here(rt, ctx, 0x08B053E8u);
        call_here(rt, ctx, 0x08B56940u);
    }
}
// Finds the first node of the list at self + 0x58 whose key range does not come before a1's (the keys are the words at
// +0xF0 and +0xF4), stores 2 at a1 + 0xA4 and calls 0x08B34888, 0x08B1FC10 and 0x08B34B24 on it; tail-calls 0x08B28C74
// with self + 0x64 as a0.
void func_08B10A7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[4]; G[19] = G[4] + 0x58u; G[18] = G[5]; G[17] = word(rt, G[19] + 4u); G[5] = word(rt, G[5] + 0xF0u); G[6] = word(rt, G[18] + 0xF4u); while (G[17] != 0u) { G[3] = word(rt, G[17]); G[4] = word(rt, G[3] + 0xF0u); G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[4]) ? 1u : 0u; G[3] = word(rt, G[3] + 0xF4u); if (G[2] != 0u) break; G[2] = static_cast<std::int32_t>(G[4]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u; G[3] = static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; if (G[2] == 0u && G[3] != 0u) break; G[17] = word(rt, G[17] + 8u); } G[16] = G[18] + 4u; G[4] = G[16]; call_here(rt, ctx, 0x08B34888u); G[2] = 2u; put(rt, G[18] + 0xA4u, G[2]); G[5] = G[17]; G[6] = G[18] + 0x3Cu; G[4] = G[19]; call_here(rt, ctx, 0x08B1FC10u); G[4] = G[16]; call_here(rt, ctx, 0x08B34B24u); G[4] = G[20] + 0x64u; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08B28C74u); }
// Looks up the slot of the object at self + 0x1E0 (0x08B344E0, 0x08B2DDF4). With 0xB0000 set in the result the record
// at self + 0x258..0x260 is reset to -1; otherwise 0x08B3412C gives the slot, and when it differs from the stored one the
// record is rewritten through 0x08B11E3C and 0x08B144F0. Calls 0x08B3457C and returns the slot.
void func_08B14724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 object = self + 0x1E0u;
    {
        GuestFrame frame(ctx, 0x10u);
        G[4] = object;
        call_here(rt, ctx, 0x08B344E0u);
        u32 slot = 0xFFFFFFFFu;
        G[4] = object;
        call_here(rt, ctx, 0x08B2DDF4u);
        if ((G[2] & 0xB0000u) != 0u) {
            put(rt, self + 0x260u, 0xFFFFFFFFu);
            store8(self + 0x258u, 0u);
            put(rt, self + 0x25Cu, 0xFFFFFFFFu);
        } else {
            G[4] = object;
            call_here(rt, ctx, 0x08B3412Cu);
            slot = G[2];
            if (slot != word(rt, self + 0x25Cu)) {
                put(rt, self + 0x260u, 0xFFFFFFFFu);
                put(rt, self + 0x25Cu, slot);
                store8(self + 0x258u, 0u);
                G[4] = self;
                call_here(rt, ctx, 0x08B11E3Cu);
                if (static_cast<s32>(slot) > 0) {
                    G[4] = self;
                    call_here(rt, ctx, 0x08B144F0u);
                    store8(self + 0x258u, G[2]);
                    if (G[2] != 0u) put(rt, self + 0x260u, slot);
                }
            }
            slot = word(rt, self + 0x260u);
        }
        G[4] = object;
        call_here(rt, ctx, 0x08B3457Cu);
        G[2] = slot;
    }
}
// Allocates a 0x20-byte record (0x08B62344), fills its two words from a1 with a reference count bump on the text
// behind a1 + 4, and hands it to 0x08B1F1C4 (a1 + 0x2C) and 0x08B28C74 (a1). Returns self.
void func_08B1A338(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[19] = G[5]; G[18] = G[6]; call_here(rt, ctx, 0x08B1A2ACu); G[4] = G[17]; call_here(rt, ctx, 0x08B1A0B4u); G[4] = 0x20u; call_here(rt, ctx, 0x08B62344u); put(rt, G[2], 0u); G[4] = G[2] + 8u; G[16] = G[2]; put(rt, G[2] + 4u, 0u); call_here(rt, ctx, 0x08B34DA8u); G[2] = word(rt, G[17]); put(rt, G[16] + 0x10u, G[2]); G[2] = word(rt, G[17] + 4u); put(rt, G[16] + 0x14u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[2] = word(rt, G[18] + 4u); G[3] = word(rt, G[18]); G[5] = G[16]; put(rt, G[16] + 0x1Cu, G[2]); G[4] = G[19] + 0x2Cu; put(rt, G[16] + 0x18u, G[3]); call_here(rt, ctx, 0x08B1F1C4u); G[4] = G[19]; call_here(rt, ctx, 0x08B28C74u); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Table walk: with a0 = 1 and a1 = -1 it calls 0x08B20D10 on 0x08D68B50 (a1 = 0), then tail-calls it on 0x08D68B60
// (a1 = 1). With a0 = 0 and a1 = -1 it calls the first virtual of the objects at 0x08D68B60 and 0x08D68B50, in that order.
void func_08B212D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; if (G[4] == G[2]) { G[2] = 0xFFFFu; if (G[5] == G[2]) { G[4] = 0x08D68B50u; G[5] = 0u; call_here(rt, ctx, 0x08B20D10u); G[4] = 0x08D68B60u; G[5] = 1u; tail = true; } } else { G[2] = 0xFFFFu; if (G[4] == 0u && G[5] == G[2]) { G[2] = 0x08D68B70u; G[3] = 0x08D70000u; G[16] = G[2]; G[18] = 0x08D68B50u; G[17] = G[2] - 0x10u; G[3] = word(rt, G[17]); for (;;) { G[16] -= 0x10u; G[4] = G[16]; G[2] = word(rt, G[3]); G[17] -= 0x10u; call_here(rt, ctx, G[2]); if (G[16] == G[18]) break; G[3] = word(rt, G[17]); } } } } G[16] = s0; G[17] = s1; G[18] = s2; if (tail) jump(ctx, 0x08B20D10u); }
// Packs the 6-byte packet at a1 (a word, then bytes at +4 and +5) into a frame record and runs through the self + 0x8F8
// entries with 0x08B2F948. An entry whose link is set and whose word and bytes match the record goes to 0x08B31000
// (a2 = a3 = 0) and the count is re-read.
void func_08B31150(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 source = G[5];
    {
        GuestFrame frame(ctx, 0x20u);
        G[7] = 0u;
        const u32 packed = load8(source) | (load8(source + 1u) << 8) | (load8(source + 2u) << 16) | (load8(source + 3u) << 24);
        const u32 byte4 = load8(source + 4u);
        const u32 byte5 = load8(source + 5u);
        G[2] = packed;
        G[3] = byte4;
        G[4] = byte5;
        u32 count = word(rt, self + 0x8F8u);
        put(rt, frame.at(4u), G[7]);
        put(rt, frame.at(0u), packed);
        store8(frame.at(4u), byte4);
        store8(frame.at(5u), byte5);
        if (static_cast<s32>(count) > 0) {
            u32 index = 0u;
            G[5] = 0u;
            for (;;) {
                G[4] = self;
                call_here(rt, ctx, 0x08B2F948u);
                const u32 record = G[2];
                G[5] = record;
                const u32 link = word(rt, record + 4u);
                index += 1u;
                G[2] = link;
                if (link != 0u) {
                    if (word(rt, record + 8u) == word(rt, frame.at(0u))) {
                        if (word(rt, record + 0xCu) == word(rt, frame.at(4u))) {
                            G[4] = self;
                            G[6] = 0u;
                            G[7] = 0u;
                            G[5] = word(rt, record);
                            call_here(rt, ctx, 0x08B31000u);
                            count = word(rt, self + 0x8F8u);
                        }
                    }
                }
                G[2] = static_cast<s32>(index) < static_cast<s32>(count) ? 1u : 0u;
                if (G[2] == 0u) break;
                G[5] = index;
            }
        }
    }
}
// Reads one character through 0x08B38A14 (-1 at the end). A digit starts a run: the digits go into a 0x40-byte frame
// buffer through 0x08B38938, the buffer is converted by 0x08B77BFC into the word at a1. Then 0x08B388FC runs.
// Returns 1 for any character read, 0 at the end.
void func_08B38A84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 out = G[5];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x40u);
        call_here(rt, ctx, 0x08B38A14u);
        u32 c = G[2];
        G[4] = 0u;
        if (c != 0xFFFFFFFFu) {
            const u32 buffer = frame.at(0u);
            u32 cursor = buffer;
            if ((c - 0x30u) < 0xAu) {
                for (;;) {
                    store8(cursor, c);
                    G[4] = self;
                    call_here(rt, ctx, 0x08B38938u);
                    c = G[2];
                    cursor += 1u;
                    if (c == 0xFFFFFFFFu || (c - 0x30u) >= 0xAu) break;
                }
                G[4] = buffer;
                store8(cursor, 0u);
                call_here(rt, ctx, 0x08B77BFCu);
                put(rt, out, G[2]);
            }
            G[4] = self;
            call_here(rt, ctx, 0x08B388FCu);
            result = 1u;
        }
    }
    G[2] = result;
}
// Two virtual calls on self around a 0x08B47AB8 / 0x08B47AE8 / 0x08B47ACC trio, with a 0x550-byte frame: the first
// virtual is at vtable +0x3C, the second at +0x64 with the low byte of t1 as a3. Returns the second virtual's result.
void func_08B47D10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 a1 = G[5];
    const u32 a2 = G[6];
    const u32 a3 = G[7];
    const u32 t0 = G[8];
    const u32 flag = G[9] & 0xFFu;
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x550u);
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08B47AB8u);
        G[3] = word(rt, self);
        G[2] = word(rt, G[3] + 0x3Cu);
        G[4] = self;
        call_here(rt, ctx, G[2]);
        G[5] = a2;
        G[6] = a3;
        G[4] = frame.at(0u);
        put(rt, frame.at(8u), G[2]);
        put(rt, frame.at(0xCu), G[3]);
        put(rt, frame.at(0x14u), a1);
        call_here(rt, ctx, 0x08B47AE8u);
        G[6] = t0;
        G[3] = word(rt, self);
        G[7] = flag;
        G[4] = self;
        G[2] = word(rt, G[3] + 0x64u);
        G[5] = frame.at(0u);
        call_here(rt, ctx, G[2]);
        result = G[2];
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08B47ACCu);
        G[2] = result;
    }
}
// Looks up a record through 0x08B785BC and, when it is set, through 0x08B784B0; the record gets the sign-extended
// index in its +0xC halfword (with bit 8 when the frame's flag word has bit 3), the a1 halfword at +0xE, and the
// method table words at +0x20..+0x2C. Returns the record, or 0.
void func_08B77F84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 a1 = G[5];
    const u32 a2 = G[6];
    u32 out = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        G[5] = a2;
        G[6] = frame.at(0u);
        G[4] = self;
        call_here(rt, ctx, 0x08B785BCu);
        const u32 index = G[2];
        if (index != 0u) {
            G[4] = self;
            call_here(rt, ctx, 0x08B784B0u);
            const u32 record = G[2];
            if (record != 0u) {
                const u32 flags = sext(index, 16);
                store16(record + 0xCu, flags);
                if ((word(rt, frame.at(0u)) & 8u) != 0u) store16(record + 0xCu, flags | 0x100u);
                put(rt, record + 0x20u, 0x08B7B6F0u);
                put(rt, record + 0x24u, 0x08B7B780u);
                store16(record + 0xEu, a1);
                put(rt, record + 0x28u, 0x08B7B804u);
                put(rt, record + 0x2Cu, 0x08B7B898u);
                put(rt, record + 0x1Cu, record);
            }
            out = record;
        }
    }
    G[2] = out;
}
// Builds a record with 0x08A98220 (from a 0x1C-byte block of 0x08A5BC20), stores the 0x08CB8CE8 method table at its
// head, the a3 and t0 words at +0x14 and +0x18, and passes it through 0x08A69B3C, 0x08A69D68, 0x08A5D414, 0x08A7C5C8
// and 0x08A5B9EC.
void func_08B8782C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x30u); G[18] = frame.at(8u); G[21] = G[4]; G[4] = G[18]; G[20] = G[8]; G[19] = G[7]; G[17] = frame.at(4u); call_here(rt, ctx, 0x08A69B3Cu); G[4] = 0x1Cu; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[18]; G[16] = G[2]; call_here(rt, ctx, 0x08A98220u); G[2] = 0x08CB8CE8u; put(rt, G[16], G[2]); G[4] = G[18]; put(rt, G[16] + 0x14u, G[19]); put(rt, G[16] + 0x18u, G[20]); call_here(rt, ctx, 0x08A69D68u); G[4] = G[17]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[21]; G[5] = G[17]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
// Copies `count` (a1) records of 0x40 bytes from the source (a2) to the destination (a0), one per iteration: the word at
// +4, +8 and five floats at +0xC..+0x1C, the vtable word 0x08CCFC90 at +0, then 0x089FA280 on the first and the second
// half (+0x20 and +0x30). A null destination skips the copy and still advances by 0x40.
void func_08BE84CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = G[5];
    const u32 source = G[6];
    {
        GuestFrame frame(ctx, 0x20u);
        if (count != 0u) {
            G[2] = 0x08CD0000u;
            u32 destination = G[4];
            u32 index = 0u;
            do {
                index += 1u;
                G[4] = destination + 0x20u;
                G[5] = source + 0x20u;
                if (destination != 0u) {
                    G[2] = word(rt, source + 4u);
                    G[3] = word(rt, source + 8u);
                    ctx.fpr[0] = float_at(rt, source + 0xCu);
                    ctx.fpr[1] = float_at(rt, source + 0x10u);
                    ctx.fpr[2] = float_at(rt, source + 0x14u);
                    ctx.fpr[3] = float_at(rt, source + 0x18u);
                    ctx.fpr[4] = float_at(rt, source + 0x1Cu);
                    put(rt, destination + 4u, G[2]);
                    put(rt, destination + 8u, G[3]);
                    put_float(rt, destination + 0xCu, ctx.fpr[0]);
                    put_float(rt, destination + 0x10u, ctx.fpr[1]);
                    put_float(rt, destination + 0x14u, ctx.fpr[2]);
                    put_float(rt, destination + 0x18u, ctx.fpr[3]);
                    put_float(rt, destination + 0x1Cu, ctx.fpr[4]);
                    put(rt, destination, 0x08CCFC90u);
                    call_here(rt, ctx, 0x089FA280u);
                    G[4] = destination + 0x30u;
                    G[5] = source + 0x30u;
                    call_here(rt, ctx, 0x089FA280u);
                }
                destination += 0x40u;
            } while (count != index);
        }
    }
}
// Makes the object at a0 take the link state of the object at a1 (0x08C00860, 0x08C27F70, then the +8 and +0xC chains
// are walked). Does nothing when the two are the same object. Returns a0.
void func_08C280A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[16] = G[4]; if (G[4] != G[5]) { G[5] = word(rt, G[4] + 8u); G[19] = G[4] + 0xCu; G[18] = G[4] + 8u; call_here(rt, ctx, 0x08C00860u); G[6] = G[16] + 4u; put(rt, G[16] + 0xCu, G[6]); G[20] = G[16] + 0x10u; put(rt, G[16] + 8u, 0u); put(rt, G[16] + 0x10u, G[6]); G[5] = word(rt, G[17] + 8u); put(rt, G[16] + 0x14u, 0u); if (G[5] != 0u) { G[4] = G[16]; call_here(rt, ctx, 0x08C27F70u); put(rt, G[16] + 8u, G[2]); for (;;) { G[3] = word(rt, G[2] + 8u); if (G[3] == 0u) break; G[2] = G[3]; } put(rt, G[19], G[2]); G[3] = word(rt, G[18]); for (;;) { G[2] = word(rt, G[3] + 0xCu); if (G[2] == 0u) break; G[3] = G[2]; } put(rt, G[20], G[3]); G[2] = word(rt, G[17] + 0x14u); put(rt, G[16] + 0x14u, G[2]); } } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// Walks the tree of records from a1 (the child at +0xC is visited first, then the chain at +8): each node's child goes
// through this function again, and the node's pointer at +0x1C is released (0x08B60804, 0x08B8542C when the count is not
// positive) before 0x08A69D68 and 0x08A5BC54 finish it. A node whose pointer is the 0x08D74FD0 empty representation is skipped.
void func_08C2BA70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    u32 node = G[5];
    {
        GuestFrame frame(ctx, 0x30u);
        if (node != 0u) {
            do {
                G[5] = word(rt, node + 0xCu);
                G[4] = self;
                const u32 slot = node + 0x10u;
                call_here(rt, ctx, 0x08C2BA70u);
                const u32 record = word(rt, node + 0x1Cu);
                G[5] = 0xFFFFFFFFu;
                const u32 next = word(rt, node + 8u);
                const u32 representation = record - 0xCu;
                G[4] = record - 4u;
                if (representation != kEmptyRepresentation) {
                    call_here(rt, ctx, 0x08B60804u);
                    G[4] = representation;
                    G[5] = frame.at(0u);
                    if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
                }
                G[4] = slot;
                call_here(rt, ctx, 0x08A69D68u);
                G[4] = node;
                G[5] = 0x24u;
                G[6] = 4u;
                call_here(rt, ctx, 0x08A5BC54u);
                node = next;
            } while (node != 0u);
        }
    }
}
// Calls a pointer-to-member style target: the adjustment word at self + 0x18 (sra 1) offsets the object found through
// a2, and the target is the pointer at self + 0x14 itself, or (low bit set) the vtable entry at that pointer. Returns
// through 0x08A5B9EC with the frame buffer, after 0x08A76ABC has filled the buffer.
void func_08C37F8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[5] = G[8]; G[17] = G[4]; G[4] = frame.at(0u); G[16] = G[6]; call_here(rt, ctx, 0x08A76ABCu); G[5] = word(rt, G[17] + 0x18u); G[16] = word(rt, G[16]); G[6] = word(rt, G[17] + 0x14u); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = G[5] & 1u; G[7] = G[6]; G[4] = G[16] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]) + G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[17] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x1Cu); G[2] = word(rt, G[4]) + G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[17] + 0x1Cu); G[4] = G[3] + G[5]; } G[5] = frame.at(0u); call_here(rt, ctx, G[2]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
// Fills a 0x24-byte object at self from the descriptor at a1: the words at +0x0C..+0x24 of a1 go to the object's
// fields (each pointer offset by self), then 0x08C771D4 and 0x08C54A7C finish it on the object at self + 0xC.
void func_08C7A064(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5] + 4u; G[16] = G[4]; G[17] = G[16] + 0xCu; G[2] = word(rt, G[5] + 8u); G[12] = word(rt, G[5]); G[6] = word(rt, G[5] + 0x10u); G[7] = word(rt, G[5] + 4u); G[4] = word(rt, G[2] - 0xCu); put(rt, G[16] + 4u, 0u); G[4] = G[16] + G[4]; G[2] = word(rt, G[6] - 0xCu); G[3] = word(rt, G[7] - 0xCu); G[6] = word(rt, G[12] - 0xCu); G[11] = word(rt, G[5] + 0x24u); G[7] = word(rt, G[5] + 0xCu); G[8] = word(rt, G[5] + 0x14u); G[9] = word(rt, G[5] + 0x18u); G[10] = word(rt, G[5] + 0x20u); G[2] += G[16]; G[3] += G[16]; G[6] += G[16]; put(rt, G[4], G[7]); G[4] = G[17]; put(rt, G[2] + 8u, G[8]); put(rt, G[3], G[9]); put(rt, G[16], G[12]); put(rt, G[6], G[10]); put(rt, G[16] + 8u, G[11]); call_here(rt, ctx, 0x08C771D4u); G[2] = word(rt, G[16]); G[5] = G[17]; G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; call_here(rt, ctx, 0x08C54A7Cu); } G[16] = s0; G[17] = s1; G[18] = s2; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_212
} // namespace gt::game

#define HOT212(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_212::name, gt::ReturnKind::kind)
HOT212(0x08844828u, func_08844828, Word);
HOT212(0x08879354u, func_08879354, Word);
HOT212(0x0892A1F4u, func_0892A1F4, Word);
HOT212(0x08984A40u, func_08984A40, Word);
HOT212(0x08999370u, func_08999370, Word);
HOT212(0x089A62D8u, func_089A62D8, Word);
HOT212(0x089BE400u, func_089BE400, Word);
HOT212(0x089D3FACu, func_089D3FAC, Word);
HOT212(0x089D41E0u, func_089D41E0, Word);
HOT212(0x089DF454u, func_089DF454, Word);
HOT212(0x08A5DAB8u, func_08A5DAB8, Word);
// HOT212(0x08C5D020u, func_08C5D020, Word);  // no comparable synthetic case yet
HOT212(0x08845910u, func_08845910, Word);
HOT212(0x08847088u, func_08847088, Word);
HOT212(0x0884DA48u, func_0884DA48, Word);
HOT212(0x08A2D378u, func_08A2D378, Word);
HOT212(0x088795B4u, func_088795B4, Word);
// HOT212(0x0892A2C0u, func_0892A2C0, Word);  // no comparable synthetic case yet
HOT212(0x08984BBCu, func_08984BBC, Word);
HOT212(0x08984DE0u, func_08984DE0, Word);
HOT212(0x089DF5CCu, func_089DF5CC, Word);
HOT212(0x089D3EF0u, func_089D3EF0, Word);
HOT212(0x089E40F8u, func_089E40F8, Word);
HOT212(0x089E4908u, func_089E4908, Word);
HOT212(0x089D44ECu, func_089D44EC, Word);
HOT212(0x089DF928u, func_089DF928, Word);
HOT212(0x08A034A0u, func_08A034A0, Word);
HOT212(0x089E403Cu, func_089E403C, Word);
HOT212(0x089E41B4u, func_089E41B4, Word);
HOT212(0x089DF510u, func_089DF510, Word);
HOT212(0x08A031D8u, func_08A031D8, Word);
HOT212(0x08A0311Cu, func_08A0311C, Word);
HOT212(0x08A5F674u, func_08A5F674, Word);
HOT212(0x08A72F34u, func_08A72F34, Word);
HOT212(0x08A82D30u, func_08A82D30, Word);
HOT212(0x08A85704u, func_08A85704, Word);
HOT212(0x08A87A38u, func_08A87A38, Word);
HOT212(0x08A8ABD4u, func_08A8ABD4, Word);
HOT212(0x08A95CA8u, func_08A95CA8, Word);
HOT212(0x08A975C8u, func_08A975C8, Word);
HOT212(0x08AAFE14u, func_08AAFE14, Word);
HOT212(0x08AB1598u, func_08AB1598, Word);
// HOT212(0x08C5D104u, func_08C5D104, Word);  // no comparable synthetic case yet
HOT212(0x0885DDD8u, func_0885DDD8, Word);
HOT212(0x08876E04u, func_08876E04, Word);
HOT212(0x088818A0u, func_088818A0, Word);
HOT212(0x08895AC4u, func_08895AC4, Word);
HOT212(0x088A748Cu, func_088A748C, Word);
HOT212(0x088AB4A4u, func_088AB4A4, Word);
HOT212(0x088B3FC4u, func_088B3FC4, Word);
HOT212(0x088BC000u, func_088BC000, Word);
HOT212(0x088C5834u, func_088C5834, Float);
HOT212(0x088CC058u, func_088CC058, Word);
HOT212(0x088EF93Cu, func_088EF93C, Word);
HOT212(0x088F3084u, func_088F3084, Word);
HOT212(0x08920470u, func_08920470, Word);
HOT212(0x08936944u, func_08936944, Word);
HOT212(0x0894F514u, func_0894F514, Float);
HOT212(0x089724D8u, func_089724D8, Word);
HOT212(0x089727C0u, func_089727C0, Word);
HOT212(0x089729F4u, func_089729F4, Word);
HOT212(0x089739ECu, func_089739EC, Word);
HOT212(0x0897E2E0u, func_0897E2E0, Word);
HOT212(0x0898A0CCu, func_0898A0CC, Word);
HOT212(0x089A0610u, func_089A0610, Word);
HOT212(0x089A6160u, func_089A6160, Word);
// HOT212(0x089B8DA0u, func_089B8DA0, Word);  // no comparable synthetic case yet
// HOT212(0x089C946Cu, func_089C946C, Word);  // no comparable synthetic case yet
HOT212(0x08A01014u, func_08A01014, Word);
HOT212(0x08A0AA60u, func_08A0AA60, Word);
HOT212(0x08A10F4Cu, func_08A10F4C, Word);
HOT212(0x08A110C4u, func_08A110C4, Word);
HOT212(0x08A26124u, func_08A26124, Word);
HOT212(0x08A5CEB8u, func_08A5CEB8, Word);
HOT212(0x08A5FF2Cu, func_08A5FF2C, Word);
HOT212(0x08A629FCu, func_08A629FC, Word);
// HOT212(0x08A737ECu, func_08A737EC, Word);  // no comparable synthetic case yet
HOT212(0x08A8E0E8u, func_08A8E0E8, Word);
HOT212(0x08A907CCu, func_08A907CC, Word);
// HOT212(0x08A96560u, func_08A96560, Word);  // no comparable synthetic case yet
HOT212(0x08A9C650u, func_08A9C650, Word);
// HOT212(0x08AB06CCu, func_08AB06CC, Word);  // no comparable synthetic case yet
// HOT212(0x08AB1E50u, func_08AB1E50, Word);  // no comparable synthetic case yet
HOT212(0x08AC4794u, func_08AC4794, Word);
HOT212(0x08AE0BACu, func_08AE0BAC, Word);
HOT212(0x08AFA4B8u, func_08AFA4B8, Word);
HOT212(0x08B05444u, func_08B05444, Word);
// HOT212(0x08B10A7Cu, func_08B10A7C, Word);  // no comparable synthetic case yet
HOT212(0x08B14724u, func_08B14724, Word);
// HOT212(0x08B1A338u, func_08B1A338, Word);  // no comparable synthetic case yet
HOT212(0x08B212D8u, func_08B212D8, Word);
HOT212(0x08B31150u, func_08B31150, Word);
HOT212(0x08B38A84u, func_08B38A84, Word);
HOT212(0x08B47D10u, func_08B47D10, Word);
HOT212(0x08B77F84u, func_08B77F84, Word);
HOT212(0x08B8782Cu, func_08B8782C, Word);
HOT212(0x08BE84CCu, func_08BE84CC, Word);
HOT212(0x08C280A0u, func_08C280A0, Word);
HOT212(0x08C2BA70u, func_08C2BA70, Word);
HOT212(0x08C37F8Cu, func_08C37F8C, Word);
// HOT212(0x08C7A064u, func_08C7A064, Word);  // no comparable synthetic case yet
