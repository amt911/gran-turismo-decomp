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

// Like call_set, with float arguments in f12, f13 (set as the original sets them before the jal).
void call_set_floats(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target,
                     std::initializer_list<std::uint32_t> arguments, std::initializer_list<float> floats) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// The start of 0x08972E2C and 0x08972EF0: the stream's virtual +8 fills a temporary (text data at frame + 0xC, frame + 0x14 points
// at frame + 4) under the 0x08CCD9F0 descriptor, then the text it gave is dropped (the descriptor retagged 0x08CCD990).
void read_stream_text(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 stream) {
    const u32 vtable = word(rt, stream);
    put(rt, frame.at(0xCu), kEmptyStreamText + 0xCu);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(8u), 0x08CCD9F0u);
    put(rt, frame.at(0x14u), frame.at(4u));
    call_set(rt, ctx, word(rt, vtable + 8u), {stream, frame.at(8u)});
    const u32 data = word(rt, frame.at(0xCu));
    put(rt, frame.at(8u), 0x08CCD990u);
    drop_string_reference(rt, ctx, frame, data, kEmptyStreamText, 0x08B8542Cu);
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

// 0x088771CC: reads a value pair into a frame slot (0x08AB85F0, 0x08AB856C, 0x08B77BF4, 0x08B71EC8) and, when the pair's
// second word is positive, hands the float it came with to the object 0x088757B0 finds for 0x08CA0074 (0x08AF4470); the string
// it read is dropped.
void func_088771CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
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
        if (static_cast<s32>(word(rt, frame.at(0xCu))) > 0) {
            const u32 found = call_set(rt, ctx, 0x088757B0u, {self, 0x08CA0074u});
            ctx.fpr[12] = scale;
            if (found != 0u) call_set(rt, ctx, 0x08AF4470u, {found + 0xCu});
        }
        ctx.gpr[2] = kEmptyNotifierText;
        drop_string_reference(rt, ctx, frame, word(rt, frame.at(4u)), kEmptyNotifierText, 0x08B93554u);
    }
    ctx.fpr[20] = saved_f20;
}
void func_089714C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_stream_flag(rt, ctx, 0x089664D4u, 4u); }
// 0x0899DDA0: builds a slot object (0x0899DD60), reads the float 0x0899D164 gives it, and when a2 is positive replaces that
// float by the one a3's object returns from its virtual +0x54; the value is written back through 0x0899D174 and the slot freed.
void func_0899DDA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x30u); G[4] = frame.at(0u); G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x0899DD60u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA496Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0899D164u); ctx.fpr[20] = ctx.fpr[0]; if (static_cast<std::int32_t>(G[17]) > 0) { G[16] = word(rt, G[18]); G[4] = 0x08CA485Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[20] = ctx.fpr[0]; } G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA496Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[16]; call_here(rt, ctx, 0x0899D214u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
void func_08BE8408(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_entry_range(rt, ctx); }
// 0x08C06570: moves the 0x10-byte entries [a2, *end) (end being *(a0 + 4)) down to a1 through 0x089641C4, lowers the stored end
// by the moved bytes rounded down to 0x10 with 0x08C06560, and answers a1.
void func_08C06570(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; const std::uint32_t s7 = G[23]; { GuestFrame frame(ctx, 0x40u); G[23] = G[4] + 4u; G[22] = G[6]; G[21] = G[5]; G[20] = G[4]; G[2] = word(rt, G[4] + 4u) - G[6]; G[19] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 4); G[17] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[16] = G[6]; G[18] = 0u; do { G[4] = G[17]; G[5] = G[16]; G[18] += 1u; call_here(rt, ctx, 0x089641C4u); G[16] += 0x10u; G[17] += 0x10u; } while (G[19] != G[18]); } G[5] = word(rt, G[23]); G[4] = G[17]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08C06560u); G[3] = word(rt, G[20] + 4u); G[2] = (G[22] - G[21]) & 0xFFFFFFF0u; G[3] -= G[2]; put(rt, G[20] + 4u, G[3]); G[2] = G[21]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; G[23] = s7; }
// 0x08C24FDC: moves the 4-byte entries [a2, *end) (end being *(a0 + 4)) down to a1 through 0x08A6A23C, lowers the stored end by
// the moved bytes rounded down to 4 with 0x08C24F98, and answers a1.
void func_08C24FDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; const std::uint32_t s7 = G[23]; { GuestFrame frame(ctx, 0x40u); G[23] = G[4] + 4u; G[22] = G[6]; G[21] = G[5]; G[20] = G[4]; G[2] = word(rt, G[4] + 4u) - G[6]; G[19] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 2); G[17] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[16] = G[6]; G[18] = 0u; do { G[4] = G[17]; G[5] = G[16]; G[18] += 1u; call_here(rt, ctx, 0x08A6A23Cu); G[16] += 4u; G[17] += 4u; } while (G[19] != G[18]); } G[5] = word(rt, G[23]); G[4] = G[17]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08C24F98u); G[3] = word(rt, G[20] + 4u); G[2] = (G[22] - G[21]) & 0xFFFFFFFCu; G[3] -= G[2]; put(rt, G[20] + 4u, G[3]); G[2] = G[21]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; G[23] = s7; }
// 0x08C1C680: a tail call through two bound member-function pairs (see forward_member_call above).
void func_08C1C680(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_member_call(rt, ctx); }
// func_08C1C680 with other constants:
void func_08C2DD8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_member_call(rt, ctx); }
// func_08C1C680 with other constants:
void func_08C1C790(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD1EB0u); }
// 0x08C5CC70: initialises a stream object at a0 from a1 (vtable 0x08CDB838, a flag from a2, 0x08B60910 with a zero argument),
// swaps the table to 0x08CDB890, and when a1 answers 0x08B35FD8 for both 0x08CB57E4 and 0x08CB57E8 moves it into a frame slot
// and rebinds the stream to it (0x08B61B90, 0x08B60910, 0x08B61BC8).
void func_08C5CC70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { G[2] = 0x08CE0000u; GuestFrame frame(ctx, 0x20u); G[6] = G[6] != 0u ? 1u : 0u; G[2] = 0x08CDB838u; G[17] = G[5]; G[5] = 0u; G[16] = G[4]; put(rt, G[4] + 4u, G[6]); put(rt, G[4], G[2]); G[6] = 0u; put(rt, G[4] + 8u, 0u); call_here(rt, ctx, 0x08B60910u); G[2] = 0x08CDB890u; G[5] = 0x08CB0000u; put(rt, G[16], G[2]); G[5] = 0x08CB57E4u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[5] = G[17]; G[4] = frame.at(0u); G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); G[4] = G[16]; G[5] = word(rt, frame.at(0u)); G[6] = 0u; call_here(rt, ctx, 0x08B60910u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B61BC8u); } } } G[16] = s0; G[17] = s1; }
void func_08877290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { notify_with_scale(rt, ctx, 0x08AF4468u); }
void func_08971584(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_stream_flag(rt, ctx, 0x089664D4u, 1u); }
void func_08971648(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_stream_flag(rt, ctx, 0x08966610u, 4u); }
void func_0897170C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_stream_flag(rt, ctx, 0x08966610u, 1u); }
// 0x0899DE64: the same as 0x0899DDA0 but the value is written back through 0x0899D174.
void func_0899DE64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x30u); G[4] = frame.at(0u); G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x0899DD60u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA496Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0899D164u); ctx.fpr[20] = ctx.fpr[0]; if (static_cast<std::int32_t>(G[17]) > 0) { G[16] = word(rt, G[18]); G[4] = 0x08CA485Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[20] = ctx.fpr[0]; } G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA496Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[16]; call_here(rt, ctx, 0x0899D174u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
// 0x08C0CE08: copies the 0x40-byte entries [a0, a1) to a2 (see copy_entry_range above).
void func_08C0CE08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { copy_entry_range(rt, ctx); }
// 0x08C122C8: moves the 0x10-byte entries [a2, *end) (end being *(a0 + 4)) down to a1 through 0x089FB570, lowers the stored end
// by the moved bytes rounded down to 0x10 with 0x08C12284, and answers a1.
void func_08C122C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; const std::uint32_t s7 = G[23]; { GuestFrame frame(ctx, 0x40u); G[23] = G[4] + 4u; G[22] = G[6]; G[21] = G[5]; G[20] = G[4]; G[2] = word(rt, G[4] + 4u) - G[6]; G[19] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 4); G[17] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[16] = G[6]; G[18] = 0u; do { G[4] = G[17]; G[5] = G[16]; G[18] += 1u; call_here(rt, ctx, 0x089FB570u); G[16] += 0x10u; G[17] += 0x10u; } while (G[19] != G[18]); } G[5] = word(rt, G[23]); G[4] = G[17]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08C12284u); G[3] = word(rt, G[20] + 4u); G[2] = (G[22] - G[21]) & 0xFFFFFFF0u; G[3] -= G[2]; put(rt, G[20] + 4u, G[3]); G[2] = G[21]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; G[23] = s7; }
void func_08C24C98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_member_call(rt, ctx); }
void func_08C2A814(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_member_call(rt, ctx); }
void func_08C375F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_member_call(rt, ctx); }
void func_08C37824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_member_call(rt, ctx); }
// 0x08C1F1D4: allocates a 0x24-byte node initialised from a1 with the table 0x08CD25B8 (see construct_node above).
void func_08C1F1D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD25B8u); }
// 0x08C1F404: allocates a 0x24-byte node initialised from a1 with the table 0x08CD2600 (see construct_node above).
void func_08C1F404(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD2600u); }
// 0x08C24358: allocates a 0x24-byte node initialised from a1 with the table 0x08CD36E0 (see construct_node above).
void func_08C24358(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD36E0u); }
// 0x08C248EC: allocates a 0x24-byte node initialised from a1 with the table 0x08CD3948 (see construct_node above).
void func_08C248EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD3948u); }
void func_08C24DA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD39D0u); }
// 0x08C29A14: allocates a 0x24-byte node initialised from a1 with the table 0x08CD41E0 (see construct_node above).
void func_08C29A14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD41E0u); }
// 0x08C2A1D0: allocates a 0x24-byte node initialised from a1 with the table 0x08CD4270 (see construct_node above).
void func_08C2A1D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD4270u); }
// 0x08C2A6F4: allocates a 0x24-byte node initialised from a1 with the table 0x08CD4348 (see construct_node above).
void func_08C2A6F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD4348u); }
// 0x08C2A924: allocates a 0x24-byte node initialised from a1 with the table 0x08CD4390 (see construct_node above).
void func_08C2A924(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD4390u); }
void func_08C2D124(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD44F0u); }
// 0x08C2D68C: allocates a 0x24-byte node initialised from a1 with the table 0x08CD4538 (see construct_node above).
void func_08C2D68C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD4538u); }
// 0x08C2DA9C: allocates a 0x24-byte node initialised from a1 with the table 0x08CD46E8 (see construct_node above).
void func_08C2DA9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD46E8u); }
// 0x08C2F54C: allocates a 0x24-byte node initialised from a1 with the table 0x08CD4800 (see construct_node above).
void func_08C2F54C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD4800u); }
void func_08C37704(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD56D8u); }
void func_08C37934(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { construct_node(rt, ctx, 0x08CD5720u); }
// Shared body of 0x08C5CD5C, 0x08C5CE48 and 0x08C5CF34: stores a flag and a vtable in the object (a0), runs `init` on it, then
// when both string checks (0x08B35FD8 on a1 against 0x08CB57E4 and 0x08CB57E8) hold, moves a1 through 0x08B61B90 / `init` / 0x08B61BC8.
// Returns 0 when a check fails.
void init_flagged_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 first_vtable, u32 second_vtable, u32 init) {
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, first_vtable);
    put(rt, self + 4u, flag);
    put(rt, self + 8u, 0u);
    call_set(rt, ctx, init, {self, 0u, 0u});
    put(rt, self, second_vtable);
    if (call_set(rt, ctx, 0x08B35FD8u, {name, 0x08CB57E4u}) == 0u) return;
    if (call_set(rt, ctx, 0x08B35FD8u, {name, 0x08CB57E8u}) == 0u) return;
    call_set(rt, ctx, 0x08B61B90u, {frame.at(0u), name, 0u});
    call_set(rt, ctx, init, {self, word(rt, frame.at(0u)), 0u});
    call_set(rt, ctx, 0x08B61BC8u, {frame.at(0u)});
}
// Releases the string in `slot`: 0x088547C4 fills the slot from `source`; a null text is first reported through 0x08A5BB7C with
// 0x08C995DC; 0x08854678 frees the text and its result is returned; 0x08A5B9EC then releases the slot.
u32 release_text_slot(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot, u32 source) {
    call_set(rt, ctx, 0x088547C4u, {slot, source});
    const u32 text = word(rt, slot);
    if (text == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C995DCu});
    const u32 released = call_set(rt, ctx, 0x08854678u, {text});
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
    return released;
}
// 0x08C37704: the construct_node pattern with vtable 0x08CD56D8 (node 0x24 bytes from a1, two (pointer, count) pairs from a2 / a3).
// 0x08C37934: the construct_node pattern with vtable 0x08CD5720 (node 0x24 bytes from a1, two (pointer, count) pairs from a2 / a3).
// 0x08C311E0: calls 0x08B855E0 for each element of the range [a1, a2) that a2 reaches (count from the object's end at +4),
// then 0x08C309E8 with the object's end and a stack slot; the end moves back by (a2 - a1) rounded down to 4 bytes. Returns a1.
void func_08C311E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; const std::uint32_t s7 = G[23]; { GuestFrame frame(ctx, 0x40u); G[23] = G[4] + 4u; G[22] = G[6]; G[21] = G[5]; G[20] = G[4]; G[2] = word(rt, G[4] + 4u) - G[6]; G[19] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 2); G[17] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[16] = G[6]; G[18] = 0u; do { G[4] = G[17]; G[5] = G[16]; G[18] += 1u; call_here(rt, ctx, 0x08B855E0u); G[16] += 4u; G[17] += 4u; } while (G[19] != G[18]); } G[5] = word(rt, G[23]); G[4] = G[17]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08C309E8u); G[3] = word(rt, G[20] + 4u); G[2] = (G[22] - G[21]) & 0xFFFFFFFCu; G[3] -= G[2]; put(rt, G[20] + 4u, G[3]); G[2] = G[21]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; G[23] = s7; }
// 0x08C5CD5C: object (a0) with vtable 0x08CDB838 then 0x08CDB890, flag = (a2 != 0), calls 0x08B60910; see init_flagged_pair.
void func_08C5CD5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { init_flagged_pair(rt, ctx, 0x08CDB838u, 0x08CDB890u, 0x08B60910u); }
// 0x08C5CE48: object (a0) with vtable 0x08CDB800 then 0x08CDB8C8, flag = (a2 != 0), calls 0x08B60C98; see init_flagged_pair.
void func_08C5CE48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { init_flagged_pair(rt, ctx, 0x08CDB800u, 0x08CDB8C8u, 0x08B60C98u); }
// 0x08C5CF34: the same as 0x08C5CE48 (vtable 0x08CDB800 then 0x08CDB8C8, flag = (a2 != 0), calls 0x08B60C98); see init_flagged_pair.
void func_08C5CF34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { init_flagged_pair(rt, ctx, 0x08CDB800u, 0x08CDB8C8u, 0x08B60C98u); }
// 0x088212F8: releases the string of each of its two sources (a0 into a slot, then a1; see release_text_slot), then returns
// 1 when the first 0x088A7608 length is below the second, else 0 (signed).
void func_088212F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(4u); G[17] = G[5]; G[5] = G[4]; G[4] = G[19]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C995DCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[19]; G[18] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); G[5] = G[17]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08C995DCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = frame.at(0u); G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x088A7608u); G[4] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x088A7608u); G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x0882D4BC: 0x08B85EB8 writes a string into a slot from a2, 0x0899C764 and 0x089A9324 act on the object (a0) with it, the slot's
// string is released by drop_string_reference (0x08B60804 / 0x08B8542C, empty text 0x08D74FD0).
void func_0882D4BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[18] = frame.at(4u); G[20] = G[4]; G[4] = G[18]; G[19] = G[7]; G[17] = G[5]; G[5] = G[6]; G[6] = frame.at(1u); G[16] = frame.at(8u); call_here(rt, ctx, 0x08B85EB8u); G[6] = G[17]; G[7] = G[18]; G[8] = G[19]; G[4] = G[16]; G[5] = G[20]; call_here(rt, ctx, 0x0899C764u); G[5] = G[16]; G[4] = G[20]; call_here(rt, ctx, 0x089A9324u); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x0883D73C: for a1 >= 2 (signed), builds a string from a2 (0x0893600C, 0x0883B848, 0x08935B10), calls the vtable method at +0x3C
// of the object at word(a2 + 4) and passes its result on (0x08935EC4, 0x08A85B1C), then releases the object (0x08A5BAD8 when a0 is
// not the slot) and the slot (0x08A5B9EC, 0x08932448). Returns nothing when a1 < 2.
void func_0883D73C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    ctx.gpr[5] = static_cast<s32>(count) < 2 ? 1u : 0u;
    if (ctx.gpr[5] != 0u) return;
    GuestFrame frame(ctx, 0x1A0u);
    const u32 slot = frame.at(8u);
    call_set(rt, ctx, 0x0893600Cu, {slot, 0u});
    call_set(rt, ctx, 0x0883B848u, {holder});
    ctx.gpr[6] = ctx.gpr[2];
    ctx.gpr[7] = ctx.gpr[3];
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08935B10u);
    const u32 entry = word(rt, holder + 4u);
    if (entry == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BD48u});
    const u32 method = word(rt, word(rt, entry) + 0x3Cu);
    const u32 member = call_set(rt, ctx, method, {entry});
    const u32 wrapped = call_set(rt, ctx, 0x08935EC4u, {slot, member});
    call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0u), wrapped});
    if (self != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call_set(rt, ctx, 0x08932448u, {slot});
}
// 0x0884B9D0: releases the string of the slot (0x08847008 fills it from a1, 0x08846E50 frees the text, 0x08A5B9EC releases the
// slot), then 0x088D47EC / 0x08B2B4D8 make a value and a block, 0x088D51BC runs on the text, 0x08A44D9C fills the result, and
// the object (a0) is released by 0x08A5BAD8 when it is not the slot.
void func_0884B9D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = frame.at(4u); G[19] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C9CBBCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[17]; G[18] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); call_here(rt, ctx, 0x088D47ECu); G[5] = G[2]; G[4] = 0x10u; G[17] = G[2]; call_here(rt, ctx, 0x08B2B4D8u); G[16] = G[2]; G[4] = G[18]; G[5] = G[2]; call_here(rt, ctx, 0x088D51BCu); G[4] = frame.at(0u); G[5] = G[16]; G[6] = G[17]; G[7] = 1u; call_here(rt, ctx, 0x08A44D9Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x088E4DFC: copies the object at word(a0) + 0x178 out: one halfword (sign-extended) to a1, two words to a2, the halfword at +2 to
// a3, and 16 words from +0x10 to the block at t0. The result is 1 when the halfword written to a1 (+1) is non-zero; 0x08B344E0 runs
// on the object before the copy and 0x08B3457C after it, with a1 / a2 / a3 left at the end of the copy.
void func_088E4DFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = G[5]; G[20] = G[4]; G[19] = G[7]; G[18] = G[6]; G[17] = G[8]; G[16] = word(rt, G[4]); G[4] = G[16] + 0x1C8u; call_here(rt, ctx, 0x08B344E0u); G[2] = sext(load16(G[16] + 0x178u), 16); G[16] += 0x178u; G[5] = G[16]; put(rt, G[21], G[2]); G[6] = 0u; G[7] = 0x10u; G[2] = word(rt, G[16] + 8u); G[3] = word(rt, G[16] + 0xCu); put(rt, G[18], G[2]); put(rt, G[18] + 4u, G[3]); G[4] = sext(load16(G[16] + 2u), 16); put(rt, G[19], G[4]); do { G[2] = word(rt, G[5] + 0x10u); G[6] += 1u; G[5] += 4u; put(rt, G[17], G[2]); G[17] += 4u; } while (G[6] != G[7]); G[4] = word(rt, G[20]) + 0x1C8u; call_here(rt, ctx, 0x08B3457Cu); G[2] = word(rt, G[21]) + 1u; G[2] = G[2] != 0u ? 1u : 0u; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
// 0x088E58DC: 0x08B0979C and 0x08B09908 make a value, then for the two entries at a0 and a0 + 4 (null entries skipped): an entry
// already flagged at +0x521 fails; otherwise its vtable method +8 must return non-zero, then 0x088ED560 and 0x088ED6F4 run, the
// flag byte is set and the word at +0x50C is 1. A failure calls 0x088E57CC on a0 and returns 0; success returns 1.
void func_088E58DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = 1u; G[19] = 1u; G[18] = G[4]; G[17] = 2u; call_here(rt, ctx, 0x08B0979Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B09908u); G[16] = word(rt, G[18]); bool bad = false; for (;;) { G[4] = G[16]; if (G[16] != 0u) { G[2] = load8(G[16] + 0x521u); if (G[2] != 0u) { bad = true; break; } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[4] = G[16]; if (G[2] == 0u) { bad = true; break; } call_here(rt, ctx, 0x088ED560u); G[4] = G[16]; G[5] = 0u; call_here(rt, ctx, 0x088ED6F4u); store8(G[16] + 0x521u, G[20]); put(rt, G[16] + 0x50Cu, G[19]); } G[17] -= 1u; G[16] = word(rt, G[18] + 4u); if (G[17] == 0u) break; } if (bad) { G[4] = G[18]; call_here(rt, ctx, 0x088E57CCu); G[2] = 0u; } else G[2] = 1u; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x088E77D0: when word(a0 + 0x10) equals a1, the object at word(a0) gets +0x14 = 0xB4 and runs 0x08917E80 (a1 = 0xB, a2 = 2, a3 = 0)
// and 0x088DA788; its slot a2 (+0x1C, incremented) gets the difference of the two +0x74 / +0x24 values (also stored at +0x28 and
// the slot at +0x30), and the byte at word(word(a0 + 8) ...) is cleared. Then it tail-jumps through the vtable slot +0x78 of
// word(a0 + 8) with a1 = a2 (the index), a2 = the difference and a3 = 0. Otherwise it returns word(a0 + 0x10) in v0 (a2 = 2, a3 = 0).
void func_088E77D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 wanted = ctx.gpr[5];
    const u32 index = ctx.gpr[6];
    ctx.gpr[7] = 0u;
    ctx.gpr[6] = 2u;
    const u32 current = word(rt, self + 0x10u);
    ctx.gpr[2] = current;
    if (current != wanted) return;
    u32 next = 0u;
    u32 difference = 0u;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0x14u, 0xB4u);
        call_set(rt, ctx, 0x08917E80u, {word(rt, word(rt, self) + 0x5C8u), 0xBu, 2u, 0u});
        const u32 owner = call_set(rt, ctx, 0x088DA788u, {word(rt, self), word(rt, self + 0x10u)});
        const u32 slot_index = word(rt, self + 0x1Cu);
        const u32 slot = self + 4u * slot_index;
        const u32 delta = word(rt, owner + 0x74u) - word(rt, self + 0x24u);
        put(rt, self + 0x28u, delta);
        put(rt, slot + 0x30u, delta);
        const u32 mark = word(rt, owner + 0x74u);
        ctx.gpr[3] = mark;
        const u32 parent = word(rt, self);
        put(rt, self + 0x1Cu, slot_index + 1u);
        put(rt, self + 0x24u, mark);
        store8(word(rt, parent + 0x618u), 0u);
        next = word(rt, self + 8u);
        difference = word(rt, self + 0x28u);
        const u32 table = word(rt, next);
        ctx.gpr[2] = table;
        target = word(rt, table + 0x78u);
    }
    ctx.gpr[4] = next;
    ctx.gpr[5] = index;
    ctx.gpr[6] = difference;
    ctx.gpr[25] = target;
    jump(ctx, target);
}
// Copies `end - src` bytes of 16-byte entries from src to dst (each entry: four words, the same order): leaves the last words in
// v0..a1, src / dst / end in a2 / a3 / t0 as the copy loop does.
void copy_entries(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 src, u32 dst, u32 end) {
    do {
        ctx.gpr[2] = word(rt, src);
        ctx.gpr[3] = word(rt, src + 4u);
        ctx.gpr[4] = word(rt, src + 8u);
        ctx.gpr[5] = word(rt, src + 0xCu);
        put(rt, dst, ctx.gpr[2]);
        src += 0x10u;
        dst += 0x10u;
        put(rt, dst - 0xCu, ctx.gpr[3]);
        put(rt, dst - 8u, ctx.gpr[4]);
        put(rt, dst - 4u, ctx.gpr[5]);
    } while (src != end);
    ctx.gpr[6] = src;
    ctx.gpr[7] = dst;
    ctx.gpr[8] = end;
}
// 0x088E8D1C: 0x088E85C4 on the record at +0x30 gives a kind (v1); when the record's +0x54 is zero, kind 3 runs 0x088E8A44 (a1 = 7),
// a kind other than 0 that is below the +0x14 limit runs it with a1 = 0, and the byte at +0x2A2 is cleared; otherwise kind 0 or 7
// stores word +0x14 as a halfword at +0x20 and tail-jumps to 0x088E8A44 (a1 = 3).
void func_088E8D1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 record = object + 0x30u;
    GuestFrame frame(ctx, 0x10u);
    const u32 state = call_set(rt, ctx, 0x088E85C4u, {object});
    const u32 flag = word(rt, record + 0x54u);
    if (flag != 0u) {
        if (state == 0u || state == 7u) {
            store16(object + 0x20u, word(rt, record + 0x14u));
            call_set(rt, ctx, 0x088E8A44u, {object, 3u});
        } else {
            ctx.gpr[2] = 7u;
        }
        return;
    }
    if (state == 3u) {
        call_set(rt, ctx, 0x088E8A44u, {object, 7u});
    } else if (state == 0u) {
        ctx.gpr[2] = 3u;
    } else {
        const s32 level = static_cast<std::int16_t>(load16(object + 0x20u));
        ctx.gpr[2] = static_cast<u32>(level + 1);
        if (level + 1 < static_cast<s32>(word(rt, record + 0x14u))) call_set(rt, ctx, 0x088E8A44u, {object, 0u});
    }
    store8(object + 0x2A2u, 0u);
}
// 0x088EBBF8: calls the method at +0x9C of the object at +0x538 (a1 & 0xFF is t0 for the next step). When it returns non-zero, the
// object at +0x538 gets 0x08B08AC0 (of +0xA8) and the method at +0x2C of its vtable is called with the results and the byte; on a
// non-zero result, five words at +0x560..+0x574 are cleared. Returns that result (0 when a step fails).
void func_088EBBF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[20] = G[4]; G[4] = word(rt, G[4] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x9Cu); G[21] = G[5] & 0xFFu; call_here(rt, ctx, G[2]); G[3] = 0u; if (G[2] != 0u) { G[17] = word(rt, G[20] + 0x538u); G[18] = word(rt, G[20] + 0xA8u); G[2] = word(rt, G[17]); G[4] = G[18]; G[19] = word(rt, G[2] + 0x2Cu); call_here(rt, ctx, 0x08B08AC0u); G[16] = G[2]; call_here(rt, ctx, 0x088D4808u); G[7] = G[2]; G[4] = G[17]; G[5] = G[18]; G[6] = G[16]; G[8] = G[21]; call_here(rt, ctx, G[19]); G[3] = 1u; if (G[2] != 0u) { put(rt, G[20] + 0x574u, 0u); put(rt, G[20] + 0x560u, 0u); put(rt, G[20] + 0x564u, 0u); put(rt, G[20] + 0x568u, 0u); put(rt, G[20] + 0x570u, 0u); } else G[3] = 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
// 0x088ECCD4: calls the method at +0x18 of the object (a0) with a1 = 0, then builds a 0x30-byte frame: the call's v0 / v1, the
// halfwords a1 & 0xFF and (a2 != 0), the four halfwords at a2 when a2 is set, and four bytes of the object at +0x4AC. Then the
// method at +0xF4 of the object at +0x538 runs with (a1 = 0, a2 = -1, a3 = 3, t0 = frame, t1 = 0x18).
void func_088ECCD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[18] = G[4]; G[17] = G[6]; G[16] = G[5] & 0xFFu; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x18u); G[5] = 0u; call_here(rt, ctx, G[2]); G[4] = G[17] != 0u ? 1u : 0u; put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), G[3]); store16(frame.at(8u), G[16]); store16(frame.at(0xAu), G[4]); if (G[17] != 0u) { G[5] = 0u; G[6] = 8u; do { G[2] = G[17] + G[5]; G[4] = load16(G[2]); G[3] = frame.at(0u) + G[5]; G[5] += 2u; store16(G[3] + 0xCu, G[4]); } while (G[5] != G[6]); } G[3] = G[18]; G[4] = frame.at(0x14u); G[5] = frame.at(0x18u); do { G[2] = load8(G[3] + 0x4ACu); store8(G[4], G[2]); G[4] += 1u; G[3] += 1u; } while (G[4] != G[5]); G[4] = word(rt, G[18] + 0x538u); G[8] = frame.at(0u); G[5] = 0u; G[3] = word(rt, G[4]); G[6] = 0xFFFFFFFFu; G[7] = 3u; G[2] = word(rt, G[3] + 0xF4u); G[9] = 0x18u; call_here(rt, ctx, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088EF344: calls 0x08B344E0 on self + 4, then when word(self + 0x38) is non-zero copies 18 entries of 16 bytes: from self + 0x160 into
// the table at that word and clears the flag at +0x280 (when the flag is set), otherwise from the table into self + 0x40; then
// tail-jumps to 0x08B3457C with a0 = self + 4.
void func_088EF344(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = self + 4u;
        call_here(rt, ctx, 0x08B344E0u);
        ctx.gpr[3] = word(rt, self + 0x38u);
        ctx.gpr[4] = self + 4u;
        if (ctx.gpr[3] != 0u) {
            const u32 table = ctx.gpr[3];
            if (load8(self + 0x280u) != 0u) {
                copy_entries(rt, ctx, self + 0x160u, table, self + 0x280u);
                store8(self + 0x280u, 0u);
            } else {
                copy_entries(rt, ctx, table, self + 0x40u, table + 0x120u);
            }
            ctx.gpr[4] = self + 4u;
        }
    }
    jump(ctx, 0x08B3457Cu);
}
void func_088F6F04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 flags = ctx.gpr[6] & 0xFFu;
    const u32 kind = load8(object + 0xFDu);
    const float scaled = ctx.fpr[12] * 4096.0f;
    if (kind >= 6u) {
        ctx.fpr[12] = scaled;
        ctx.fpr[0] = 4096.0f;
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = kind;
        return;
    }
    // Index = (kind + the byte at +0xFC) mod 6 by the multiply-high trick of the original (`mult` by 0x2AAAAAAB, then x - 6 * hi).
    const u32 base_index = kind + load8(object + 0xFCu);
    const s32 quotient = static_cast<s32>((static_cast<std::int64_t>(static_cast<s32>(base_index)) * 0x2AAAAAABLL) >> 32);
    const u32 index = base_index - 6u * static_cast<u32>(quotient);
    const u32 record = object + 0x74u + index * 20u;
    u32 last_word = 0u;
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) {
        last_word = word(rt, source + offset);
        put(rt, record + offset, last_word);
    }
    // The float to unsigned conversion: at or above 2^31 it converts (value - 2^31) and sets bit 31.
    const u32 truncated = (2147483648.0f <= scaled)
        ? (static_cast<u32>(trunc_w_s(scaled - 2147483648.0f)) | 0x80000000u)
        : static_cast<u32>(trunc_w_s(scaled));
    store16(record + 0x12u, flags);
    store16(record + 0x10u, truncated);
    const u32 count = load8(object + 0xFDu) + 1u;
    store8(object + 0xFDu, count);
    ctx.gpr[2] = count;
    ctx.gpr[3] = 6u * static_cast<u32>(quotient);
    ctx.fpr[0] = std::bit_cast<float>(last_word);
}
// 0x08908098: adds the delta (a1) to the pointer and count fields of the object (a0) at +0x34 .. +0x58, +0x64, +0x68 and +0x70; the
// word at +0x6C becomes the next delta (the delta plus that word). v0 / v1 are the new +0x70 / +0x34 values.
void func_08908098(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 delta = ctx.gpr[5];
    const u32 offsets[] = {0x34u, 0x38u, 0x3Cu, 0x40u, 0x44u, 0x48u, 0x4Cu, 0x50u, 0x54u, 0x58u, 0x64u, 0x68u, 0x70u};
    for (const u32 offset : offsets) put(rt, self + offset, word(rt, self + offset) + delta);
    const u32 next = delta + word(rt, self + 0x6Cu);
    put(rt, self + 0x6Cu, next);
    ctx.gpr[5] = next;
    ctx.gpr[3] = word(rt, self + 0x34u);
    ctx.gpr[2] = word(rt, self + 0x70u);
}
void func_089511BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[11] = load8(G[4] + 0x10u); put(rt, G[6], G[11]); G[8] = G[6]; G[9] = G[4]; G[7] = 0u; G[1] = 0x3DD67750u; ctx.fpr[2] = std::bit_cast<float>(G[1]); do { G[2] = G[7] < 2u ? 1u : 0u; G[1] = 0x447A0000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[3] = 0x3E8u; if (G[2] == 0u) { G[2] = load16(G[9] + 0x44u); G[3] = G[2] & 0xFFFFu; ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[2])); } store16(G[6] + 4u, G[3]); ctx.fpr[1] = psp_mul(ctx.fpr[0], ctx.fpr[2]); if (G[7] == 0u) ctx.fpr[1] = -ctx.fpr[1]; ctx.fpr[0] = float_at(rt, G[4] + 0x80u); G[3] = G[7] < 1u ? 1u : 0u; G[10] = G[4] + 0x80u; ctx.fpr[0] = ctx.fpr[1] / ctx.fpr[0]; put_float(rt, G[8] + 0x2Cu, ctx.fpr[0]); if (G[3] == 0u && G[7] != G[11]) G[2] = load16(G[9] + 0x36u); else G[2] = load16(G[5] + 0xCCu); store16(G[6] + 0x18u, G[2]); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[2])); ctx.fpr[1] = psp_mul(ctx.fpr[0], ctx.fpr[2]); if (G[3] != 0u) ctx.fpr[1] = -ctx.fpr[1]; ctx.fpr[0] = float_at(rt, G[10]); G[7] += 1u; G[2] = static_cast<std::int32_t>(G[11]) < static_cast<std::int32_t>(G[7]) ? 1u : 0u; ctx.fpr[0] = ctx.fpr[1] / ctx.fpr[0]; G[4] += 4u; G[6] += 2u; G[9] += 2u; put_float(rt, G[8] + 0x54u, ctx.fpr[0]); G[8] += 4u; } while (G[2] == 0u); }
// 0x08972E2C: reads the string the stream a1 gives (its virtual +8 gets the 0x08CCD9F0 descriptor and a temporary whose data
// points at the frame), drops that temporary, and calls 0x08966E24(self, text, 0) where text is the frame's own slot.
void func_08972E2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x40u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[19] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[3] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD9F0u; put(rt, frame.at(8u), G[2]); put(rt, frame.at(0x14u), G[19]); G[2] = word(rt, G[3] + 8u); G[5] = frame.at(8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[18]; G[5] = G[19]; G[6] = 0u; call_here(rt, ctx, 0x08966E24u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08972EF0: the same string read and drop as 0x08972E2C, then calls 0x08966E24(self, 0, text) (the text in a2, not a1).
void func_08972EF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x40u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[19] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[3] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD9F0u; put(rt, frame.at(8u), G[2]); put(rt, frame.at(0x14u), G[19]); G[2] = word(rt, G[3] + 8u); G[5] = frame.at(8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[18]; G[6] = G[19]; G[5] = 0u; call_here(rt, ctx, 0x08966E24u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x0898564C: reads a string from the stream a1 (its virtual +8 gets the 0x08CCD978 descriptor), drops the temporary, and stores
// at self + 0x70 a float: 1.0 when the text word is zero, 0.0 otherwise.
void func_0898564C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 stream = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 text = frame.at(4u);
        const u32 vtable = word(rt, stream);
        put(rt, frame.at(0xCu), kEmptyStreamText + 0xCu);
        put(rt, frame.at(0x10u), 0xFFFFFFFFu);
        put(rt, frame.at(0x14u), text);
        put(rt, frame.at(8u), 0x08CCD978u);
        ctx.gpr[4] = stream;
        ctx.gpr[5] = frame.at(8u);
        call_here(rt, ctx, word(rt, vtable + 8u));
        const u32 data = word(rt, frame.at(0xCu));
        ctx.gpr[3] = data;
        ctx.gpr[2] = 0x08CCD990u;
        put(rt, frame.at(8u), 0x08CCD990u);
        drop_string_reference(rt, ctx, frame, data, kEmptyStreamText, 0x08B8542Cu);
        const u32 flag = word(rt, text);
        ctx.gpr[2] = flag;
        ctx.fpr[0] = flag == 0u ? 1.0f : 0.0f;
        put_float(rt, self + 0x70u, ctx.fpr[0]);
    }
}
// 0x0898DB58: clears bit 16 of the object's word at +0x58 and calls 0x08A4DB50(object, entry + 0x228) and 0x08A4D764(object), then
// adds the byte at self + index + 0x428 to a step computed from the object's floats (+0x68, +0x24, +0x2C) and stores it back.
// Returns the byte's change (new - old) in v0; f20 is restored.
void func_0898DB58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float saved_f20 = ctx.fpr[20];
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 table = 0x08CF68E8u;
        const u32 entry = (index << 2) + self;
        const u32 cell = self + index;
        const u32 object = word(rt, table);
        ctx.gpr[6] = object;
        ctx.fpr[20] = float_at(rt, object + 0x2Cu);
        put(rt, object + 0x58u, ins(word(rt, object + 0x58u), 0u, 16u));
        ctx.gpr[4] = object;
        ctx.gpr[5] = word(rt, entry + 0x228u);
        call_here(rt, ctx, 0x08A4DB50u);
        ctx.gpr[4] = word(rt, table);
        call_here(rt, ctx, 0x08A4D764u);
        const u32 current = word(rt, table);
        ctx.gpr[2] = current;
        const s32 before = static_cast<s32>(sext(load8(cell + 0x428u), 8));
        ctx.gpr[3] = static_cast<u32>(before);
        float f2 = float_at(rt, current + 0x68u) + 14.0f;
        const float f3 = float_at(rt, current + 0x24u);
        float f1 = float_at(rt, current + 0x2Cu) - ctx.fpr[20];
        f2 = psp_mul(f2, f3);
        const float half = psp_mul(f2, -0.5f);
        f1 = f1 + half;
        f1 = f1 / f2;
        const u32 level = static_cast<u32>(trunc_w_s(f1));
        ctx.gpr[4] = level;
        ctx.fpr[0] = std::bit_cast<float>(level);
        const u32 next = level + 1u;
        store8(cell + 0x428u, static_cast<std::uint8_t>(next));
        ctx.gpr[2] = next - static_cast<u32>(before);
    }
    ctx.fpr[20] = saved_f20;
}
// 0x0898E358: calls 0x0898E170 with a0 = the frame slot sp+4 (a1..a3 pass through); the text there and the object that a3 points to
// are each checked for null (0x08A5BB7C asserts). It calls the object's virtual +0x3C, then 0x0898D8D4(text, that result), releases
// sp+4 (0x08A5B9EC), calls 0x08A85B1C(sp+0, the new result), releases the word at sp+0 through 0x08A5BAD8 when a0 is not sp+0, and
// finally releases sp+0 (0x08A5B9EC).
void func_0898E358(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(4u); G[18] = G[4]; G[4] = G[19]; G[16] = G[7]; call_here(rt, ctx, 0x0898E170u); G[17] = word(rt, frame.at(4u)); G[4] = 0x08CA3CB8u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16]); G[4] = 0x08CA3C7Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x0898D8D4u); G[16] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x089B6344: calls 0x08966434(self). When that answers non-zero it calls 0x08966E24(self, 0, sp+0) with sp+0 cleared, then
// 0x08966CF0(self) with f12 = 0, f13 = -1. Then 0x08966370(self) and, when non-zero, the same pair with the arguments and the
// f12/f13 values swapped. Last, the object's virtual +0x19C runs on self; when that answers non-zero it walks the list at self + 0xF4:
// for each element this function runs recursively, then 0x08968A38 on it, the next element being 0x08968A38's result (until 0).
void func_089B6344(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; call_here(rt, ctx, 0x08966434u); G[4] = G[16]; if (G[2] != 0u) { G[5] = frame.at(0u); G[6] = 0u; put(rt, frame.at(0u), 0u); call_here(rt, ctx, 0x08966E24u); ctx.fpr[12] = 0.0f; G[1] = 0xBF800000u; ctx.fpr[13] = std::bit_cast<float>(G[1]); G[4] = G[16]; call_here(rt, ctx, 0x08966CF0u); } G[4] = G[16]; call_here(rt, ctx, 0x08966370u); if (G[2] != 0u) { G[4] = G[16]; G[5] = 0u; G[6] = frame.at(0u); put(rt, frame.at(0u), 0u); call_here(rt, ctx, 0x08966E24u); ctx.fpr[13] = 0.0f; G[1] = 0xBF800000u; ctx.fpr[12] = std::bit_cast<float>(G[1]); G[4] = G[16]; call_here(rt, ctx, 0x08966CF0u); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x19Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); if (G[2] != 0u) { G[16] = word(rt, G[16] + 0xF4u); while (G[16] != 0u) { G[4] = G[16]; call_here(rt, ctx, 0x089B6344u); G[4] = G[16]; call_here(rt, ctx, 0x08968A38u); G[16] = G[2]; } } } G[16] = s0; }
// 0x089F9D80: allocates a 0x20-byte block (0x08B35840(0x10, 0x20)) into self, sets self + 8 to its end, sets the four floats of
// a 1.0 table in the frame and runs 0x08BE6028(block, 1, table, frame slot) with the -1 word at sp+0x20. Then self's block word is
// read back, self + 0xC = -1 and self + 4 = block + 0x20; when that block is not the source (a1) it calls 0x089641C4(block, source)
// and copies the word at source + 0x10 to block + 0x10.
void func_089F9D80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x50u);
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
        put(rt, self + 8u, 0u);
        ctx.gpr[4] = 0x10u;
        ctx.gpr[5] = 0x20u;
        call_here(rt, ctx, 0x08B35840u);
        const u32 block = ctx.gpr[2];
        put(rt, self, block);
        put(rt, self + 4u, block);
        put(rt, self + 8u, block + 0x20u);
        ctx.fpr[0] = 1.0f;
        put_float(rt, frame.at(0x10u), ctx.fpr[0]);
        put_float(rt, frame.at(0x14u), ctx.fpr[0]);
        put_float(rt, frame.at(0x18u), ctx.fpr[0]);
        put_float(rt, frame.at(0x1Cu), ctx.fpr[0]);
        put(rt, frame.at(0x20u), 0xFFFFFFFFu);
        ctx.gpr[4] = block;
        ctx.gpr[5] = 1u;
        ctx.gpr[6] = frame.at(0x10u);
        ctx.gpr[7] = frame.at(0u);
        call_here(rt, ctx, 0x08BE6028u);
        ctx.gpr[5] = source;
        const u32 current = word(rt, self);
        put(rt, self + 0xCu, 0xFFFFFFFFu);
        ctx.gpr[2] = current + 0x20u;
        put(rt, self + 4u, current + 0x20u);
        ctx.gpr[4] = current;
        if (current != source) {
            call_here(rt, ctx, 0x089641C4u);
            put(rt, current + 0x10u, word(rt, source + 0x10u));
        }
    }
}
// 0x08A2E264: when a2 (signed) is at least 2, reads the object at a3's word, asserts it non-null (0x08A5BB7C), and calls its virtual
// +0x3C; then the same on the object at a3 + 4 gives a2. Last it tail-calls 0x08B0997C(the word at 0x08CF6648, the first result,
// the second result). With a2 below 2 it does nothing (a2 is left as 1).
void func_08A2E264(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 tail_target = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        ctx.gpr[6] = static_cast<s32>(ctx.gpr[6]) < 2 ? 1u : 0u;
        if (ctx.gpr[6] == 0u) {
            const u32 slot = ctx.gpr[7];
            const u32 first = word(rt, slot);
            const u32 root = word(rt, 0x08CF6648u);
            if (first == 0u) {
                ctx.gpr[4] = 0x08CAC378u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 first_method = word(rt, word(rt, first) + 0x3Cu);
            ctx.gpr[4] = first;
            call_here(rt, ctx, first_method);
            const u32 left = ctx.gpr[2];
            const u32 second = word(rt, slot + 4u);
            if (second == 0u) {
                ctx.gpr[4] = 0x08CAC378u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 second_method = word(rt, word(rt, second) + 0x3Cu);
            ctx.gpr[4] = second;
            call_here(rt, ctx, second_method);
            ctx.gpr[6] = ctx.gpr[2];
            ctx.gpr[4] = root;
            ctx.gpr[5] = left;
            tail_target = 0x08B0997Cu;
        }
    }
    if (tail_target != 0u) jump(ctx, tail_target);
}
// 0x08A347FC: with a2 == 0 it looks the object up into the frame slot sp+4 (0x08A343C4, a3 kept), asserts it non-null (0x08A5BB7C with
// 0x08CACE80), releases the object's +0x18 block through 0x08A5BAD8 when that block is not self, then releases sp+4 (0x08A5B9EC).
// With a2 == 1 it looks the object up into sp+0, asserts it, calls 0x08A34244(object, a3) and releases sp+0. Other a2 values do nothing.
void func_08A347FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 target = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 argument = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        call_set(rt, ctx, 0x08A343C4u, {frame.at(4u), ctx.gpr[5]});
        const u32 owner = word(rt, frame.at(4u));
        if (owner == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACE80u});
        if (owner + 0x18u != target) call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, owner + 0x18u)});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
        return;
    }
    if (mode == 1u) {
        call_set(rt, ctx, 0x08A343C4u, {frame.at(0u), ctx.gpr[5]});
        const u32 owner = word(rt, frame.at(0u));
        if (owner == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACE80u});
        call_set(rt, ctx, 0x08A34244u, {owner, argument});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        return;
    }
    ctx.gpr[2] = 1u;
}
// 0x08A3E7FC: 0x08A76ACC(self, a1); self's word = 0x08CD13B0; self + 0x14 = 0x08B62344(0x1C) and 0x08B0B06C(that). Then the
// byte at 0x08D77170 decides the flag: when it is zero 0x08B6441C(0x08D77170) runs and, if that answers non-zero, the global at
// 0x08D77178 gets 0x08CD1E80 and 0x08B64494(0x08D77170) runs. Finally self + 0x18 = 0x08D77178 and the tail call
// 0x08A3D710(word at self + 0x14, a1).
void func_08A3E7FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 tail_target = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        call_here(rt, ctx, 0x08A76ACCu);
        put(rt, self, 0x08CD13B0u);
        ctx.gpr[4] = 0x1Cu;
        call_here(rt, ctx, 0x08B62344u);
        const u32 block = ctx.gpr[2];
        ctx.gpr[4] = block;
        call_here(rt, ctx, 0x08B0B06Cu);
        put(rt, self + 0x14u, block);
        const u32 table = 0x08D77170u;
        const u32 result_slot = 0x08D77178u;
        ctx.gpr[5] = sext(load8(table), 8);
        if (ctx.gpr[5] == 0u) {
            ctx.gpr[4] = table;
            call_here(rt, ctx, 0x08B6441Cu);
            if (ctx.gpr[2] != 0u) {
                ctx.gpr[2] = 0x08CD1E80u;
                put(rt, result_slot, ctx.gpr[2]);
                ctx.gpr[4] = table;
                call_here(rt, ctx, 0x08B64494u);
            }
        }
        ctx.gpr[4] = word(rt, self + 0x14u);
        put(rt, self + 0x14u + 4u, result_slot);
        ctx.gpr[5] = argument;
        tail_target = 0x08A3D710u;
    }
    if (tail_target != 0u) jump(ctx, tail_target);
}
// 0x08A44B64: when a2 is positive, takes the object at a3's word (asserted, 0x08CADDF4), calls its virtual +0x3C, then 0x08B2B5E0 on that
// result. The value from 0x08B2B5E0 goes into 0x08B36018 with a1 = 0 and a2 = the first result. The frame slot gets 0x08A449B8(a1) and
// that object (asserted, 0x08CADE28) goes into 0x08A44598(object, second, first, 1); the slot is released last (0x08A5B9EC).
void func_08A44B64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 argument = ctx.gpr[5];
    const u32 source = ctx.gpr[7];
    {
        GuestFrame frame(ctx, 0x30u);
        if (static_cast<s32>(ctx.gpr[6]) > 0) {
            const u32 object = word(rt, source);
            if (object == 0u) {
                ctx.gpr[4] = 0x08CADDF4u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 method = word(rt, word(rt, object) + 0x3Cu);
            ctx.gpr[4] = object;
            call_here(rt, ctx, method);
            const u32 first = ctx.gpr[2];
            ctx.gpr[4] = first;
            call_here(rt, ctx, 0x08B2B5E0u);
            const u32 second = ctx.gpr[2];
            ctx.gpr[4] = second;
            ctx.gpr[5] = 0u;
            ctx.gpr[6] = first;
            call_here(rt, ctx, 0x08B36018u);
            ctx.gpr[4] = frame.at(0u);
            ctx.gpr[5] = argument;
            call_here(rt, ctx, 0x08A449B8u);
            const u32 target = word(rt, frame.at(0u));
            if (target == 0u) {
                ctx.gpr[4] = 0x08CADE28u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            ctx.gpr[4] = target;
            ctx.gpr[5] = second;
            ctx.gpr[6] = first;
            ctx.gpr[7] = 1u;
            call_here(rt, ctx, 0x08A44598u);
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}
// 0x08A57CB0: only when a2 == 1: 0x08A57854(sp+0) gives the target word (asserted, 0x08CAF7EC); the object at a3's word (asserted,
// 0x08CAF778) answers its virtual +0x3C with a value that goes to 0x08A56784(sp+4, target, value). The slot sp+4 is then released
// through 0x08A5BAD8 when a0 is not sp+4, then released itself (0x08A5B9EC), and sp+0 is released last. Other a2 values return with v0 = 1.
void func_08A57CB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[7];
    ctx.gpr[2] = 1u;
    {
        GuestFrame frame(ctx, 0x30u);
        if (ctx.gpr[6] == 1u) {
            const u32 slot = frame.at(4u);
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A57854u);
            const u32 target = word(rt, frame.at(0u));
            if (target == 0u) {
                ctx.gpr[4] = 0x08CAF7ECu;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 object = word(rt, source);
            if (object == 0u) {
                ctx.gpr[4] = 0x08CAF778u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 method = word(rt, word(rt, object) + 0x3Cu);
            ctx.gpr[4] = object;
            call_here(rt, ctx, method);
            ctx.gpr[6] = ctx.gpr[2];
            ctx.gpr[4] = slot;
            ctx.gpr[5] = target;
            call_here(rt, ctx, 0x08A56784u);
            if (self != slot) {
                ctx.gpr[4] = self;
                ctx.gpr[5] = word(rt, slot);
                call_here(rt, ctx, 0x08A5BAD8u);
            }
            ctx.gpr[4] = slot;
            call_here(rt, ctx, 0x08A5B9ECu);
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}
// 0x08A58394: sets self's word to 0x08CB7730, 0x08A76ACC(self, a1) and 0x08A52A98(self + 0x14, a1). The object at a1's word (asserted,
// 0x08CAF798) answers its virtual +0x120, and that answer goes to 0x08A5BC20(0x18, 4) and 0x08A56018(block, 0, answer, 0, 0); the result
// is stored in the frame slot and released through 0x08A5BAB8(self + 0x18, slot). Last, self + 0x1C = 0.
void func_08A58394(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = G[4]; G[19] = G[18] + 0x18u; G[16] = G[5]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CB7730u; G[5] = G[16]; G[4] = G[18] + 0x14u; put(rt, G[18], G[2]); call_here(rt, ctx, 0x08A52A98u); G[16] = word(rt, G[16]); G[4] = 0x08CAF798u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x120u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = 4u; G[4] = 0x18u; G[16] = G[2]; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[6] = G[16]; G[5] = 0u; G[7] = 0u; G[8] = 0u; G[17] = G[2]; call_here(rt, ctx, 0x08A56018u); G[4] = G[19]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[17]); call_here(rt, ctx, 0x08A5BAB8u); put(rt, G[18] + 0x1Cu, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A74758: when the word at a2 is zero, releases the slot self + 0x14 through 0x08A5BAD8 (a1 = 0) unless a2 already is that slot.
// Otherwise the child at self + 0x14 (if any) answers its virtual +0x28; a non-zero answer makes the child the target: its
// virtual +0x64 is tail-called with (child, a2). Otherwise the slot self + 0x14 is released through 0x08A5BAD8 with a2's word
// unless a2 is that slot.
void func_08A74758(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[6];
    u32 tail = 0u;
    ctx.gpr[2] = word(rt, source);
    {
        GuestFrame frame(ctx, 0x10u);
        if (ctx.gpr[2] == 0u) {
            const u32 slot = self + 0x14u;
            ctx.gpr[4] = slot;
            ctx.gpr[5] = 0u;
            if (source != slot) tail = 0x08A5BAD8u;
        } else {
            const u32 child = word(rt, self + 0x14u);
            bool answered = false;
            if (child != 0u) {
                ctx.gpr[4] = child;
                call_here(rt, ctx, word(rt, word(rt, child) + 0x28u));
                answered = ctx.gpr[2] != 0u;
            }
            if (answered) {
                const u32 target = word(rt, self + 0x14u);
                if (target == 0u) {
                    ctx.gpr[4] = 0x08CB0C20u;
                    call_here(rt, ctx, 0x08A5BB7Cu);
                }
                const u32 vtable = word(rt, target);
                ctx.gpr[2] = vtable;
                ctx.gpr[4] = target;
                ctx.gpr[5] = source;
                tail = word(rt, vtable + 0x64u);
            } else {
                const u32 slot = self + 0x14u;
                ctx.gpr[4] = slot;
                if (source != slot) {
                    ctx.gpr[5] = word(rt, source);
                    tail = 0x08A5BAD8u;
                }
            }
        }
    }
    if (tail != 0u) jump(ctx, tail);
}
// 0x08A990D4: copies the elements of the list at self + 0x14 .. self + 0x18 (a 4-byte stride): each round asks 0x08B7AD4C for a value
// and picks the element index as that value modulo ((stride >> 2) + 1); the element at that index goes to the frame slot through
// 0x08A76ABC, the old element is released through 0x08A5BAD8 when it is not the cursor, and the slot is released at the end of each
// round (0x08A5B9EC). Runs while the cursor is not the end and the list is not empty.
void func_08A990D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 slot = frame.at(0u);
        const u32 end = word(rt, self + 0x18u);
        const u32 begin = word(rt, self + 0x14u);
        u32 cursor = begin + 4u;
        if (begin != end && end != cursor) {
            u32 stride = cursor - begin;
            do {
                call_here(rt, ctx, 0x08B7AD4Cu);
                divide(ctx, ctx.gpr[2], sra(stride, 2) + 1u);
                const u32 index_offset = ctx.hi << 2;
                const u32 element = begin + index_offset;
                stride += 4u;
                ctx.gpr[4] = slot;
                ctx.gpr[5] = cursor;
                ctx.gpr[6] = index_offset;
                call_here(rt, ctx, 0x08A76ABCu);
                ctx.gpr[4] = cursor;
                if (element != cursor) {
                    ctx.gpr[5] = word(rt, element);
                    call_here(rt, ctx, 0x08A5BAD8u);
                }
                cursor += 4u;
                ctx.gpr[4] = element;
                if (element != slot) {
                    ctx.gpr[5] = word(rt, slot);
                    call_here(rt, ctx, 0x08A5BAD8u);
                }
                ctx.gpr[4] = slot;
                call_here(rt, ctx, 0x08A5B9ECu);
            } while (end != cursor);
        }
    }
}
// 0x08AB1F0C: f20 = float(the byte at self + 0x14). The object at a3's word (asserted, 0x08CB3AF0) answers its virtual +0x44, and
// 0x08B67720(f20, float(answer)) gives a float that is truncated to an integer (values from 2^31 up take the top bit as well) and
// passed to 0x08A85B1C(sp+0, bits). The slot sp+0 is released through 0x08A5BAD8 when a1 is not sp+0, then released itself (0x08A5B9EC).
void func_08AB1F0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[4] = load8(G[4] + 0x14u); G[16] = word(rt, G[7]); ctx.fpr[20] = static_cast<float>(static_cast<std::int32_t>(G[4])); G[4] = 0x08CB3AF0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[13] = static_cast<float>(static_cast<std::int32_t>(G[2])); call_here(rt, ctx, 0x08B67720u); G[1] = 0x4F000000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[2] = ctx.fpr[0] - ctx.fpr[1]; const bool big = ctx.fpr[1] <= ctx.fpr[0]; G[5] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[5]); G[4] = frame.at(0u); if (big) { G[5] = trunc_w_s(ctx.fpr[2]); ctx.fpr[2] = std::bit_cast<float>(G[5]); G[2] = 0x80000000u; G[5] |= G[2]; } call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; }
// 0x08AC20A4: sets self's word to 0x08CD6530. When the list at self + 0x38 is non-empty and self's flag (halfword +0x3E, bit 0) is clear,
// it walks the elements from the last one (array + 44 * count, the count at array - 4) down to the first: each element's object
// (the word at the element) gets its first function called with the element's address. Then 0x08B61FC0(last - 4) releases the
// array and the list word is cleared. With the flag set only the list word is cleared. Last: halfword self + 0x3C = 0,
// 0x08AC2680(self + 4), and self's word = 0x08CD6578.
void func_08AC20A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    put(rt, object, 0x08CD6530u);
    const u32 begin = word(rt, object + 0x38u);
    if (begin != 0u) {
        if ((load16(object + 0x3Eu) & 1u) != 0u) {
            put(rt, object + 0x38u, 0u);
        } else {
            // 44-byte elements, destroyed from the last to the first until the object's end pointer (+0x38) reaches the element.
            const u32 end = begin + word(rt, begin - 4u) * 44u;
            u32 released = end;
            if (begin != end) {
                u32 element = end - 44u;
                do {
                    released = element;
                    call_set(rt, ctx, word(rt, word(rt, element)), {element});
                    if (word(rt, object + 0x38u) == element) break;
                    element -= 44u;
                } while (true);
            }
            call_set(rt, ctx, 0x08B61FC0u, {released - 4u});
            put(rt, object + 0x38u, 0u);
        }
    }
    store16(object + 0x3Cu, 0u);
    call_set(rt, ctx, 0x08AC2680u, {object + 4u});
    put(rt, object, 0x08CD6578u);
    ctx.gpr[2] = 0x08CD6578u;
}
// 0x08AC3490: copies 0x118 bytes from a0 + 0xC94 to a1 when a2 (signed) is at least 0x118, else returns 0 without copying. The copy
// runs in 16-byte steps up to a0 + 0xDA4 and then the last 8 bytes; words are stored as plain words when source and destination are
// both aligned, else byte by byte. v0 = 1 when it copied.
void func_08AC3490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    ctx.gpr[6] = static_cast<s32>(ctx.gpr[6]) < 0x118 ? 1u : 0u;
    ctx.gpr[2] = 0u;
    if (ctx.gpr[6] != 0u) return;
    const u32 source = base + 0xC94u;
    const u32 end = base + 0xDA4u;
    const bool unaligned = ((source | destination) & 3u) != 0u;
    const auto store_word = [&](u32 address, u32 value) {
        if (!unaligned) {
            put(rt, address, value);
            return;
        }
        for (u32 byte = 0u; byte < 4u; ++byte) store8(address + byte, static_cast<std::uint8_t>(value >> (8u * byte)));
    };
    u32 in = source;
    u32 out = destination;
    do {
        const u32 w0 = word(rt, in);
        const u32 w1 = word(rt, in + 4u);
        const u32 w2 = word(rt, in + 8u);
        const u32 w3 = word(rt, in + 0xCu);
        store_word(out, w0);
        store_word(out + 4u, w1);
        store_word(out + 8u, w2);
        store_word(out + 0xCu, w3);
        in += 0x10u;
        out += 0x10u;
    } while (in != end);
    const u32 tail0 = word(rt, end);
    const u32 tail1 = word(rt, end + 4u);
    store_word(out + 4u, tail1);
    store_word(out, tail0);
    ctx.gpr[6] = out;
    ctx.gpr[2] = 1u;
}
// 0x08ADF39C: 0x08ADBF4C(self, a1, sp+0, a3) fills the frame word sp+0 and answers non-zero when it succeeded. On success with a
// positive count in sp+0, 0x08ADEBA0(1, self, a1, a2, a3, 0) runs and its result is returned. Otherwise a message is built from
// the 0x08C90FE4 / 0x08C910CC strings with line 0x46F (and 0x08AD83B8 when the flag word at 0x08CDFB3C is set) and v0 = -2.
void func_08ADF39C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    {
        GuestFrame frame(ctx, 0x30u);
        ctx.gpr[6] = frame.at(0u);
        call_here(rt, ctx, 0x08ADBF4Cu);
        const bool ok = ctx.gpr[2] != 0u;
        const u32 count = word(rt, frame.at(0u));
        ctx.gpr[2] = count;
        bool fail = true;
        if (ok) {
            ctx.gpr[4] = 1u;
            ctx.gpr[5] = self;
            ctx.gpr[6] = first;
            ctx.gpr[7] = second;
            ctx.gpr[8] = third;
            ctx.gpr[9] = 0u;
            if (static_cast<s32>(count) > 0) {
                call_here(rt, ctx, 0x08ADEBA0u);
                fail = false;
            }
        }
        if (fail) {
            ctx.gpr[2] = 0x08CE0000u;
            const u32 flag = word(rt, 0x08CDFB3Cu) & 1u;
            ctx.gpr[3] = flag;
            ctx.gpr[5] = 0x08C90FE4u;
            ctx.gpr[6] = 0x46Fu;
            ctx.gpr[7] = 0x08C910CCu;
            ctx.gpr[8] = self;
            ctx.gpr[9] = first;
            ctx.gpr[10] = second;
            if (flag != 0u) {
                ctx.gpr[2] = 0x08CE0000u;
                ctx.gpr[4] = word(rt, 0x08CDFB40u);
                call_here(rt, ctx, 0x08AD83B8u);
            }
            ctx.gpr[2] = 0xFFFFFFFEu;
        }
    }
}
// 0x08AF6DCC: with a list at self + 0x30 (a halfword count at its head) and a1 below that count, the entries of the table at self + 0x18
// (stride 0x98) are checked against the halfwords of the list after a1 * (self's halfword +0x14) (a 2-byte walk): a halfword at +0x8A of
// each entry that differs is rewritten and 0x08AF6D2C(self, entry, -1) runs. Returns v0 = 0 after the walk, the walk start when the
// count is not positive, and leaves v0 as it was when the list is empty.
void func_08AF6DCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 list = word(rt, self + 0x30u);
        if (list != 0u) {
            const bool inside = static_cast<s32>(ctx.gpr[5]) < static_cast<s32>(load16(list));
            ctx.gpr[2] = inside ? 1u : 0u;
            if (inside) {
                const u32 count = load16(self + 0x14u);
                const u32 product = ctx.gpr[5] * count;
                ctx.gpr[2] = list + (product << 1);
                u32 halfword = ctx.gpr[2] + 2u;
                if (static_cast<s32>(count) > 0) {
                    u32 index = 0u;
                    u32 offset = 0u;
                    do {
                        const s32 expected = static_cast<std::int16_t>(load16(halfword));
                        ++index;
                        const u32 entry = word(rt, self + 0x18u) + offset;
                        const s32 stored = static_cast<std::int16_t>(load16(entry + 0x8Au));
                        halfword += 2u;
                        offset += 0x98u;
                        ctx.gpr[4] = self;
                        ctx.gpr[5] = entry;
                        ctx.gpr[6] = 0xFFFFFFFFu;
                        if (stored != expected) {
                            store16(entry + 0x8Au, static_cast<std::uint16_t>(expected));
                            call_here(rt, ctx, 0x08AF6D2Cu);
                        }
                        const u32 current = load16(self + 0x14u);
                        if (!(static_cast<s32>(index) < static_cast<s32>(current))) break;
                    } while (true);
                    ctx.gpr[2] = 0u;
                }
            }
        }
    }
}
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
// func_08C6F564(record = a0, object = a1, input = a2): copies the 8-word `input` block to the frame and calls the object's
// virtual slot +0x10 with a0 = a 0x20-byte buffer at sp+0x20 (an output block) and a2 / a3 = input[0] / input[1]; the 8
// words the callee wrote there are then copied into `record`. a3 has no other use (it reaches the call in t1). v0 = `record`.
void func_08C6F564(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 record = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const u32 input = ctx.gpr[6];
    const u32 argument = ctx.gpr[7];
    GuestFrame frame(ctx, 0x50u);
    u32 block[8];
    for (unsigned i = 0; i < 8u; ++i) block[i] = word(rt, input + 4u * i);
    for (unsigned i = 0; i < 8u; ++i) put(rt, frame.at(4u * i), block[i]);
    const u32 output = frame.at(0x20u);
    const u32 handler = word(rt, word(rt, object) + 0x10u);
    // the temporaries the original leaves for the callee: v0 = input[2], t1 = a3, t2..t4 / t6 = input[4..7]
    ctx.gpr[2] = block[2];
    ctx.gpr[9] = argument;
    ctx.gpr[10] = block[4];
    ctx.gpr[11] = block[5];
    ctx.gpr[12] = block[6];
    ctx.gpr[13] = handler;
    ctx.gpr[14] = block[7];
    (void)call_set(rt, ctx, handler, {output, object, block[0], block[1], 0u});
    for (unsigned i = 0; i < 8u; ++i) block[i] = word(rt, output + 4u * i);
    for (unsigned i = 0; i < 8u; ++i) put(rt, record + 4u * i, block[i]);
    ctx.gpr[2] = record;
}
// func_08C746F0(count = a0, character = a1 & 0xFF): a counted string of `count` copies of the byte `character`, at the end
// of a block from func_08C74398(count, 0): block[0] = count, block[8] = 0, a single character is stored inline (the jal's
// delay slot) instead of letting func_08B36018(chars, character, count) fill it, and the byte at 0x08CDBE28 terminates it.
// count == 0 returns the shared empty string at 0x08D77498 + 0xC and allocates nothing. v0 = the characters.
void func_08C746F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 empty_text = 0x08D77498u + 0xCu;
    const u32 count = ctx.gpr[4];
    const u32 character = sext(ctx.gpr[5], 8);
    GuestFrame frame(ctx, 0x20u);
    if (count == 0u) {
        ctx.gpr[2] = empty_text;
        return;
    }
    const u32 block = call_set(rt, ctx, 0x08C74398u, {count, 0u});
    const u32 chars = block + 0xCu;
    if (count == 1u) store8(chars, character);
    else (void)call_set(rt, ctx, 0x08B36018u, {chars, character, count});
    put(rt, block, count);
    put(rt, block + 8u, 0u);
    store8(chars + count, load8(0x08CDBE28u));
    ctx.gpr[2] = chars;
}
// 0x08C566EC: after 0x08C55FDC reports a flag byte, one byte is taken from self's stream (the base at self + [vtable - 0xC], its
// stream pointer at +0x78: buffer at +4, end at +8). With no stream, or when the buffer is spent and the stream's virtual +0x2C
// returns -1, 0x08C54CFC runs on the base's sub-object at +0x14 with bit 0 set. Returns self.
// 0x08C56B9C: the twin of 0x08C566EC: after the 0x08C55FDC flag, the byte at the stream's buffer is returned (read, not taken) or,
// when the buffer is spent, the stream's virtual +0x24 gives it. A -1 runs 0x08C54CFC on the base's sub-object at +0x14 with bit 1
// set. Returns the byte, or -1 when the flag is clear.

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
HOT214(0x08C2DD8Cu, func_08C2DD8C, Word);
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
