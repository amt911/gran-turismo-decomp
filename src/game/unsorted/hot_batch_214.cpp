// Hot batch 214: forty-nine-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_214 {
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

// The `std::string` representation every empty string shares (0x08D74FD0 for the stream readers, 0x08D75298 for the notifier).
constexpr u32 kEmptyStreamText = 0x08D74FD0u;
constexpr u32 kEmptyNotifierText = 0x08D75298u;

// Drops one reference of the string whose characters start at `data` (representation at data - 0xC, count at data - 4): the shared
// empty representation is left alone, otherwise 0x08B60804 decrements the count and `destroy` frees the representation at zero or
// below. a0 / a1 are left as the original leaves them (the pointer and -1, or the representation and the frame).
void drop_string_reference(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 data, u32 empty_text, u32 destroy) {
    const u32 representation = data - 0xCu;
    ctx.gpr[4] = data - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (representation == empty_text) return;
    const s32 remaining = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
    ctx.gpr[4] = representation;
    ctx.gpr[5] = frame.at(0u);
    if (remaining <= 0) call_set(rt, ctx, destroy, {representation, frame.at(0u)});
}

// 0x088771CC / 0x08877290: reads a value pair into a frame slot through three calls, and when the second field of the result is
// positive looks an object up (0x088757B0 with the constant 0x08CA0074) and hands it the float the pair came with (`adjust`).
void notify_with_scale(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 adjust) {
    const u32 self = ctx.gpr[4];
    const float saved_f20 = ctx.fpr[20];
    {
        GuestFrame frame(ctx, 0x40u);
        const u32 text = frame.at(4u);
        call_set(rt, ctx, 0x08AB85F0u, {text});
        call_set(rt, ctx, 0x08AB856Cu, {text});
        const u32 low = call_set(rt, ctx, 0x08B77BF4u, {ctx.gpr[2]});
        call_set(rt, ctx, 0x08B71EC8u, {low, ctx.gpr[3]});
        const float scale = ctx.fpr[0];
        ctx.fpr[20] = scale;
        const s32 count = static_cast<s32>(word(rt, frame.at(0xCu)));
        ctx.gpr[2] = static_cast<u32>(count);
        ctx.gpr[4] = self;
        ctx.gpr[5] = 0x08CA0074u;
        if (count > 0) {
            const u32 found = call_set(rt, ctx, 0x088757B0u, {self, 0x08CA0074u});
            ctx.gpr[4] = found + 0xCu;
            ctx.fpr[12] = scale;
            if (found != 0u) call_set(rt, ctx, adjust, {found + 0xCu});
        }
        const u32 data = word(rt, frame.at(4u));
        ctx.gpr[3] = data;
        ctx.gpr[2] = kEmptyNotifierText;
        drop_string_reference(rt, ctx, frame, data, kEmptyNotifierText, 0x08B93554u);
    }
    ctx.fpr[20] = saved_f20;
}

// 0x089714C0 / 0x08971584 / 0x08971648 / 0x0897170C: reads a byte from the stream a1 (its virtual +8 gets a descriptor tagged
// 0x08CCD9C0 and a temporary string that points at the byte), drops the string, and when the byte is non-zero calls
// `target(self, argument)`.
void forward_stream_flag(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, u32 argument) {
    const u32 self = ctx.gpr[4];
    const u32 stream = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 vtable = word(rt, stream);
    ctx.gpr[6] = vtable;
    put(rt, frame.at(8u), kEmptyStreamText + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), frame.at(1u));
    put(rt, frame.at(4u), 0x08CCD9C0u);
    call_set(rt, ctx, word(rt, vtable + 8u), {stream, frame.at(4u), vtable});
    const u32 data = word(rt, frame.at(8u));
    ctx.gpr[3] = data;
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, frame.at(4u), 0x08CCD990u);
    drop_string_reference(rt, ctx, frame, data, kEmptyStreamText, 0x08B8542Cu);
    const u32 flag = rt.memory().load8(frame.at(1u));
    ctx.gpr[2] = flag;
    ctx.gpr[4] = self;
    ctx.gpr[5] = argument;
    if (flag != 0u) call_set(rt, ctx, target, {self, argument});
}

// 0x08BE8408 / 0x08C0CE08: copies the 0x40-byte entries [source, end) to `destination`: a word pair, five floats and the table
// 0x08CCFC90 at the head, then two 0x089FA280 calls for the sub-objects at +0x20 and +0x30; a null destination skips the copy but
// still advances. Returns the destination after the last entry.
void copy_entry_range(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 source = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 destination = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    if (source != end) {
        ctx.gpr[2] = 0x08CD0000u;
        do {
            ctx.gpr[4] = destination + 0x20u;
            ctx.gpr[5] = source + 0x20u;
            if (destination != 0u) {
                ctx.gpr[2] = word(rt, source + 4u);
                ctx.gpr[3] = word(rt, source + 8u);
                for (unsigned i = 0; i < 5u; ++i) ctx.fpr[i] = float_at(rt, source + 0xCu + 4u * i);
                put(rt, destination + 4u, ctx.gpr[2]);
                put(rt, destination + 8u, ctx.gpr[3]);
                for (unsigned i = 0; i < 5u; ++i) put_float(rt, destination + 0xCu + 4u * i, ctx.fpr[i]);
                put(rt, destination, 0x08CCFC90u);
                call_set(rt, ctx, 0x089FA280u, {destination + 0x20u, source + 0x20u});
                call_set(rt, ctx, 0x089FA280u, {destination + 0x30u, source + 0x30u});
            }
            source += 0x40u;
            destination += 0x40u;
        } while (source != end);
    }
    ctx.gpr[2] = destination;
}

// 0x08C1C680 and its four copies: a tail call through a bound member-function pointer pair. self + 0x14 / +0x18 is the first
// (function or vtable offset, adjustment << 1 | virtual) applied to the object *a2; the result is adjusted again by the pair at
// +0x1C / +0x20, and the resolved function is entered with the original arguments (a1, a3 -> a2, t0 -> a3) by a jump.
void forward_member_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = ctx.gpr[4];
        const u32 argument1 = ctx.gpr[5];
        const u32 holder_slot = ctx.gpr[6];
        const u32 argument2 = ctx.gpr[7];
        const u32 argument3 = ctx.gpr[8];
        const u32 adjustment = word(rt, self + 0x18u);
        const u32 holder = word(rt, holder_slot);
        const u32 function = word(rt, self + 0x14u);
        const u32 object = holder + sra(adjustment, 1);
        ctx.gpr[9] = adjustment;
        ctx.gpr[6] = holder;
        ctx.gpr[5] = function;
        ctx.gpr[4] = object;
        ctx.gpr[3] = adjustment & 1u;
        ctx.gpr[2] = function;
        if ((adjustment & 1u) != 0u) ctx.gpr[2] = word(rt, word(rt, object) + function);
        call_here(rt, ctx, ctx.gpr[2]);
        const u32 resolved = ctx.gpr[2];
        ctx.gpr[5] = resolved;
        const u32 second = word(rt, self + 0x20u);
        const u32 half = sra(second, 1);
        ctx.gpr[3] = half;
        ctx.gpr[2] = second & 1u;
        ctx.gpr[4] = resolved + half;
        if ((second & 1u) != 0u) {
            const u32 offset = word(rt, self + 0x1Cu);
            ctx.gpr[3] = offset;
            ctx.gpr[2] = word(rt, ctx.gpr[4]) + offset;
            target = word(rt, ctx.gpr[2]);
        } else {
            target = word(rt, self + 0x1Cu);
        }
        ctx.gpr[25] = target;
        ctx.gpr[5] = argument1;
        ctx.gpr[6] = argument2;
        ctx.gpr[7] = argument3;
    }
    jump(ctx, target);
}

