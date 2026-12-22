// Hot batch 208: forty-three-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_208 {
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

using u32 = std::uint32_t;
using s32 = std::int32_t;
// A `jal` with a0.. loaded from `arguments` first (the registers the original sets before it); v0 / v1 / f0 as the callee left them.
u32 call_args(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// A `lw v0, slot(vtable); jalr v0` call: v0 holds the target when the callee starts.
u32 call_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = target;
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// `a0 = message; if (reference == 0) call 0x08A5BB7C`: the failure handler of a null checked reference. a0 holds the message either way.
void check_reference(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 reference, u32 message) {
    ctx.gpr[4] = message;
    if (reference == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
}
// Four wrappers share this body. With a2 > 0: 0x088297A8 fills the text pointer at frame + 0 (0x088294D0 converts the pointer it
// holds, 0x08A5B9EC releases the temporary), `convert` makes an argument of the conversion; the object a3 points at (checked)
// answers its virtual at `slot`, and `forward` gets both. With a2 <= 0 nothing happens and v0 is what it was on entry.
void forward_converted_text(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 convert, u32 slot, u32 forward) {
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(0u);
    const u32 holder = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        call_args(rt, ctx, 0x088297A8u, {text});
        const u32 source = word(rt, text);
        check_reference(rt, ctx, source, 0x08C9A2F8u);
        const u32 converted = call_args(rt, ctx, 0x088294D0u, {source});
        call_args(rt, ctx, 0x08A5B9ECu, {text});
        const u32 argument = call_args(rt, ctx, convert, {converted});
        const u32 target = word(rt, holder);
        check_reference(rt, ctx, target, 0x08C9A2B4u);
        const u32 result = call_virtual(rt, ctx, word(rt, word(rt, target) + slot), {target});
        call_args(rt, ctx, forward, {argument, result});
    }
}
// A counted string from [begin, end) (a0, a1): the shared empty representation `empty_rep` when the range is empty, else a new one
// from `allocate` (length, 0) holding the characters, its length at +0, 0 at +8 and the terminator byte kept at `terminator`.
// Returns the character pointer (representation + 0xC).
u32 make_counted_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 empty_rep, u32 allocate, u32 terminator) {
    GuestFrame frame(ctx, 0x20u);
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    const u32 length = end - begin;
    u32 text = empty_rep + 0xCu;
    if (begin != end) {
        const u32 representation = call_args(rt, ctx, allocate, {length, 0u});
        text = representation + 0xCu;
        ctx.gpr[2] = 1u;  // v0 holds the constant 1 the length is compared with
        if (length != 1u) call_args(rt, ctx, 0x08B79A88u, {text, begin, length});
        else rt.memory().store8(text, rt.memory().load8(begin));
        put(rt, representation, length);
        put(rt, representation + 8u, 0u);
        rt.memory().store8(text + length, rt.memory().load8(terminator));
    }
    ctx.gpr[2] = text;
    return text;
}
// With a1 >= 2: a0 = the virtual +0x3C of the object a2 points at (checked), a1 = the same for the object at a2 + 4 (checked; made 0 / 1
// when `normalize`), then the jump to `target`. With a1 < 2 nothing happens.
void tail_after_two_virtuals(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, bool normalize) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 holder = ctx.gpr[6];
        ctx.gpr[5] = static_cast<s32>(ctx.gpr[5]) < 2 ? 1u : 0u;
        if (ctx.gpr[5] == 0u) {
            const u32 first = word(rt, holder);
            check_reference(rt, ctx, first, 0x08C9BA2Cu);
            const u32 left = call_virtual(rt, ctx, word(rt, word(rt, first) + 0x3Cu), {first});
            const u32 second = word(rt, holder + 4u);
            check_reference(rt, ctx, second, 0x08C9BA2Cu);
            const u32 right = call_virtual(rt, ctx, word(rt, word(rt, second) + 0x3Cu), {second});
            ctx.gpr[5] = normalize ? (right != 0u ? 1u : 0u) : right;
            ctx.gpr[4] = left;
            tail = true;
        }
    }
    if (tail) jump(ctx, target);
}
// Drops one use of the counted object `shared` (use count at +4; at zero its virtual +8 runs and the weak count at +8 drops, at zero
// its virtual +0xC runs). v0 is the constant 1 the counts are compared with when a count does not reach zero.
void release_counted(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 shared) {
    const u32 uses = word(rt, shared + 4u);
    put(rt, shared + 4u, uses - 1u);
    ctx.gpr[2] = 1u;
    if (uses == 1u) {
        call_virtual(rt, ctx, word(rt, word(rt, shared) + 8u), {shared});
        const u32 weak = word(rt, shared + 8u);
        put(rt, shared + 8u, weak - 1u);
        ctx.gpr[2] = 1u;
        if (weak == 1u) call_virtual(rt, ctx, word(rt, word(rt, shared) + 0xCu), {shared});
    }
}
// Destructor body: the vtable becomes `first`, the counted object at `offset` (when set) loses a use, the vtable becomes `last`, and
// the base destructor `base` runs as a tail call with a0 = the object.
void destroy_with_shared_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, u32 first, u32 last, u32 base) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 shared = word(rt, self + offset);
        put(rt, self, first);
        if (shared != 0u) release_counted(rt, ctx, shared);
        ctx.gpr[2] = last;
        put(rt, self, last);
        ctx.gpr[4] = self;
    }
    jump(ctx, base);
}
// `count` (a1) records of 12 bytes at a0, each built from the same range at a2 (begin at +0, end at +4): a block of the range's length
// rounded down to 32 bytes from 0x08B35840 (16, size), then 0x08C0D7F8 (begin, end, block, frame + 0) fills it. The range pointer
// does not move between records, as in the original.
void build_blocks(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 count = ctx.gpr[5];
    const u32 range = ctx.gpr[6];
    if (count != 0u) {
        u32 record = ctx.gpr[4];
        u32 done = 0u;
        do {
            const u32 size = (word(rt, range + 4u) - word(rt, range)) & ~0x1Fu;
            put(rt, record + 4u, 0u);
            put(rt, record, 0u);
            ++done;
            put(rt, record + 8u, 0u);
            const u32 block = call_args(rt, ctx, 0x08B35840u, {0x10u, size});
            put(rt, record, block);
            put(rt, record + 4u, block);
            put(rt, record + 8u, block + size);
            const u32 filled = call_args(rt, ctx, 0x08C0D7F8u, {word(rt, range), word(rt, range + 4u), block, frame.at(0u)});
            put(rt, record + 4u, filled);
            record += 0xCu;
        } while (count != done);
    }
}
// Asks the object a0 (virtual +0x108) for 8 bytes at frame + 0 and joins them into a 64-bit value (v1:v0): byte i shifted by 8 * i,
// or by 8 * (7 - i) when the object's flag at +0x24 is set; 0 when it did not deliver 8 bytes.
void read_eight_bytes(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 buffer = frame.at(0u);
    const u32 delivered = call_virtual(rt, ctx, word(rt, word(rt, self) + 0x108u), {self, buffer, 8u});
    std::uint64_t value = 0u;
    if (delivered == 8u) {
        const bool swapped = word(rt, self + 0x24u) != 0u;
        for (u32 i = 0u; i < 8u; ++i) {
            const std::uint64_t byte = rt.memory().load8(buffer + i);
            value |= byte << ((swapped ? 7u - i : i) * 8u);
        }
    }
    ctx.gpr[2] = static_cast<u32>(value);
    ctx.gpr[3] = static_cast<u32>(value >> 32);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_0882AD6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    forward_converted_text(rt, ctx, 0x0885E710u, 0x30u, 0x08917ACCu);
}
void func_088375E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    tail_after_two_virtuals(rt, ctx, 0x0892B904u, true);
}
void func_08B956D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    make_counted_string(rt, ctx, 0x08D75298u, 0x08B93B20u, 0x08CBF760u);
}
void func_08BC04A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    destroy_with_shared_member(rt, ctx, 8u, 0x08CC51D0u, 0x08CC2548u, 0x08B64654u);
}
// Two slot calls on the descriptor a1: the first on the object at a2 + (desc[+0x18] >> 1) through desc[+0x14] (a virtual slot when
// bit 0 of desc[+0x18] is set, the slot value itself otherwise), the second on the object at that result + (desc[+0x20] >> 1)
// through desc[+0x1C] the same way. Then 0x08B88F44(self, second result); v0 = self.
void func_08BEB9E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[6] + G[2]; G[2] = G[3] & 1u; G[5] = word(rt, G[5] + 0x14u); if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } else G[2] = G[5]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08B88F44u); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08C0E1AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    build_blocks(rt, ctx);
}
void func_08C39C2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    read_eight_bytes(rt, ctx);
}
// Same two slot calls as the neighbouring functions (see func_08BEB9E4); the last call is 0x08A76ABC(self, second result).
void func_08BF863C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[6] + G[2]; G[2] = G[3] & 1u; G[5] = word(rt, G[5] + 0x14u); if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } else G[2] = G[5]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A76ABCu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// Same two slot calls as the neighbouring functions (see func_08BEB9E4); the last call is 0x08A76ABC(self, second result).
void func_08BFDE18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[6] + G[2]; G[2] = G[3] & 1u; G[5] = word(rt, G[5] + 0x14u); if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } else G[2] = G[5]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A76ABCu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// Same two slot calls as the neighbouring functions (see func_08BEB9E4), then 0x08B88F44(self, second result); v0 = self.
void func_08C0632C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[6] + G[2]; G[2] = G[3] & 1u; G[5] = word(rt, G[5] + 0x14u); if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } else G[2] = G[5]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08B88F44u); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// Same two slot calls as the neighbouring functions (see func_08BEB9E4), then 0x08B88F44(self, second result); v0 = self.
void func_08C07D78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[6] + G[2]; G[2] = G[3] & 1u; G[5] = word(rt, G[5] + 0x14u); if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } else G[2] = G[5]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08B88F44u); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_0882AEB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    forward_converted_text(rt, ctx, 0x0885E710u, 0x30u, 0x08917970u);
}
void func_0882B090(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    forward_converted_text(rt, ctx, 0x0885E710u, 0x3Cu, 0x08917AC0u);
}
void func_0882BBBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    forward_converted_text(rt, ctx, 0x0885EDF8u, 0x3Cu, 0x088E0B78u);
}
void func_08BEEC3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    make_counted_string(rt, ctx, 0x08D74FD0u, 0x08B8543Cu, 0x08CB7430u);
}
// Counted string from the range a0..a1: the empty range gives 0x08D74FDC (the shared empty text); otherwise the block of the range's
// length comes from 0x08B8543C(length, 0), a single character is copied directly and more through 0x08B79A88, the length goes to +0,
// 0 to +8, and the terminator byte 0x08CB7430 follows the characters. v0 = the character pointer.
void func_08C308D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    const u32 length = end - begin;
    ctx.gpr[2] = 0x08D74FD0u;
    ctx.gpr[3] = end;
    ctx.gpr[4] = length;
    ctx.gpr[5] = 0u;
    u32 text = 0x08D74FDCu;
    if (begin != end) {
        const u32 representation = call_args(rt, ctx, 0x08B8543Cu, {length, 0u});
        text = representation + 0xCu;
        ctx.gpr[2] = 1u;
        ctx.gpr[5] = begin;
        ctx.gpr[6] = length;
        ctx.gpr[4] = text;
        if (length != 1u) {
            call_here(rt, ctx, 0x08B79A88u);
        } else {
            ctx.gpr[2] = load8(begin);
            store8(text, ctx.gpr[2]);
        }
        ctx.gpr[3] = 0x08CB0000u;
        ctx.gpr[4] = load8(0x08CB7430u);
        put(rt, representation, length);
        put(rt, representation + 8u, 0u);
        store8(text + length, ctx.gpr[4]);
    }
    ctx.gpr[2] = text;
}
void func_08BC05FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    destroy_with_shared_member(rt, ctx, 8u, 0x08CC4388u, 0x08CC2548u, 0x08B64654u);
}
void func_08837738(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    tail_after_two_virtuals(rt, ctx, 0x0892B954u, true);
}
void func_08C0E30C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    build_blocks(rt, ctx);
}
void func_08C39E0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    read_eight_bytes(rt, ctx);
}
void func_08BC789C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    destroy_with_shared_member(rt, ctx, 0x14u, 0x08CC5258u, 0x08CBF488u, 0x08B64654u);
}
// Copy through a temporary slot: 0x0881BD98 fills the slot at frame + 0 and the object in it is converted by 0x0881B068 (a null
// object reports message 0x08C98F48 through 0x08A5BB7C first); 0x0881AA7C makes the third argument of 0x08A950D0 (reference at
// frame + 4, 0, that, 0x10); 0x0881B324 takes the object and the +0x14 word of the reference's holder; the owner a0 is released by
// 0x08A5BAD8 when it is not the reference, and 0x08A5B9EC ends with the reference.
void func_0881EF0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x0881BD98u); G[4] = 0x08C98F48u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[16] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0881AA7Cu); G[6] = G[2]; G[4] = G[17]; G[7] = 0x10u; G[5] = 0u; call_here(rt, ctx, 0x08A950D0u); G[2] = word(rt, frame.at(4u)); G[4] = G[16]; G[5] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x0881B324u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0882B698(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(0u);
    const u32 argument = ctx.gpr[5];
    const u32 holder = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 target = word(rt, holder);
        check_reference(rt, ctx, target, 0x08C9A2B4u);
        const u32 result = call_virtual(rt, ctx, word(rt, word(rt, target) + 0x3Cu), {target});
        call_args(rt, ctx, 0x088297A8u, {text, argument});
        const u32 source = word(rt, text);
        check_reference(rt, ctx, source, 0x08C9A2F8u);
        const u32 converted = call_args(rt, ctx, 0x088294D0u, {source});
        const u32 value = call_args(rt, ctx, 0x0885EDF8u, {converted});
        call_args(rt, ctx, 0x08A5B9ECu, {text});
        call_args(rt, ctx, 0x088D6C00u, {value, result});
    }
}
// With a1 >= 2: a0 = the virtual +0x3C of the object a2 points at (checked), a1 = the same for the object at a2 + 4 (checked), then a
// tail jump to 0x0892B92C(first, second). With a1 < 2 nothing happens.
void func_0883768C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    tail_after_two_virtuals(rt, ctx, 0x0892B92Cu, false);
}
// Object setup: vtable 0x08CBF680; +4 = a 0x4244-byte block from 0x08B62344, initialised by 0x0886A5C8; +8 = 0x08D752D8. When the
// flag byte at 0x08D752D0 is 0, 0x08B6441C runs on that table and, if it returns non-zero, the table's first entry is set to
// 0x08CBF690 and 0x08B64494 runs on it. v0 and v1 are 0x08D70000 unless a call changed them.
void func_0886A658(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    put(rt, object, 0x08CBF680u);
    const u32 block = call_args(rt, ctx, 0x08B62344u, {0x4244u});
    call_args(rt, ctx, 0x0886A5C8u, {block});
    put(rt, object + 4u, block);
    const u32 table = 0x08D752D0u;
    ctx.gpr[3] = 0x08D70000u;
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[5] = sext(load8(table), 8u);
    if (ctx.gpr[5] == 0u) {
        ctx.gpr[4] = table;
        call_args(rt, ctx, 0x08B6441Cu, {table});
        ctx.gpr[5] = 0x08D70000u;
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[2] = 0x08CBF690u;
            put(rt, 0x08D752D8u, ctx.gpr[2]);
            call_args(rt, ctx, 0x08B64494u, {table});
        }
    }
    put(rt, object + 8u, 0x08D752D8u);
}
// Object init with a tail call: the word at +0x18C is cleared and +0x40 = a1. When a1 is set: +0x44 = 0x08BA6000(a1, 0x08884EE8),
// 0x08AF93DC(*unit, unit, 0x08C89A00, 2) fills its +4 with self + 0x50, 0x08AF8FF0 gets (*(+0x44), +0x78 sign-extended from 12
// bits), +0x16C is cleared, then 0x08884DA0(self, 1) and 0x0888531C(self), and the tail jump to 0x08884EF8(self).
// Installs the object at self + 0x40 from a1 (0 leaves it empty and returns with v0 = 0). With a1 set it creates the object at
// +0x44 (0x08BA6000 from a1 and 0x08884EE8), sets its two fields (0x08AF93DC, 0x08AF8FF0 with the sign-extended 12-bit
// field at +0x78), then calls 0x08884DA0 (a1 = 1) and 0x0888531C on self, and tail-jumps to 0x08884EF8 with a0 = self.
void func_088853F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[2] = G[5]; G[16] = G[4]; G[4] = G[5]; G[5] = 0x08884EE8u; put(rt, G[16] + 0x18Cu, 0u); put(rt, G[16] + 0x40u, G[2]); if (G[2] != 0u) { call_here(rt, ctx, 0x08BA6000u); put(rt, G[16] + 0x44u, G[2]); G[6] = 0x08C89A00u; G[4] = word(rt, G[2]); G[7] = 2u; G[5] = G[2]; call_here(rt, ctx, 0x08AF93DCu); G[3] = word(rt, G[16] + 0x44u); G[2] = G[16] + 0x50u; put(rt, G[3] + 4u, G[2]); G[5] = word(rt, G[16] + 0x78u); G[4] = word(rt, G[16] + 0x44u); G[5] <<= 20; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 20); call_here(rt, ctx, 0x08AF8FF0u); G[4] = G[16]; put(rt, G[16] + 0x16Cu, 0u); G[5] = 1u; call_here(rt, ctx, 0x08884DA0u); G[4] = G[16]; call_here(rt, ctx, 0x0888531Cu); G[4] = G[16]; tail = true; } } G[16] = s0; if (tail) jump(ctx, 0x08884EF8u); }
// Releases the object chain at a0: calls the virtual +8 of the first object (when set), then the object at +4 loses a use; when
// that was the last use its virtual +8 runs and its weak count at +8 drops; when that was the last weak use, the tail jump goes to
// its virtual +0xC with a0 = the object.
// Releases a chain of two counted references starting at a0. The first object (at a0) gets its virtual +8 called when present.
// The next node (at a0 + 4) drops its count at +4; at zero its virtual +8 is called, then its count at +8 drops; at zero the
// object's virtual +0xC is tail-jumped with a0 = that node. A zero link stops the chain.
void func_088875CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4]); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); } G[16] = word(rt, G[16] + 4u); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[16]); G[4] = G[16]; G[25] = word(rt, G[2] + 0xCu); tail = true; } } } } G[16] = s0; if (tail) jump(ctx, G[25]); }
// Object refresh: when +0x2C is non-negative and the flag byte +0x635 is set, 0x08B344E0 and 0x08B3457C run, 0x088CD5DC runs and the flag
// is cleared; then 0x08B344E0 runs, +0xB50 gets the word at +0x5DC and the floats at +0x610 (+4) and +0x614 (+8), 0x08B3457C runs, and
// 0x088CB9B0(object, i) runs for i = 0 .. 0x23. v0 is the word at +0x2C when nothing runs.
// Does nothing when the word at +0x2C is negative. Otherwise: when the byte at +0x635 is set, 0x08B344E0, 0x088CD5DC and
// 0x08B3457C run and the byte is cleared; then 0x08B344E0 runs, the float at +0x610 goes to +0xB54, the word at +0x5DC
// to +0xB50 and the float at +0x614 to +0xB58, 0x08B3457C runs, and 0x088CB9B0 runs for each index 0..0x23 (0x24 times).
// v0 is what the last call left.
void func_088CD62C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4] + 0x2Cu); G[17] = G[4]; if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = load8(G[4] + 0x635u); if (G[2] != 0u) { call_here(rt, ctx, 0x08B344E0u); G[4] = G[17]; call_here(rt, ctx, 0x088CD5DCu); store8(G[17] + 0x635u, 0u); G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); } G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); ctx.fpr[0] = float_at(rt, G[17] + 0x610u); G[3] = G[17] + 0xB50u; G[2] = word(rt, G[17] + 0x5DCu); put_float(rt, G[3] + 4u, ctx.fpr[0]); G[4] = G[17]; G[16] = 0u; ctx.fpr[0] = float_at(rt, G[17] + 0x614u); put(rt, G[17] + 0xB50u, G[2]); G[18] = 0x24u; put_float(rt, G[3] + 8u, ctx.fpr[0]); call_here(rt, ctx, 0x08B3457Cu); G[5] = G[16]; do { G[4] = G[17]; G[16] += 1u; call_here(rt, ctx, 0x088CB9B0u); G[5] = G[16]; } while (G[16] != G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Splits the float argument f12 against 0x088FB028 (called on a2, its result in f0): the integer n (a1, +1 when f12 is above the
// result, -1 when f12 is negative, each after another 0x088FB028 call) goes to +0x10, +0x14, +0x18, +0x1C, and the remainder goes to
// the floats at +0 and +4. The saved f20 is restored.
void func_088D07F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put_float(rt, frame.at(0x20u), ctx.fpr[20]);
    ctx.fpr[20] = ctx.fpr[12];
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[6];
    const u32 index = ctx.gpr[5];
    u32 n = index;
    call_args(rt, ctx, 0x088FB028u, {source});
    ctx.gpr[4] = source;
    const bool below = ctx.fpr[0] < ctx.fpr[20];
    ctx.fpr[1] = ctx.fpr[20];
    if (below) {
        n = index + 1u;
        call_here(rt, ctx, 0x088FB028u);
        ctx.fpr[1] = ctx.fpr[20] - ctx.fpr[0];
    }
    ctx.fpr[0] = 0.0f;
    const bool negative = ctx.fpr[20] < ctx.fpr[0];
    ctx.gpr[4] = source;
    if (negative) {
        n -= 1u;
        call_here(rt, ctx, 0x088FB028u);
        ctx.fpr[1] = ctx.fpr[20] + ctx.fpr[0];
    }
    put(rt, self + 0x10u, n);
    put_float(rt, self, ctx.fpr[1]);
    put_float(rt, self + 4u, ctx.fpr[1]);
    put(rt, self + 0x1Cu, n);
    put(rt, self + 0x18u, n);
    put(rt, self + 0x14u, n);
    ctx.fpr[20] = float_at(rt, frame.at(0x20u));
}
// Calls the object that 0x088DCD28(a2) returns: its virtual +0x8C gives a count; for each i below the count its virtual +0x90 (object, i)
// is asked, and every non-zero answer adds one to the word at +0x5C of self. The byte at +0x5B is 1 when every answer was non-zero, else 0.
void func_088D0CCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = G[6]; G[20] = 1u; call_here(rt, ctx, 0x088DCD28u); G[4] = G[2]; G[3] = word(rt, G[2]); G[16] = G[2]; G[2] = word(rt, G[3] + 0x8Cu); call_here(rt, ctx, G[2]); G[19] = G[2]; if (static_cast<std::int32_t>(G[2]) > 0) { G[17] = 0u; G[3] = word(rt, G[16]); do { G[5] = G[17]; G[2] = word(rt, G[3] + 0x90u); G[4] = G[16]; call_here(rt, ctx, G[2]); if (G[2] != 0u) { G[2] = word(rt, G[18] + 0x5Cu); G[2] += 1u; put(rt, G[18] + 0x5Cu, G[2]); } else G[20] = 0u; G[17] += 1u; if (G[19] == G[17]) break; G[3] = word(rt, G[16]); } while (true); } store8(G[18] + 0x5Bu, G[20]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// Closes the two objects at self (word +0 and +4), each through its +0xEC member: 0x08B344E0 and the virtual +0x50 (object, -1) of the
// first, then 0x08B3457C; when the second exists the same pair runs on it and the tail jump to 0x08B3457C(second + 0xEC) ends it. The
// result of each virtual that is not null gets the byte a1 & 0xFF at +0xA.
void func_088E649C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[5] & 0xFFu; G[16] = G[4]; G[4] = word(rt, G[4]); G[4] += 0xECu; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = 0xFFFFFFFFu; call_here(rt, ctx, G[2]); if (G[2] != 0u) store8(G[2] + 0xAu, G[17]); G[4] = word(rt, G[16]); G[4] += 0xECu; call_here(rt, ctx, 0x08B3457Cu); G[2] = word(rt, G[16] + 4u); G[4] = G[2] + 0xECu; if (G[2] != 0u) { call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16] + 4u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = 0xFFFFFFFFu; call_here(rt, ctx, G[2]); if (G[2] != 0u) store8(G[2] + 0xAu, G[17]); G[4] = word(rt, G[16] + 4u); G[4] += 0xECu; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B3457Cu); }
// Test on the object at a0 (its first word `object`): when word(object + 0x548) is non-negative, 0x08B344E0(object + 0xEC) runs, then the
// virtual +0x50 of `object` (object, index). A null answer runs 0x08B3457C(object + 0xEC) and the result is 0; otherwise the answer's
// word at +0x38 and 0x08B3457C(object + 0xEC), 0x08B0979C, and 0x08B09B5C(result, word, a1) run, and the result is 1 when that is non-zero.
// v0 = v1 = the result (0 when the index is negative).
void func_088E7004(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 arg2 = ctx.gpr[5];
    const u32 object = word(rt, self);
    ctx.gpr[2] = object;
    const u32 index = word(rt, object + 0x548u);
    ctx.gpr[4] = object + 0xECu;
    ctx.gpr[3] = 0u;
    u32 result = 0u;
    if (static_cast<s32>(index) >= 0) {
        call_here(rt, ctx, 0x08B344E0u);
        ctx.gpr[4] = object;
        ctx.gpr[3] = word(rt, object);
        const u32 answer = call_virtual(rt, ctx, word(rt, ctx.gpr[3] + 0x50u), {object, index});
        if (answer == 0u) {
            ctx.gpr[4] = object + 0xECu;
            call_here(rt, ctx, 0x08B3457Cu);
            ctx.gpr[3] = 0u;
        } else {
            const u32 next = word(rt, answer + 0x38u);
            ctx.gpr[4] = object + 0xECu;
            call_here(rt, ctx, 0x08B3457Cu);
            call_here(rt, ctx, 0x08B0979Cu);
            const u32 converted = ctx.gpr[2];
            call_args(rt, ctx, 0x08B09B5Cu, {converted, next, arg2});
            result = ctx.gpr[2] != 0u ? 1u : 0u;
            ctx.gpr[3] = result;
        }
    }
    ctx.gpr[2] = ctx.gpr[3];
}
// Transforms the point at a1 (floats x, y, z) by the matrix at a2 into the three floats at a0: component r = x*m[+0x40+4r] + y*m[+0x50+4r]
// + z*m[+0x60+4r] + m[+0x70+4r], summed in that order. f0 ends as the last row's z term, z*m[+0x68].
void func_088F8688(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 point = ctx.gpr[5];
    const u32 matrix = ctx.gpr[6];
    float last_z = 0.0f;
    for (u32 row = 0u; row < 3u; ++row) {
        const u32 step = row * 4u;
        // The point is read again for every row, after the previous row's store: out may be the point itself.
        const float x = float_at(rt, point);
        const float y = float_at(rt, point + 4u);
        const float z = float_at(rt, point + 8u);
        const float xt = psp_mul(x, float_at(rt, matrix + 0x40u + step));
        const float yt = psp_mul(y, float_at(rt, matrix + 0x50u + step));
        const float zt = psp_mul(z, float_at(rt, matrix + 0x60u + step));
        put_float(rt, out + step, xt + yt + zt + float_at(rt, matrix + 0x70u + step));
        last_z = zt;
    }
    ctx.fpr[0] = last_z;
}
// Newton-style refinement of the value at +0xC of the object at a0: at most five rounds (v0 counts the rounds left) of a step taken from the
// remainder that starts at the float at 0x08CDDD68 (the step is 0x3C88AB7C while the remainder is at least that, else the remainder itself)
// and shrinks by it; the value is rewritten each round, and the loop stops when the remainder falls below 0x3727C5AC. f0 = the last value.
void func_08926564(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float scale = ctx.fpr[12];
    const float start = float_at(rt, self + 0xCu);
    const float a = float_at(rt, self + 0x14u);
    const float term = psp_mul(a, scale);
    const float factor = float_at(rt, self + 0x18u);
    const float divisor = float_at(rt, self + 0x1Cu);
    const float epsilon = std::bit_cast<float>(0x3C88AB7Cu);
    const float tiny = std::bit_cast<float>(0x3727C5ACu);
    float remaining = float_at(rt, 0x08CDDD68u);
    float ratio = 1.0f;
    float value = start;
    u32 rounds = 5u;
    for (;;) {
        const bool big = epsilon <= remaining;
        const float factor_value = psp_mul(factor, value);
        float step = epsilon;
        --rounds;
        if (!big) step = remaining;
        if (0.0f < remaining) ratio = step / remaining;
        float next = psp_mul(ratio, term);
        remaining = remaining - step;
        next = next + factor_value;
        const bool done = remaining < tiny;
        next = next / divisor;
        next = psp_mul(step, next);
        next = value + next;
        value = next;
        put_float(rt, self + 0xCu, value);
        if (done || rounds == 0u) break;
    }
    ctx.gpr[2] = rounds;
    ctx.fpr[0] = value;
}
// Mode 1: with a1 = 0xFFFF, 0x08929C64(0x08CF2910), 0x08929D88(0x08CF290C), 0x0892A7D0(0x08CF2900). Other modes: with a0 = 0 and a1 = 0xFFFF,
// 0x08BDD878(word 0x08CF2900, word 0x08CF2904, frame) runs, then 0x08B35254 on the word at 0x08CF2900 when it is set, then 0x08929DF0(0x08CF290C)
// and 0x08929CB0(0x08CF2910). v0 is 1 for a0 other than 0 or 1, 0xFFFF after the mode test, and the last call's v0 when the work runs.
void func_08929F14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 mode = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    ctx.gpr[2] = 1u;
    if (mode == 1u) {
        ctx.gpr[4] = 0x08CF2910u;
        ctx.gpr[2] = 0xFFFFu;
        if (value == 0xFFFFu) {
            call_here(rt, ctx, 0x08929C64u);
            ctx.gpr[4] = 0x08CF290Cu;
            call_here(rt, ctx, 0x08929D88u);
            ctx.gpr[4] = 0x08CF2900u;
            call_here(rt, ctx, 0x0892A7D0u);
        }
    } else if (mode == 0u) {
        ctx.gpr[2] = 0xFFFFu;
        ctx.gpr[3] = 0x08CF2900u;
        ctx.gpr[6] = frame.at(0u);
        if (value == 0xFFFFu) {
            call_args(rt, ctx, 0x08BDD878u, {word(rt, 0x08CF2900u), word(rt, 0x08CF2904u)});
            ctx.gpr[2] = word(rt, 0x08CF2900u);
            ctx.gpr[4] = ctx.gpr[2];
            if (ctx.gpr[2] != 0u) call_here(rt, ctx, 0x08B35254u);
            ctx.gpr[4] = 0x08CF290Cu;
            call_here(rt, ctx, 0x08929DF0u);
            ctx.gpr[4] = 0x08CF2910u;
            call_here(rt, ctx, 0x08929CB0u);
        }
    }
}
// Four-step loop on the object at a0: for i = 0..3 the owner from 0x08955300(object, i) gives a float at +0xC8 that is compared with the
// float at 0x364 of table entry (i >> 1) (table = word +0xC, entry = 116 * (i >> 1) + table); the bit of step i is set in the mask (a1 at
// entry) when the first is smaller. v0 = the mask.
void func_0893C870(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = ctx.gpr[4];
    u32 mask = ctx.gpr[5];
    u32 bit = 1u;
    const u32 table = word(rt, object + 0xCu);
    u32 i = 0u;
    do {
        ctx.gpr[5] = i;
        const u32 owner = call_args(rt, ctx, 0x08955300u, {object, i});
        const u32 half = static_cast<u32>(static_cast<s32>(i) >> 1);
        ctx.gpr[4] = half;
        ctx.gpr[5] = half << 2;
        ctx.gpr[3] = ((((half << 5) - (half << 2)) + half) << 2) + table;
        ctx.fpr[1] = float_at(rt, owner + 0xC8u);
        ctx.fpr[0] = float_at(rt, ctx.gpr[3] + 0x364u);
        ++i;
        if (ctx.fpr[1] < ctx.fpr[0]) mask |= bit;
        bit <<= 1;
    } while (i != 4u);
    ctx.gpr[2] = mask;
}
void func_08949DE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = G[4]; G[5] &= 0xFFu; G[1] = 0x42C80000u; ctx.fpr[3] = std::bit_cast<float>(G[1]); G[1] = 0x41A00000u; ctx.fpr[2] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(0x10u), ctx.fpr[20]); G[2] = word(rt, G[3] + 8u); G[3] = sext(load16(G[2] + 0x58Eu), 16); G[17] = G[2] + 0x594u; G[16] = G[2] + 0x598u; ctx.fpr[0] = std::bit_cast<float>(G[3]); ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(G[3])); if (G[5] == 0u) { G[1] = 0x447A0000u; ctx.fpr[3] = std::bit_cast<float>(G[1]); G[1] = 0x42480000u; ctx.fpr[2] = std::bit_cast<float>(G[1]); } ctx.fpr[20] = float_at(rt, G[17]); ctx.fpr[0] = float_at(rt, G[16]); ctx.fpr[20] = ctx.fpr[1] - ctx.fpr[20]; ctx.fpr[0] = psp_mul(ctx.fpr[2], ctx.fpr[0]); ctx.fpr[20] = psp_mul(ctx.fpr[3], ctx.fpr[20]); ctx.fpr[20] = ctx.fpr[20] - ctx.fpr[0]; call_here(rt, ctx, 0x0895549Cu); ctx.fpr[2] = float_at(rt, G[16]); ctx.fpr[20] = psp_mul(ctx.fpr[20], ctx.fpr[0]); ctx.fpr[2] = ctx.fpr[2] + ctx.fpr[20]; put_float(rt, G[16], ctx.fpr[2]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[2]); ctx.fpr[1] = float_at(rt, G[17]); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; put_float(rt, G[17], ctx.fpr[1]); ctx.fpr[20] = float_at(rt, frame.at(0x10u)); } G[16] = s0; G[17] = s1; }
void func_089C9528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBB888u; G[17] = G[4] + 0x14u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] = G[17]; G[5] = word(rt, G[17] + 8u); call_here(rt, ctx, 0x08C012FCu); G[2] = G[16] + 0x18u; put(rt, G[17] + 0x10u, G[2]); G[4] = G[16]; put(rt, G[17] + 0xCu, G[2]); put(rt, G[17] + 8u, 0u); put(rt, G[17] + 0x14u, 0u); call_here(rt, ctx, 0x089C946Cu); G[4] = G[16] + 0x48u; G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08C01C34u); G[4] = G[16] + 0x40u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x3Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x38u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x30u; call_here(rt, ctx, 0x08C00980u); G[5] = word(rt, G[17] + 8u); G[4] = G[17]; call_here(rt, ctx, 0x08C012FCu); G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[16]; G[5] = 0x80u; G[6] = 4u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A5BC54u); }
void func_08A13F1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD0418u; G[5] = 0u; G[16] = G[4]; G[17] = G[16] + 0x10u; put(rt, G[4], G[2]); G[2] = 0x08D00000u; G[4] = word(rt, 0x08CFFAACu); call_here(rt, ctx, 0x08ACF184u); G[2] = 1u; store8(G[16] + 0x41u, G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08A1371Cu); G[4] = G[17]; call_here(rt, ctx, 0x08B28C74u); G[4] = word(rt, G[16] + 0x3Cu); call_here(rt, ctx, 0x08B1B99Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A12AE0u); G[4] = G[16] + 0x240u; call_here(rt, ctx, 0x08ACEF04u); G[4] = G[16] + 0x200u; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16] + 0x178u; call_here(rt, ctx, 0x08A19DD4u); G[4] = G[16] + 0x140u; call_here(rt, ctx, 0x08A19DD4u); G[4] = G[16] + 0xA0u; call_here(rt, ctx, 0x08B241A0u); G[4] = G[16] + 0x5Cu; call_here(rt, ctx, 0x08C15D30u); G[4] = G[17]; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x089C16C8u); }
void func_08A142C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 0xACu; G[17] = G[4]; G[4] = G[18]; G[19] = G[5]; G[16] = G[17] + 0x108u; call_here(rt, ctx, 0x08B34888u); G[4] = word(rt, G[17] + 0x108u); G[3] = 1u; if (G[4] != 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B34B2Cu); G[4] = word(rt, G[17] + 0x108u); G[3] = 1u; } G[5] = word(rt, G[16]); G[2] = G[3]; put(rt, G[16], G[2]); G[2] = 1u; G[4] = word(rt, G[17] + 0x108u); G[5] = word(rt, G[19]); G[6] = 0x1Fu; G[4] = G[17] + 0x18Du; call_here(rt, ctx, 0x08B7C830u); G[4] = G[18]; call_here(rt, ctx, 0x08B34B24u); G[4] = G[17] + 0xD8u; call_here(rt, ctx, 0x08B28C74u); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B28C44u); }
// For a1 >= 2 (signed): calls the virtual at +0x3C of the object at word(a2) with the constant 0x08CAB9D8 checked as the failure
// message, then does the same for the object at word(a2 + 4), and tail-jumps to 0x08AB9894 with a0 = (first result + (second
// result << 10)). For a1 < 2 nothing happens.
void func_08A29780(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[5] = static_cast<std::int32_t>(G[5]) < 2 ? 1u : 0u; G[17] = G[6]; if (G[5] == 0u) { G[16] = word(rt, G[6]); G[4] = 0x08CAB9D8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[17] + 4u); G[4] = 0x08CAB9D8u; G[18] = G[2]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] <<= 10; G[4] = G[18] + G[2]; tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; if (tail) jump(ctx, 0x08AB9894u); }
void func_08A2D434(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = G[5]; G[19] = G[4]; call_here(rt, ctx, 0x08B0979Cu); G[4] = frame.at(0u); G[5] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08A2D338u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CAC2A8u; G[17] = frame.at(4u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A2D1B8u); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08B0A034u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[19]; if (G[19] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Creates the object pair at a0: a node whose vtable is 0x08CD4658 and whose +0x14 is 0x08A80F14 (both from the constants),
// stores the second node's handle at sp+4, runs 0x08A76AB4 with a0 = the owner, and releases the temporary at sp+0. v0 = a0 back.
// Two 0x18-byte blocks from 0x08A5BC20. The first (object) is set up by 0x08A86BDC with frame slot 0, gets 0x08CD4658 at +0 and
// 0x08A80F14 at +0x14. The second is linked to it by 0x08A86FA8; 0x08A76AB4 stores the second at frame slot 4 for self; 0x08A69B3C
// and 0x08A69D68 take frame slot 0. v0 = self.
void func_08A812D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = G[4];
        G[5] = 0x08CB15ECu;
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A69B3Cu);
        G[4] = 0x18u;
        G[5] = 4u;
        call_here(rt, ctx, 0x08A5BC20u);
        G[4] = G[2];
        G[5] = frame.at(0u);
        const u32 object = G[2];
        call_here(rt, ctx, 0x08A86BDCu);
        put(rt, object, 0x08CD4658u);
        G[2] = 0x08A80F14u;
        G[4] = 0x18u;
        G[5] = 4u;
        put(rt, object + 0x14u, G[2]);
        call_here(rt, ctx, 0x08A5BC20u);
        G[4] = G[2];
        G[5] = object;
        const u32 fresh = G[2];
        call_here(rt, ctx, 0x08A86FA8u);
        G[5] = frame.at(4u);
        G[4] = self;
        put(rt, frame.at(4u), fresh);
        call_here(rt, ctx, 0x08A76AB4u);
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A69D68u);
        G[2] = self;
    }
}
// Shifts the 64-bit pair at a0 + 0x18 (low) and + 0x1C (high) by the count the virtual at +0x4C of the object at word(a3)
// returns (the object is checked against 0x08CB168C): a count with bit 5 set moves the low word into the high one. Then
// 0x08A83160 gets the frame slot, the flag, and the two words; 0x08A5BAD8 runs when a1 is not the frame slot, and 0x08A5B9EC
// releases the temporary. v0 is what the last call left.
void func_08A84048(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 self = G[4];
        const u32 a1 = G[5];
        const u32 target = word(rt, G[7]);
        const u32 lo_in = word(rt, self + 0x18u);
        const u32 hi_in = word(rt, self + 0x1Cu);
        check_reference(rt, ctx, target, 0x08CB168Cu);
        G[3] = word(rt, target);
        G[2] = word(rt, G[3] + 0x4Cu);
        G[4] = target;
        call_here(rt, ctx, G[2]);
        const u32 count = G[2];
        const u32 flag = count & 0x20u;
        const u32 shift = count & 31u;
        const u32 low_shifted = lo_in << shift;
        const u32 high_shifted = (hi_in << shift) | ((lo_in >> 1) >> (~count & 31u));
        G[4] = frame.at(0u);
        G[5] = flag;
        G[6] = flag != 0u ? 0u : low_shifted;
        G[7] = flag != 0u ? low_shifted : high_shifted;
        call_here(rt, ctx, 0x08A83160u);
        G[4] = a1;
        if (a1 != frame.at(0u)) {
            G[5] = word(rt, frame.at(0u));
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Stores the sentinel table 0x08D74FD0 + 0xC at self's +0. When the word at a1 + 0x1C is set, 0x08C00AD4 fills a new object
// (out-slot frame + 4; the object's a2 = that word, a1 = the word at a1 + 0x14), then 0x08B35F60 and 0x08B8A4C0 work on
// self and it; the node at the slot - 0xC is released by 0x08B60804 (and 0x08B8542C when v0 <= 0) unless it is the sentinel
// 0x08D74FD0. v0 = self.
void func_08A95718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = G[4];
        const u32 a1 = G[5];
        const u32 table = 0x08D74FD0u;
        put(rt, self, table + 0xCu);
        const u32 extra = word(rt, a1 + 0x1Cu);
        if (extra != 0u) {
            G[5] = word(rt, a1 + 0x14u);
            G[6] = extra;
            G[7] = frame.at(1u);
            G[4] = frame.at(4u);
            call_here(rt, ctx, 0x08C00AD4u);
            const u32 obj = word(rt, frame.at(4u));
            G[4] = obj;
            call_here(rt, ctx, 0x08B35F60u);
            G[6] = G[2];
            G[5] = obj;
            G[4] = self;
            call_here(rt, ctx, 0x08B8A4C0u);
            const u32 slot = word(rt, frame.at(4u));
            G[5] = 0xFFFFFFFFu;
            G[4] = slot - 4u;
            if (slot - 0xCu != table) {
                call_here(rt, ctx, 0x08B60804u);
                G[4] = slot - 0xCu;
                G[5] = frame.at(0u);
                if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
            }
        }
        G[2] = self;
    }
}
void func_08A9AF28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; G[5] += 1u; { GuestFrame frame(ctx, 0x20u); G[2] = G[5] < 2u ? 1u : 0u; G[18] = G[4]; G[16] = 1u; if (G[2] == 0u) { G[16] <<= 1; for (;;) { G[2] = G[16] < G[5] ? 1u : 0u; if (G[2] == 0u) break; G[16] <<= 1; } } G[4] = frame.at(0u); G[17] = G[18] + 0x14u; call_here(rt, ctx, 0x08A76AA0u); G[4] = word(rt, G[18] + 0x14u); G[7] = word(rt, G[17] + 4u); G[2] = G[7] - G[4]; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 2); G[3] = G[16] < G[2] ? 1u : 0u; G[5] = G[7]; if (G[3] != 0u) { G[5] = G[16] << 2; G[5] = G[4] + G[5]; G[6] = G[7]; G[4] = G[17]; call_here(rt, ctx, 0x08B85798u); } else { G[6] = G[16] - G[2]; G[4] = G[17]; G[7] = frame.at(0u); call_here(rt, ctx, 0x08B85F30u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Copies a byte run into a buffer: the destination is the buffer of the object at word(a0 + 0x14) and the source is the byte
// run that the pointer at a2 points to, `count` bytes (`count` from 0x08A951B8 when a4 is smaller than the room a3 has
// left); the copy runs backwards when a1 != 0. Then the pointer at a2 advances by `count`. v0 = a0 at the end.
void func_08AA6CBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = G[4];
        const bool reverse = (G[5] & 0xFFu) != 0u;
        const u32 out = G[6];
        const u32 room = G[7] - word(rt, out);
        G[7] = room;
        const u32 count = G[8] < room ? G[8] : room;
        G[5] = count;
        call_here(rt, ctx, 0x08A951B8u);
        if (count != 0u) {
            for (u32 i = 0u; i != count; ++i) {
                const u32 source = word(rt, out) + i;
                const u32 offset = reverse ? count - 1u - i : i;
                const u32 dest = word(rt, word(rt, self) + 0x14u) + offset;
                store8(dest, load8(source));
            }
        }
        put(rt, out, word(rt, out) + count);
        G[2] = self;
    }
}
// Builds a 40-byte node from the literal 0x08C902BC (text at sp+4), links it to a0 through the temporary at sp+8, then releases the
// temporary at sp+4 unless it is the empty sentinel 0x08D74FD0 (length check 0x08B60804; release 0x08B8542C when it is not positive).
// Calls 0x08B85EB8 (a1 = 0x08C902BC, a2 = frame + 1), allocates a 0x28-byte block (0x08A5BC20), calls 0x08AB481C on it with the
// slot at frame + 4, stores the block at frame + 8 and calls 0x08A76AB4 on self. Then the node at word(frame + 4) - 0xC is
// released by 0x08B60804 (and 0x08B8542C when v0 <= 0) unless it is the sentinel 0x08D74FD0. v0 = 0x08D74FD0 unless that ran.
void func_08AB4864(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = G[4];
        const u32 name_slot = frame.at(4u);
        G[4] = name_slot;
        G[5] = 0x08C902BCu;
        G[6] = frame.at(1u);
        call_here(rt, ctx, 0x08B85EB8u);
        G[4] = 0x28u;
        G[5] = 4u;
        call_here(rt, ctx, 0x08A5BC20u);
        const u32 fresh = G[2];
        G[4] = fresh;
        G[5] = name_slot;
        call_here(rt, ctx, 0x08AB481Cu);
        G[4] = self;
        G[5] = frame.at(8u);
        put(rt, frame.at(8u), fresh);
        call_here(rt, ctx, 0x08A76AB4u);
        const u32 table = 0x08D74FD0u;
        G[2] = table;
        const u32 slot = word(rt, name_slot);
        G[4] = slot - 4u;
        G[5] = 0xFFFFFFFFu;
        if (slot - 0xCu != table) {
            call_here(rt, ctx, 0x08B60804u);
            G[4] = slot - 0xCu;
            G[5] = frame.at(0u);
            if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
        }
    }
}
void func_08AC4B78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = float_at(rt, G[4] + 0x25A8u); ctx.fpr[1] = 0.0f; G[1] = 0x3F800000u; ctx.fpr[2] = std::bit_cast<float>(G[1]); const bool up = ctx.fpr[1] < ctx.fpr[0]; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[12]); if (up) { ctx.fpr[3] = float_at(rt, G[4] + 0x25A0u); ctx.fpr[3] = ctx.fpr[3] + ctx.fpr[0]; const bool top = ctx.fpr[2] <= ctx.fpr[3]; put_float(rt, G[4] + 0x25A0u, ctx.fpr[3]); if (top) { ctx.fpr[3] = ctx.fpr[2]; put_float(rt, G[4] + 0x25A8u, ctx.fpr[1]); put_float(rt, G[4] + 0x25A0u, ctx.fpr[2]); } } else { ctx.fpr[0] = float_at(rt, G[4] + 0x25ACu); const bool down = ctx.fpr[1] < ctx.fpr[0]; ctx.fpr[12] = psp_mul(ctx.fpr[0], ctx.fpr[12]); if (down) { ctx.fpr[3] = float_at(rt, G[4] + 0x25A0u); ctx.fpr[3] = ctx.fpr[3] - ctx.fpr[12]; const bool bot = ctx.fpr[3] <= ctx.fpr[1]; put_float(rt, G[4] + 0x25A0u, ctx.fpr[3]); if (bot) { ctx.fpr[3] = ctx.fpr[1]; put_float(rt, G[4] + 0x25ACu, ctx.fpr[1]); put_float(rt, G[4] + 0x25A0u, ctx.fpr[1]); store8(G[4] + 0x25B2u, 0u); } } else ctx.fpr[3] = float_at(rt, G[4] + 0x25A0u); } ctx.fpr[0] = float_at(rt, G[4] + 0x2598u); ctx.fpr[1] = float_at(rt, G[4] + 0x259Cu); ctx.fpr[2] = float_at(rt, G[4] + 0x25A4u); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[3]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[2]); }
void func_08AC4ED4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4] + 8u; G[16] = G[4]; G[4] = G[17]; put_float(rt, frame.at(0x10u), ctx.fpr[20]); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x08B344E0u); ctx.fpr[1] = 0.0f; ctx.fpr[0] = float_at(rt, G[16] + 0x25A0u); bool reset = ctx.fpr[0] <= ctx.fpr[1]; if (!reset) { G[2] = load8(G[16] + 0x25B1u); G[1] = 0x3C800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); const bool big = ctx.fpr[0] < ctx.fpr[20]; G[1] = 0x42800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); if (G[2] != 0u) reset = true; else { put_float(rt, G[16] + 0x25A8u, ctx.fpr[1]); if (big) { G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[20]; } put_float(rt, G[16] + 0x25ACu, ctx.fpr[0]); } } if (reset) { store8(G[16] + 0x25B1u, 0u); put(rt, G[16] + 0x25A0u, 0u); store8(G[16] + 0x25B2u, 0u); put(rt, G[16] + 0x25A8u, 0u); put(rt, G[16] + 0x25ACu, 0u); } G[4] = G[17]; ctx.fpr[20] = float_at(rt, frame.at(0x10u)); } G[16] = s0; G[17] = s1; jump(ctx, 0x08B3457Cu); }
// Resets the state block at a0: initialises the sub-objects at +8, +0x30 and +0x460, clears the flags, timers and counters, sets
// the float pair at +0x259C / +0x25A4 to 1.0f, builds the table at +0x5C (0x400 entries) and clears the pointer pair at +0 / +4.
void func_08AC6658(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[4] = self + 8u;
    call_here(rt, ctx, 0x08B28DCCu);
    ctx.gpr[4] = self + 0x30u;
    call_here(rt, ctx, 0x08B28D34u);
    ctx.gpr[4] = self + 0x460u;
    call_here(rt, ctx, 0x08AC646Cu);
    ctx.fpr[0] = 1.0f;
    store8(self + 0x25B1u, 0u);
    ctx.gpr[4] = self + 0x25C0u;
    ctx.gpr[5] = self + 0x6A00u;
    store8(self + 0x25B2u, 0u);
    ctx.gpr[6] = 2u;
    put_float(rt, self + 0x25A4u, ctx.fpr[0]);
    store8(self + 0x25B3u, 0u);
    put_float(rt, self + 0x259Cu, ctx.fpr[0]);
    put(rt, self + 0x2598u, 0u);
    put(rt, self + 0x25A0u, 0u);
    put(rt, self + 0x25A8u, 0u);
    put(rt, self + 0x25ACu, 0u);
    store8(self + 0x25B0u, 0u);
    store8(self + 0x25B4u, 0u);
    put(rt, self + 0x25B8u, 0u);
    put(rt, self + 0x25BCu, 0u);
    call_here(rt, ctx, 0x08C3CC64u);
    put(rt, self + 0x25E0u, 0xFFFFFFFFu);
    ctx.gpr[4] = self + 0x5Cu;
    ctx.gpr[5] = 0u;
    store8(self + 0x25DCu, 0u);
    ctx.gpr[6] = 0x400u;
    put(rt, self + 0x25E4u, 0u);
    call_here(rt, ctx, 0x08B36018u);
    put(rt, self + 4u, 0u);
    put(rt, self, 0u);
}
void func_08AD83B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x830u); G[16] = G[5]; G[5] = 0x2Fu; G[20] = G[4]; G[4] = G[16]; put(rt, frame.at(0x828u), G[10]); put(rt, frame.at(0x82Cu), G[11]); G[19] = G[7]; G[18] = G[6]; G[17] = frame.at(0x400u); put(rt, frame.at(0x820u), G[8]); put(rt, frame.at(0x824u), G[9]); call_here(rt, ctx, 0x08B7C9E4u); G[3] = G[2] + 1u; if (G[2] != 0u) G[16] = G[3]; G[7] = G[16]; G[8] = G[18]; G[9] = G[19]; G[6] = G[20]; G[4] = frame.at(0u); G[5] = 0x08C9084Cu; call_here(rt, ctx, 0x08B37640u); G[6] = frame.at(0x820u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B373ECu); G[4] = G[17]; call_here(rt, ctx, 0x08AD8464u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08AD9958(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08D40000u; G[5] = 0x08D405D0u; G[4] <<= 4; G[3] = word(rt, G[5] + 0x18u); G[16] = G[3] + G[4]; G[2] = word(rt, G[16] + 4u); G[17] = G[5]; if (static_cast<std::int32_t>(G[2]) > 0) { G[2] = word(rt, G[16] + 0xCu); do { G[3] = word(rt, G[16]); G[2] <<= 4; G[3] += G[2]; G[7] = word(rt, G[3] + 0xCu); G[4] = word(rt, G[3]); G[5] = word(rt, G[3] + 4u); G[6] = word(rt, G[3] + 8u); call_here(rt, ctx, 0x08AD98F0u); call_here(rt, ctx, 0x08AEB808u); G[2] = word(rt, G[16] + 0xCu); G[3] = word(rt, G[17] + 0x1Cu); G[2] += 1u; if (G[3] == 0u) { rt.unsupported(0x08AD99C8u, 0x000001CDu, "special? not lowered yet"); return; } if (G[2] == 0x80000000u && G[3] == 0xFFFFFFFFu) { ctx.lo = 0x80000000u; ctx.hi = 0u; } else { ctx.lo = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) / static_cast<std::int32_t>(G[3])); ctx.hi = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) % static_cast<std::int32_t>(G[3])); } G[2] = word(rt, G[16] + 4u); G[2] -= 1u; put(rt, G[16] + 4u, G[2]); G[4] = ctx.hi; put(rt, G[16] + 0xCu, G[4]); call_here(rt, ctx, 0x08AEB82Cu); G[2] = word(rt, G[16] + 4u); if (static_cast<std::int32_t>(G[2]) <= 0) break; G[2] = word(rt, G[16] + 0xCu); } while (true); } } G[16] = s0; G[17] = s1; }
// obj = 0x08ADB278(a0, a1 = a3, a2). When obj and word(obj + 0x3C) are non-zero, walks 8-byte entries from word(obj + 0x3C):
// entry k counts when bit (word(entry + 8) >> 28) of a2 is set (arithmetic shift); each counted entry, when a1 is set, writes
// word(obj + 0x14) + word(entry + 0xC) to the output words from a1 onwards. The walk stops after word(obj + 0x40) entries.
// v0 = the count of set bits, 0 when there was no object or no list.
void func_08ADC8DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 a1 = G[5];
        const u32 a2 = G[6];
        G[5] = G[7];
        call_here(rt, ctx, 0x08ADB278u);
        const u32 obj = G[2];
        G[7] = obj;
        u32 hits = 0u;
        bool zero = true;
        if (obj != 0u) {
            const u32 entry_list = word(rt, obj + 0x3Cu);
            if (entry_list != 0u) {
                zero = false;
                u32 bound = word(rt, obj + 0x40u);
                if (static_cast<s32>(bound) > 0) {
                    u32 entry = entry_list;
                    u32 out_ptr = a1;
                    u32 k = 0u;
                    for (;;) {
                        const u32 shift = word(rt, entry + 8u) >> 28;
                        const bool bit = ((static_cast<s32>(a2) >> (shift & 31u)) & 1u) != 0u;
                        k += 1u;
                        if (bit) {
                            hits += 1u;
                            if (a1 != 0u) {
                                put(rt, out_ptr, word(rt, obj + 0x14u) + word(rt, entry + 0xCu));
                                bound = word(rt, obj + 0x40u);
                            }
                            out_ptr += 4u;
                        }
                        entry += 8u;
                        if (!(static_cast<s32>(k) < static_cast<s32>(bound))) break;
                    }
                }
            }
        }
        G[2] = zero ? 0u : hits;
    }
}
void func_08B0603C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[5] = G[6] + 0x38u; G[17] = G[4]; G[16] = G[6]; put_float(rt, frame.at(0x18u), ctx.fpr[22]); ctx.fpr[22] = ctx.fpr[12]; put_float(rt, frame.at(0x14u), ctx.fpr[21]); ctx.fpr[21] = ctx.fpr[13]; put_float(rt, frame.at(0x10u), ctx.fpr[20]); call_here(rt, ctx, 0x08BBBEC4u); G[4] = G[17] + 0xCu; G[5] = G[16] + 0x50u; ctx.fpr[20] = ctx.fpr[0]; call_here(rt, ctx, 0x08BBBEC4u); ctx.fpr[1] = float_at(rt, G[18] + 0x30u); const bool lt = ctx.fpr[1] < ctx.fpr[21]; ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[0]; if (!lt) ctx.fpr[1] = ctx.fpr[21]; ctx.fpr[1] = -ctx.fpr[1]; ctx.fpr[0] = float_at(rt, G[18] + 0x2Cu); ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[22]); ctx.fpr[0] = psp_mul(ctx.fpr[20], ctx.fpr[0]); if (!(ctx.fpr[0] < ctx.fpr[1])) ctx.fpr[0] = ctx.fpr[1]; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[20]; ctx.fpr[22] = float_at(rt, frame.at(0x18u)); ctx.fpr[21] = float_at(rt, frame.at(0x14u)); ctx.fpr[20] = float_at(rt, frame.at(0x10u)); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Two tail calls at the end of a chain: reads the word at a0 + 0xA0 and at a1 + 0xA0, calls the virtual at +0xA0 of the object at a0
// (with a1 = the word at a1 + 0xA0) and of its own object (the second result), 0x08B17A98 on both results, the virtual at +0xB4
// of a0 with those results, stores the answer at a1 + 0xA8, calls 0x08B17AA8 on the first result, and tail-jumps to 0x08B17AA8
// with a0 = the second result.
void func_08B16BB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = G[4];
        const u32 other = G[5];
        const u32 other_slot = word(rt, other + 0xA0u);
        G[2] = word(rt, word(rt, self) + 0xA0u);
        call_here(rt, ctx, G[2]);
        const u32 left = G[2];
        G[5] = other_slot;
        G[2] = word(rt, word(rt, self) + 0xA0u);
        G[4] = self;
        call_here(rt, ctx, G[2]);
        const u32 right = G[2];
        G[4] = left;
        call_here(rt, ctx, 0x08B17A98u);
        const u32 res_a = G[2];
        G[4] = right;
        call_here(rt, ctx, 0x08B17A98u);
        const u32 res_b = G[2];
        const u32 method = word(rt, word(rt, self) + 0xB4u);
        G[4] = self;
        G[5] = res_a;
        G[6] = res_b;
        call_here(rt, ctx, method);
        put(rt, other + 0xA8u, G[2]);
        G[4] = left;
        call_here(rt, ctx, 0x08B17AA8u);
        G[4] = right;
    }
    jump(ctx, 0x08B17AA8u);
}
// Takes the byte a1 (and the object a0). With a0 null the result is that byte. Otherwise 08B7DF7C (a0, 0, 10) answers first:
// nonzero gives 1. Else 08B7B8C4 (a0, string, 10) is asked for each of four strings at 0x08CB5374..0x08CB5388 and the result is 1
// at the first zero answer, 0 when none is zero.
void func_08B1E390(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 byte = ctx.gpr[5] & 0xFFu;
    const u32 self = ctx.gpr[4];
    ctx.gpr[6] = 0xAu;
    ctx.gpr[5] = 0u;
    u32 result = byte;
    if (self != 0u) {
        call_here(rt, ctx, 0x08B7DF7Cu);
        result = 1u;
        if (ctx.gpr[2] == 0u) {
            static constexpr u32 strings[4] = {0x08CB5374u, 0x08CB537Cu, 0x08CB5380u, 0x08CB5388u};
            bool hit = false;
            for (const u32 string : strings) {
                ctx.gpr[5] = string;
                ctx.gpr[4] = self;
                call_here(rt, ctx, 0x08B7B8C4u);
                if (ctx.gpr[2] == 0u) { hit = true; break; }
            }
            result = hit ? 1u : 0u;
        }
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}
// Raises the byte at a0 + 4 to a2 + a4 when it is lower (signed), then for i = 0 .. a2 - 1 calls 0x08B21410 (a1, a3 + i) and
// 0x08B21758 (a0, a4 + i, the first call's result). v0 is the compare when no call runs, v1 = a2 + a4 unless a call changed it.
void func_08B217AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 base = ctx.gpr[7];
    const u32 offset = ctx.gpr[8];
    const u32 end = count + offset;
    ctx.gpr[3] = end;
    ctx.gpr[2] = static_cast<s32>(load8(object + 4u)) < static_cast<s32>(end) ? 1u : 0u;
    if (ctx.gpr[2] != 0u) store8(object + 4u, static_cast<std::uint8_t>(end));
    if (static_cast<s32>(count) > 0) {
        for (u32 i = 0u; i != count; ++i) {
            ctx.gpr[4] = source;
            ctx.gpr[5] = base + i;
            call_here(rt, ctx, 0x08B21410u);
            ctx.gpr[4] = object;
            ctx.gpr[5] = offset + i;
            ctx.gpr[6] = ctx.gpr[2];
            call_here(rt, ctx, 0x08B21758u);
            ctx.gpr[5] = base + (i + 1u);
        }
    }
}
// Sets the vtable 0x08CD9538 of the object a0, calls 08B28DCC on the object at +4 (a1 as it came in), stores a1 at +0x2C and a2 at +0x30,
// calls 08C4FB18 on +0x34 and 08C4FB30 on +0x40 (both with a1 = the object, a2 = a2 as it came in), then sets the vtable 0x08D68B7C at
// +0x5C and +0x60, clears +0x64, +0x68 and +0x6C. When the word at +0x30 is not 0 it tail-calls 0x08B221B4 with a0 = that word, a1 = the object.
void func_08B222B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        const u32 first = ctx.gpr[5];
        const u32 second = ctx.gpr[6];
        put(rt, self, 0x08CD9538u);
        ctx.gpr[4] = self + 4u;
        call_here(rt, ctx, 0x08B28DCCu);
        ctx.gpr[5] = self;
        ctx.gpr[4] = self + 0x34u;
        put(rt, self + 0x2Cu, first);
        put(rt, self + 0x30u, second);
        call_here(rt, ctx, 0x08C4FB18u);
        ctx.gpr[4] = self + 0x40u;
        call_here(rt, ctx, 0x08C4FB30u);
        const u32 object = word(rt, self + 0x30u);
        ctx.gpr[2] = 0x08D68B7Cu;
        put(rt, self + 0x60u, ctx.gpr[2]);
        put(rt, self + 0x5Cu, ctx.gpr[2]);
        put(rt, self + 0x64u, 0u);
        put(rt, self + 0x68u, 0u);
        put(rt, self + 0x6Cu, 0u);
        ctx.gpr[3] = object;
        ctx.gpr[4] = object;
        ctx.gpr[5] = self;
        tail = object != 0u;
    }
    if (tail) jump(ctx, 0x08B221B4u);
}
// Looks up an index with 08B33898 (a0 = the object) and, when it is not negative, takes the entry out of the word table at 0x08D6921C:
// the count at 0x08D6925C drops by one, the entries after the index move down one place and the lookup's index is kept. Calls 08B34D40
// and 08B34D80 (a0 = 0x08D69214) before and after. Returns 1 when the index was not negative, else 0.
void func_08B33950(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    ctx.gpr[4] = 0x08D69214u;
    call_here(rt, ctx, 0x08B34D40u);
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08B33898u);
    const u32 index = ctx.gpr[2];
    if (static_cast<s32>(index) >= 0) {
        const u32 newcount = word(rt, 0x08D6925Cu) - 1u;
        put(rt, 0x08D6925Cu, newcount);
        ctx.gpr[5] = newcount;
        if (static_cast<s32>(index) < static_cast<s32>(newcount)) {
            const u32 moved = newcount - index;
            ctx.gpr[6] = moved;
            ctx.gpr[7] = (index << 2u) - ((index + 1u) << 2u);
            u32 source = ((index + 1u) << 2u) + 0x08D6921Cu;
            for (u32 i = 0; i != moved; ++i) {
                put(rt, source + ctx.gpr[7], word(rt, source));
                source += 4u;
            }
            ctx.gpr[5] = moved;
        }
    }
    ctx.gpr[4] = 0x08D69214u;
    call_here(rt, ctx, 0x08B34D80u);
    ctx.gpr[2] = static_cast<s32>(index) >= 0 ? 1u : 0u;
}
// Finds a node of a table: the first nonzero byte at +0x20 .. +0x20 + count - 1 (index i) selects the list head word(self + 4 * i).
// Walks that list (entries hold the object at +0, the next entry at +8) for an object whose words at +0x38 and +0x3C are a2 and a3.
// Returns the object (v0 = v1), or 0 when there is no such byte, no head or no match.
void func_08B3F098(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 count = word(rt, self + 0x24u);
    const u32 wanted_first = ctx.gpr[6];
    const u32 wanted_second = ctx.gpr[7];
    u32 result = 0u;
    if (count != 0u) {
        u32 index = 0u;
        bool found = load8(self + 0x20u) != 0u;
        if (!found) {
            u32 probe = 0u;
            for (;;) {
                probe += 1u;
                if (count == probe) break;
                if (load8(self + 0x20u + probe) != 0u) { found = true; index = probe; break; }
            }
        }
        if (found && static_cast<s32>(index) >= 0) {
            u32 entry = word(rt, self + index * 4u);
            if (entry != 0u) {
                u32 object = word(rt, entry);
                for (;;) {
                    if (word(rt, object + 0x38u) == wanted_first && word(rt, object + 0x3Cu) == wanted_second) {
                        result = object;
                        break;
                    }
                    entry = word(rt, entry + 8u);
                    if (entry == 0u) break;
                    object = word(rt, entry);
                }
            }
        }
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}
// With a1 (sign-extended) below 0x20 and a2 (sign-extended) not negative: the byte at frame + 0 is the inverse of the flag the virtual at
// +0xA0 of the object at a0's first word gives (called with a0 = self), then 0x08B42A90 gets a0 = self, a1 = 0x4E2B, a2 = frame, a3 = 0xC,
// t0 = t1 = 1, t2 = t3 = 0, word 0xFFFFFFFF at frame + 4, halfwords a1 and a2 at frame + 8 and + 0xA. Otherwise v0 = 0 and v1 is kept.
void func_08B43370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 small = sext(ctx.gpr[5] & 0xFFFFu, 16);
    const u32 length = sext(ctx.gpr[6] & 0xFFFFu, 16);
    if (static_cast<s32>(small) < 0x20 && static_cast<s32>(length) >= 0) {
        const u32 object = word(rt, self);
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        put(rt, frame.at(8u), 0u);
        ctx.gpr[3] = object;
        const u32 target = word(rt, object + 0xA0u);
        ctx.gpr[2] = target;
        call_here(rt, ctx, target);
        store8(frame.at(0u), static_cast<std::uint8_t>(ctx.gpr[2] ^ 1u));
        ctx.gpr[4] = self;
        ctx.gpr[5] = 0x4E2Bu;
        ctx.gpr[6] = frame.at(0u);
        ctx.gpr[7] = 0xCu;
        ctx.gpr[8] = 1u;
        ctx.gpr[9] = 1u;
        ctx.gpr[10] = 0u;
        ctx.gpr[11] = 0u;
        ctx.gpr[2] = 0xFFFFFFFFu;
        put(rt, frame.at(4u), ctx.gpr[2]);
        store16(frame.at(8u), static_cast<std::uint16_t>(small));
        store16(frame.at(0xAu), static_cast<std::uint16_t>(length));
        call_here(rt, ctx, 0x08B42A90u);
    } else {
        ctx.gpr[2] = 0u;
    }
}
// With a1 (the key) nonzero: a lookup in the 16-byte entries at a0. The byte at a0 + 0x202 is the first entry's index (0xFF: none); each
// entry has its key word at +8 and the next index at +3. The first entry whose key equals a1 (or none) decides: when found, 0x08B59BC0
// (a0, a0 + 0x202, index) and 0x08B59D6C (a0, index) run and v0 = 1; otherwise v0 = 0. With a1 == 0, v0 = 1 and nothing runs.
void func_08B59F6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; G[17] = G[4]; if (G[5] != 0u) { G[16] = load8(G[4] + 0x202u); G[2] = 0xFFu; G[4] = G[16] << 4; bool found = false; if (G[16] != G[2]) { G[2] = G[4] + G[17]; G[3] = word(rt, G[2] + 8u); found = G[5] == G[3]; while (!found) { G[16] = load8(G[2] + 3u); G[2] = 0xFFu; G[4] = G[16] << 4; G[3] = G[4] + G[17]; if (G[16] == G[2]) break; G[2] = word(rt, G[3] + 8u); if (G[5] == G[2]) { found = true; break; } G[2] = G[4] + G[17]; } } if (found) { G[6] = G[16]; G[4] = G[17]; G[5] = G[17] + 0x202u; call_here(rt, ctx, 0x08B59BC0u); G[4] = G[17]; G[5] = G[16]; call_here(rt, ctx, 0x08B59D6Cu); G[2] = 1u; } else G[2] = 0u; } } G[16] = s0; G[17] = s1; }
// Builds a record of 0x18 bytes on the frame: 0x08A69B3C fills the frame's record, 0x08A5BC20 (0x18, 4) allocates the object and
// 0x08A98220 (object, record) links it; the object's vtable becomes 0x08CBEB68 and its +0x14 takes a3. 0x08A69D68 (record), 0x08A5D414
// (frame + 4, object) and 0x08A7C5C8 (a0, frame + 4) run, then 0x08A5B9EC releases frame + 4.
// Creates a new object from a3 (frame slots 0, 4 and 8 hold its address and the names, `0x08CBEB68` is its vtable) and wires it
// through 0x08A98220, 0x08A69D68, 0x08A5D414, 0x08A7C5C8 and 0x08A5B9EC; the value at +0x14 is the caller's a3. v0 is what the
// last call left.
void func_08B8D470(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 self = G[4];
        const u32 value = G[7];
        const u32 slot8 = frame.at(8u);
        G[4] = slot8;
        call_here(rt, ctx, 0x08A69B3Cu);
        G[4] = 0x18u;
        G[5] = 4u;
        call_here(rt, ctx, 0x08A5BC20u);
        const u32 fresh = G[2];
        G[4] = fresh;
        G[5] = slot8;
        call_here(rt, ctx, 0x08A98220u);
        put(rt, fresh, 0x08CBEB68u);
        G[4] = slot8;
        put(rt, fresh + 0x14u, value);
        call_here(rt, ctx, 0x08A69D68u);
        G[4] = frame.at(4u);
        G[5] = frame.at(0u);
        put(rt, frame.at(0u), fresh);
        call_here(rt, ctx, 0x08A5D414u);
        G[4] = self;
        G[5] = frame.at(4u);
        call_here(rt, ctx, 0x08A7C5C8u);
        G[4] = frame.at(4u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Builds a record of 0x18 bytes on the frame: 0x08A69B3C fills the frame's record, 0x08A5BC20 (0x18, 4) allocates the object and
// 0x08A98220 (object, record) links it; the object's vtable becomes 0x08CCE118 and its +0x14 takes t0. 0x08A69D68 (record), 0x08A5D414
// (frame + 4, object) and 0x08A7C5C8 (a0, frame + 4) run, then 0x08A5B9EC releases frame + 4.
// The same as the function above with a4 (not a3) as the value stored at +0x14 and the vtable 0x08CCE118.
void func_08BEEB08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 self = G[4];
        const u32 value = G[8];
        const u32 slot8 = frame.at(8u);
        G[4] = slot8;
        call_here(rt, ctx, 0x08A69B3Cu);
        G[4] = 0x18u;
        G[5] = 4u;
        call_here(rt, ctx, 0x08A5BC20u);
        const u32 fresh = G[2];
        G[4] = fresh;
        G[5] = slot8;
        call_here(rt, ctx, 0x08A98220u);
        put(rt, fresh, 0x08CCE118u);
        G[4] = slot8;
        put(rt, fresh + 0x14u, value);
        call_here(rt, ctx, 0x08A69D68u);
        G[4] = frame.at(4u);
        G[5] = frame.at(0u);
        put(rt, frame.at(0u), fresh);
        call_here(rt, ctx, 0x08A5D414u);
        G[4] = self;
        G[5] = frame.at(4u);
        call_here(rt, ctx, 0x08A7C5C8u);
        G[4] = frame.at(4u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// The node at head - 0xC (head = the word at a0) is checked against a1: when its word at +4 is a1 and its word at +8 is positive,
// nothing happens (v0 = that word). Otherwise a3 = max(a1, word(node)) (unsigned), 0x08B94288 (node, frame + 0, word(node) subtracted
// from a3, a3) gives a result that is stored at a0; first 0x08B60804 (head - 4, -1) and, when it is not positive, 0x08B93554 (node, frame + 0)
// run, unless the head's node is the static sentinel 0x08D75298.
// Releases the object at a0 when a1 differs from the word at the frame slot, with the list head 0x08D75298 as the sentinel:
// the node at word(a0) - 0xC gives the limit; 0x08B94288 runs on the node with a1 and the clamped count, then the node's
// count at +0xC is refreshed (0x08B60804 and, when v0 <= 0, 0x08B93554) unless the node is the sentinel; finally the object
// word at a0 is set to the returned count. Returns v0 as the last call left it, or the early value.
void func_08B951FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[7] = G[5]; G[17] = G[4]; G[5] = frame.at(0u); G[6] = word(rt, G[4]); G[3] = G[6] - 0xCu; G[2] = word(rt, G[3] + 4u); G[4] = G[3]; bool go = true; if (G[2] == G[7]) { G[2] = word(rt, G[3] + 8u); if (static_cast<std::int32_t>(G[2]) <= 0) go = false; } if (go) { G[6] = word(rt, G[6] - 0xCu); G[2] = G[7] < G[6] ? 1u : 0u; if (G[2] != 0u) G[7] = G[6]; G[6] = G[7] - G[6]; call_here(rt, ctx, 0x08B94288u); G[3] = word(rt, G[17]); G[18] = G[2]; G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } put(rt, G[17], G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08BBB988(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[5] <<= 2; G[16] = G[6]; G[2] = word(rt, G[4] + 4u); G[4] = word(rt, G[4] + 0x1Cu); G[17] = G[2] + G[5]; G[5] = sext(load16(G[17]), 16); call_here(rt, ctx, 0x08B03BB4u); G[3] = load16(G[2] + 0xE2u); G[4] = load16(G[17] + 2u); G[5] = G[2] + 0xB0u; G[3] &= 1u; G[4] <<= 17; if (G[3] == 0u) G[5] = 0u; G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[4]) >> 17); G[3] = G[2] + 0x50u; G[6] = G[2] + 0x20u; G[7] = G[2] + 0x38u; put(rt, G[16] + 0x14u, G[3]); store16(G[16], G[4]); put(rt, G[16] + 8u, G[6]); put(rt, G[16] + 0xCu, G[5]); put(rt, G[16] + 0x10u, G[7]); store16(G[16] + 2u, 0u); put(rt, G[16] + 4u, G[2]); G[3] = load16(G[2] + 0xE2u) & 4u; G[8] = 0u; if (G[3] != 0u) { G[2] = load16(G[17] + 2u) & 0x8000u; if (G[2] != 0u) G[8] = 1u; } G[2] = G[8]; } G[16] = s0; G[17] = s1; }
// Walks the ring of nodes from the word at a0 + 0x98 (the sentinel is a0 + 0x98 itself). For each node, a2 is the smaller of the two
// words at (word(node + 8) - 0xC) and (word(a1) - 0xC) (both stored in the frame); 0x08B36170 (word(node + 8), a1, a2) decides whether the
// walk ends there (returns the node when it answers 0 and both words are equal) or goes on to the next node. Returns the node reached.
void func_08BD5D54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x30u); G[21] = G[4] + 0x98u; G[2] = word(rt, G[4] + 0x98u); G[19] = G[2]; if (G[2] != G[21]) { G[20] = word(rt, G[5]); G[18] = G[2]; for (;;) { G[2] = word(rt, G[18] + 8u); G[5] = G[20]; G[17] = word(rt, G[2] - 0xCu); G[2] = frame.at(4u); put(rt, frame.at(0u), G[17]); G[16] = word(rt, G[20] - 0xCu); G[3] = G[16] < G[17] ? 1u : 0u; put(rt, frame.at(4u), G[16]); if (G[3] == 0u) G[2] = frame.at(0u); G[6] = word(rt, G[2]); G[4] = word(rt, G[18] + 8u); call_here(rt, ctx, 0x08B36170u); if (G[2] == 0u) { G[2] = G[19]; if (G[17] == G[16]) break; } G[19] = word(rt, G[18]); if (G[21] == G[19]) break; G[18] = G[19]; } } G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
// Partition step over 8-byte pairs: a low scan from a0 and a high scan from a1 move past the pairs that 0x08B35FD8 (pair word, pivot word(a2))
// reports below the pivot. While the scans have not crossed, the two pairs swap word by word and the low scan moves on; once they have, v0 =
// the low pointer and the loop ends. The byte a3 is stored at frame + 0 first, as in the original.
void func_08BDA6D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[19] = word(rt, G[6]); G[18] = G[4]; G[16] = G[5]; store8(frame.at(0u), G[7]); for (;;) { for (;;) { G[20] = word(rt, G[18]); G[5] = G[19]; G[4] = G[20]; call_here(rt, ctx, 0x08B35FD8u); if (static_cast<std::int32_t>(G[2]) >= 0) break; G[18] += 8u; } G[16] -= 8u; for (;;) { G[17] = word(rt, G[16]); G[4] = G[19]; G[5] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (static_cast<std::int32_t>(G[2]) >= 0) break; G[16] -= 8u; } G[2] = G[18] < G[16] ? 1u : 0u; if (G[2] == 0u) { G[2] = G[18]; break; } G[2] = word(rt, G[16] + 4u); G[4] = word(rt, G[18] + 4u); put(rt, G[18], G[17]); put(rt, G[18] + 4u, G[2]); G[18] += 8u; put(rt, G[16] + 4u, G[4]); put(rt, G[16], G[20]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_208
} // namespace gt::game

#define HOT208(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_208::name, gt::ReturnKind::kind)
HOT208(0x0882AD6Cu, func_0882AD6C, Word);
HOT208(0x088375E0u, func_088375E0, Word);
HOT208(0x08B956D8u, func_08B956D8, Word);
HOT208(0x08BC04A8u, func_08BC04A8, Word);
// HOT208(0x08BEB9E4u, func_08BEB9E4, Word);  // no comparable synthetic case yet
HOT208(0x08C0E1ACu, func_08C0E1AC, Word);
HOT208(0x08C39C2Cu, func_08C39C2C, DoubleWord);
// HOT208(0x08BF863Cu, func_08BF863C, Word);  // no comparable synthetic case yet
// HOT208(0x08BFDE18u, func_08BFDE18, Word);  // no comparable synthetic case yet
// HOT208(0x08C0632Cu, func_08C0632C, Word);  // no comparable synthetic case yet
// HOT208(0x08C07D78u, func_08C07D78, Word);  // no comparable synthetic case yet
HOT208(0x0882AEB8u, func_0882AEB8, Word);
HOT208(0x0882B090u, func_0882B090, Word);
HOT208(0x0882BBBCu, func_0882BBBC, Word);
HOT208(0x08BEEC3Cu, func_08BEEC3C, Word);
HOT208(0x08C308D4u, func_08C308D4, Word);
HOT208(0x08BC05FCu, func_08BC05FC, Word);
HOT208(0x08837738u, func_08837738, Word);
HOT208(0x08C0E30Cu, func_08C0E30C, Word);
HOT208(0x08C39E0Cu, func_08C39E0C, DoubleWord);
HOT208(0x08BC789Cu, func_08BC789C, Word);
// HOT208(0x0881EF0Cu, func_0881EF0C, Word);  // no comparable synthetic case yet
HOT208(0x0882B698u, func_0882B698, Word);
HOT208(0x0883768Cu, func_0883768C, Word);
HOT208(0x0886A658u, func_0886A658, Word);
HOT208(0x088853F0u, func_088853F0, Word);
HOT208(0x088875CCu, func_088875CC, Word);
HOT208(0x088CD62Cu, func_088CD62C, Word);
HOT208(0x088D07F0u, func_088D07F0, Word);
// HOT208(0x088D0CCCu, func_088D0CCC, Word);  // no comparable synthetic case yet
// HOT208(0x088E649Cu, func_088E649C, Word);  // no comparable synthetic case yet
HOT208(0x088E7004u, func_088E7004, Word);
HOT208(0x088F8688u, func_088F8688, Word);
HOT208(0x08926564u, func_08926564, Word);
HOT208(0x08929F14u, func_08929F14, Word);
HOT208(0x0893C870u, func_0893C870, Word);
HOT208(0x08949DE0u, func_08949DE0, Word);
// HOT208(0x089C9528u, func_089C9528, Word);  // no comparable synthetic case yet
// HOT208(0x08A13F1Cu, func_08A13F1C, Word);  // no comparable synthetic case yet
// HOT208(0x08A142C8u, func_08A142C8, Word);  // no comparable synthetic case yet
HOT208(0x08A29780u, func_08A29780, Word);
// HOT208(0x08A2D434u, func_08A2D434, Word);  // no comparable synthetic case yet
HOT208(0x08A812D4u, func_08A812D4, Word);
HOT208(0x08A84048u, func_08A84048, Word);
HOT208(0x08A95718u, func_08A95718, Word);
// HOT208(0x08A9AF28u, func_08A9AF28, Word);  // no comparable synthetic case yet
HOT208(0x08AA6CBCu, func_08AA6CBC, Word);
HOT208(0x08AB4864u, func_08AB4864, Word);
HOT208(0x08AC4B78u, func_08AC4B78, Float);
HOT208(0x08AC4ED4u, func_08AC4ED4, Word);
HOT208(0x08AC6658u, func_08AC6658, Word);
// HOT208(0x08AD83B8u, func_08AD83B8, Word);  // no comparable synthetic case yet
HOT208(0x08AD9958u, func_08AD9958, Word);
HOT208(0x08ADC8DCu, func_08ADC8DC, Word);
HOT208(0x08B0603Cu, func_08B0603C, Float);
HOT208(0x08B16BB0u, func_08B16BB0, Word);
HOT208(0x08B1E390u, func_08B1E390, Word);
HOT208(0x08B217ACu, func_08B217AC, Word);
HOT208(0x08B222B0u, func_08B222B0, Word);
HOT208(0x08B33950u, func_08B33950, Word);
HOT208(0x08B3F098u, func_08B3F098, Word);
HOT208(0x08B43370u, func_08B43370, Word);
// HOT208(0x08B59F6Cu, func_08B59F6C, Word);  // no comparable synthetic case yet
HOT208(0x08B8D470u, func_08B8D470, Word);
HOT208(0x08BEEB08u, func_08BEEB08, Word);
HOT208(0x08B951FCu, func_08B951FC, Word);
// HOT208(0x08BBB988u, func_08BBB988, Word);  // no comparable synthetic case yet
// HOT208(0x08BD5D54u, func_08BD5D54, Word);  // no comparable synthetic case yet
// HOT208(0x08BDA6D8u, func_08BDA6D8, Word);  // no comparable synthetic case yet