// 0x08C1C790 and six copies: allocates a 0x24-byte node (0x08A5BC20, 4-aligned), initialises it from a1 (0x08A80214), sets its
// table to `vtable` and two (pointer, count) pairs read through a2 / a3 at +0x14/+0x18 and +0x1C/+0x20, links it into a frame
// slot (0x08A5D414), and registers that with the owner a0 (0x08A7C5C8) before releasing the slot (0x08A5B9EC).
void construct_node(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 owner = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 first = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 second_value = word(rt, second);
    const u32 first_value = word(rt, first);
    const u32 second_extra = word(rt, second + 4u);
    const u32 first_extra = word(rt, first + 4u);
    const u32 node = call_set(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call_set(rt, ctx, 0x08A80214u, {node, name});
    put(rt, node, vtable);
    put(rt, node + 0x18u, first_extra);
    put(rt, node + 0x14u, first_value);
    put(rt, node + 0x20u, second_extra);
    put(rt, node + 0x1Cu, second_value);
    put(rt, frame.at(0u), node);
    call_set(rt, ctx, 0x08A5D414u, {frame.at(4u), frame.at(0u)});
    call_set(rt, ctx, 0x08A7C5C8u, {owner, frame.at(4u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_088771CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x40u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B77BF4u); G[4] = G[2]; G[5] = G[3]; call_here(rt, ctx, 0x08B71EC8u); G[2] = word(rt, frame.at(0xCu)); ctx.fpr[20] = ctx.fpr[0]; G[4] = G[17]; G[5] = 0x08CA0074u; if (static_cast<std::int32_t>(G[2]) > 0) { call_here(rt, ctx, 0x088757B0u); G[4] = G[2] + 0xCu; ctx.fpr[12] = ctx.fpr[20]; if (G[2] != 0u) call_here(rt, ctx, 0x08AF4470u); } G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; }
void func_089714C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_stream_flag(rt, ctx, 0x089664D4u, 4u); }
void func_0899DDA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x30u); G[4] = frame.at(0u); G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x0899DD60u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA496Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0899D164u); ctx.fpr[20] = ctx.fpr[0]; if (static_cast<std::int32_t>(G[17]) > 0) { G[16] = word(rt, G[18]); G[4] = 0x08CA485Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[20] = ctx.fpr[0]; } G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA496Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[16]; call_here(rt, ctx, 0x0899D214u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
void func_08BE8408(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_entry_range(rt, ctx); }
void func_08C06570(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; const std::uint32_t s7 = G[23]; { GuestFrame frame(ctx, 0x40u); G[23] = G[4] + 4u; G[22] = G[6]; G[21] = G[5]; G[20] = G[4]; G[2] = word(rt, G[4] + 4u) - G[6]; G[19] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 4); G[17] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[16] = G[6]; G[18] = 0u; do { G[4] = G[17]; G[5] = G[16]; G[18] += 1u; call_here(rt, ctx, 0x089641C4u); G[16] += 0x10u; G[17] += 0x10u; } while (G[19] != G[18]); } G[5] = word(rt, G[23]); G[4] = G[17]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08C06560u); G[3] = word(rt, G[20] + 4u); G[2] = (G[22] - G[21]) & 0xFFFFFFF0u; G[3] -= G[2]; put(rt, G[20] + 4u, G[3]); G[2] = G[21]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; G[23] = s7; }
void func_08C24FDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; const std::uint32_t s7 = G[23]; { GuestFrame frame(ctx, 0x40u); G[23] = G[4] + 4u; G[22] = G[6]; G[21] = G[5]; G[20] = G[4]; G[2] = word(rt, G[4] + 4u) - G[6]; G[19] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 2); G[17] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[16] = G[6]; G[18] = 0u; do { G[4] = G[17]; G[5] = G[16]; G[18] += 1u; call_here(rt, ctx, 0x08A6A23Cu); G[16] += 4u; G[17] += 4u; } while (G[19] != G[18]); } G[5] = word(rt, G[23]); G[4] = G[17]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08C24F98u); G[3] = word(rt, G[20] + 4u); G[2] = (G[22] - G[21]) & 0xFFFFFFFCu; G[3] -= G[2]; put(rt, G[20] + 4u, G[3]); G[2] = G[21]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; G[23] = s7; }
void func_08C1C680(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[7]; G[18] = G[8]; G[17] = G[5]; G[16] = G[4]; G[9] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[6]); G[5] = word(rt, G[16] + 0x14u); G[4] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[9]) >> 1); G[3] = G[9] & 1u; G[2] = G[5]; if (G[3] != 0u) G[2] = word(rt, word(rt, G[4]) + G[5]); call_here(rt, ctx, G[2]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]) + G[3]; G[25] = word(rt, G[2]); } else { G[25] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } G[5] = G[17]; G[6] = G[19]; G[7] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, G[25]); }
void func_08C1C790(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD1EB0u); }
void func_08C5CC70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { G[2] = 0x08CE0000u; GuestFrame frame(ctx, 0x20u); G[6] = G[6] != 0u ? 1u : 0u; G[2] = 0x08CDB838u; G[17] = G[5]; G[5] = 0u; G[16] = G[4]; put(rt, G[4] + 4u, G[6]); put(rt, G[4], G[2]); G[6] = 0u; put(rt, G[4] + 8u, 0u); call_here(rt, ctx, 0x08B60910u); G[2] = 0x08CDB890u; G[5] = 0x08CB0000u; put(rt, G[16], G[2]); G[5] = 0x08CB57E4u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[5] = G[17]; G[4] = frame.at(0u); G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); G[4] = G[16]; G[5] = word(rt, frame.at(0u)); G[6] = 0u; call_here(rt, ctx, 0x08B60910u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B61BC8u); } } } G[16] = s0; G[17] = s1; }
void func_08877290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { notify_with_scale(rt, ctx, 0x08AF4468u); }
void func_08971584(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_stream_flag(rt, ctx, 0x089664D4u, 1u); }
void func_08971648(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_stream_flag(rt, ctx, 0x08966610u, 4u); }
void func_0897170C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_stream_flag(rt, ctx, 0x08966610u, 1u); }
void func_0899DE64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x30u); G[4] = frame.at(0u); G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x0899DD60u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA496Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0899D164u); ctx.fpr[20] = ctx.fpr[0]; if (static_cast<std::int32_t>(G[17]) > 0) { G[16] = word(rt, G[18]); G[4] = 0x08CA485Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[20] = ctx.fpr[0]; } G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA496Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[16]; call_here(rt, ctx, 0x0899D174u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
void func_08C0CE08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { G[2] = 0x08CD0000u; G[20] = 0x08CCFC90u; G[18] = G[4]; do { G[4] = G[16] + 0x20u; G[5] = G[17] + 0x20u; if (G[16] != 0u) { G[2] = word(rt, G[17] + 4u); G[3] = word(rt, G[17] + 8u); ctx.fpr[0] = float_at(rt, G[17] + 0xCu); ctx.fpr[1] = float_at(rt, G[17] + 0x10u); ctx.fpr[2] = float_at(rt, G[17] + 0x14u); ctx.fpr[3] = float_at(rt, G[17] + 0x18u); ctx.fpr[4] = float_at(rt, G[17] + 0x1Cu); put(rt, G[16] + 4u, G[2]); put(rt, G[16] + 8u, G[3]); put_float(rt, G[16] + 0xCu, ctx.fpr[0]); put_float(rt, G[16] + 0x10u, ctx.fpr[1]); put_float(rt, G[16] + 0x14u, ctx.fpr[2]); put_float(rt, G[16] + 0x18u, ctx.fpr[3]); put_float(rt, G[16] + 0x1Cu, ctx.fpr[4]); put(rt, G[16], G[20]); call_here(rt, ctx, 0x089FA280u); G[5] = G[17] + 0x30u; G[4] = G[16] + 0x30u; call_here(rt, ctx, 0x089FA280u); } G[17] = G[18] + 0x40u; G[18] = G[17]; G[16] += 0x40u; } while (G[17] != G[19]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08C122C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; const std::uint32_t s7 = G[23]; { GuestFrame frame(ctx, 0x40u); G[23] = G[4] + 4u; G[22] = G[6]; G[21] = G[5]; G[20] = G[4]; G[2] = word(rt, G[4] + 4u) - G[6]; G[19] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 4); G[17] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[16] = G[6]; G[18] = 0u; do { G[4] = G[17]; G[5] = G[16]; G[18] += 1u; call_here(rt, ctx, 0x089FB570u); G[16] += 0x10u; G[17] += 0x10u; } while (G[19] != G[18]); } G[5] = word(rt, G[23]); G[4] = G[17]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08C12284u); G[3] = word(rt, G[20] + 4u); G[2] = (G[22] - G[21]) & 0xFFFFFFF0u; G[3] -= G[2]; put(rt, G[20] + 4u, G[3]); G[2] = G[21]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; G[23] = s7; }
void func_08C24C98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_member_call(rt, ctx); }
void func_08C2A814(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_member_call(rt, ctx); }
void func_08C375F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_member_call(rt, ctx); }
void func_08C37824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_member_call(rt, ctx); }
void func_08C1F1D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; { GuestFrame frame(ctx, 0x30u); G[22] = G[4]; G[4] = 0x24u; G[17] = G[5]; G[5] = 4u; G[21] = word(rt, G[7]); G[20] = word(rt, G[6]); G[19] = word(rt, G[7] + 4u); G[18] = word(rt, G[6] + 4u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08A80214u); G[2] = 0x08CD25B8u; G[17] = frame.at(4u); put(rt, G[16], G[2]); G[4] = G[17]; G[5] = frame.at(0u); put(rt, G[16] + 0x18u, G[18]); put(rt, G[16] + 0x14u, G[20]); put(rt, G[16] + 0x20u, G[19]); put(rt, G[16] + 0x1Cu, G[21]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[22]; G[5] = G[17]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; }
void func_08C1F404(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; { GuestFrame frame(ctx, 0x30u); G[22] = G[4]; G[4] = 0x24u; G[17] = G[5]; G[5] = 4u; G[21] = word(rt, G[7]); G[20] = word(rt, G[6]); G[19] = word(rt, G[7] + 4u); G[18] = word(rt, G[6] + 4u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08A80214u); G[2] = 0x08CD2600u; G[17] = frame.at(4u); put(rt, G[16], G[2]); G[4] = G[17]; G[5] = frame.at(0u); put(rt, G[16] + 0x18u, G[18]); put(rt, G[16] + 0x14u, G[20]); put(rt, G[16] + 0x20u, G[19]); put(rt, G[16] + 0x1Cu, G[21]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[22]; G[5] = G[17]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; }
void func_08C24358(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; { GuestFrame frame(ctx, 0x30u); G[22] = G[4]; G[4] = 0x24u; G[17] = G[5]; G[5] = 4u; G[21] = word(rt, G[7]); G[20] = word(rt, G[6]); G[19] = word(rt, G[7] + 4u); G[18] = word(rt, G[6] + 4u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08A80214u); G[2] = 0x08CD36E0u; G[17] = frame.at(4u); put(rt, G[16], G[2]); G[4] = G[17]; G[5] = frame.at(0u); put(rt, G[16] + 0x18u, G[18]); put(rt, G[16] + 0x14u, G[20]); put(rt, G[16] + 0x20u, G[19]); put(rt, G[16] + 0x1Cu, G[21]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[22]; G[5] = G[17]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; }
void func_08C248EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; { GuestFrame frame(ctx, 0x30u); G[22] = G[4]; G[4] = 0x24u; G[17] = G[5]; G[5] = 4u; G[21] = word(rt, G[7]); G[20] = word(rt, G[6]); G[19] = word(rt, G[7] + 4u); G[18] = word(rt, G[6] + 4u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08A80214u); G[2] = 0x08CD3948u; G[17] = frame.at(4u); put(rt, G[16], G[2]); G[4] = G[17]; G[5] = frame.at(0u); put(rt, G[16] + 0x18u, G[18]); put(rt, G[16] + 0x14u, G[20]); put(rt, G[16] + 0x20u, G[19]); put(rt, G[16] + 0x1Cu, G[21]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[22]; G[5] = G[17]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; }
void func_08C24DA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD39D0u); }
void func_08C29A14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; { GuestFrame frame(ctx, 0x30u); G[22] = G[4]; G[4] = 0x24u; G[17] = G[5]; G[5] = 4u; G[21] = word(rt, G[7]); G[20] = word(rt, G[6]); G[19] = word(rt, G[7] + 4u); G[18] = word(rt, G[6] + 4u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08A80214u); G[2] = 0x08CD41E0u; G[17] = frame.at(4u); put(rt, G[16], G[2]); G[4] = G[17]; G[5] = frame.at(0u); put(rt, G[16] + 0x18u, G[18]); put(rt, G[16] + 0x14u, G[20]); put(rt, G[16] + 0x20u, G[19]); put(rt, G[16] + 0x1Cu, G[21]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[22]; G[5] = G[17]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; }
void func_08C2A1D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; { GuestFrame frame(ctx, 0x30u); G[22] = G[4]; G[4] = 0x24u; G[17] = G[5]; G[5] = 4u; G[21] = word(rt, G[7]); G[20] = word(rt, G[6]); G[19] = word(rt, G[7] + 4u); G[18] = word(rt, G[6] + 4u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08A80214u); G[2] = 0x08CD4270u; G[17] = frame.at(4u); put(rt, G[16], G[2]); G[4] = G[17]; G[5] = frame.at(0u); put(rt, G[16] + 0x18u, G[18]); put(rt, G[16] + 0x14u, G[20]); put(rt, G[16] + 0x20u, G[19]); put(rt, G[16] + 0x1Cu, G[21]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[22]; G[5] = G[17]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; }
void func_08C2A6F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; { GuestFrame frame(ctx, 0x30u); G[22] = G[4]; G[4] = 0x24u; G[17] = G[5]; G[5] = 4u; G[21] = word(rt, G[7]); G[20] = word(rt, G[6]); G[19] = word(rt, G[7] + 4u); G[18] = word(rt, G[6] + 4u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08A80214u); G[2] = 0x08CD4348u; G[17] = frame.at(4u); put(rt, G[16], G[2]); G[4] = G[17]; G[5] = frame.at(0u); put(rt, G[16] + 0x18u, G[18]); put(rt, G[16] + 0x14u, G[20]); put(rt, G[16] + 0x20u, G[19]); put(rt, G[16] + 0x1Cu, G[21]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[22]; G[5] = G[17]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; }
void func_08C2A924(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; { GuestFrame frame(ctx, 0x30u); G[22] = G[4]; G[4] = 0x24u; G[17] = G[5]; G[5] = 4u; G[21] = word(rt, G[7]); G[20] = word(rt, G[6]); G[19] = word(rt, G[7] + 4u); G[18] = word(rt, G[6] + 4u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08A80214u); G[2] = 0x08CD4390u; G[17] = frame.at(4u); put(rt, G[16], G[2]); G[4] = G[17]; G[5] = frame.at(0u); put(rt, G[16] + 0x18u, G[18]); put(rt, G[16] + 0x14u, G[20]); put(rt, G[16] + 0x20u, G[19]); put(rt, G[16] + 0x1Cu, G[21]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[22]; G[5] = G[17]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; }
void func_08C2D124(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD44F0u); }
void func_08C2D68C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; { GuestFrame frame(ctx, 0x30u); G[22] = G[4]; G[4] = 0x24u; G[17] = G[5]; G[5] = 4u; G[21] = word(rt, G[7]); G[20] = word(rt, G[6]); G[19] = word(rt, G[7] + 4u); G[18] = word(rt, G[6] + 4u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08A80214u); G[2] = 0x08CD4538u; G[17] = frame.at(4u); put(rt, G[16], G[2]); G[4] = G[17]; G[5] = frame.at(0u); put(rt, G[16] + 0x18u, G[18]); put(rt, G[16] + 0x14u, G[20]); put(rt, G[16] + 0x20u, G[19]); put(rt, G[16] + 0x1Cu, G[21]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[22]; G[5] = G[17]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; }
void func_08C2DA9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; { GuestFrame frame(ctx, 0x30u); G[22] = G[4]; G[4] = 0x24u; G[17] = G[5]; G[5] = 4u; G[21] = word(rt, G[7]); G[20] = word(rt, G[6]); G[19] = word(rt, G[7] + 4u); G[18] = word(rt, G[6] + 4u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08A80214u); G[2] = 0x08CD46E8u; G[17] = frame.at(4u); put(rt, G[16], G[2]); G[4] = G[17]; G[5] = frame.at(0u); put(rt, G[16] + 0x18u, G[18]); put(rt, G[16] + 0x14u, G[20]); put(rt, G[16] + 0x20u, G[19]); put(rt, G[16] + 0x1Cu, G[21]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[22]; G[5] = G[17]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; }
void func_08C2F54C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; { GuestFrame frame(ctx, 0x30u); G[22] = G[4]; G[4] = 0x24u; G[17] = G[5]; G[5] = 4u; G[21] = word(rt, G[7]); G[20] = word(rt, G[6]); G[19] = word(rt, G[7] + 4u); G[18] = word(rt, G[6] + 4u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08A80214u); G[2] = 0x08CD4800u; G[17] = frame.at(4u); put(rt, G[16], G[2]); G[4] = G[17]; G[5] = frame.at(0u); put(rt, G[16] + 0x18u, G[18]); put(rt, G[16] + 0x14u, G[20]); put(rt, G[16] + 0x20u, G[19]); put(rt, G[16] + 0x1Cu, G[21]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[22]; G[5] = G[17]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; }
void func_08C37704(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; { GuestFrame frame(ctx, 0x30u); G[22] = G[4]; G[4] = 0x24u; G[17] = G[5]; G[5] = 4u; G[21] = word(rt, G[7]); G[20] = word(rt, G[6]); G[19] = word(rt, G[7] + 4u); G[18] = word(rt, G[6] + 4u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08A80214u); G[2] = 0x08CD56D8u; G[17] = frame.at(4u); put(rt, G[16], G[2]); G[4] = G[17]; G[5] = frame.at(0u); put(rt, G[16] + 0x18u, G[18]); put(rt, G[16] + 0x14u, G[20]); put(rt, G[16] + 0x20u, G[19]); put(rt, G[16] + 0x1Cu, G[21]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[22]; G[5] = G[17]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; }
void func_08C37934(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; { GuestFrame frame(ctx, 0x30u); G[22] = G[4]; G[4] = 0x24u; G[17] = G[5]; G[5] = 4u; G[21] = word(rt, G[7]); G[20] = word(rt, G[6]); G[19] = word(rt, G[7] + 4u); G[18] = word(rt, G[6] + 4u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08A80214u); G[2] = 0x08CD5720u; G[17] = frame.at(4u); put(rt, G[16], G[2]); G[4] = G[17]; G[5] = frame.at(0u); put(rt, G[16] + 0x18u, G[18]); put(rt, G[16] + 0x14u, G[20]); put(rt, G[16] + 0x20u, G[19]); put(rt, G[16] + 0x1Cu, G[21]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[22]; G[5] = G[17]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; }
void func_08C311E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; const std::uint32_t s7 = G[23]; { GuestFrame frame(ctx, 0x40u); G[23] = G[4] + 4u; G[22] = G[6]; G[21] = G[5]; G[20] = G[4]; G[2] = word(rt, G[4] + 4u) - G[6]; G[19] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 2); G[17] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[16] = G[6]; G[18] = 0u; do { G[4] = G[17]; G[5] = G[16]; G[18] += 1u; call_here(rt, ctx, 0x08B855E0u); G[16] += 4u; G[17] += 4u; } while (G[19] != G[18]); } G[5] = word(rt, G[23]); G[4] = G[17]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08C309E8u); G[3] = word(rt, G[20] + 4u); G[2] = (G[22] - G[21]) & 0xFFFFFFFCu; G[3] -= G[2]; put(rt, G[20] + 4u, G[3]); G[2] = G[21]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; G[23] = s7; }
void func_08C5CD5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { G[2] = 0x08CE0000u; GuestFrame frame(ctx, 0x20u); G[6] = G[6] != 0u ? 1u : 0u; G[2] = 0x08CDB838u; G[17] = G[5]; G[5] = 0u; G[16] = G[4]; put(rt, G[4] + 4u, G[6]); put(rt, G[4], G[2]); G[6] = 0u; put(rt, G[4] + 8u, 0u); call_here(rt, ctx, 0x08B60910u); G[2] = 0x08CDB890u; G[5] = 0x08CB0000u; put(rt, G[16], G[2]); G[5] = 0x08CB57E4u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[5] = G[17]; G[4] = frame.at(0u); G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); G[4] = G[16]; G[5] = word(rt, frame.at(0u)); G[6] = 0u; call_here(rt, ctx, 0x08B60910u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B61BC8u); } } } G[16] = s0; G[17] = s1; }
void func_08C5CE48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { G[2] = 0x08CE0000u; GuestFrame frame(ctx, 0x20u); G[6] = G[6] != 0u ? 1u : 0u; G[2] = 0x08CDB800u; G[17] = G[5]; G[5] = 0u; G[16] = G[4]; put(rt, G[4] + 4u, G[6]); put(rt, G[4], G[2]); G[6] = 0u; put(rt, G[4] + 8u, 0u); call_here(rt, ctx, 0x08B60C98u); G[2] = 0x08CDB8C8u; G[5] = 0x08CB0000u; put(rt, G[16], G[2]); G[5] = 0x08CB57E4u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[5] = G[17]; G[4] = frame.at(0u); G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); G[4] = G[16]; G[5] = word(rt, frame.at(0u)); G[6] = 0u; call_here(rt, ctx, 0x08B60C98u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B61BC8u); } } } G[16] = s0; G[17] = s1; }
void func_08C5CF34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { G[2] = 0x08CE0000u; GuestFrame frame(ctx, 0x20u); G[6] = G[6] != 0u ? 1u : 0u; G[2] = 0x08CDB800u; G[17] = G[5]; G[5] = 0u; G[16] = G[4]; put(rt, G[4] + 4u, G[6]); put(rt, G[4], G[2]); G[6] = 0u; put(rt, G[4] + 8u, 0u); call_here(rt, ctx, 0x08B60C98u); G[2] = 0x08CDB8C8u; G[5] = 0x08CB0000u; put(rt, G[16], G[2]); G[5] = 0x08CB57E4u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[5] = G[17]; G[4] = frame.at(0u); G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); G[4] = G[16]; G[5] = word(rt, frame.at(0u)); G[6] = 0u; call_here(rt, ctx, 0x08B60C98u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B61BC8u); } } } G[16] = s0; G[17] = s1; }
void func_088212F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(4u); G[17] = G[5]; G[5] = G[4]; G[4] = G[19]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C995DCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[19]; G[18] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); G[5] = G[17]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08C995DCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = frame.at(0u); G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x088A7608u); G[4] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x088A7608u); G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_0882D4BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[18] = frame.at(4u); G[20] = G[4]; G[4] = G[18]; G[19] = G[7]; G[17] = G[5]; G[5] = G[6]; G[6] = frame.at(1u); G[16] = frame.at(8u); call_here(rt, ctx, 0x08B85EB8u); G[6] = G[17]; G[7] = G[18]; G[8] = G[19]; G[4] = G[16]; G[5] = G[20]; call_here(rt, ctx, 0x0899C764u); G[5] = G[16]; G[4] = G[20]; call_here(rt, ctx, 0x089A9324u); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_0883D73C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x1A0u); G[5] = static_cast<std::int32_t>(G[5]) < 2 ? 1u : 0u; G[17] = frame.at(8u); G[18] = G[4]; G[4] = G[17]; G[16] = G[6]; if (G[5] == 0u) { call_here(rt, ctx, 0x0893600Cu); G[4] = G[16]; call_here(rt, ctx, 0x0883B848u); G[6] = G[2]; G[4] = G[17]; G[7] = G[3]; call_here(rt, ctx, 0x08935B10u); G[16] = word(rt, G[16] + 4u); G[4] = 0x08C9BD48u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08935EC4u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08932448u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0884B9D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = frame.at(4u); G[19] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C9CBBCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[17]; G[18] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); call_here(rt, ctx, 0x088D47ECu); G[5] = G[2]; G[4] = 0x10u; G[17] = G[2]; call_here(rt, ctx, 0x08B2B4D8u); G[16] = G[2]; G[4] = G[18]; G[5] = G[2]; call_here(rt, ctx, 0x088D51BCu); G[4] = frame.at(0u); G[5] = G[16]; G[6] = G[17]; G[7] = 1u; call_here(rt, ctx, 0x08A44D9Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_088E4DFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = G[5]; G[20] = G[4]; G[19] = G[7]; G[18] = G[6]; G[17] = G[8]; G[16] = word(rt, G[4]); G[4] = G[16] + 0x1C8u; call_here(rt, ctx, 0x08B344E0u); G[2] = sext(load16(G[16] + 0x178u), 16); G[16] += 0x178u; G[5] = G[16]; put(rt, G[21], G[2]); G[6] = 0u; G[7] = 0x10u; G[2] = word(rt, G[16] + 8u); G[3] = word(rt, G[16] + 0xCu); put(rt, G[18], G[2]); put(rt, G[18] + 4u, G[3]); G[4] = sext(load16(G[16] + 2u), 16); put(rt, G[19], G[4]); do { G[2] = word(rt, G[5] + 0x10u); G[6] += 1u; G[5] += 4u; put(rt, G[17], G[2]); G[17] += 4u; } while (G[6] != G[7]); G[4] = word(rt, G[20]) + 0x1C8u; call_here(rt, ctx, 0x08B3457Cu); G[2] = word(rt, G[21]) + 1u; G[2] = G[2] != 0u ? 1u : 0u; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_088E58DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = 1u; G[19] = 1u; G[18] = G[4]; G[17] = 2u; call_here(rt, ctx, 0x08B0979Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B09908u); G[16] = word(rt, G[18]); bool bad = false; for (;;) { G[4] = G[16]; if (G[16] != 0u) { G[2] = load8(G[16] + 0x521u); if (G[2] != 0u) { bad = true; break; } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[4] = G[16]; if (G[2] == 0u) { bad = true; break; } call_here(rt, ctx, 0x088ED560u); G[4] = G[16]; G[5] = 0u; call_here(rt, ctx, 0x088ED6F4u); store8(G[16] + 0x521u, G[20]); put(rt, G[16] + 0x50Cu, G[19]); } G[17] -= 1u; G[16] = word(rt, G[18] + 4u); if (G[17] == 0u) break; } if (bad) { G[4] = G[18]; call_here(rt, ctx, 0x088E57CCu); G[2] = 0u; } else G[2] = 1u; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_088E77D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[7] = 0u; G[17] = G[6]; G[6] = 2u; G[2] = word(rt, G[4] + 0x10u); G[16] = G[4]; if (G[2] == G[5]) { G[3] = word(rt, G[4]); G[2] = 0xB4u; put(rt, G[4] + 0x14u, G[2]); G[5] = 0xBu; G[4] = word(rt, G[3] + 0x5C8u); call_here(rt, ctx, 0x08917E80u); G[4] = word(rt, G[16]); G[5] = word(rt, G[16] + 0x10u); call_here(rt, ctx, 0x088DA788u); G[6] = word(rt, G[16] + 0x1Cu); G[4] = word(rt, G[2] + 0x74u); G[5] = word(rt, G[16] + 0x24u); G[3] = (G[6] << 2) + G[16]; G[4] -= G[5]; put(rt, G[16] + 0x28u, G[4]); G[6] += 1u; G[5] = G[17]; put(rt, G[3] + 0x30u, G[4]); G[3] = word(rt, G[2] + 0x74u); G[4] = word(rt, G[16]); put(rt, G[16] + 0x1Cu, G[6]); put(rt, G[16] + 0x24u, G[3]); G[2] = word(rt, G[4] + 0x618u); store8(G[2], 0u); G[4] = word(rt, G[16] + 8u); G[6] = word(rt, G[16] + 0x28u); G[2] = word(rt, G[4]); G[25] = word(rt, G[2] + 0x78u); tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, G[25]); }
void func_088E8D1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[4] + 0x30u; call_here(rt, ctx, 0x088E85C4u); G[3] = G[2]; G[2] = word(rt, G[16] + 0x54u); if (G[2] == 0u) { G[2] = 3u; G[4] = G[17]; if (G[3] == G[2]) { G[5] = 7u; call_here(rt, ctx, 0x088E8A44u); } else if (G[3] != 0u) { G[2] = sext(load16(G[17] + 0x20u), 16) + 1u; G[3] = word(rt, G[16] + 0x14u); G[3] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; if (G[3] != 0u) { G[4] = G[17]; G[5] = 0u; call_here(rt, ctx, 0x088E8A44u); } } store8(G[17] + 0x2A2u, 0u); } else { G[2] = 3u; bool go = G[3] == 0u; if (!go) { G[2] = 7u; go = G[3] == G[2]; } if (go) { G[2] = word(rt, G[16] + 0x14u); G[4] = G[17]; G[5] = 3u; store16(G[17] + 0x20u, G[2]); tail = true; } } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x088E8A44u); }
void func_088EBBF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[20] = G[4]; G[4] = word(rt, G[4] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x9Cu); G[21] = G[5] & 0xFFu; call_here(rt, ctx, G[2]); G[3] = 0u; if (G[2] != 0u) { G[17] = word(rt, G[20] + 0x538u); G[18] = word(rt, G[20] + 0xA8u); G[2] = word(rt, G[17]); G[4] = G[18]; G[19] = word(rt, G[2] + 0x2Cu); call_here(rt, ctx, 0x08B08AC0u); G[16] = G[2]; call_here(rt, ctx, 0x088D4808u); G[7] = G[2]; G[4] = G[17]; G[5] = G[18]; G[6] = G[16]; G[8] = G[21]; call_here(rt, ctx, G[19]); G[3] = 1u; if (G[2] != 0u) { put(rt, G[20] + 0x574u, 0u); put(rt, G[20] + 0x560u, 0u); put(rt, G[20] + 0x564u, 0u); put(rt, G[20] + 0x568u, 0u); put(rt, G[20] + 0x570u, 0u); } else G[3] = 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_088ECCD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[18] = G[4]; G[17] = G[6]; G[16] = G[5] & 0xFFu; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x18u); G[5] = 0u; call_here(rt, ctx, G[2]); G[4] = G[17] != 0u ? 1u : 0u; put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), G[3]); store16(frame.at(8u), G[16]); store16(frame.at(0xAu), G[4]); if (G[17] != 0u) { G[5] = 0u; G[6] = 8u; do { G[2] = G[17] + G[5]; G[4] = load16(G[2]); G[3] = frame.at(0u) + G[5]; G[5] += 2u; store16(G[3] + 0xCu, G[4]); } while (G[5] != G[6]); } G[3] = G[18]; G[4] = frame.at(0x14u); G[5] = frame.at(0x18u); do { G[2] = load8(G[3] + 0x4ACu); store8(G[4], G[2]); G[4] += 1u; G[3] += 1u; } while (G[4] != G[5]); G[4] = word(rt, G[18] + 0x538u); G[8] = frame.at(0u); G[5] = 0u; G[3] = word(rt, G[4]); G[6] = 0xFFFFFFFFu; G[7] = 3u; G[2] = word(rt, G[3] + 0xF4u); G[9] = 0x18u; call_here(rt, ctx, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088EF344(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 4u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); G[3] = word(rt, G[16] + 0x38u); G[4] = G[17]; if (G[3] != 0u) { G[2] = load8(G[16] + 0x280u); G[6] = G[3]; if (G[2] != 0u) { G[7] = G[3]; G[6] = G[16] + 0x160u; G[8] = G[16] + 0x280u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[8]); store8(G[16] + 0x280u, 0u); } else { G[7] = G[16] + 0x40u; G[8] = G[3] + 0x120u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[8]); } G[4] = G[17]; } } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3457Cu); }
void func_088F6F04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = load8(G[4] + 0xFDu); G[1] = 0x45800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[7] = G[4]; G[2] = static_cast<std::int32_t>(G[3]) < 6 ? 1u : 0u; G[1] = 0x4F000000u; ctx.fpr[2] = std::bit_cast<float>(G[1]); G[6] &= 0xFFu; G[9] = G[4] + 0x74u; ctx.fpr[12] = psp_mul(ctx.fpr[12], ctx.fpr[0]); if (G[2] != 0u) { G[4] = load8(G[4] + 0xFCu); G[2] = 0x2AAAAAABu; G[4] = G[3] + G[4]; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[4])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } ctx.fpr[1] = float_at(rt, G[5]); ctx.fpr[3] = ctx.fpr[12] - ctx.fpr[2]; const bool big = ctx.fpr[2] <= ctx.fpr[12]; { const std::uint32_t t = trunc_w_s(ctx.fpr[12]); ctx.fpr[12] = std::bit_cast<float>(t); } G[2] = ctx.hi; G[3] = (G[2] << 3) - (G[2] << 1); G[4] -= G[3]; G[2] = G[4] << 4; G[4] <<= 2; G[4] += G[2]; G[4] = G[9] + G[4]; put_float(rt, G[4], ctx.fpr[1]); G[8] = std::bit_cast<std::uint32_t>(ctx.fpr[12]); ctx.fpr[0] = float_at(rt, G[5] + 4u); put_float(rt, G[4] + 4u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[5] + 8u); put_float(rt, G[4] + 8u, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[5] + 0xCu); put_float(rt, G[4] + 0xCu, ctx.fpr[0]); if (big) { { const std::uint32_t t = trunc_w_s(ctx.fpr[3]); ctx.fpr[3] = std::bit_cast<float>(t); } G[2] = 0x80000000u; G[8] = std::bit_cast<std::uint32_t>(ctx.fpr[3]) | G[2]; } store16(G[4] + 0x12u, G[6]); store16(G[4] + 0x10u, G[8]); G[2] = load8(G[7] + 0xFDu) + 1u; store8(G[7] + 0xFDu, G[2]); } }
void func_08908098(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; G[16] = word(rt, G[4] + 0x68u) + G[5]; G[17] = word(rt, G[4] + 0x6Cu); G[3] = word(rt, G[4] + 0x34u) + G[5]; G[6] = word(rt, G[4] + 0x38u) + G[5]; G[7] = word(rt, G[4] + 0x3Cu) + G[5]; G[8] = word(rt, G[4] + 0x40u) + G[5]; G[9] = word(rt, G[4] + 0x44u) + G[5]; G[10] = word(rt, G[4] + 0x48u) + G[5]; G[11] = word(rt, G[4] + 0x4Cu) + G[5]; G[12] = word(rt, G[4] + 0x50u) + G[5]; G[13] = word(rt, G[4] + 0x54u) + G[5]; G[14] = word(rt, G[4] + 0x58u) + G[5]; G[15] = word(rt, G[4] + 0x64u) + G[5]; G[2] = word(rt, G[4] + 0x70u) + G[5]; put(rt, G[4] + 0x68u, G[16]); G[5] += G[17]; put(rt, G[4] + 0x70u, G[2]); put(rt, G[4] + 0x34u, G[3]); put(rt, G[4] + 0x38u, G[6]); put(rt, G[4] + 0x3Cu, G[7]); put(rt, G[4] + 0x40u, G[8]); put(rt, G[4] + 0x44u, G[9]); put(rt, G[4] + 0x48u, G[10]); put(rt, G[4] + 0x4Cu, G[11]); put(rt, G[4] + 0x50u, G[12]); put(rt, G[4] + 0x54u, G[13]); put(rt, G[4] + 0x58u, G[14]); put(rt, G[4] + 0x64u, G[15]); put(rt, G[4] + 0x6Cu, G[5]); G[16] = s0; G[17] = s1; }
void func_089511BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[11] = load8(G[4] + 0x10u); put(rt, G[6], G[11]); G[8] = G[6]; G[9] = G[4]; G[7] = 0u; G[1] = 0x3DD67750u; ctx.fpr[2] = std::bit_cast<float>(G[1]); do { G[2] = G[7] < 2u ? 1u : 0u; G[1] = 0x447A0000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[3] = 0x3E8u; if (G[2] == 0u) { G[2] = load16(G[9] + 0x44u); G[3] = G[2] & 0xFFFFu; ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[2])); } store16(G[6] + 4u, G[3]); ctx.fpr[1] = psp_mul(ctx.fpr[0], ctx.fpr[2]); if (G[7] == 0u) ctx.fpr[1] = -ctx.fpr[1]; ctx.fpr[0] = float_at(rt, G[4] + 0x80u); G[3] = G[7] < 1u ? 1u : 0u; G[10] = G[4] + 0x80u; ctx.fpr[0] = ctx.fpr[1] / ctx.fpr[0]; put_float(rt, G[8] + 0x2Cu, ctx.fpr[0]); if (G[3] == 0u && G[7] != G[11]) G[2] = load16(G[9] + 0x36u); else G[2] = load16(G[5] + 0xCCu); store16(G[6] + 0x18u, G[2]); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[2])); ctx.fpr[1] = psp_mul(ctx.fpr[0], ctx.fpr[2]); if (G[3] != 0u) ctx.fpr[1] = -ctx.fpr[1]; ctx.fpr[0] = float_at(rt, G[10]); G[7] += 1u; G[2] = static_cast<std::int32_t>(G[11]) < static_cast<std::int32_t>(G[7]) ? 1u : 0u; ctx.fpr[0] = ctx.fpr[1] / ctx.fpr[0]; G[4] += 4u; G[6] += 2u; G[9] += 2u; put_float(rt, G[8] + 0x54u, ctx.fpr[0]); G[8] += 4u; } while (G[2] == 0u); }
void func_08972E2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x40u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[19] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[3] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD9F0u; put(rt, frame.at(8u), G[2]); put(rt, frame.at(0x14u), G[19]); G[2] = word(rt, G[3] + 8u); G[5] = frame.at(8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[18]; G[5] = G[19]; G[6] = 0u; call_here(rt, ctx, 0x08966E24u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08972EF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x40u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[19] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[3] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD9F0u; put(rt, frame.at(8u), G[2]); put(rt, frame.at(0x14u), G[19]); G[2] = word(rt, G[3] + 8u); G[5] = frame.at(8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[18]; G[6] = G[19]; G[5] = 0u; call_here(rt, ctx, 0x08966E24u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_0898564C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD978u; put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(0x8u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, frame.at(4u)); ctx.fpr[0] = 0.0f; if (G[2] == 0u) { G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); } put_float(rt, G[18] + 0x70u, ctx.fpr[0]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0898DB58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[16] = 0x08CF0000u; G[3] = (G[5] << 2) + G[4]; G[6] = word(rt, 0x08CF68E8u); G[18] = G[4]; G[17] = G[5] + G[18]; G[2] = word(rt, G[6] + 0x58u); ctx.fpr[20] = float_at(rt, G[6] + 0x2Cu); G[2] &= 0xFFFEFFFFu; put(rt, G[6] + 0x58u, G[2]); G[5] = word(rt, G[3] + 0x228u); G[4] = word(rt, 0x08CF68E8u); call_here(rt, ctx, 0x08A4DB50u); G[4] = word(rt, 0x08CF68E8u); call_here(rt, ctx, 0x08A4D764u); G[2] = word(rt, 0x08CF68E8u); G[1] = 0x41600000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[3] = sext(load8(G[17] + 0x428u), 8); ctx.fpr[2] = float_at(rt, G[2] + 0x68u); ctx.fpr[3] = float_at(rt, G[2] + 0x24u); ctx.fpr[1] = float_at(rt, G[2] + 0x2Cu); ctx.fpr[2] = ctx.fpr[2] + ctx.fpr[0]; G[1] = 0xBF000000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[20]; ctx.fpr[2] = psp_mul(ctx.fpr[2], ctx.fpr[3]); ctx.fpr[0] = psp_mul(ctx.fpr[2], ctx.fpr[0]); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; ctx.fpr[1] = ctx.fpr[1] / ctx.fpr[2]; G[4] = trunc_w_s(ctx.fpr[1]); ctx.fpr[0] = std::bit_cast<float>(G[4]); G[2] = G[4] + 1u; store8(G[17] + 0x428u, G[2]); G[2] -= G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
void func_0898E358(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(4u); G[18] = G[4]; G[4] = G[19]; G[16] = G[7]; call_here(rt, ctx, 0x0898E170u); G[17] = word(rt, frame.at(4u)); G[4] = 0x08CA3CB8u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16]); G[4] = 0x08CA3C7Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x0898D8D4u); G[16] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_089B6344(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; call_here(rt, ctx, 0x08966434u); G[4] = G[16]; if (G[2] != 0u) { G[5] = frame.at(0u); G[6] = 0u; put(rt, frame.at(0u), 0u); call_here(rt, ctx, 0x08966E24u); ctx.fpr[12] = 0.0f; G[1] = 0xBF800000u; ctx.fpr[13] = std::bit_cast<float>(G[1]); G[4] = G[16]; call_here(rt, ctx, 0x08966CF0u); } G[4] = G[16]; call_here(rt, ctx, 0x08966370u); if (G[2] != 0u) { G[4] = G[16]; G[5] = 0u; G[6] = frame.at(0u); put(rt, frame.at(0u), 0u); call_here(rt, ctx, 0x08966E24u); ctx.fpr[13] = 0.0f; G[1] = 0xBF800000u; ctx.fpr[12] = std::bit_cast<float>(G[1]); G[4] = G[16]; call_here(rt, ctx, 0x08966CF0u); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x19Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); if (G[2] != 0u) { G[16] = word(rt, G[16] + 0xF4u); while (G[16] != 0u) { G[4] = G[16]; call_here(rt, ctx, 0x089B6344u); G[4] = G[16]; call_here(rt, ctx, 0x08968A38u); G[16] = G[2]; } } } G[16] = s0; }
void func_089F9D80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x50u); G[16] = G[4]; G[19] = G[5]; G[5] = 0x20u; G[17] = 0xFFFFFFFFu; put(rt, G[4], 0u); G[4] = 0x10u; put(rt, G[16] + 4u, 0u); put(rt, G[16] + 8u, 0u); call_here(rt, ctx, 0x08B35840u); G[3] = G[2] + 0x20u; put(rt, G[16], G[2]); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[4] = G[2]; put(rt, G[16] + 4u, G[2]); G[5] = 1u; G[6] = frame.at(0x10u); put(rt, G[16] + 8u, G[3]); G[7] = frame.at(0u); put_float(rt, frame.at(0x10u), ctx.fpr[0]); put_float(rt, frame.at(0x1Cu), ctx.fpr[0]); put_float(rt, frame.at(0x18u), ctx.fpr[0]); put_float(rt, frame.at(0x14u), ctx.fpr[0]); put(rt, frame.at(0x20u), G[17]); call_here(rt, ctx, 0x08BE6028u); G[5] = G[19]; G[18] = word(rt, G[16]); put(rt, G[16] + 0xCu, G[17]); G[2] = G[18] + 0x20u; G[4] = G[18]; put(rt, G[16] + 4u, G[2]); if (G[18] != G[19]) { call_here(rt, ctx, 0x089641C4u); G[3] = word(rt, G[19] + 0x10u); put(rt, G[18] + 0x10u, G[3]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A2E264(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; bool tail = false; { GuestFrame frame(ctx, 0x20u); G[6] = static_cast<std::int32_t>(G[6]) < 2 ? 1u : 0u; G[17] = G[7]; if (G[6] == 0u) { G[16] = word(rt, G[7]); G[4] = 0x08CAC378u; G[2] = 0x08CF0000u; G[19] = word(rt, 0x08CF6648u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17] + 4u); G[18] = G[2]; G[4] = 0x08CAC378u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[19]; G[5] = G[18]; tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (tail) jump(ctx, 0x08B0997Cu); }
void func_08A347FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[7]; G[17] = G[4]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08A343C4u); G[16] = word(rt, frame.at(4u)); G[2] = G[16] + 0x18u; if (G[16] == 0u) { G[4] = 0x08CACE80u; call_here(rt, ctx, 0x08A5BB7Cu); G[2] = G[16] + 0x18u; } if (G[2] != G[17]) { G[5] = word(rt, G[16] + 0x18u); G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A343C4u); G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) { G[4] = 0x08CACE80u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[5] = G[18]; call_here(rt, ctx, 0x08A34244u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A3E7FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[17] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CD13B0u; put(rt, G[17], G[2]); G[4] = 0x1Cu; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08B0B06Cu); put(rt, G[17] + 0x14u, G[16]); G[3] = 0x08D70000u; G[2] = 0x08D70000u; G[5] = sext(load8(0x08D77170u), 8); G[16] = 0x08D77170u; G[19] = 0x08D77178u; G[4] = G[16]; G[17] += 0x14u; if (G[5] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[19] = 0x08D77178u; G[4] = G[16]; if (G[2] != 0u) { G[2] = 0x08CD1E80u; put(rt, 0x08D77178u, G[2]); call_here(rt, ctx, 0x08B64494u); } } G[4] = word(rt, G[17]); put(rt, G[17] + 4u, G[19]); G[5] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08A3D710u); }
void func_08A44B64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[5]; if (static_cast<std::int32_t>(G[6]) > 0) { G[16] = word(rt, G[7]); G[4] = 0x08CADDF4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[2]; G[17] = G[2]; call_here(rt, ctx, 0x08B2B5E0u); G[4] = G[2]; G[6] = G[17]; G[5] = 0u; G[18] = G[2]; call_here(rt, ctx, 0x08B36018u); G[4] = frame.at(0u); G[5] = G[19]; call_here(rt, ctx, 0x08A449B8u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CADE28u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[18]; G[6] = G[17]; G[7] = 1u; call_here(rt, ctx, 0x08A44598u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A57CB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[2] = 1u; G[18] = frame.at(4u); G[17] = G[4]; G[4] = frame.at(0u); G[16] = G[7]; if (G[6] == G[2]) { call_here(rt, ctx, 0x08A57854u); G[19] = word(rt, frame.at(0u)); G[4] = 0x08CAF7ECu; if (G[19] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16]); G[4] = 0x08CAF778u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; call_here(rt, ctx, 0x08A56784u); G[4] = G[17]; if (G[17] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A58394(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = G[4]; G[19] = G[18] + 0x18u; G[16] = G[5]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CB7730u; G[5] = G[16]; G[4] = G[18] + 0x14u; put(rt, G[18], G[2]); call_here(rt, ctx, 0x08A52A98u); G[16] = word(rt, G[16]); G[4] = 0x08CAF798u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x120u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = 4u; G[4] = 0x18u; G[16] = G[2]; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[6] = G[16]; G[5] = 0u; G[7] = 0u; G[8] = 0u; G[17] = G[2]; call_here(rt, ctx, 0x08A56018u); G[4] = G[19]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[17]); call_here(rt, ctx, 0x08A5BAB8u); put(rt, G[18] + 0x1Cu, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A74758(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; std::uint32_t tail = 0u; { G[2] = word(rt, G[6]); GuestFrame frame(ctx, 0x10u); G[17] = G[6]; G[16] = G[4]; if (G[2] == 0u) { G[4] += 0x14u; G[5] = 0u; if (G[6] != G[4]) tail = 0x08A5BAD8u; } else { G[4] = word(rt, G[4] + 0x14u); bool virt = false; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x28u); call_here(rt, ctx, G[2]); virt = G[2] != 0u; } if (virt) { G[16] = word(rt, G[16] + 0x14u); if (G[16] == 0u) { G[4] = 0x08CB0C20u; call_here(rt, ctx, 0x08A5BB7Cu); } G[2] = word(rt, G[16]); G[4] = G[16]; G[5] = G[17]; G[25] = word(rt, G[2] + 0x64u); tail = G[25]; } else { G[4] = G[16] + 0x14u; if (G[17] != G[4]) { G[5] = word(rt, G[17]); tail = 0x08A5BAD8u; } } } } G[16] = s0; G[17] = s1; if (tail != 0u) jump(ctx, tail); }
void func_08A990D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x30u); G[20] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x14u); G[17] = G[19] + 4u; if (G[19] != G[20] && G[20] != G[17]) { G[21] = frame.at(0u); G[18] = G[17] - G[19]; do { call_here(rt, ctx, 0x08B7AD4Cu); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[18]) >> 2) + 1u; { const std::int32_t dividend = static_cast<std::int32_t>(G[2]); const std::int32_t divisor = static_cast<std::int32_t>(G[3]); if (divisor == 0) { ctx.lo = dividend >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = static_cast<std::uint32_t>(dividend); } else if (dividend == static_cast<std::int32_t>(0x80000000u) && divisor == -1) { ctx.lo = 0x80000000u; ctx.hi = 0u; } else { ctx.lo = static_cast<std::uint32_t>(dividend / divisor); ctx.hi = static_cast<std::uint32_t>(dividend % divisor); } } G[4] = frame.at(0u); G[5] = G[17]; G[18] += 4u; G[6] = ctx.hi << 2; G[16] = G[19] + G[6]; call_here(rt, ctx, 0x08A76ABCu); G[4] = G[17]; if (G[16] != G[17]) { G[5] = word(rt, G[16]); call_here(rt, ctx, 0x08A5BAD8u); } G[17] += 4u; G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[21]; call_here(rt, ctx, 0x08A5B9ECu); } while (G[20] != G[17]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08AB1F0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[4] = load8(G[4] + 0x14u); G[16] = word(rt, G[7]); ctx.fpr[20] = static_cast<float>(static_cast<std::int32_t>(G[4])); G[4] = 0x08CB3AF0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[13] = static_cast<float>(static_cast<std::int32_t>(G[2])); call_here(rt, ctx, 0x08B67720u); G[1] = 0x4F000000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[2] = ctx.fpr[0] - ctx.fpr[1]; const bool big = ctx.fpr[1] <= ctx.fpr[0]; G[5] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[5]); G[4] = frame.at(0u); if (big) { G[5] = trunc_w_s(ctx.fpr[2]); ctx.fpr[2] = std::bit_cast<float>(G[5]); G[2] = 0x80000000u; G[5] |= G[2]; } call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; }
void func_08AC20A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD6530u; G[18] = G[4]; G[5] = word(rt, G[4] + 0x38u); put(rt, G[4], G[2]); if (G[5] != 0u) { G[2] = load16(G[4] + 0x3Eu) & 1u; if (G[2] != 0u) put(rt, G[18] + 0x38u, 0u); else { G[2] = word(rt, G[5] - 4u); G[4] = G[2] << 2; G[3] = G[2] << 4; G[3] -= G[4]; G[3] -= G[2]; G[3] <<= 2; G[16] = G[5] + G[3]; G[3] = G[16] - 0x2Cu; G[17] = G[3]; if (G[5] != G[16]) { do { G[2] = word(rt, G[17]); G[16] = G[3]; G[4] = G[3]; G[3] = word(rt, G[2]); G[17] -= 0x2Cu; call_here(rt, ctx, G[3]); G[2] = word(rt, G[18] + 0x38u); G[3] = G[16] - 0x2Cu; } while (G[2] != G[16]); } G[4] = G[16] - 4u; call_here(rt, ctx, 0x08B61FC0u); put(rt, G[18] + 0x38u, 0u); } } store16(G[18] + 0x3Cu, 0u); G[4] = G[18] + 4u; call_here(rt, ctx, 0x08AC2680u); G[2] = 0x08CD6578u; put(rt, G[18], G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08AC3490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = static_cast<std::int32_t>(G[6]) < 0x118 ? 1u : 0u; G[2] = 0u; if (G[6] == 0u) { G[7] = G[4] + 0xC94u; G[2] = (G[7] | G[5]) & 3u; G[6] = G[5]; G[8] = G[4] + 0xDA4u; const bool un = G[2] != 0u; do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); G[7] += 0x10u; if (un) { store8(G[6], G[2]); store8(G[6] + 1u, G[2] >> 8); store8(G[6] + 2u, G[2] >> 16); store8(G[6] + 3u, G[2] >> 24); store8((G[6] + 4u), G[3]); store8((G[6] + 4u) + 1u, G[3] >> 8); store8((G[6] + 4u) + 2u, G[3] >> 16); store8((G[6] + 4u) + 3u, G[3] >> 24); store8((G[6] + 8u), G[4]); store8((G[6] + 8u) + 1u, G[4] >> 8); store8((G[6] + 8u) + 2u, G[4] >> 16); store8((G[6] + 8u) + 3u, G[4] >> 24); store8((G[6] + 0xCu), G[5]); store8((G[6] + 0xCu) + 1u, G[5] >> 8); store8((G[6] + 0xCu) + 2u, G[5] >> 16); store8((G[6] + 0xCu) + 3u, G[5] >> 24); } else { put(rt, G[6], G[2]); put(rt, G[6] + 4u, G[3]); put(rt, G[6] + 8u, G[4]); put(rt, G[6] + 0xCu, G[5]); } G[6] += 0x10u; } while (G[7] != G[8]); if (un) { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); store8(G[6], G[2]); store8(G[6] + 1u, G[2] >> 8); store8(G[6] + 2u, G[2] >> 16); store8(G[6] + 3u, G[2] >> 24); store8((G[6] + 4u), G[3]); store8((G[6] + 4u) + 1u, G[3] >> 8); store8((G[6] + 4u) + 2u, G[3] >> 16); store8((G[6] + 4u) + 3u, G[3] >> 24); } else { G[2] = word(rt, G[7] + 4u); G[3] = word(rt, G[7]); put(rt, G[6] + 4u, G[2]); put(rt, G[6], G[3]); } G[2] = 1u; } }
void func_08ADF39C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[6]; G[6] = frame.at(0u); G[18] = G[5]; G[17] = G[4]; G[16] = G[7]; call_here(rt, ctx, 0x08ADBF4Cu); const bool ok = G[2] != 0u; G[2] = word(rt, frame.at(0u)); bool fail = true; if (ok) { G[5] = G[17]; G[6] = G[18]; G[7] = G[19]; G[8] = G[16]; G[4] = 1u; G[9] = 0u; if (static_cast<std::int32_t>(G[2]) > 0) { call_here(rt, ctx, 0x08ADEBA0u); fail = false; } } if (fail) { G[2] = 0x08CE0000u; G[3] = word(rt, 0x08CDFB3Cu) & 1u; G[5] = 0x08C90FE4u; G[7] = 0x08C910CCu; G[8] = G[17]; G[9] = G[18]; G[10] = G[19]; G[6] = 0x46Fu; if (G[3] != 0u) { G[2] = 0x08CE0000u; G[4] = word(rt, 0x08CDFB40u); call_here(rt, ctx, 0x08AD83B8u); } G[2] = 0xFFFFFFFEu; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08AF6DCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = word(rt, G[4] + 0x30u); if (G[4] != 0u) { G[2] = load16(G[4]); G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] != 0u) { G[8] = load16(G[17] + 0x14u); G[3] = G[8] & 0xFFFFu; ctx.lo = static_cast<std::uint32_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[5])) * static_cast<std::int32_t>(G[3])); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[5])) * static_cast<std::int32_t>(G[3])) >> 32); G[2] = ctx.lo << 1; G[2] += G[4]; G[16] = G[2] + 2u; if (static_cast<std::int32_t>(G[3]) > 0) { G[19] = 0u; G[18] = 0u; G[2] = word(rt, G[17] + 0x18u); for (;;) { G[7] = sext(load16(G[16]), 16); G[19] += 1u; G[2] += G[18]; G[3] = sext(load16(G[2] + 0x8Au), 16); G[16] += 2u; G[18] += 0x98u; G[5] = G[2]; G[4] = G[17]; G[6] = 0xFFFFFFFFu; if (G[3] != G[7]) { store16(G[2] + 0x8Au, G[7]); call_here(rt, ctx, 0x08AF6D2Cu); } G[8] = load16(G[17] + 0x14u); G[2] = G[8] & 0xFFFFu; G[2] = static_cast<std::int32_t>(G[19]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) break; G[2] = word(rt, G[17] + 0x18u); } } } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08AFA6CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; const std::uint32_t s7 = G[23]; const std::uint32_t fp = G[30]; { GuestFrame frame(ctx, 0x30u); G[22] = G[5]; G[5] = 0u; G[21] = G[4]; G[4] = G[9]; G[20] = G[11]; G[19] = G[10]; G[18] = G[8]; G[17] = G[7]; G[16] = G[6]; G[3] = word(rt, G[9]); G[23] = word(rt, frame.at(0x30u)); G[2] = word(rt, G[3] + 0x40u); G[30] = word(rt, frame.at(0x34u)); call_here(rt, ctx, G[2]); G[9] = G[2]; put(rt, frame.at(0x30u), G[23]); G[4] = G[21] + 0x2Cu; G[5] = G[22]; put(rt, frame.at(0x34u), G[30]); G[6] = G[16]; G[7] = G[17]; G[8] = G[18]; G[10] = G[19]; G[11] = G[20]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; G[23] = s7; G[30] = fp; jump(ctx, 0x08B52B00u); }
// 0x08AFD994: when the halfword at self + 0xEC is non-negative, it indexes the table at list + 0x44 (8 bytes per link). The walk
// starts at that link; 0x08B016F4(list, link) runs for each link, and the next link is the table entry given by the halfword at
// the link's +6 (null when that halfword is negative). Afterwards self + 0xEC becomes -1. The frame keeps the walk's state as the
// original stores it.
void func_08AFD994(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 list = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    const u32 index = sext(load16(self + 0xECu), 16);
    ctx.gpr[3] = index;
    if (static_cast<s32>(index) >= 0) {
        const u32 table_slot = list + 0x44u;
        const u32 seed = word(rt, frame.at(0u));
        ctx.gpr[3] = index << 3;
        u32 link = word(rt, table_slot) + (index << 3);
        put(rt, frame.at(0x20u), seed);
        put(rt, frame.at(0xCu), 0u);
        put(rt, frame.at(8u), link);
        put(rt, frame.at(4u), table_slot);
        put(rt, frame.at(0x10u), seed);
        put(rt, frame.at(0x14u), table_slot);
        put(rt, frame.at(0x18u), link);
        put(rt, frame.at(0x1Cu), 0u);
        put(rt, frame.at(0x24u), table_slot);
        put(rt, frame.at(0x28u), link);
        put(rt, frame.at(0x2Cu), 0u);
        while (link != 0u) {
            const u32 halfword = sext(load16(link + 6u), 16);
            u32 next = 0u;
            ctx.gpr[3] = halfword << 3;
            if (static_cast<s32>(halfword) >= 0) next = word(rt, table_slot) + (halfword << 3);
            ctx.gpr[4] = list;
            ctx.gpr[5] = link;
            ctx.gpr[6] = link;
            call_here(rt, ctx, 0x08B016F4u);
            link = next;
        }
        ctx.gpr[2] = 0xFFFFFFFFu;
        store16(self + 0xECu, 0xFFFFFFFFu);
    }
}
// 0x08B0A52C: looks a key up through 0x08B0A458 on the object a1 (the key is a2, or the word at 0x08CE0A24 when a2 is 0) and answers
// 1 when the key is 1. For key 5 with an object, the object's virtual +0x10 gets a record built from a1's fields (+0x7C flag, +0x70
// halfword, +0x78 word, +0x56 byte) and the answer is 1 when it returns non-zero. Otherwise 0.
void func_08B0A52C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[5];
    const u32 key = ctx.gpr[6] != 0u ? ctx.gpr[6] : word(rt, 0x08CE0A24u);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[5] = key;
    call_here(rt, ctx, 0x08B0A458u);
    const u32 object = ctx.gpr[2];
    u32 answer = 0u;
    if (object != 0u) {
        if (key == 1u) {
            answer = 1u;
        } else if (key == 5u) {
            const u32 flag = (word(rt, self + 0x7Cu) ^ 1u) < 1u ? 1u : 0u;
            const u32 field70 = word(rt, self + 0x70u);
            const u32 field78 = word(rt, self + 0x78u);
            const u32 field56 = load8(self + 0x56u);
            put(rt, frame.at(0u), 0u);
            put(rt, frame.at(0x10u), 0u);
            store16(frame.at(2u), field70);
            put(rt, frame.at(0xCu), field78);
            store8(frame.at(0x10u), flag);
            store8(frame.at(0x11u), field56);
            put(rt, frame.at(4u), 0u);
            put(rt, frame.at(8u), 0u);
            put(rt, frame.at(0x14u), 0u);
            store16(frame.at(0u), 0u);
            const u32 table = word(rt, object);
            ctx.gpr[3] = table;
            ctx.gpr[4] = object;
            ctx.gpr[5] = frame.at(0u);
            ctx.gpr[6] = field78;
            ctx.gpr[7] = field56;
            call_here(rt, ctx, word(rt, table + 0x10u));
            answer = ctx.gpr[2] != 0u ? 1u : 0u;
        }
    }
    ctx.gpr[2] = answer;
}
// 0x08B0C8D8: builds the sub-object at self + 0x20 (0x08B0C778 on self, then 0x08B0EA48 with a1 and the sub-object) and keeps the
// pointer at self + 8. When it is non-null: its back link (+0x54) is self, its +0x7C is a3 and its +0x94 is the fifth argument,
// 0x08B0DE84 / 0x08B0DF0C run on it and 0x08B0C880 on self (a negative result also runs 0x08B0C358). Without it self + 4 becomes 2.
// Returns the 0x08B0C880 result, or -1.
void func_08B0C8D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[16] = G[5]; G[20] = G[8]; G[19] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x08B0C778u); G[5] = G[16]; G[4] = G[18] + 0x20u; call_here(rt, ctx, 0x08B0EA48u); put(rt, G[18] + 8u, G[2]); G[5] = G[17]; if (G[2] != 0u) { put(rt, G[2] + 0x54u, G[18]); G[4] = word(rt, G[18] + 8u); call_here(rt, ctx, 0x08B0DE84u); G[2] = word(rt, G[18] + 8u); put(rt, G[2] + 0x7Cu, G[19]); G[3] = word(rt, G[18] + 8u); put(rt, G[3] + 0x94u, G[20]); G[4] = word(rt, G[18] + 8u); call_here(rt, ctx, 0x08B0DF0Cu); G[4] = G[18]; call_here(rt, ctx, 0x08B0C880u); G[16] = G[2]; G[4] = G[18]; if (static_cast<std::int32_t>(G[2]) < 0) call_here(rt, ctx, 0x08B0C358u); } else { G[2] = 2u; put(rt, G[18] + 4u, G[2]); G[16] = 0xFFFFFFFFu; } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08B0E0CC: constructor of the 0xF4-byte object a0: the vtable 0x08CD7C38 at +0, the base initialiser 0x08B28D34 on +4, two
// 0x08C4C7E0 sub-objects at +0x3C and +0x5C (each given the object as a1), the field defaults, then 0x08B0CE58 on +0xA8.
void func_08B0E0CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CD7C38u);
    ctx.gpr[4] = self + 4u;
    call_here(rt, ctx, 0x08B28D34u);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x34u, 0u);
    put(rt, self + 0x38u, 0u);
    ctx.gpr[4] = self + 0x3Cu;
    ctx.gpr[5] = self;
    call_here(rt, ctx, 0x08C4C7E0u);
    put(rt, self + 0x48u, 0u);
    put(rt, self + 0x4Cu, 0u);
    put(rt, self + 0x50u, 0u);
    put(rt, self + 0x54u, 0u);
    put(rt, self + 0x58u, 0u);
    ctx.gpr[4] = self + 0x5Cu;
    ctx.gpr[5] = self;
    call_here(rt, ctx, 0x08C4C7E0u);
    put(rt, self + 0x7Cu, 4u);
    put(rt, self + 0x94u, 5u);
    store8(self + 0x68u, 0u);
    put(rt, self + 0x6Cu, 0u);
    put(rt, self + 0x70u, 0u);
    put(rt, self + 0x74u, 0u);
    put(rt, self + 0x78u, 0u);
    put(rt, self + 0x8Cu, 0u);
    put(rt, self + 0x90u, 0u);
    put(rt, self + 0x98u, 0u);
    put(rt, self + 0x9Cu, 0u);
    put(rt, self + 0xA0u, 0u);
    put(rt, self + 0xA4u, 0u);
    ctx.gpr[4] = self + 0xA8u;
    call_here(rt, ctx, 0x08B0CE58u);
    put(rt, self + 0xF4u, 0u);
    store8(self + 0xE8u, 0u);
    store8(self + 0xE9u, 0u);
    put(rt, self + 0xECu, 0u);
    put(rt, self + 0xF0u, 0u);
}
// 0x08B276BC: for each of the count records at a1 (0x10 bytes, the halfword at +0xE is the key), compares it with the halfword at
// self + 0x3C: a match bumps the halfword at self + 0x3E; otherwise 0x08B27684 runs, the key is stored at self + 0x3C and, when it
// is zero, the halfword at self + 0x3E becomes 1; a non-zero key runs 0x08B27474 and 0x08B27444 on it.
void func_08B276BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        u32 record = ctx.gpr[5];
        do {
            const u32 key = load16(record + 0xEu);
            ctx.gpr[4] = self;
            if (load16(self + 0x3Cu) == key) {
                const u32 bumped = load16(self + 0x3Eu) + 1u;
                store16(self + 0x3Eu, bumped);
                ctx.gpr[2] = bumped;
            } else {
                call_here(rt, ctx, 0x08B27684u);
                ctx.gpr[4] = self;
                ctx.gpr[5] = key;
                store16(self + 0x3Cu, key);
                if (key == 0u) {
                    store16(self + 0x3Eu, 1u);
                } else {
                    call_here(rt, ctx, 0x08B27474u);
                    ctx.gpr[4] = self;
                    ctx.gpr[5] = key;
                    call_here(rt, ctx, 0x08B27444u);
                }
            }
            index += 1u;
            record += 0x10u;
        } while (index != count);
    }
}
void func_08B2E55C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08C7A888u); G[16] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B2E13Cu); G[11] = 0x08D70000u; G[6] = G[2]; G[2] = word(rt, 0x08D68D88u); G[10] = G[2] - 1u; G[3] = static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[10]) ? 1u : 0u; if (G[3] != 0u) { G[3] = G[6] + 1u; G[4] = G[3] << 4; G[5] = G[6] << 2; G[2] = G[6] << 4; G[3] <<= 2; G[4] -= G[3]; G[2] -= G[5]; G[9] = G[2] - G[4]; G[2] = 0x08D68DC0u; G[8] = G[10] - G[6]; G[7] = 0u; G[6] = G[4] + G[2]; do { G[3] = (load8(G[6]) | (load8(G[6] + 1u) << 8) | (load8(G[6] + 2u) << 16) | (load8(G[6] + 3u) << 24)); G[4] = (load8((G[6] + 4u)) | (load8((G[6] + 4u) + 1u) << 8) | (load8((G[6] + 4u) + 2u) << 16) | (load8((G[6] + 4u) + 3u) << 24)); G[5] = (load8((G[6] + 8u)) | (load8((G[6] + 8u) + 1u) << 8) | (load8((G[6] + 8u) + 2u) << 16) | (load8((G[6] + 8u) + 3u) << 24)); G[2] = G[6] + G[9]; store8(G[2], G[3]); store8(G[2] + 1u, G[3] >> 8); store8(G[2] + 2u, G[3] >> 16); store8(G[2] + 3u, G[3] >> 24); G[7] += 1u; G[6] += 0xCu; store8((G[2] + 4u), G[4]); store8((G[2] + 4u) + 1u, G[4] >> 8); store8((G[2] + 4u) + 2u, G[4] >> 16); store8((G[2] + 4u) + 3u, G[4] >> 24); store8((G[2] + 8u), G[5]); store8((G[2] + 8u) + 1u, G[5] >> 8); store8((G[2] + 8u) + 2u, G[5] >> 16); store8((G[2] + 8u) + 3u, G[5] >> 24); } while (G[7] != G[8]); } put(rt, 0x08D68D88u, G[10]); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08C7A8A8u); }
// 0x08B31C7C: when the object at a0 answers its virtual +0x64 and then its virtual +0x10 with non-zero, 0x08C7AF20 fills a 16-byte
// record in the frame; a non-negative result copies the record to a1 (byte by byte: a1 may be unaligned). Returns 1 when copied,
// else 0; after a copy v1 is the record's word at +4, a0 and a1 its words at +0xC and +8.
void func_08B31C7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    GuestFrame frame(ctx, 0x90u);
    u32 result = 0u;
    ctx.gpr[3] = word(rt, self);
    call_here(rt, ctx, word(rt, ctx.gpr[3] + 0x64u));
    if (ctx.gpr[2] != 0u) {
        const u32 table = word(rt, self);
        ctx.gpr[3] = table;
        call_here(rt, ctx, word(rt, table + 0x10u));
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[4] = 9u;
            ctx.gpr[5] = frame.at(0u);
            ctx.gpr[6] = 0u;
            call_here(rt, ctx, 0x08C7AF20u);
            if (static_cast<s32>(ctx.gpr[2]) >= 0) {
                for (u32 word_index = 0u; word_index < 4u; ++word_index) {
                    const u32 value = word(rt, frame.at(4u * word_index));
                    for (u32 byte = 0u; byte < 4u; ++byte) store8(destination + 4u * word_index + byte, value >> (8u * byte));
                }
                ctx.gpr[3] = word(rt, frame.at(4u));
                ctx.gpr[4] = word(rt, frame.at(0xCu));
                ctx.gpr[5] = word(rt, frame.at(8u));
                result = 1u;
            }
        }
    }
    ctx.gpr[2] = result;
}
// 0x08B48398: allocates a 0x44-byte object from the pool at self + 0x28 (0x08B2CB18, size 0x44, alignment 0x10) and initialises it:
// 0x08B3FA98 on the sub-objects at +4 and +0x1A, then 0x08B3F838 on the same two (the head word zeroed first), and the flags and
// words at +0x30..+0x40 cleared. A non-zero a1 gives a second allocation from the same pool, stored at +0x40. Returns the object
// (null when the allocation fails; the stores then go to the null object's fields as the original does).
void func_08B48398(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[4]; G[6] = 0x10u; G[19] = G[5]; G[5] = 0x44u; G[4] = word(rt, G[4] + 0x28u); call_here(rt, ctx, 0x08B2CB18u); G[17] = G[2] + 4u; G[16] = G[2]; G[4] = G[17]; G[18] = G[2] + 0x1Au; if (G[2] != 0u) { call_here(rt, ctx, 0x08B3FA98u); G[4] = G[18]; call_here(rt, ctx, 0x08B3FA98u); G[4] = G[17]; put(rt, G[16], 0u); call_here(rt, ctx, 0x08B3F838u); G[4] = G[18]; call_here(rt, ctx, 0x08B3F838u); store8(G[16] + 0x30u, 0u); store8(G[16] + 0x31u, 0u); store8(G[16] + 0x32u, 0u); put(rt, G[16] + 0x34u, 0u); put(rt, G[16] + 0x38u, 0u); put(rt, G[16] + 0x3Cu, 0u); put(rt, G[16] + 0x40u, 0u); } G[5] = G[19]; G[6] = 0x10u; if (G[19] != 0u) { G[4] = word(rt, G[20] + 0x28u); call_here(rt, ctx, 0x08B2CB18u); put(rt, G[16] + 0x40u, G[2]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08B7564C: a 0x9F0-byte frame. Each round calls 0x08B7394C(target, slot) and sets the mode from the words at target + 0x4D0 and
// source + 0x10: 4 when they are equal, else 0. A non-null stack argument (frame + 0x9B0) is then called with (1, mode | 2, *source,
// source[+4], source, target): an answer of 7 returns 7, 8 goes on, anything else returns 2. A zero mode runs 0x08B75204(target, slot)
// and the next round; a non-zero mode ends with 0x08B77B04(target). Returns 2 when the first call answers non-zero.
void func_08B7564C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 source = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    GuestFrame frame(ctx, 0x9F0u);
    for (;;) {
        ctx.gpr[4] = target;
        ctx.gpr[5] = frame.at(0u);
        call_here(rt, ctx, 0x08B7394Cu);
        const u32 difference = word(rt, target + 0x4D0u) ^ word(rt, source + 0x10u);
        ctx.gpr[3] = difference;
        ctx.gpr[4] = word(rt, source + 0x10u);
        const u32 mode = difference != 0u ? 0u : 4u;
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[2] = 2u;
            break;
        }
        const u32 callback = word(rt, frame.at(0x9B0u));
        if (callback != 0u) {
            ctx.gpr[4] = 1u;
            ctx.gpr[5] = mode | 2u;
            ctx.gpr[6] = word(rt, source);
            ctx.gpr[7] = word(rt, source + 4u);
            ctx.gpr[8] = source;
            ctx.gpr[9] = target;
            call_here(rt, ctx, callback);
            const u32 answer = ctx.gpr[2];
            if (answer == 7u) break;
            ctx.gpr[2] = 2u;
            if (answer != 8u) break;
        }
        ctx.gpr[4] = target;
        if (mode != 0u) {
            call_here(rt, ctx, 0x08B77B04u);
            break;
        }
        ctx.gpr[5] = frame.at(0u);
        call_here(rt, ctx, 0x08B75204u);
    }
}
// 0x08B820E0: two 0x08B81D9C calls, one on a0 and one on a1 (their pairs land in frame slots 0 and 4), then the difference of the
// sizes: a positive difference calls 0x08B71720 with the first pair's second value raised by the difference << 20, otherwise with the fourth
// argument lowered by it. Returns the callee's v0 / v1.
void func_08B820E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08B81D9Cu);
    const u32 first_value = ctx.gpr[2];
    const u32 first_extra = ctx.gpr[3];
    ctx.gpr[4] = second;
    ctx.gpr[5] = frame.at(4u);
    call_here(rt, ctx, 0x08B81D9Cu);
    ctx.gpr[6] = ctx.gpr[2];
    ctx.gpr[7] = ctx.gpr[3];
    const u32 span = (word(rt, first + 0x10u) - word(rt, second + 0x10u)) << 5;
    const u32 delta = word(rt, frame.at(0u)) - word(rt, frame.at(4u)) + span;
    const u32 shifted = delta << 20;
    ctx.gpr[4] = first_value;
    if (static_cast<s32>(delta) > 0) {
        ctx.gpr[5] = first_extra + shifted;
    } else {
        ctx.gpr[5] = first_extra;
        ctx.gpr[7] = ctx.gpr[7] - shifted;
    }
    call_here(rt, ctx, 0x08B71720u);
}
// 0x08BBA8C0: asks the list at a0 + 0xC for its count (its virtual +8), then for each index calls the element's virtual +0xC with the
// index and a frame slot. The element the slot names (a halfword times 48 in the table at owner + 0x30, the pointer at owner + 0xA4)
// gives the object whose float at +0x20 goes to f12 for 0x08AFCC14 with a0 = a2, a1 = the slot's word, a2 = 0, a3 = 1.
// Returns the v0 of the last call (the count call when there is none).
void func_08BBA8C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = G[4]; G[4] = word(rt, G[4] + 0xCu); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); G[19] = G[6]; call_here(rt, ctx, G[2]); G[18] = G[2]; if (static_cast<std::int32_t>(G[2]) > 0) { G[17] = 0u; G[4] = word(rt, G[16] + 0xCu); do { G[5] = G[17]; G[6] = frame.at(0u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); G[17] += 1u; call_here(rt, ctx, G[2]); G[7] = word(rt, G[16] + 8u); G[3] = sext(load16(frame.at(0u)), 16); G[5] = word(rt, frame.at(8u)); G[4] = word(rt, G[7] + 0x30u); G[2] = G[3] << 6; G[3] <<= 4; G[2] -= G[3]; G[2] += G[4]; G[3] = sext(load16(G[2] + 0x2Cu), 16); G[6] = word(rt, G[7] + 0xA4u); G[4] = G[19]; G[3] = (G[3] << 2) + G[6]; G[2] = word(rt, G[3]); G[6] = 0u; G[7] = 1u; ctx.fpr[12] = float_at(rt, G[2] + 0x20u); call_here(rt, ctx, 0x08AFCC14u); if (G[18] == G[17]) break; G[4] = word(rt, G[16] + 0xCu); } while (true); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08BBF3A8: releases the records [a0, a1) of 0x14 bytes: 0x08BBEBE4 reads each record's string into a frame slot, 0x08B35254 runs
// on its +4 pointer when set, and the string's representation (data - 0xC) is released through 0x08B60804 and 0x08B93554 unless it is
// the shared empty text 0x08D75298. With no records v0 / v1 are left as they were.
void func_08BBF3A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x30u); G[19] = G[5]; G[18] = G[4]; if (G[5] != G[4]) { G[2] = 0x08D70000u; G[21] = 0x08D75298u; G[17] = G[4]; G[20] = frame.at(1u); do { G[4] = word(rt, G[17] + 4u); G[5] = word(rt, G[17] + 8u); G[6] = G[20]; G[18] += 0x14u; call_here(rt, ctx, 0x08BBEBE4u); G[2] = word(rt, G[17] + 4u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); G[2] = word(rt, G[17]); G[5] = 0xFFFFFFFFu; G[17] = G[18]; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[16] != G[21]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } while (G[18] != G[19]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08BDBA80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[6]; G[18] = G[5]; G[17] = G[4]; call_here(rt, ctx, 0x08BDB740u); G[2] = G[18] < G[20] ? 1u : 0u; G[4] = G[17]; if (G[2] != 0u) { G[2] = G[18] - G[17]; G[19] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 3); G[16] = G[18]; do { G[11] = word(rt, G[16] + 4u); G[13] = word(rt, G[17] + 4u); G[10] = word(rt, G[16]); G[12] = word(rt, G[17]); G[2] = static_cast<std::int32_t>(G[11]) < static_cast<std::int32_t>(G[13]) ? 1u : 0u; G[4] = G[17]; G[8] = G[10]; G[9] = G[11]; G[5] = 0u; G[6] = G[19]; bool push = G[2] != 0u; if (!push && G[11] == G[13]) { G[2] = G[10] < G[12] ? 1u : 0u; push = G[2] != 0u; } else if (!push) G[2] = G[10] < G[12] ? 1u : 0u; if (push) { put(rt, G[16], G[12]); put(rt, G[16] + 4u, G[13]); call_here(rt, ctx, 0x08BDB668u); } G[16] += 8u; G[2] = G[16] < G[20] ? 1u : 0u; } while (G[2] != 0u); G[4] = G[17]; } G[5] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08BDB9ECu); }
// 0x08BE8588: the same copy of 0x40-byte entries as 0x08BE8408 (see copy_entry_range), returning the destination after the last one.
void func_08BE8588(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_entry_range(rt, ctx); }
// 0x08C1CF0C: links a new 0x14-byte record into the list at a0. `left` is 1 unless a1 is zero, a2 is not the head (a0 + 4) and
// 0x08B35FD8 on the word *a3 is negative. The record comes from 0x08B35DA0; its +0x10 gets the word *a3 when non-null; 0x08B5F2B8
// links it with a0 = left; the count at a0 + 0x14 goes up. Returns the record, with v1 the new count.
void func_08C1CF0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 head = self + 4u;
    const u32 anchor = ctx.gpr[6];
    const u32 value_slot = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    bool left = true;
    if (ctx.gpr[5] == 0u && anchor != head) {
        ctx.gpr[2] = word(rt, value_slot);
        ctx.gpr[3] = word(rt, anchor + 0x10u);
        ctx.gpr[4] = word(rt, ctx.gpr[2]);
        ctx.gpr[5] = word(rt, ctx.gpr[3]);
        call_here(rt, ctx, 0x08B35FD8u);
        left = static_cast<s32>(ctx.gpr[2]) < 0;
    }
    ctx.gpr[4] = 0x14u;
    call_here(rt, ctx, 0x08B35DA0u);
    const u32 node = ctx.gpr[2];
    ctx.gpr[5] = node;
    ctx.gpr[4] = left ? 1u : 0u;
    ctx.gpr[6] = anchor;
    ctx.gpr[7] = head;
    if (node + 0x10u != 0u) put(rt, node + 0x10u, word(rt, value_slot));
    call_here(rt, ctx, 0x08B5F2B8u);
    const u32 count = word(rt, self + 0x14u) + 1u;
    put(rt, self + 0x14u, count);
    ctx.gpr[2] = node;
    ctx.gpr[3] = count;
}
// 0x08C35C80: destroys the array [a0, a1) of 0xC-byte records. For fewer than 17 records (count = (end - begin) / 12) 0x08C35A60 runs
// on the whole range. Otherwise it runs on the first 0xC0 bytes, then for each record from there 0x08AAE214 gets the word at +0 into
// a frame slot, 0x08C35920 gets the record with its byte at +8, and 0x08A5B9EC releases the slot. Returns the last call's v0.
void func_08C35C80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = G[5]; G[2] = G[18] - G[4]; G[3] = 0xAAAAAAABu; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 2); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])) * static_cast<std::int32_t>(G[3]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[2] = ctx.lo; G[2] = static_cast<std::int32_t>(G[2]) < 0x11 ? 1u : 0u; if (G[2] != 0u) { G[5] = G[18]; call_here(rt, ctx, 0x08C35A60u); } else { G[16] = G[4] + 0xC0u; G[5] = G[16]; call_here(rt, ctx, 0x08C35A60u); G[19] = frame.at(4u); if (G[16] != G[18]) { G[17] = G[16]; G[2] = word(rt, G[16]); do { G[5] = G[16] + 4u; G[4] = G[19]; put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08AAE214u); G[4] = G[17]; G[2] = load8(G[16] + 8u); G[6] = G[16]; G[5] = frame.at(0u); G[17] += 0xCu; store8(frame.at(8u), G[2]); call_here(rt, ctx, 0x08C35920u); G[4] = G[19]; G[16] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); if (G[17] == G[18]) break; G[2] = word(rt, G[16]); } while (true); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08C4F268: copies the records [a0, a1) (0x10 bytes: a byte buffer and its count at +4, flag bytes at +8 and +9, a word at +0xC)
// to the output a2. A null output only skips its record. Otherwise the output gets a count, a new buffer from 0x08B6461C that takes
// the source bytes, and the flags and word. Returns the output after the last record.
void func_08C4F268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { do { if (G[16] == 0u) G[17] += 0x10u; else { put(rt, G[16] + 4u, 0u); G[4] = word(rt, G[17] + 4u); put(rt, G[16], 0u); put(rt, G[16] + 4u, G[4]); if (static_cast<std::int32_t>(G[4]) > 0) { call_here(rt, ctx, 0x08B6461Cu); G[3] = word(rt, G[16] + 4u); put(rt, G[16], G[2]); if (static_cast<std::int32_t>(G[3]) > 0) { G[5] = 0u; G[2] = word(rt, G[17]); do { G[3] = word(rt, G[16]); G[2] += G[5]; G[4] = load8(G[2]); G[3] += G[5]; G[5] += 1u; store8(G[3], G[4]); G[2] = word(rt, G[16] + 4u); G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) break; G[2] = word(rt, G[17]); } while (true); } } G[2] = load8(G[17] + 8u); G[3] = load8(G[17] + 9u); G[4] = word(rt, G[17] + 0xCu); store8(G[16] + 8u, G[2]); store8(G[16] + 9u, G[3]); put(rt, G[16] + 0xCu, G[4]); G[17] += 0x10u; } G[16] += 0x10u; } while (G[18] != G[17]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08C566EC: after 0x08C55FDC reports a flag byte, one byte is taken from self's stream (the base at self + [vtable - 0xC], its
// stream pointer at +0x78: buffer at +4, end at +8). With no stream, or when the buffer is spent and the stream's virtual +0x2C
// returns -1, 0x08C54CFC runs on the base's sub-object at +0x14 with bit 0 set. Returns self.
void func_08C566EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self + 4u, 0u);
    ctx.gpr[5] = self;
    ctx.gpr[6] = 1u;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08C55FDCu);
    if (load8(frame.at(0u)) != 0u) {
        const u32 offset = word(rt, word(rt, self) - 0xCu);
        const u32 stream = word(rt, self + offset + 0x78u);
        bool fail = false;
        u32 tail_offset = 0u;
        if (stream == 0u) {
            fail = true;
            tail_offset = offset;
        } else {
            const u32 current = word(rt, stream + 4u);
            const u32 end = word(rt, stream + 8u);
            u32 value = 0u;
            if (current < end) {
                put(rt, stream + 8u, end - 1u);
                value = load8(end - 1u);
            } else {
                const u32 table = word(rt, stream);
                ctx.gpr[3] = table;
                ctx.gpr[4] = stream;
                value = call_set(rt, ctx, word(rt, table + 0x2Cu), {stream, 0xFFFFFFFFu});
            }
            ctx.gpr[3] = value;
            if (value == 0xFFFFFFFFu) {
                fail = true;
                tail_offset = word(rt, word(rt, self) - 0xCu);
            }
        }
        if (fail) {
            ctx.gpr[4] = self + tail_offset;
            ctx.gpr[5] = word(rt, self + tail_offset + 0x14u) | 1u;
            call_here(rt, ctx, 0x08C54CFCu);
        }
    }
    ctx.gpr[2] = self;
}
// 0x08C56B9C: the twin of 0x08C566EC: after the 0x08C55FDC flag, the byte at the stream's buffer is returned (read, not taken) or,
// when the buffer is spent, the stream's virtual +0x24 gives it. A -1 runs 0x08C54CFC on the base's sub-object at +0x14 with bit 1
// set. Returns the byte, or -1 when the flag is clear.
void func_08C56B9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self + 4u, 0u);
    ctx.gpr[5] = self;
    ctx.gpr[6] = 1u;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08C55FDCu);
    u32 result = 0xFFFFFFFFu;
    if (load8(frame.at(0u)) != 0u) {
        const u32 offset = word(rt, word(rt, self) - 0xCu);
        const u32 stream = word(rt, self + offset + 0x78u);
        const u32 current = word(rt, stream + 8u);
        const u32 end = word(rt, stream + 0xCu);
        ctx.gpr[3] = current;
        if (current < end) {
            result = load8(current);
        } else {
            const u32 table = word(rt, stream);
            ctx.gpr[3] = table;
            ctx.gpr[4] = stream;
            call_here(rt, ctx, word(rt, table + 0x24u));
            result = ctx.gpr[2];
        }
        if (result == 0xFFFFFFFFu) {
            const u32 tail_offset = word(rt, word(rt, self) - 0xCu);
            ctx.gpr[4] = self + tail_offset;
            ctx.gpr[5] = word(rt, self + tail_offset + 0x14u) | 2u;
            call_here(rt, ctx, 0x08C54CFCu);
        }
    }
    ctx.gpr[2] = result;
}
void func_08C6F564(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x50u); G[9] = G[7]; G[16] = G[4]; G[4] = frame.at(0x20u); G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[8] = word(rt, G[5]); put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), G[3]); G[2] = word(rt, G[6] + 8u); G[3] = word(rt, G[6] + 0xCu); G[10] = word(rt, G[6] + 0x10u); G[14] = word(rt, G[6] + 0x1Cu); G[11] = word(rt, G[6] + 0x14u); G[12] = word(rt, G[6] + 0x18u); G[7] = word(rt, frame.at(4u)); G[6] = word(rt, frame.at(0u)); G[13] = word(rt, G[8] + 0x10u); put(rt, frame.at(8u), G[2]); G[8] = 0u; put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x10u), G[10]); put(rt, frame.at(0x14u), G[11]); put(rt, frame.at(0x18u), G[12]); put(rt, frame.at(0x1Cu), G[14]); call_here(rt, ctx, G[13]); G[2] = G[16]; G[4] = word(rt, frame.at(0x24u)); G[5] = word(rt, frame.at(0x28u)); G[6] = word(rt, frame.at(0x2Cu)); G[7] = word(rt, frame.at(0x30u)); G[8] = word(rt, frame.at(0x34u)); G[9] = word(rt, frame.at(0x38u)); G[10] = word(rt, frame.at(0x3Cu)); G[3] = word(rt, frame.at(0x20u)); put(rt, G[16] + 4u, G[4]); put(rt, G[16], G[3]); put(rt, G[16] + 8u, G[5]); put(rt, G[16] + 0xCu, G[6]); put(rt, G[16] + 0x10u, G[7]); put(rt, G[16] + 0x14u, G[8]); put(rt, G[16] + 0x18u, G[9]); put(rt, G[16] + 0x1Cu, G[10]); } G[16] = s0; }
void func_08C746F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { G[2] = 0x08D77498u; GuestFrame frame(ctx, 0x20u); G[19] = G[2] + 0xCu; G[18] = sext(G[5], 8); G[5] = 0u; G[16] = G[4]; if (G[4] != 0u) { call_here(rt, ctx, 0x08C74398u); G[19] = G[2] + 0xCu; G[17] = G[2]; G[3] = sext(G[18], 8); G[2] = 1u; G[6] = G[16]; G[5] = G[3]; G[4] = G[19]; if (G[16] == G[2]) store8(G[17] + 0xCu, G[3]); else call_here(rt, ctx, 0x08B36018u); G[3] = 0x08CE0000u; G[4] = load8(0x08CDBE28u); G[2] = G[16] + G[19]; put(rt, G[17], G[16]); put(rt, G[17] + 8u, 0u); store8(G[2], G[4]); } G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_214
} // namespace gt::game

#define HOT214(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_214::name, gt::ReturnKind::kind)
HOT214(0x088771CCu, func_088771CC, Word);
HOT214(0x089714C0u, func_089714C0, Word);
// HOT214(0x0899DDA0u, func_0899DDA0, Word);  // no comparable synthetic case yet
HOT214(0x08BE8408u, func_08BE8408, Word);
HOT214(0x08C06570u, func_08C06570, Word);
// HOT214(0x08C24FDCu, func_08C24FDC, Word);  // no comparable synthetic case yet
HOT214(0x08C1C680u, func_08C1C680, Word);
HOT214(0x08C1C790u, func_08C1C790, Word);
// HOT214(0x08C5CC70u, func_08C5CC70, Word);  // no comparable synthetic case yet
HOT214(0x08877290u, func_08877290, Word);
HOT214(0x08971584u, func_08971584, Word);
HOT214(0x08971648u, func_08971648, Word);
HOT214(0x0897170Cu, func_0897170C, Word);
// HOT214(0x0899DE64u, func_0899DE64, Word);  // no comparable synthetic case yet
HOT214(0x08C0CE08u, func_08C0CE08, Word);
// HOT214(0x08C122C8u, func_08C122C8, Word);  // no comparable synthetic case yet
HOT214(0x08C24C98u, func_08C24C98, Word);
HOT214(0x08C2A814u, func_08C2A814, Word);
HOT214(0x08C375F4u, func_08C375F4, Word);
HOT214(0x08C37824u, func_08C37824, Word);
HOT214(0x08C1F1D4u, func_08C1F1D4, Word);
HOT214(0x08C1F404u, func_08C1F404, Word);
// HOT214(0x08C24358u, func_08C24358, Word);  // no comparable synthetic case yet
// HOT214(0x08C248ECu, func_08C248EC, Word);  // no comparable synthetic case yet
HOT214(0x08C24DA8u, func_08C24DA8, Word);
HOT214(0x08C29A14u, func_08C29A14, Word);
HOT214(0x08C2A1D0u, func_08C2A1D0, Word);
// HOT214(0x08C2A6F4u, func_08C2A6F4, Word);  // no comparable synthetic case yet
HOT214(0x08C2A924u, func_08C2A924, Word);
HOT214(0x08C2D124u, func_08C2D124, Word);
// HOT214(0x08C2D68Cu, func_08C2D68C, Word);  // no comparable synthetic case yet
// HOT214(0x08C2DA9Cu, func_08C2DA9C, Word);  // no comparable synthetic case yet
HOT214(0x08C2F54Cu, func_08C2F54C, Word);
// HOT214(0x08C37704u, func_08C37704, Word);  // no comparable synthetic case yet
// HOT214(0x08C37934u, func_08C37934, Word);  // no comparable synthetic case yet
// HOT214(0x08C311E0u, func_08C311E0, Word);  // no comparable synthetic case yet
// HOT214(0x08C5CD5Cu, func_08C5CD5C, Word);  // no comparable synthetic case yet
// HOT214(0x08C5CE48u, func_08C5CE48, Word);  // no comparable synthetic case yet
// HOT214(0x08C5CF34u, func_08C5CF34, Word);  // no comparable synthetic case yet
// HOT214(0x088212F8u, func_088212F8, Word);  // no comparable synthetic case yet
// HOT214(0x0882D4BCu, func_0882D4BC, Word);  // no comparable synthetic case yet
HOT214(0x0883D73Cu, func_0883D73C, Word);
// HOT214(0x0884B9D0u, func_0884B9D0, Word);  // no comparable synthetic case yet
// HOT214(0x088E4DFCu, func_088E4DFC, Word);  // no comparable synthetic case yet
// HOT214(0x088E58DCu, func_088E58DC, Word);  // no comparable synthetic case yet
HOT214(0x088E77D0u, func_088E77D0, Word);
HOT214(0x088E8D1Cu, func_088E8D1C, Word);
// HOT214(0x088EBBF8u, func_088EBBF8, Word);  // no comparable synthetic case yet
// HOT214(0x088ECCD4u, func_088ECCD4, Word);  // no comparable synthetic case yet
HOT214(0x088EF344u, func_088EF344, Word);
HOT214(0x088F6F04u, func_088F6F04, Word);
HOT214(0x08908098u, func_08908098, Word);
HOT214(0x089511BCu, func_089511BC, Word);
HOT214(0x08972E2Cu, func_08972E2C, Word);
HOT214(0x08972EF0u, func_08972EF0, Word);
HOT214(0x0898564Cu, func_0898564C, Word);
HOT214(0x0898DB58u, func_0898DB58, Word);
// HOT214(0x0898E358u, func_0898E358, Word);  // no comparable synthetic case yet
HOT214(0x089B6344u, func_089B6344, Word);
HOT214(0x089F9D80u, func_089F9D80, Word);
HOT214(0x08A2E264u, func_08A2E264, Word);
HOT214(0x08A347FCu, func_08A347FC, Word);
HOT214(0x08A3E7FCu, func_08A3E7FC, Word);
HOT214(0x08A44B64u, func_08A44B64, Word);
HOT214(0x08A57CB0u, func_08A57CB0, Word);
// HOT214(0x08A58394u, func_08A58394, Word);  // no comparable synthetic case yet
HOT214(0x08A74758u, func_08A74758, Word);
HOT214(0x08A990D4u, func_08A990D4, Word);
// HOT214(0x08AB1F0Cu, func_08AB1F0C, Word);  // no comparable synthetic case yet
HOT214(0x08AC20A4u, func_08AC20A4, Word);
HOT214(0x08AC3490u, func_08AC3490, Word);
HOT214(0x08ADF39Cu, func_08ADF39C, Word);
HOT214(0x08AF6DCCu, func_08AF6DCC, Word);
HOT214(0x08AFA6CCu, func_08AFA6CC, Word);
HOT214(0x08AFD994u, func_08AFD994, Word);
HOT214(0x08B0A52Cu, func_08B0A52C, Word);
// HOT214(0x08B0C8D8u, func_08B0C8D8, Word);  // no comparable synthetic case yet
HOT214(0x08B0E0CCu, func_08B0E0CC, Word);
HOT214(0x08B276BCu, func_08B276BC, Word);
HOT214(0x08B2E55Cu, func_08B2E55C, Word);
HOT214(0x08B31C7Cu, func_08B31C7C, Word);
// HOT214(0x08B48398u, func_08B48398, Word);  // no comparable synthetic case yet
HOT214(0x08B7564Cu, func_08B7564C, Word);
HOT214(0x08B820E0u, func_08B820E0, DoubleWord);
HOT214(0x08BBA8C0u, func_08BBA8C0, Word);
HOT214(0x08BBF3A8u, func_08BBF3A8, Word);
HOT214(0x08BDBA80u, func_08BDBA80, Word);
HOT214(0x08BE8588u, func_08BE8588, Word);
HOT214(0x08C1CF0Cu, func_08C1CF0C, Word);
HOT214(0x08C35C80u, func_08C35C80, Word);
// HOT214(0x08C4F268u, func_08C4F268, Word);  // no comparable synthetic case yet
HOT214(0x08C566ECu, func_08C566EC, Word);
HOT214(0x08C56B9Cu, func_08C56B9C, Word);
HOT214(0x08C6F564u, func_08C6F564, Word);
HOT214(0x08C746F0u, func_08C746F0, Word);
